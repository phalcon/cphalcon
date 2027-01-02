
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Additional enhancements inspired by FastRoute and Symfony
 *
 * @link    https://github.com/nikic/FastRoute
 * @license https://github.com/nikic/FastRoute/blob/master/LICENSE
 * @link    https://github.com/symfony/routing
 * @license https://github.com/symfony/routing/blob/8.1/LICENSE
 * @link    https://github.com/Jurigag/fast-micro-router-phalcon
 */

namespace Phalcon\Mvc;

use Phalcon\Cache\Adapter\AdapterInterface as CacheAdapterInterface;
use Phalcon\Config\ConfigInterface;
use Phalcon\Contracts\Mvc\MvcTypes;
use Phalcon\Di\AbstractInjectionAware;
use Phalcon\Di\DiInterface;
use Phalcon\Events\EventsAwareInterface;
use Phalcon\Events\ManagerInterface;
use Phalcon\Http\RequestInterface;
use Phalcon\Mvc\Router\Exception;
use Phalcon\Mvc\Router\Exceptions\BeforeMatchNotCallable;
use Phalcon\Mvc\Router\Exceptions\ConfigKeyMustBeArray;
use Phalcon\Mvc\Router\Exceptions\EmptyGroupOfRoutes;
use Phalcon\Mvc\Router\Exceptions\GroupRoutesMustBeArray;
use Phalcon\Mvc\Router\Exceptions\InvalidConfigSource;
use Phalcon\Mvc\Router\Exceptions\InvalidNotFoundPaths;
use Phalcon\Mvc\Router\Exceptions\InvalidRoutePosition;
use Phalcon\Mvc\Router\Exceptions\MissingGroupRouteKey;
use Phalcon\Mvc\Router\Exceptions\MissingRouteConfigKey;
use Phalcon\Mvc\Router\Exceptions\RequestServiceUnavailable;
use Phalcon\Mvc\Router\Exceptions\UnknownHttpMethod;
use Phalcon\Mvc\Router\Exceptions\WrongPathsKey;
use Phalcon\Mvc\Router\Group;
use Phalcon\Mvc\Router\GroupBeforeMatch;
use Phalcon\Mvc\Router\GroupInterface;
use Phalcon\Mvc\Router\Route;
use Phalcon\Mvc\Router\RouteInterface;
use Phalcon\Traits\Php\FileTrait;
use WeakMap;

/**
 * Phalcon\Mvc\Router is the standard framework router. Routing is the
 * process of taking a URI endpoint (that part of the URI which comes after the
 * base URL) and decomposing it into parameters to determine which module,
 * controller, and action of that controller should receive the request
 *
 * ```php
 * use Phalcon\Mvc\Router;
 *
 * $router = new Router();
 *
 * $router->add(
 *     "/documentation/{chapter}/{name}\.{type:[a-z]+}",
 *     [
 *         "controller" => "documentation",
 *         "action"     => "show",
 *     ]
 * );
 *
 * $router->handle(
 *     "/documentation/1/examples.html"
 * );
 *
 * echo $router->getControllerName();
 * ```
 *
 * @phpstan-import-type mvc_router_defaults from MvcTypes
 * @phpstan-import-type mvc_router_http_methods from MvcTypes
 * @phpstan-import-type mvc_router_config_group from MvcTypes
 * @phpstan-import-type mvc_router_config_route from MvcTypes
 * @phpstan-import-type mvc_router_dump from MvcTypes
 * @phpstan-import-type mvc_router_dumped_route from MvcTypes
 * @phpstan-import-type mvc_router_hostname_buckets from MvcTypes
 * @phpstan-import-type mvc_router_index_buckets from MvcTypes
 * @phpstan-import-type mvc_router_matches from MvcTypes
 * @phpstan-import-type mvc_router_method_buckets from MvcTypes
 * @phpstan-import-type mvc_router_mounted_route from MvcTypes
 * @phpstan-import-type mvc_router_params from MvcTypes
 * @phpstan-import-type mvc_router_paths from MvcTypes
 * @phpstan-import-type mvc_router_regex_chunks from MvcTypes
 * @phpstan-import-type mvc_router_regex_disabled from MvcTypes
 * @phpstan-import-type mvc_router_regex_mark_map from MvcTypes
 * @phpstan-import-type mvc_router_route_meta from MvcTypes
 * @phpstan-import-type mvc_router_shadow_buckets from MvcTypes
 * @phpstan-import-type mvc_router_static_buckets from MvcTypes
 */
class Router extends AbstractInjectionAware implements RouterInterface, EventsAwareInterface
{
    use FileTrait;

    /**
     * @var int
     */
    const POSITION_FIRST = 0;
    /**
     * @var int
     */
    const POSITION_LAST = 1;

    /**
     * Number of alternatives per combined-regex chunk. Empirically derived
     * (FastRoute uses ~10) - keeps each chunk below PCRE's optimizer cliff.
     *
     * @var int
     */
    const REGEX_CHUNK_SIZE = 10;

    /**
     * @var int
     */
    const URI_SOURCE_GET_URL = 0;
    /**
     * @var int
     */
    const URI_SOURCE_SERVER_REQUEST_URI = 1;

    protected string action = "";

    /**
     * Pre-merged per-method candidate buckets in attach order. For each HTTP
     * method seen on any registered route, the bucket contains the
     * method-specific routes followed by the "*" (no-constraint) routes.
     * The "*" key itself holds only the no-constraint routes - used when the
     * request method has no specific bucket.
     *
     * Built in rebuildMethodIndex(); consumed by handle() in reverse.
     *
     * @phpstan-var mvc_router_method_buckets
     */
    protected array candidatesByMethod = [];

    /**
     * Combined PCRE pattern per method bucket (chunked list of strings).
     * Each chunk uses (?|...) branch reset and (*:N) mark labels. Built
     * only when the bucket has no hostname routes and all patterns are
     * the standard `#^...$#u` shape.
     *
     * @phpstan-var mvc_router_regex_chunks
     */
    protected array combinedRegexByMethod = [];

    /**
     * Boolean per method bucket: true when the combined regex cannot be
     * built (hostname route present, exotic pattern shape, etc.).
     *
     * @phpstan-var mvc_router_regex_disabled
     */
    protected array combinedRegexDisabled = [];

    /**
     * Map from MARK label back to the route index in
     * candidatesByMethod[method]. One per chunk.
     *
     *   combinedRegexMarkMap[method][chunkIdx][markLabel] = routeIdx
     *
     * @phpstan-var mvc_router_regex_mark_map
     */
    protected array combinedRegexMarkMap = [];

    protected string controller = "";

    protected string defaultAction = "";

    protected string defaultController = "";

    protected string defaultModule = "";

    protected string defaultNamespace = "";

    /**
     * @phpstan-var mvc_router_params
     */
    protected array defaultParams = [];

    protected ?<ManagerInterface> eventsManager = null;

    /**
     * Per-method buckets of routes with hostname constraints, grouped by
     * raw hostname string. Routes are referenced by their index into
     * candidatesByMethod[method]. Built in rebuildMethodIndex().
     *
     * Shape: hostnameByMethod[method][hostname] = list of route indices.
     *
     * @phpstan-var mvc_router_hostname_buckets
     */
    protected array hostnameByMethod = [];

    /**
     * Per-method indices of routes without a hostname constraint, in
     * attach order.
     *
     * Shape: hostnameLessByMethod[method] = list of route indices into
     * candidatesByMethod[method].
     * @phpstan-var mvc_router_index_buckets
     */
    protected array hostnameLessByMethod = [];

    /**
     * @phpstan-var array<array-key, int|string>
     */
    protected array keyRouteIds = [];

    /**
     * @phpstan-var array<string, int|string>
     */
    protected array keyRouteNames = [];

    protected ?<RouteInterface> matchedRoute = null;

    /**
     * @phpstan-var mvc_router_matches
     */
    protected array matches = [];

    /**
     * @phpstan-var mvc_router_method_buckets
     */
    protected array methodRoutes = [];

    protected bool methodRoutesDirty = true;

    protected string module = "";

    protected string namespaceName = "";

    /**
     * @var array|string|null
     *
     * @phpstan-var mvc_router_paths|string|null
     */
    protected notFoundPaths = null;

    /**
     * @phpstan-var mvc_router_params
     */
    protected array params = [];

    /**
     * Lazy-write cache target set by useCache(). When non-null, handle()
     * writes buildDispatcherDump() to this cache after a successful
     * rebuild on cache miss, then clears the property to skip subsequent
     * writes.
     */
    protected ?<CacheAdapterInterface> pendingCache = null;

    protected string pendingCacheKey = "";

    protected bool removeExtraSlashes = false;

    /**
     * Single-source per-route metadata cache. One entry per route, keyed
     * by the route's intrinsic id. Replaces the previous per-method-bucket
     * replication of metadata arrays. Built once in rebuildMethodIndex().
     *
     * Shape: routeMeta[routeId] = [
     *     "pattern":     string,        // compiled pattern
     *     "isRegex":     bool,
     *     "hostname":    string|null,
     *     "hostRegex":   string|null,
     *     "beforeMatch": callable|null
     *   ]
     *
     * @phpstan-var array<string, mvc_router_route_meta>
     */
    protected array routeMeta = [];

    /**
     * @phpstan-var list<RouteInterface>
     */
    protected array routes = [];

    /**
     * Static-route hash, populated by rebuildMethodIndex(). For each method
     * bucket (including "*"), maps URI => list of routes whose compiled
     * pattern is a literal string equal to that URI.
     *
     * @phpstan-var mvc_router_static_buckets
     */
    protected array staticByMethod = [];

    /**
     * Shadow-detection map. If staticShadowedByMethod[method][uri] is set,
     * the static URI in that bucket is shadowed by a later-attached regex
     * route - the fast path MUST NOT be used; fall through to the dynamic
     * loop so the regex wins (reverse-iteration semantics).
     *
     * @phpstan-var mvc_router_shadow_buckets
     */
    protected array staticShadowedByMethod = [];

    /**
    * @var int
     */
    protected uriSource = self::URI_SOURCE_GET_URL;

    protected bool wasMatched = false;

    /**
     * The values that mount() gave to the routes of a group, and the values of
     * the routes themselves. A group can be mounted again with new values.
     *
     * @phpstan-var WeakMap<RouteInterface, mvc_router_mounted_route>|null
     */
    private static ?<WeakMap> mountedRoutes = null;

    /**
     * Phalcon\Mvc\Router constructor
     *
     * @param bool defaultRoutes
     */
    public function __construct(bool defaultRoutes = true)
    {
        if defaultRoutes {
            /**
             * Two routes are added by default to match /:controller/:action and
             * /:controller/:action/:params
             */
            this->attach(
                new Route(
                    "#^/([\\w0-9\\_\\-]+)[/]{0,1}$#u",
                    [
                        "controller": 1
                    ]
                )
            );

            this->attach(
                new Route(
                    "#^/([\\w0-9\\_\\-]+)/([\\w0-9\\.\\_]+)(/.*)?$#u",
                    [
                        "controller": 1,
                        "action":     2,
                        "params":     3
                    ]
                )
            );
        }
    }

    /**
     * Adds a route to the router without any HTTP constraint
     *
     *```php
     * use Phalcon\Mvc\Router;
     *
     * $router->add("/about", "About::index");
     *
     * $router->add(
     *     "/about",
     *     "About::index",
     *     ["GET", "POST"]
     * );
     *
     * $router->add(
     *     "/about",
     *     "About::index",
     *     ["GET", "POST"],
     *     Router::POSITION_FIRST
     * );
     *```
     *
     * @param string            $pattern
     * @param array|string|null $paths = [
     *                                 'module => '',
     *                                 'controller' => '',
     *                                 'action' => '',
     *                                 'namespace' => ''
     *                                 ]
     * @param array|string|null $httpMethods
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function add(
         string pattern,
        var paths = null,
        var httpMethods = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        var route;

        /**
         * Every route is internally stored as a Phalcon\Mvc\Router\Route
         */
        let route = new Route(pattern, paths, httpMethods);

        this->attach(route, position);

        return route;
    }

    /**
     * Adds a route to the router that only match if the HTTP method is CONNECT
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addConnect(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "CONNECT", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is DELETE
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addDelete(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "DELETE", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is GET
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addGet(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "GET", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is HEAD
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addHead(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "HEAD", position);
    }

    /**
     * Add a route to the router that only match if the HTTP method is OPTIONS
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addOptions(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "OPTIONS", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is PATCH
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addPatch(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "PATCH", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is POST
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addPost(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "POST", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is PURGE
     * (Squid and Varnish support)
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addPurge(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "PURGE", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is PUT
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addPut(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "PUT", position);
    }

    /**
     * Adds a route to the router that only match if the HTTP method is TRACE
     *
     * @param string            $pattern
     * @param array|string|null $paths  = [
     *                                  'module => '',
     *                                  'controller' => '',
     *                                  'action' => '',
     *                                  'namespace' => ''
     *                                  ]
     * @param int               $position
     *
     * @return RouteInterface
     */
    public function addTrace(
         string pattern,
        var paths = null,
        int position = Router::POSITION_LAST
    ) -> <RouteInterface> {
        return this->add(pattern, paths, "TRACE", position);
    }

    /**
     * Attach Route object to the routes stack.
     *
     * ```php
     * use Phalcon\Mvc\Router;
     * use Phalcon\Mvc\Router\Route;
     *
     * class CustomRoute extends Route {
     *      // ...
     * }
     *
     * $router = new Router();
     *
     * $router->attach(
     *     new CustomRoute("/about", "About::index", ["GET", "HEAD"]),
     *     Router::POSITION_FIRST
     * );
     * ```
     *
     * @param RouteInterface $route
     * @param int            $position
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function attach(
        <RouteInterface> route,
        int position = Router::POSITION_LAST
    ) -> <static> {
        switch position {
            case self::POSITION_LAST:
                let this->routes[] = route;
                break;
            case self::POSITION_FIRST:
                let this->routes = array_merge([route], this->routes);
                break;
            default:
                throw new InvalidRoutePosition();
        }

        let this->methodRoutesDirty = true;

        return this;
    }

    /**
     * Produces a pure-data array describing every piece of state needed
     * to reconstruct this router. The returned array is var_export-able
     * (no closures). Used by dumpDispatcher() and by
     * Phalcon\Cache integration via useCache().
     *
     * Throws when a route has a Closure beforeMatch or converter - those
     * cannot be cached.
     *
     * @throws \Phalcon\Mvc\Router\Exception
     *
     * @phpstan-return mvc_router_dump
     */
    public function buildDispatcherDump() -> array
    {
        var route, cb, converters, convName, converter, dumpedRoutes,
            routeToIdx, scalarIdx, scalarSubKey, scalarVal,
            methodRoutesScalar, candidatesScalar, staticScalar,
            innerKey, innerVal, mostInnerVal, mostInnerArr,
            meta, routeId, routeMeta;

        if this->methodRoutesDirty {
            this->rebuildMethodIndex();
        }

        let dumpedRoutes = [];
        let routeToIdx   = [];

        for scalarIdx, route in this->routes {
            let routeToIdx[spl_object_id(route)] = scalarIdx;

            let cb = route->getBeforeMatch();
            if typeof cb == "object" && (
                cb instanceof \Closure ||
                (cb instanceof GroupBeforeMatch && cb->hasClosure())
            ) {
                throw new Exception(
                    "Cannot cache router: route id '" . route->getRouteId() .
                    "' has a Closure beforeMatch - only string/array callables are cacheable"
                );
            }

            let converters = route->getConverters();
            if typeof converters === "array" {
                for convName, converter in converters {
                    if converter instanceof \Closure {
                        throw new Exception(
                            "Cannot cache router: route id '" . route->getRouteId() .
                            "' has a Closure converter for '" . convName .
                            "' - only string/array callables are cacheable"
                        );
                    }
                }
            }

            if typeof cb == "object" && cb instanceof GroupBeforeMatch {
                let cb = cb->toArray();
            }

            let dumpedRoutes[] = [
                "class":       get_class(route),
                "pattern":     route->getPattern(),
                "paths":       route->getPaths(),
                "methods":     route->getHttpMethods(),
                "hostname":    route->getHostname(),
                "name":        route->getName(),
                "id":          route->getRouteId(),
                "beforeMatch": cb,
                "converters":  converters
            ];
        }

        let methodRoutesScalar = [];
        for innerKey, innerVal in this->methodRoutes {
            let mostInnerArr = [];
            for scalarVal in innerVal {
                let mostInnerArr[] = routeToIdx[spl_object_id(scalarVal)];
            }
            let methodRoutesScalar[innerKey] = mostInnerArr;
        }

        let candidatesScalar = [];
        for innerKey, innerVal in this->candidatesByMethod {
            let mostInnerArr = [];
            for scalarVal in innerVal {
                let mostInnerArr[] = routeToIdx[spl_object_id(scalarVal)];
            }
            let candidatesScalar[innerKey] = mostInnerArr;
        }

        let staticScalar = [];
        for innerKey, innerVal in this->staticByMethod {
            let staticScalar[innerKey] = [];
            for scalarSubKey, mostInnerVal in innerVal {
                let mostInnerArr = [];
                for scalarVal in mostInnerVal {
                    let mostInnerArr[] = routeToIdx[spl_object_id(scalarVal)];
                }
                let staticScalar[innerKey][scalarSubKey] = mostInnerArr;
            }
        }

        /**
         * The condition of a route is also in the data of the route
         */
        let routeMeta = [];
        for routeId, meta in this->routeMeta {
            let cb = meta["beforeMatch"];
            if typeof cb == "object" && cb instanceof GroupBeforeMatch {
                let cb = cb->toArray();
            }

            let routeMeta[routeId] = array_merge(meta, ["beforeMatch": cb]);
        }

        return [
            "version":                1,
            "routes":                 dumpedRoutes,
            "methodRoutes":           methodRoutesScalar,
            "candidatesByMethod":     candidatesScalar,
            "staticByMethod":         staticScalar,
            "staticShadowedByMethod": this->staticShadowedByMethod,
            "hostnameByMethod":       this->hostnameByMethod,
            "hostnameLessByMethod":   this->hostnameLessByMethod,
            "combinedRegexByMethod":  this->combinedRegexByMethod,
            "combinedRegexDisabled":  this->combinedRegexDisabled,
            "combinedRegexMarkMap":   this->combinedRegexMarkMap,
            "routeMeta":              routeMeta
        ];
    }

    /**
     * Removes all the pre-defined routes
     */
    public function clear() -> void
    {
        let this->routes                 = [],
            this->methodRoutes           = [],
            this->candidatesByMethod     = [],
            this->routeMeta              = [],
            this->staticByMethod         = [],
            this->staticShadowedByMethod = [],
            this->hostnameByMethod       = [],
            this->hostnameLessByMethod   = [],
            this->combinedRegexByMethod  = [],
            this->combinedRegexDisabled  = [],
            this->combinedRegexMarkMap   = [],
            this->methodRoutesDirty      = true;
    }

    /**
     * File-shaped helper around buildDispatcherDump(). Writes the dump as
     * a `<?php return [...];` file, atomically (temp + rename) so concurrent
     * dumps don't corrupt the result.
     *
     * @throws \Phalcon\Mvc\Router\Exception
     */
    public function dumpDispatcher(string path) -> void
    {
        var dump, php, tmpPath;

        let dump    = this->buildDispatcherDump();
        let php     = "<?php\nreturn " . var_export(dump, true) . ";\n";
        let tmpPath = path . ".tmp." . (string) getmypid();

        if this->phpFilePutContents(tmpPath, php) === false {
            throw new Exception("Failed to write router cache temp file: " . tmpPath);
        }

        if !rename(tmpPath, path) {
            this->phpUnlink(tmpPath);
            throw new Exception("Failed to commit router cache: " . path);
        }
    }

    /**
     * Returns the processed action name
     */
    public function getActionName() -> string
    {
        return this->action;
    }

    /**
     * Returns the processed controller name
     */
    public function getControllerName() -> string
    {
        return this->controller;
    }

    /**
     * Returns an array of default parameters
     *
     * @phpstan-return array<string, mixed>
     */
    public function getDefaults() -> array
    {
        return [
            "namespace":  this->defaultNamespace,
            "module":     this->defaultModule,
            "controller": this->defaultController,
            "action":     this->defaultAction,
            "params":     this->defaultParams
        ];
    }

    /**
     * Returns the internal event manager
     */
    public function getEventsManager() -> <ManagerInterface> | null
    {
        return this->eventsManager;
    }

    /**
     * @phpstan-return array<array-key, int|string>
     */
    public function getKeyRouteIds() -> array
    {
        return this->keyRouteIds;
    }

    /**
     * @phpstan-return array<string, int|string>
     */
    public function getKeyRouteNames() -> array
    {
        return this->keyRouteNames;
    }

    /**
     * Returns the route that matches the handled URI
     */
    public function getMatchedRoute() -> <RouteInterface> | null
    {
        return this->matchedRoute;
    }

    /**
     * Returns the sub expressions in the regular expression matched
     *
     * @phpstan-return mvc_router_matches
     */
    public function getMatches() -> array
    {
        return this->matches;
    }

    /**
     * Returns the routes indexed by HTTP method.
     * Routes with no HTTP constraint are stored under the "*" key.
     *
     * @phpstan-return mvc_router_method_buckets
     */
    public function getMethodRoutes() -> array
    {
        if this->methodRoutesDirty {
            this->rebuildMethodIndex();
        }

        return this->methodRoutes;
    }

    /**
     * Returns the processed module name
     */
    public function getModuleName() -> string
    {
        return this->module;
    }

    /**
     * Returns the processed namespace name
     */
    public function getNamespaceName() -> string
    {
        return this->namespaceName;
    }

    /**
     * Returns the processed parameters
     *
     * @phpstan-return mvc_router_params
     */
    public function getParams() -> array
    {
        return this->params;
    }

    /**
     * Get rewrite info. This info is read from $_GET["_url"].
     * This returns '/' if the rewrite information cannot be read
     */
    public function getRewriteUri() -> string
    {
        var url;

        /**
         * By default we use $_GET["url"] to obtain the rewrite information
         */
        if (self::URI_SOURCE_GET_URL === this->uriSource) {
            if fetch url, _GET["_url"] {
                if !empty url {
                    return this->extractRealUri(url);
                }
            }
        } else {
            /**
             * Otherwise use the standard $_SERVER["REQUEST_URI"]
             */
            if fetch url, _SERVER["REQUEST_URI"] {
                if !empty url {
                    return this->extractRealUri(url);
                }
            }
        }

        return "/";
    }

    /**
     * Returns a route object by its id
     *
     * @param mixed $routeId
     *
     * @return RouteInterface|bool
     */
    public function getRouteById(var routeId) -> <RouteInterface> | bool
    {
        var localRouteId, route, key;

        if fetch key, this->keyRouteIds[routeId] {
            return this->routes[key];
        }

        for key, route in this->routes {
            let localRouteId = route->getRouteId();
            let this->keyRouteIds[localRouteId] = key;

            if localRouteId == routeId {
                return route;
            }
        }

        return false;
    }

    /**
     * Returns a route object by its name
     */
    public function getRouteByName(string name) -> bool | <RouteInterface>
    {
        var route, routeName, key;

        if fetch key, this->keyRouteNames[name] {
            return this->routes[key];
        }

        for key, route in this->routes {
            let routeName = route->getName();

            if !empty routeName {
                let this->keyRouteNames[routeName] = key;

                if routeName == name {
                    return route;
                }
            }
        }

        return false;
    }

    /**
     * Returns all the routes defined in the router
     *
     * @return array
     */
    public function getRoutes() -> <RouteInterface[]>
    {
        return this->routes;
    }

    /**
     * Handles routing information received from the rewrite engine
     *
     *```php
     * // Passing a URL
     * $router->handle("/posts/edit/1");
     *```
     *
     * @param string uri
     *
     * @return void
     */
    public function handle(string uri) -> void
    {
        var action, beforeMatch, candidateMethod, candidateRoutes, container,
            controller, converter, converters, currentHostName, eventsManager,
            handledUri, hostname, matched, matches, matchPosition,
            module, notFoundPaths, params, paramsStr, part, parts, paths,
            pattern, position, realUri, regexHostName, request, requestMethod,
            route, routeFound, routeId, routeIdx, routeMeta, staticBeforeMatch,
            staticBucket, staticBucketMethod, staticHostname, staticHostRegex,
            staticMatched, staticRoute, strParams, vetoedRoutes, vnamespace;

        if !uri {
            /**
             * If 'uri' isn't passed as parameter it reads _GET["_url"]
             */
            let realUri = this->getRewriteUri();
        } else {
            let realUri = this->extractRealUri(uri);
        }

        /**
         * Remove extra slashes in the route
         */
        if this->removeExtraSlashes && realUri !== "/" {
            let handledUri = rtrim(realUri, "/");
        } else {
            let handledUri = realUri;
        }

        if empty handledUri {
            let handledUri = "/";
        }

        let currentHostName = null,
            routeFound = false,
            parts = [],
            params = [],
            matches = null,
            vetoedRoutes = [],
            this->matches = [],
            this->wasMatched = false,
            this->matchedRoute = null;

        let eventsManager = this->eventsManager;
        if eventsManager !== null {
            eventsManager->fire("router:beforeCheckRoutes", this);
        }

        /**
         * Retrieve the request service from the container
         */
        let container = <DiInterface> this->container;
        if container === null {
            throw new RequestServiceUnavailable();
        }

        let request = <RequestInterface> container->get("request");

        /**
         * Build a candidate list of routes that match the request method.
         * Routes with no HTTP constraint are stored under "*" and are always
         * included. This avoids iterating the full route array per request.
         */
        if this->methodRoutesDirty {
            this->rebuildMethodIndex();
        }

        let requestMethod   = request->getMethod(),
            candidateMethod = requestMethod,
            candidateRoutes = [];

        /**
         * The combined-regex fast path below reads the bucket that gave the
         * candidates. A method with no bucket of its own uses the "*" bucket.
         */
        if !fetch candidateRoutes, this->candidatesByMethod[requestMethod] {
            let candidateMethod = "*";

            fetch candidateRoutes, this->candidatesByMethod["*"];
        }

        if typeof candidateRoutes !== "array" {
            let candidateRoutes = [];
        }

        /**
         * Resolve the current hostname once if any hostname-constrained
         * route exists in the candidate bucket. Subsequent per-route
         * checks below see a non-null currentHostName and skip their own
         * lazy fetch.
         */
        if isset this->hostnameByMethod[requestMethod]
            && !empty this->hostnameByMethod[requestMethod] {
            let currentHostName = request->getHttpHost();
        } elseif isset this->hostnameByMethod["*"]
            && !empty this->hostnameByMethod["*"] {
            let currentHostName = request->getHttpHost();
        }

        /**
         * Static-route fast path: O(1) lookup for literal URIs that are not
         * shadowed by a later-attached regex in the same bucket. Disabled
         * when an events manager is attached, so per-route events fire from
         * the regular loop and preserve their existing semantics.
         */
        if eventsManager === null {
            let staticBucketMethod = null;

            if isset this->staticByMethod[requestMethod][handledUri]
                && !isset this->staticShadowedByMethod[requestMethod][handledUri] {
                let staticBucketMethod = requestMethod;
            } elseif !isset this->candidatesByMethod[requestMethod]
                && isset this->staticByMethod["*"][handledUri]
                && !isset this->staticShadowedByMethod["*"][handledUri] {
                /**
                 * Only a method with no bucket of its own uses the "*"
                 * bucket. A method bucket has the "*" routes too, and its
                 * shadow flags apply.
                 */
                let staticBucketMethod = "*";
            }

            if staticBucketMethod !== null {
                let staticBucket = this->staticByMethod[staticBucketMethod][handledUri];

                for staticRoute in reverse staticBucket {
                    let staticHostname = staticRoute->getHostName();

                    if staticHostname !== null {
                        if currentHostName === null {
                            let currentHostName = request->getHttpHost();
                        }

                        if !currentHostName {
                            continue;
                        }

                        let staticHostRegex = staticRoute->getCompiledHostName();

                        if staticHostRegex !== null {
                            let staticMatched = preg_match(staticHostRegex, currentHostName);
                        } else {
                            let staticMatched = currentHostName == staticHostname;
                        }

                        if !staticMatched {
                            continue;
                        }
                    }

                    let staticBeforeMatch = staticRoute->getBeforeMatch();

                    if staticBeforeMatch !== null {
                        if unlikely !is_callable(staticBeforeMatch) {
                            throw new BeforeMatchNotCallable();
                        }

                        let routeFound = {staticBeforeMatch}(handledUri, staticRoute, this);

                        if !routeFound {
                            /**
                             * The per-route loop does not call this
                             * beforeMatch again.
                             */
                            let vetoedRoutes[staticRoute->getRouteId()] = true;

                            continue;
                        }
                    }

                    let routeFound         = true,
                        matches            = null,
                        parts              = staticRoute->getPaths(),
                        this->matchedRoute = staticRoute;

                    break;
                }
            }
        }

        /**
         * Combined-regex fast path: one preg_match per chunk replaces N
         * per-route preg_matches. Disabled when events are attached or the
         * bucket has hostname constraints, named groups or a "|" outside a
         * group.
         */
        var combinedChunks, combinedMarkMaps, combinedChunkIdx, combinedChunk,
            combinedMatchesLocal, combinedMarkLabel, combinedRouteIdx,
            combinedRoute, combinedRouteMeta, combinedBeforeMatch,
            combinedPaths, combinedConverters, combinedPart, combinedPosition,
            combinedMatchPosition, combinedConverter;

        if !routeFound
            && eventsManager === null
            && !isset this->combinedRegexDisabled[candidateMethod]
            && fetch combinedChunks, this->combinedRegexByMethod[candidateMethod]
        {
            let combinedMarkMaps = this->combinedRegexMarkMap[candidateMethod];

            for combinedChunkIdx, combinedChunk in combinedChunks {
                let combinedMatchesLocal = [];

                if !preg_match(combinedChunk, handledUri, combinedMatchesLocal) {
                    continue;
                }

                let combinedMarkLabel = combinedMatchesLocal["MARK"];

                /**
                 * The label is internal. The matches of the per-route loop
                 * do not have it.
                 */
                unset combinedMatchesLocal["MARK"];

                if !fetch combinedRouteIdx, combinedMarkMaps[combinedChunkIdx][combinedMarkLabel] {
                    continue;
                }

                let combinedRoute     = candidateRoutes[combinedRouteIdx],
                    combinedRouteMeta = this->routeMeta[combinedRoute->getRouteId()];

                let combinedBeforeMatch = combinedRouteMeta["beforeMatch"];

                if combinedBeforeMatch !== null {
                    if unlikely !is_callable(combinedBeforeMatch) {
                        throw new BeforeMatchNotCallable();
                    }

                    /**
                     * A veto sends the request to the per-route loop. The
                     * next match can be an earlier-attached route of this
                     * chunk, which the next chunk does not have.
                     */
                    if !{combinedBeforeMatch}(handledUri, combinedRoute, this) {
                        let vetoedRoutes[combinedRoute->getRouteId()] = true;

                        break;
                    }
                }

                let combinedPaths      = combinedRoute->getPaths(),
                    parts              = combinedPaths,
                    matches            = combinedMatchesLocal,
                    combinedConverters = combinedRoute->getConverters(),
                    this->matches      = combinedMatchesLocal,
                    this->matchedRoute = combinedRoute,
                    routeFound         = true;

                for combinedPart, combinedPosition in combinedPaths {
                    if unlikely typeof combinedPart !== "string" {
                        throw new WrongPathsKey(combinedPart);
                    }

                    if typeof combinedPosition !== "string" && typeof combinedPosition !== "integer" {
                        continue;
                    }

                    if fetch combinedMatchPosition, combinedMatchesLocal[combinedPosition] {
                        if typeof combinedConverters === "array" && fetch combinedConverter, combinedConverters[combinedPart] {
                            let parts[combinedPart] = {combinedConverter}(combinedMatchPosition);
                            continue;
                        }

                        let parts[combinedPart] = combinedMatchPosition;
                    } else {
                        if typeof combinedConverters === "array" && fetch combinedConverter, combinedConverters[combinedPart] {
                            let parts[combinedPart] = {combinedConverter}(combinedPosition);
                        } elseif typeof combinedPosition === "integer" {
                            unset parts[combinedPart];
                        }
                    }
                }

                break;
            }
        }

        /**
         * Routes are traversed in reversed order. Skipped when the static
         * fast path already produced a match.
         */
        if !routeFound {
            for routeIdx, route in array_reverse(candidateRoutes, true) {
            let routeId = route->getRouteId();

            /**
             * A fast path called the beforeMatch of this route, and it
             * returned false.
             */
            if isset vetoedRoutes[routeId] {
                continue;
            }

            let routeMeta = this->routeMeta[routeId],
                params    = [],
                matches   = null;

            /**
             * Look for hostname constraints
             */
            let hostname = routeMeta["hostname"];
            if hostname !== null {
                /**
                 * Check if the current hostname is the same as the route
                 */
                if currentHostName === null {
                    let currentHostName = request->getHttpHost();
                }

                /**
                 * No HTTP_HOST, maybe in CLI mode?
                 */
                if !currentHostName {
                    continue;
                }

                /**
                 * Check if the hostname restriction is the same as the current
                 * in the route
                 */
                let regexHostName = routeMeta["hostRegex"];

                if regexHostName !== null {
                    let matched = preg_match(regexHostName, currentHostName);
                } else {
                    let matched = currentHostName == hostname;
                }

                if !matched {
                    continue;
                }
            }

            if typeof eventsManager === "object" {
                eventsManager->fire("router:beforeCheckRoute", this, route);
            }

            /**
             * If the route has parentheses use preg_match
             */
            let pattern = routeMeta["pattern"];

            if routeMeta["isRegex"] {
                let routeFound = preg_match(pattern, handledUri, matches);
            } else {
                let routeFound = pattern == handledUri;
            }

            /**
             * Check for beforeMatch conditions
             */
            if routeFound {
                if typeof eventsManager === "object" {
                    eventsManager->fire("router:matchedRoute", this, route);
                }

                let beforeMatch = routeMeta["beforeMatch"];
                if beforeMatch !== null {
                    /**
                     * Check first if the callback is callable
                     */
                    if unlikely !is_callable(beforeMatch) {
                        throw new BeforeMatchNotCallable();
                    }

                    /**
                     * Check first if the callback is callable
                     */
                    let routeFound = {beforeMatch}(handledUri, route, this);
                }

            } else {
                if typeof eventsManager === "object" {
                    let routeFound = eventsManager->fire("router:notMatchedRoute", this, route);
                }
            }

            if routeFound {
                /**
                 * Start from the default paths
                 */
                let paths = route->getPaths(),
                    parts = paths;

                /**
                 * Check if the matches has variables
                 */
                if typeof matches === "array" {
                    /**
                     * Get the route converters if any
                     */
                    let converters = route->getConverters();

                    for part, position in paths {
                        if unlikely typeof part !== "string" {
                            throw new WrongPathsKey(part);
                        }

                        if typeof position !== "string" && typeof position !== "integer" {
                            continue;
                        }

                        if fetch matchPosition, matches[position] {
                            /**
                             * Check if the part has a converter
                             */
                            if typeof converters === "array" {
                                if fetch converter, converters[part] {
                                    let parts[part] = {converter}(matchPosition);

                                    continue;
                                }
                            }

                            /**
                             * Update the parts if there is no converter
                             */
                            let parts[part] = matchPosition;
                        } else {
                            /**
                             * Apply the converters anyway
                             */
                            if typeof converters === "array" && fetch converter, converters[part] {
                                let parts[part] = {converter}(position);
                            } elseif typeof position === "integer" {
                                /**
                                 * Remove the path if the parameter was not
                                 * matched
                                 */
                                unset parts[part];
                            }
                        }
                    }

                    /**
                     * Update the matches generated by preg_match
                     */
                    let this->matches = matches;
                }

                let this->matchedRoute = route;

                break;
            }
            }
        }

        /**
         * Update the wasMatched property indicating if the route was matched
         */
        if routeFound {
            let this->wasMatched = true;
        } else {
            let this->wasMatched = false;
        }

        /**
         * The route wasn't found, try to use the not-found paths
         */
        if !routeFound {
            let notFoundPaths = this->notFoundPaths;

            if notFoundPaths !== null {
                let parts = Route::getRoutePaths(notFoundPaths),
                    routeFound = true;
            }
        }

        /**
         * Use default values before we overwrite them if the route is matched
         */
        let this->namespaceName = this->defaultNamespace,
            this->module = this->defaultModule,
            this->controller = this->defaultController,
            this->action = this->defaultAction,
            this->params = this->defaultParams;

        if routeFound {
            /**
             * Check for a namespace
             */
            if fetch vnamespace, parts["namespace"] {
                let this->namespaceName = vnamespace;

                unset parts["namespace"];
            }

            /**
             * Check for a module
             */
            if fetch module, parts["module"] {
                let this->module = module;

                unset parts["module"];
            }

            /**
             * Check for a controller
             */
            if fetch controller, parts["controller"] {
                let this->controller = controller;

                unset parts["controller"];
            }

            /**
             * Check for an action
             */
            if fetch action, parts["action"] {
                let this->action = action;

                unset parts["action"];
            }

            /**
             * Check for parameters
             */
            if fetch paramsStr, parts["params"] {
                if typeof paramsStr == "string" {
                    let strParams = trim(paramsStr, "/");

                    if strParams !== "" {
                        let params = explode("/", strParams);
                    }
                }

                unset parts["params"];
            }

            if !empty params {
                let this->params = array_merge(params, parts);
            } else {
                let this->params = parts;
            }
        }

        if typeof eventsManager === "object" {
            eventsManager->fire("router:afterCheckRoutes", this);
        }

        if this->pendingCache !== null {
            this->pendingCache->set(this->pendingCacheKey, this->buildDispatcherDump());
            let this->pendingCache    = null,
                this->pendingCacheKey = "";
        }
    }

    /**
     * Returns whether controller name should not be mangled
     */
    public function isExactControllerName() -> bool
    {
        return true;
    }

    /**
     * File-shaped helper around loadDispatcherFromArray(). Includes the
     * file (opcache-friendly) and forwards the return value.
     *
     * @throws \Phalcon\Mvc\Router\Exception
     */
    public function loadDispatcher(string path) -> void
    {
        var dump;

        if !this->phpFileExists(path) {
            throw new Exception("Router cache not found: " . path);
        }

        let dump = require path;

        if typeof dump !== "array" {
            throw new Exception(
                "Router cache is corrupt or invalid (expected array, got " . gettype(dump) . "): " . path
            );
        }

        this->loadDispatcherFromArray(dump);
    }

    /**
     * Inverse of buildDispatcherDump(). Reconstructs every Route from the
     * scalar `routes` entries (preserving subclass and routeId), restores
     * every index, and marks the indexes clean so handle() skips rebuild.
     *
     * @throws \Phalcon\Mvc\Router\Exception
     *
     * @phpstan-param array<string, mixed> $dump
     */
    public function loadDispatcherFromArray(array dump) -> void
    {
        var routeData, route, routeClass, beforeMatch, converters,
            convName, converter, rebuiltRoutes, methodRoutesRehydrated,
            candidatesRehydrated, staticRehydrated, innerKey, innerVal,
            scalarIdx, scalarSubKey, mostInnerVal, mostInnerArr,
            beforeMatches, meta, routeId, routeMeta;
        int dumpVersion;

        if !isset dump["version"] {
            throw new Exception("Router cache is missing 'version' field");
        }

        let dumpVersion = (int) dump["version"];

        if dumpVersion !== 1 {
            throw new Exception(
                "Router cache version " . dumpVersion . " is not supported (this build supports version 1)"
            );
        }

        if !isset dump["routes"] {
            throw new Exception("Router cache is missing 'routes' field");
        }

        let beforeMatches = [];
        let rebuiltRoutes = [];

        for routeData in dump["routes"] {
            let routeClass = routeData["class"];
            let route      = new {routeClass}(routeData["pattern"], routeData["paths"], routeData["methods"]);

            if routeData["hostname"] !== null {
                route->setHostname(routeData["hostname"]);
            }

            if routeData["name"] !== null {
                route->setName(routeData["name"]);
            }

            route->setRouteId(routeData["id"]);

            let beforeMatch = routeData["beforeMatch"];
            if typeof beforeMatch == "array" && isset beforeMatch["group"] {
                let beforeMatch = new GroupBeforeMatch(beforeMatch["group"], beforeMatch["route"]);
            }

            if beforeMatch !== null {
                route->beforeMatch(beforeMatch);
            }

            let routeId                = routeData["id"],
                beforeMatches[routeId] = beforeMatch;

            let converters = routeData["converters"];
            if typeof converters === "array" {
                for convName, converter in converters {
                    route->convert(convName, converter);
                }
            }

            let rebuiltRoutes[] = route;
        }

        let this->routes = rebuiltRoutes;

        let methodRoutesRehydrated = [];
        for innerKey, innerVal in dump["methodRoutes"] {
            let mostInnerArr = [];
            for scalarIdx in innerVal {
                let mostInnerArr[] = this->routes[scalarIdx];
            }
            let methodRoutesRehydrated[innerKey] = mostInnerArr;
        }

        let candidatesRehydrated = [];
        for innerKey, innerVal in dump["candidatesByMethod"] {
            let mostInnerArr = [];
            for scalarIdx in innerVal {
                let mostInnerArr[] = this->routes[scalarIdx];
            }
            let candidatesRehydrated[innerKey] = mostInnerArr;
        }

        let staticRehydrated = [];
        for innerKey, innerVal in dump["staticByMethod"] {
            let staticRehydrated[innerKey] = [];
            for scalarSubKey, mostInnerVal in innerVal {
                let mostInnerArr = [];
                for scalarIdx in mostInnerVal {
                    let mostInnerArr[] = this->routes[scalarIdx];
                }
                let staticRehydrated[innerKey][scalarSubKey] = mostInnerArr;
            }
        }

        let routeMeta = [];
        for routeId, meta in dump["routeMeta"] {
            let beforeMatch = null;
            if isset beforeMatches[routeId] {
                let beforeMatch = beforeMatches[routeId];
            }

            let routeMeta[routeId] = array_merge(meta, ["beforeMatch": beforeMatch]);
        }

        let this->methodRoutes           = methodRoutesRehydrated,
            this->candidatesByMethod     = candidatesRehydrated,
            this->staticByMethod         = staticRehydrated,
            this->staticShadowedByMethod = dump["staticShadowedByMethod"],
            this->hostnameByMethod       = dump["hostnameByMethod"],
            this->hostnameLessByMethod   = dump["hostnameLessByMethod"],
            this->combinedRegexByMethod  = dump["combinedRegexByMethod"],
            this->combinedRegexDisabled  = dump["combinedRegexDisabled"],
            this->combinedRegexMarkMap   = dump["combinedRegexMarkMap"],
            this->routeMeta              = routeMeta,
            this->keyRouteIds            = [],
            this->keyRouteNames          = [],
            this->methodRoutesDirty      = false;
    }

    /**
     * Loads routes from an array or Phalcon\Config\Config instance.
     *
     * ```php
     * $router->loadFromConfig(
     *     [
     *         'routes' => [
     *             [
     *                 'method'  => 'get',
     *                 'pattern' => '/users',
     *                 'paths'   => 'Users::index',
     *             ],
     *         ],
     *     ]
     * );
     * ```
     *
     * @param array|ConfigInterface config
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function loadFromConfig(var config) -> <static>
    {
        var routes, routeData, defaults, notFoundPaths, removeExtra, groups, groupData;

        if typeof config === "object" {
            if !(config instanceof ConfigInterface) {
                throw new InvalidConfigSource();
            }
            let config = config->toArray();
        }

        if typeof config !== "array" {
            throw new InvalidConfigSource();
        }

        if isset config["removeExtraSlashes"] {
            let removeExtra = config["removeExtraSlashes"];
            this->removeExtraSlashes((bool) removeExtra);
        }

        if isset config["defaults"] {
            let defaults = config["defaults"];
            if typeof defaults !== "array" {
                throw new ConfigKeyMustBeArray("defaults");
            }
            this->setDefaults(defaults);
        }

        if fetch routes, config["routes"] {
            if typeof routes !== "array" {
                throw new ConfigKeyMustBeArray("routes");
            }
            for routeData in routes {
                this->addRouteFromConfig(routeData);
            }
        }

        if fetch groups, config["groups"] {
            if typeof groups !== "array" {
                throw new ConfigKeyMustBeArray("groups");
            }
            for groupData in groups {
                this->mountGroupFromConfig(groupData);
            }
        }

        if fetch notFoundPaths, config["notFound"] {
            this->notFound(notFoundPaths);
        }

        return this;
    }

    /**
     * Mounts a group of routes in the router
     *
     * @param GroupInterface group
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function mount(<GroupInterface> group) -> <static>
    {
        var groupRoutes, beforeMatch, hostname, mounted, mountedRoutes,
            route, routeCondition, routeHostname, eventsManager;

        let eventsManager = this->eventsManager;

        if typeof eventsManager == "object" {
            eventsManager->fire("router:beforeMount", this, group);
        }

        let groupRoutes = group->getRoutes();

        if unlikely empty groupRoutes {
            throw new EmptyGroupOfRoutes();
        }

        let beforeMatch = group->getBeforeMatch(),
            hostname    = group->getHostName();

        if self::mountedRoutes === null {
            let self::mountedRoutes = new WeakMap();
        }

        let mountedRoutes = self::mountedRoutes;

        for route in groupRoutes {
            let routeCondition = route->getBeforeMatch(),
                routeHostname  = route->getHostName();

            /**
             * The group is mounted again: the values of the last mount are
             * not the ones of the route
             */
            if mountedRoutes->offsetExists(route) {
                let mounted = mountedRoutes->offsetGet(route);

                if routeCondition === mounted["condition"] {
                    let routeCondition = mounted["routeCondition"];
                }

                if routeHostname === mounted["hostname"] {
                    let routeHostname = mounted["routeHostname"];
                }
            }

            /**
             * The condition of the group does not replace the one of the route
             */
            if beforeMatch !== null {
                if routeCondition === null || beforeMatch === routeCondition {
                    route->beforeMatch(beforeMatch);
                } else {
                    route->beforeMatch(
                        new GroupBeforeMatch(beforeMatch, routeCondition)
                    );
                }
            }

            if hostname !== null && routeHostname === null {
                route->setHostName(hostname);
            }

            mountedRoutes->offsetSet(
                route,
                [
                    "condition"      : route->getBeforeMatch(),
                    "hostname"       : route->getHostName(),
                    "routeCondition" : routeCondition,
                    "routeHostname"  : routeHostname
                ]
            );

            this->attach(route);
        }

        return this;
    }

    /**
     * Set a group of paths to be returned when none of the defined routes are
     * matched
     *
     * @param array|string|null paths
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function notFound(var paths) -> <static>
    {
        if unlikely (typeof paths !== "array" && typeof paths !== "string") {
            throw new InvalidNotFoundPaths();
        }

        let this->notFoundPaths = paths;

        return this;
    }

    /**
     * Set whether router must remove the extra slashes in the handled routes
     *
     * @param bool remove
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function removeExtraSlashes(bool remove) -> <static>
    {
        let this->removeExtraSlashes = remove;

        return this;
    }

    /**
     * Sets the default action name
     *
     * @param string actionName
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function setDefaultAction(string actionName) -> <static>
    {
        let this->defaultAction = actionName;

        return this;
    }

    /**
     * Sets the default controller name
     *
     * @param string controllerName
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function setDefaultController(string controllerName) -> <static>
    {
        let this->defaultController = controllerName;

        return this;
    }

    /**
     * Sets the name of the default module
     *
     * @param string moduleName
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function setDefaultModule(string moduleName) -> <static>
    {
        let this->defaultModule = moduleName;

        return this;
    }

    /**
     * Sets the name of the default namespace
     *
     * @parma string namespaceName
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function setDefaultNamespace(string namespaceName) -> <static>
    {
        let this->defaultNamespace = namespaceName;

        return this;
    }

    /**
     * Sets an array of default paths. If a route is missing a path the router
     * will use the defined here. This method must not be used to set a 404
     * route
     *
     *```php
     * $router->setDefaults(
     *     [
     *         "module" => "common",
     *         "action" => "index",
     *     ]
     * );
     *```
     *
     * @param array defaults
     *
     * @return static
     *
     * @phpstan-param mvc_router_defaults $defaults
     * @phpstan-return static
     */
    public function setDefaults(array defaults) -> <static>
    {
        var namespaceName, module, controller, action, params;

        // Set a default namespace
        if fetch namespaceName, defaults["namespace"] {
            let this->defaultNamespace = (string)namespaceName;
        }

        // Set a default module
        if fetch module, defaults["module"] {
            let this->defaultModule = (string)module;
        }

        // Set a default controller
        if fetch controller, defaults["controller"] {
            let this->defaultController = (string)controller;
        }

        // Set a default action
        if fetch action, defaults["action"] {
            let this->defaultAction = (string)action;
        }

        // Set default parameters
        if fetch params, defaults["params"] {
            let this->defaultParams = params;
        }

        return this;
    }

    /**
     * Sets the events manager
     *
     * @param ManagerInterface eventsManager
     *
     * @return void
     */
    public function setEventsManager(<ManagerInterface> eventsManager) -> void
    {
        let this->eventsManager = eventsManager;
    }

    /**
     * @param array $routeIds
     *
     * @return static
     *
     * @phpstan-param array<array-key, int|string> $routeIds
     * @phpstan-return static
     */
    public function setKeyRouteIds(array routeIds) -> <static>
    {
        let this->keyRouteIds = routeIds;

        return this;
    }

    /**
     * @param array $routeNames
     *
     * @return static
     *
     * @phpstan-param array<string, int|string> $routeNames
     * @phpstan-return static
     */
    public function setKeyRouteNames(array routeNames) -> <static>
    {
        let this->keyRouteNames = routeNames;

        return this;
    }

    /**
     * Sets the URI source. One of the URI_SOURCE_* constants
     *
     * ```php
     * $router->setUriSource(
     *     Router::URI_SOURCE_SERVER_REQUEST_URI
     * );
     * ```
     */
    public function setUriSource(int uriSource) -> <static>
    {
        let this->uriSource = uriSource;

        return this;
    }

    /**
     * Cache-instance convenience wrapper. On cache hit, restores the
     * dispatcher immediately. On miss, defers cache population until the
     * next handle() completes - at which point buildDispatcherDump() is
     * written to the cache key.
     *
     * @throws \Phalcon\Mvc\Router\Exception
     */
    public function useCache(<CacheAdapterInterface> cache,  string key = "phalcon.router.dispatcher") -> void
    {
        var stored;

        if cache->has(key) {
            let stored = cache->get(key);

            if typeof stored !== "array" {
                throw new Exception(
                    "Router cache value at key '" . key . "' is not an array"
                );
            }

            this->loadDispatcherFromArray(stored);
            return;
        }

        let this->pendingCache    = cache,
            this->pendingCacheKey = key;
    }

    /**
     * Checks if the router matches any of the defined routes
     */
    public function wasMatched() -> bool
    {
        return this->wasMatched;
    }

    /**
     * Adds a single route from a config array entry. Used by loadFromConfig.
     *
     * @param array routeData
     *
     * @return void
     *
     * @phpstan-param array<string, mixed> $routeData
     */
    protected function addRouteFromConfig(array routeData) -> void
    {
        var methodClass, pattern, paths,
            method = "",
            route  = null;

        if !fetch pattern, routeData["pattern"] {
            throw new MissingRouteConfigKey("pattern");
        }

        if !fetch paths, routeData["paths"] {
            throw new MissingRouteConfigKey("paths");
        }

        if isset routeData["method"] && routeData["method"] !== null {
            let method = strtolower((string) routeData["method"]);
        }

        switch method {
            case "":
            case "connect":
            case "delete":
            case "get":
            case "head":
            case "options":
            case "patch":
            case "post":
            case "purge":
            case "put":
            case "trace":
                let methodClass = "add" . ucfirst(method);
                let route = this->{methodClass}(pattern, paths);
                break;
            default:
                throw new UnknownHttpMethod(method);
        }

        if isset routeData["name"] {
            route->setName((string) routeData["name"]);
        }
        if isset routeData["hostname"] {
            route->setHostname((string) routeData["hostname"]);
        }
    }

    protected function extractRealUri(string uri) -> string
    {
        var urlParts, realUri;

        let urlParts = explode("?", uri, 2),
            realUri  = urlParts[0];

        return realUri;
    }

    /**
     * Builds a Group from a config entry and mounts it. Used by loadFromConfig.
     *
     * @param array groupData
     *
     * @return void
     *
     * @phpstan-param array<string, mixed> $groupData
     */
    protected function mountGroupFromConfig(array groupData) -> void
    {
        var group, paths, routes, routeData, method, methodClass, pattern, routePaths,
            route = null;

        let paths = null;
        if isset groupData["paths"] {
            let paths = groupData["paths"];
        }

        let group = new Group(paths);

        if isset groupData["prefix"] {
            group->setPrefix((string) groupData["prefix"]);
        }

        if isset groupData["hostname"] {
            group->setHostname((string) groupData["hostname"]);
        }

        if !fetch routes, groupData["routes"] {
            let routes = [];
        }

        if typeof routes !== "array" {
            throw new GroupRoutesMustBeArray();
        }

        for routeData in routes {
            if !fetch pattern, routeData["pattern"] {
                throw new MissingGroupRouteKey("pattern");
            }
            if !fetch routePaths, routeData["paths"] {
                throw new MissingGroupRouteKey("paths");
            }

            let method = "";
            if isset routeData["method"] && routeData["method"] !== null {
                let method = strtolower((string) routeData["method"]);
            }

            switch method {
                case "":
                case "connect":
                case "delete":
                case "get":
                case "head":
                case "options":
                case "patch":
                case "post":
                case "purge":
                case "put":
                case "trace":
                    let methodClass = "add" . ucfirst(method);
                    let route = group->{methodClass}(pattern, routePaths);
                    break;
                default:
                    throw new UnknownHttpMethod(method);
            }

            if isset routeData["name"] {
                route->setName((string) routeData["name"]);
            }
        }

        this->mount(group);
    }

    /**
     * Rebuilds the HTTP-method index from the current routes array.
     * Routes with no HTTP method constraint are filed under "*".
     */
    protected function rebuildMethodIndex() -> void
    {
        var route, methods, method, methodSpecific, starRoutes,
            candidates, candidatePattern, isRegex,
            bucketRoute, bucketPattern, staticUri, staticBucket,
            staticRoutesList, shadowBucket, bucket, methodRoutes,
            candidatesByMethod, routeMeta, staticByMethod,
            staticShadowedByMethod, hostnameByMethod, hostnameLessByMethod,
            combinedRegexByMethod, combinedRegexMarkMap, combinedRegexDisabled,
            routePatterns, routeHosts, candidateHost, routeData, routeMethods,
            routeIndex, starPositions, positions, positionsByMethod, bucketIdx;

        let methodRoutes           = [],
            candidatesByMethod     = [],
            positionsByMethod      = [],
            staticByMethod         = [],
            staticShadowedByMethod = [];

        /**
         * One pass over the routes: the methods of each route, the
         * single-source per-route metadata cache (keyed by the route's
         * intrinsic id), and the compiled pattern and the host name of each
         * route by its key in the routes array. The passes below read them
         * by position, so they do not call the getters again for each method
         * bucket.
         */
        let routeMethods  = null,
            starPositions = null,
            routeMeta     = [],
            routePatterns = [],
            routeHosts    = [];

        for routeIndex, route in this->routes {
            /**
             * One call for the data of the route: the route is the loop
             * variable, so each method call here has no call cache.
             */
            let routeData        = route->getIndexData(),
                methods          = routeData[0],
                candidatePattern = routeData[1],
                candidateHost    = routeData[2];
            let isRegex          = false;

            if memstr(candidatePattern, "^") {
                let isRegex = true;
            }

            let routeMeta[routeData[5]] = [
                "pattern":     candidatePattern,
                "isRegex":     isRegex,
                "hostname":    candidateHost,
                "hostRegex":   routeData[3],
                "beforeMatch": routeData[4]
            ];

            let routePatterns[routeIndex] = candidatePattern,
                routeHosts[routeIndex]    = candidateHost;

            if methods === null {
                if starPositions === null {
                    let starPositions = [];
                }

                let methodRoutes["*"][] = route,
                    starPositions[]     = routeIndex;
            } else {
                /**
                 * Keep the methods of each route that has methods, for the
                 * method buckets below. A route with no entry has no methods.
                 */
                if routeMethods === null {
                    let routeMethods = [];
                }

                let routeMethods[routeIndex] = methods;

                if typeof methods == "string" {
                    let methodRoutes[methods][] = route;
                } else {
                    for method in methods {
                        let methodRoutes[method][] = route;
                    }
                }
            }
        }

        if !fetch starRoutes, methodRoutes["*"] {
            let starRoutes = [];
        }

        for method, methodSpecific in methodRoutes {
            if method == "*" {
                let candidatesByMethod["*"] = starRoutes,
                    positionsByMethod["*"]  = starPositions;
                continue;
            }

            /**
             * Build the bucket by walking the routes in their original
             * attach order, keeping both method-specific routes and the
             * unconstrained "*" routes. array_merge() would place every
             * method-specific route ahead of the "*" routes regardless of
             * when each was attached, inverting the reverse-iteration
             * priority that route matching relies on (see #17062).
             */
            let bucket    = [],
                positions = [];

            for routeIndex, route in this->routes {
                if !fetch methods, routeMethods[routeIndex] {
                    let methods = null;
                }

                if methods === null {
                    let bucket[]    = route,
                        positions[] = routeIndex;
                } elseif typeof methods == "string" {
                    if methods === method {
                        let bucket[]    = route,
                            positions[] = routeIndex;
                    }
                } elseif in_array(method, methods) {
                    let bucket[]    = route,
                        positions[] = routeIndex;
                }
            }

            let candidatesByMethod[method] = bucket,
                positionsByMethod[method]  = positions;
        }

        /**
         * Build the static-route hash + shadow flags. For each method bucket
         * (already merged with "*" routes), walk in attach order; when a
         * regex route is encountered, mark any earlier-registered static URI
         * it would match as shadowed. The fast path consults staticByMethod
         * only when staticShadowedByMethod has no entry for that URI.
         */
        for method, candidates in candidatesByMethod {
            let positions = positionsByMethod[method];

            for bucketIdx, bucketRoute in candidates {
                let routeIndex    = positions[bucketIdx],
                    bucketPattern = routePatterns[routeIndex];

                if !memstr(bucketPattern, "^") {
                    let staticByMethod[method][bucketPattern][] = bucketRoute;

                    /**
                     * A later static route for a URI overrides an earlier regex
                     * that shadowed it, so clear any stale shadow flag - the
                     * last-registered route must win. Only a route with no host
                     * name and no beforeMatch always wins. The fast path can
                     * skip the other routes, and then go to an earlier static
                     * route past the regex route.
                     */
                    if isset staticShadowedByMethod[method][bucketPattern]
                        && routeHosts[routeIndex] === null
                        && routeMeta[bucketRoute->getRouteId()]["beforeMatch"] === null {
                        /**
                         * Remove the key from a copy of the bucket, then
                         * assign the bucket back.
                         */
                        let shadowBucket = staticShadowedByMethod[method];

                        unset shadowBucket[bucketPattern];

                        let staticShadowedByMethod[method] = shadowBucket;
                    }
                } else {
                    if fetch staticBucket, staticByMethod[method] {
                        for staticUri, staticRoutesList in staticBucket {
                            if preg_match(bucketPattern, staticUri) {
                                let staticShadowedByMethod[method][staticUri] = true;
                            }
                        }
                    }
                }
            }
        }

        /**
         * Hostname bucketing: split each method bucket into hostname-keyed
         * sub-buckets and a hostname-less list. Routes are referenced by
         * their integer index into candidatesByMethod[method].
         */
        var bucketHostname;

        let hostnameByMethod     = [],
            hostnameLessByMethod = [];

        for method, positions in positionsByMethod {
            let hostnameByMethod[method]     = [],
                hostnameLessByMethod[method] = [];

            for bucketIdx, routeIndex in positions {
                let bucketHostname = routeHosts[routeIndex];

                if bucketHostname === null {
                    let hostnameLessByMethod[method][] = bucketIdx;
                } else {
                    let hostnameByMethod[method][bucketHostname][] = bucketIdx;
                }
            }
        }

        /**
         * Combined-regex builder: for each method bucket without hostname
         * constraints, combine all regex routes into a single PCRE pattern
         * with (?|...) branch reset and (*:N) mark labels. Alternatives
         * are ordered in reverse-attach so PCRE's left-to-right first-match
         * yields reverse-iteration semantics.
         */
        var combinedAlternatives, combinedMark, combinedBody,
            hostnameBucketRef;

        let combinedRegexByMethod = [],
            combinedRegexMarkMap  = [],
            combinedRegexDisabled = [];

        for method, positions in positionsByMethod {
            let hostnameBucketRef = hostnameByMethod[method];

            if !empty hostnameBucketRef {
                let combinedRegexDisabled[method] = true;
                continue;
            }

            let combinedAlternatives = [],
                combinedMark         = [];

            for bucketIdx, routeIndex in positions {
                let bucketPattern = routePatterns[routeIndex];

                if !memstr(bucketPattern, "^") {
                    continue;
                }

                /**
                 * The pattern must have the shape "#^<body>$#u", the shape of
                 * the compiled route patterns. Another shape disables the
                 * bucket.
                 */
                if !starts_with(bucketPattern, "#^") || !ends_with(bucketPattern, "$#u") {
                    let combinedRegexDisabled[method] = true;
                    let combinedAlternatives = [];
                    break;
                }

                let combinedBody = substr(bucketPattern, 2, -3);

                /**
                 * An empty body, a body on more than one line or a named group
                 * disables the bucket. In a (?|...) group two names on one
                 * group number do not compile, and a name of one route goes
                 * into the matches of another route. A named group starts with
                 * "(?", so the regular expression runs only for such a body.
                 */
                if combinedBody === ""
                    || memstr(combinedBody, "\n")
                    || (memstr(combinedBody, "(?") && preg_match("/\\(\\?(?:P?<[^=!]|')/", combinedBody)) {
                    let combinedRegexDisabled[method] = true;
                    let combinedAlternatives = [];
                    break;
                }

                /**
                 * A "|" outside a group splits the route into two alternatives
                 * of the chunk. Both are anchored at the two ends, and only the
                 * last one has the label. The bucket is not combined.
                 */
                if memstr(combinedBody, "|") && this->hasTopLevelAlternation(combinedBody) {
                    let combinedRegexDisabled[method] = true;
                    let combinedAlternatives = [];
                    break;
                }

                let combinedAlternatives[] = combinedBody . "(*:" . bucketIdx . ")";
                let combinedMark[(string) bucketIdx] = bucketIdx;
            }

            if isset combinedRegexDisabled[method] {
                continue;
            }

            if empty combinedAlternatives {
                continue;
            }

            /**
             * Reverse alternatives so PCRE's left-to-right first-match
             * gives reverse-attach-wins. Then chunk into groups of
             * REGEX_CHUNK_SIZE so each chunk stays below the PCRE
             * optimizer cliff. chunks[0] holds the LATEST-attached batch
             * - handle() tries chunks 0..N in order.
             */
            var chunkedPatterns, chunkedMarkMaps, chunkOffset, chunkSlice,
                chunkSliceMap, chunkMarkSubset, reversedMarkIds, chunkMarkId,
                chunkPattern;

            let combinedAlternatives = array_reverse(combinedAlternatives);
            let reversedMarkIds      = array_reverse(array_keys(combinedMark));

            let chunkedPatterns = [],
                chunkedMarkMaps = [],
                chunkOffset     = 0;

            while chunkOffset < count(combinedAlternatives) {
                let chunkSlice       = array_slice(combinedAlternatives, chunkOffset, self::REGEX_CHUNK_SIZE),
                    chunkMarkSubset  = array_slice(reversedMarkIds,      chunkOffset, self::REGEX_CHUNK_SIZE),
                    chunkSliceMap    = [];

                for chunkMarkId in chunkMarkSubset {
                    let chunkSliceMap[chunkMarkId] = combinedMark[chunkMarkId];
                }

                let chunkPattern = "#^(?|" . implode("|", chunkSlice) . ")$#u";

                /**
                 * A route pattern that does not compile breaks its chunk, and
                 * the fast path would go to the next chunk. The per-route loop
                 * must try the routes of this bucket in order, so the bucket
                 * is not combined. A chunk that compiles here stays in the
                 * PCRE cache for handle().
                 */
                if preg_match(chunkPattern, "") === false {
                    let combinedRegexDisabled[method] = true;

                    break;
                }

                let chunkedPatterns[] = chunkPattern;
                let chunkedMarkMaps[] = chunkSliceMap;
                let chunkOffset += self::REGEX_CHUNK_SIZE;
            }

            if isset combinedRegexDisabled[method] {
                continue;
            }

            let combinedRegexByMethod[method] = chunkedPatterns;
            let combinedRegexMarkMap[method]  = chunkedMarkMaps;
        }

        let this->methodRoutes           = methodRoutes,
            this->candidatesByMethod     = candidatesByMethod,
            this->routeMeta              = routeMeta,
            this->staticByMethod         = staticByMethod,
            this->staticShadowedByMethod = staticShadowedByMethod,
            this->hostnameByMethod       = hostnameByMethod,
            this->hostnameLessByMethod   = hostnameLessByMethod,
            this->combinedRegexByMethod  = combinedRegexByMethod,
            this->combinedRegexMarkMap   = combinedRegexMarkMap,
            this->combinedRegexDisabled  = combinedRegexDisabled,
            this->methodRoutesDirty      = false;
    }

    /**
     * Checks if a regular expression body has a "|" outside a group. The
     * check skips escaped characters and character classes.
     */
    private function hasTopLevelAlternation(string body) -> bool
    {
        char ch;
        bool classNegated = false, escaped = false, inClass = false;
        int classLength = 0, depth = 0;

        for ch in body {
            if escaped {
                let escaped = false;

                if inClass {
                    let classLength++;
                }

                continue;
            }

            if ch == '\\' {
                let escaped = true;

                continue;
            }

            if inClass {
                /**
                 * A "]" directly after "[" or "[^" is a character of the
                 * class.
                 */
                if ch == '^' && classLength == 0 && !classNegated {
                    let classNegated = true;
                } elseif ch == ']' && classLength > 0 {
                    let inClass = false;
                } else {
                    let classLength++;
                }

                continue;
            }

            if ch == '[' {
                let inClass      = true,
                    classLength  = 0,
                    classNegated = false;
            } elseif ch == '(' {
                let depth++;
            } elseif ch == ')' {
                let depth--;
            } elseif ch == '|' && depth == 0 {
                return true;
            }
        }

        return false;
    }
}
