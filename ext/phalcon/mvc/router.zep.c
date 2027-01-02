
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/exception.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"
#include "kernel/concat.h"
#include "kernel/variables.h"
#include "kernel/string.h"
#include "kernel/require.h"
#include "kernel/file.h"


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
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Router)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc, Router, phalcon, mvc_router, phalcon_di_abstractinjectionaware_ce, phalcon_mvc_router_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("action"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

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
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("candidatesByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Combined PCRE pattern per method bucket (chunked list of strings).
	 * Each chunk uses (?|...) branch reset and (*:N) mark labels. Built
	 * only when the bucket has no hostname routes and all patterns are
	 * the standard `#^...$#u` shape.
	 *
	 * @phpstan-var mvc_router_regex_chunks
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("combinedRegexByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Boolean per method bucket: true when the combined regex cannot be
	 * built (hostname route present, exotic pattern shape, etc.).
	 *
	 * @phpstan-var mvc_router_regex_disabled
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("combinedRegexDisabled"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Map from MARK label back to the route index in
	 * candidatesByMethod[method]. One per chunk.
	 *
	 *   combinedRegexMarkMap[method][chunkIdx][markLabel] = routeIdx
	 *
	 * @phpstan-var mvc_router_regex_mark_map
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("combinedRegexMarkMap"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("controller"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("defaultAction"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("defaultController"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("defaultModule"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("defaultNamespace"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * @phpstan-var mvc_router_params
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("defaultParams"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("eventsManager"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Events\\ManagerInterface"));
	}

	/**
	 * Per-method buckets of routes with hostname constraints, grouped by
	 * raw hostname string. Routes are referenced by their index into
	 * candidatesByMethod[method]. Built in rebuildMethodIndex().
	 *
	 * Shape: hostnameByMethod[method][hostname] = list of route indices.
	 *
	 * @phpstan-var mvc_router_hostname_buckets
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("hostnameByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Per-method indices of routes without a hostname constraint, in
	 * attach order.
	 *
	 * Shape: hostnameLessByMethod[method] = list of route indices into
	 * candidatesByMethod[method].
	 * @phpstan-var mvc_router_index_buckets
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("hostnameLessByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<array-key, int|string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("keyRouteIds"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, int|string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("keyRouteNames"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("matchedRoute"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\Router\\RouteInterface"));
	}

	/**
	 * @phpstan-var mvc_router_matches
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("matches"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var mvc_router_method_buckets
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("methodRoutes"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("methodRoutesDirty"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("module"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("namespaceName"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * @var array|string|null
	 *
	 * @phpstan-var mvc_router_paths|string|null
	 */
	zend_declare_property_null(phalcon_mvc_router_ce, SL("notFoundPaths"), ZEND_ACC_PROTECTED);
	/**
	 * @phpstan-var mvc_router_params
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("params"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Lazy-write cache target set by useCache(). When non-null, handle()
	 * writes buildDispatcherDump() to this cache after a successful
	 * rebuild on cache miss, then clears the property to skip subsequent
	 * writes.
	 */
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("pendingCache"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Cache\\Adapter\\AdapterInterface"));
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("pendingCacheKey"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("removeExtraSlashes"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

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
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("routeMeta"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var list<RouteInterface>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("routes"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Static-route hash, populated by rebuildMethodIndex(). For each method
	 * bucket (including "*"), maps URI => list of routes whose compiled
	 * pattern is a literal string equal to that URI.
	 *
	 * @phpstan-var mvc_router_static_buckets
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("staticByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Shadow-detection map. If staticShadowedByMethod[method][uri] is set,
	 * the static URI in that bucket is shadowed by a later-attached regex
	 * route - the fast path MUST NOT be used; fall through to the dynamic
	 * loop so the regex wins (reverse-iteration semantics).
	 *
	 * @phpstan-var mvc_router_shadow_buckets
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("staticShadowedByMethod"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @var int
	 */
	zend_declare_property_long(phalcon_mvc_router_ce, SL("uriSource"), 0, ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("wasMatched"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * The values that mount() gave to the routes of a group, and the values of
	 * the routes themselves. A group can be mounted again with new values.
	 *
	 * @phpstan-var WeakMap<RouteInterface, mvc_router_mounted_route>|null
	 */
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_router_ce, SL("mountedRoutes"), &_zc0, ZEND_ACC_PRIVATE|ZEND_ACC_STATIC, MAY_BE_NULL, SL("WeakMap"));
	}

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_router_ce, SL("POSITION_FIRST"), 0);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_router_ce, SL("POSITION_LAST"), 1);

	/**
	 * Number of alternatives per combined-regex chunk. Empirically derived
	 * (FastRoute uses ~10) - keeps each chunk below PCRE's optimizer cliff.
	 *
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_router_ce, SL("REGEX_CHUNK_SIZE"), 10);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_router_ce, SL("URI_SOURCE_GET_URL"), 0);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_router_ce, SL("URI_SOURCE_SERVER_REQUEST_URI"), 1);

	zend_class_implements(phalcon_mvc_router_ce, 1, phalcon_mvc_routerinterface_ce);
	zend_class_implements(phalcon_mvc_router_ce, 1, phalcon_events_eventsawareinterface_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\Router constructor
 *
 * @param bool defaultRoutes
 */
PHP_METHOD(Phalcon_Mvc_Router, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1$$3, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *defaultRoutes_param = NULL, _0$$3, _2$$3, _4$$3;
	zend_bool defaultRoutes = 1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(defaultRoutes)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 0, 1, &defaultRoutes_param);
	if (defaultRoutes) {
		ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "attach", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_router_route_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 1, 0);
		zephir_array_add_key_long(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[0], "controller"), 1);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "#^/([\\w0-9\\_\\-]+)[/]{0,1}$#u");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[1], &_2$$3, &_1$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "attach", &_zephir_call_cache[0], &_0$$3);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "attach", &_zephir_call_cache[2]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_router_route_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_INIT_VAR(&_3$$3);
		zephir_create_array(&_3$$3, 3, 0);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[0], "controller"), 1);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[1], "action"), 2);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[2], "params"), 3);
		ZEPHIR_INIT_VAR(&_4$$3);
		ZVAL_STRING(&_4$$3, "#^/([\\w0-9\\_\\-]+)/([\\w0-9\\.\\_]+)(/.*)?$#u");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[3], &_4$$3, &_3$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "attach", &_zephir_call_cache[2], &_2$$3);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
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
PHP_METHOD(Phalcon_Mvc_Router, add)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *httpMethods = NULL, httpMethods_sub, *position_param = NULL, __$null, route, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_UNDEF(&httpMethods_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_ZVAL_OR_NULL(httpMethods)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		httpMethods = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		position_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	if (!httpMethods) {
		httpMethods = &httpMethods_sub;
		httpMethods = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_mvc_router_route_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &pattern_zv, paths, httpMethods);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&route, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_LONG(&_1, position);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "attach", &_zephir_call_cache[1], &route, &_1);
	zephir_check_call_status();
	RETURN_CCTOR(&route);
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
PHP_METHOD(Phalcon_Mvc_Router, addConnect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "CONNECT");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addDelete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "DELETE");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addGet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "GET");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addHead)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "HEAD");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "OPTIONS");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addPatch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "PATCH");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addPost)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "POST");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addPurge)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "PURGE");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addPut)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "PUT");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, addTrace)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval pattern_zv, *paths = NULL, paths_sub, *position_param = NULL, __$null, _0, _1;
	zend_string *pattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&pattern_zv);
	ZVAL_UNDEF(&paths_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(pattern)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(paths)
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		paths = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		position_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&pattern_zv);
	ZVAL_STR_COPY(&pattern_zv, pattern);
	if (!paths) {
		paths = &paths_sub;
		paths = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "TRACE");
	ZVAL_LONG(&_1, position);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "add", &_zephir_call_cache[0], &pattern_zv, paths, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Mvc_Router, attach)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _1$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long position = 1, ZEPHIR_LAST_CALL_STATUS;
	zval *route, route_sub, *position_param = NULL, __$true, __$false, _0$$4, _2$$4, _3$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&route_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(route, phalcon_mvc_router_routeinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 1, &route, &position_param);
	if (position == 1) { goto zephir_switch_0_clause_0; }
	if (position == 0) { goto zephir_switch_0_clause_1; }
	goto zephir_switch_0_clause_2;
	zephir_switch_0_clause_0: ;
		zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, route);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_1: ;
		ZEPHIR_INIT_VAR(&_0$$4);
		ZEPHIR_INIT_VAR(&_1$$4);
		zephir_create_array(&_1$$4, 1, 0);
		zephir_array_fast_append(&_1$$4, route);
		zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_fast_array_merge(&_0$$4, &_1$$4, &_2$$4);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, &_0$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_2: ;
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, phalcon_mvc_router_exceptions_invalidrouteposition_ce);
		zephir_constructor_start(&_3$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$5);
		zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Router.zep", 660);
		ZEPHIR_MM_RESTORE();
		return;
	zephir_switch_0_end: ;

	if (1) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "methodRoutesDirty"), 294, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "methodRoutesDirty"), 294, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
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
PHP_METHOD(Phalcon_Mvc_Router, buildDispatcherDump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[66];
	zval _26$$4, _80$$17;
	zend_bool _9$$4, _10$$4, _11$$4, _24$$4, _77$$17;
	zephir_foreach_cursor _6, _34, _46, _58, _76, _20$$6, _38$$10, _50$$12, _64$$14, _68$$15;
	HashPosition _3, _31, _43, _55, _73, _17$$6, _36$$10, _48$$12, _61$$14, _66$$15;
	zval route, cb, converters, convName, converter, dumpedRoutes, routeToIdx, scalarIdx, scalarSubKey, scalarVal, methodRoutesScalar, candidatesScalar, staticScalar, innerKey, innerVal, mostInnerVal, mostInnerArr, meta, routeId, routeMeta, _0, _1, _2, *_4, _5, _29, _30, *_32, _33, _41, _42, *_44, _45, _53, _54, *_56, _57, _71, _72, *_74, _75, _81, _7$$4, _12$$4, _27$$4, _28$$4, _13$$5, _14$$5, _15$$5, _16$$6, *_18$$6, _19$$6, _21$$8, _22$$8, _23$$8, _25$$9, _35$$10, *_37$$10, _39$$11, _40$$11, _47$$12, *_49$$12, _51$$13, _52$$13, _59$$14, _60$$14, *_62$$14, _63$$14, _65$$15, *_67$$15, _69$$16, _70$$16, _79$$17, _78$$18;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_8 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&cb);
	ZVAL_UNDEF(&converters);
	ZVAL_UNDEF(&convName);
	ZVAL_UNDEF(&converter);
	ZVAL_UNDEF(&dumpedRoutes);
	ZVAL_UNDEF(&routeToIdx);
	ZVAL_UNDEF(&scalarIdx);
	ZVAL_UNDEF(&scalarSubKey);
	ZVAL_UNDEF(&scalarVal);
	ZVAL_UNDEF(&methodRoutesScalar);
	ZVAL_UNDEF(&candidatesScalar);
	ZVAL_UNDEF(&staticScalar);
	ZVAL_UNDEF(&innerKey);
	ZVAL_UNDEF(&innerVal);
	ZVAL_UNDEF(&mostInnerVal);
	ZVAL_UNDEF(&mostInnerArr);
	ZVAL_UNDEF(&meta);
	ZVAL_UNDEF(&routeId);
	ZVAL_UNDEF(&routeMeta);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_41);
	ZVAL_UNDEF(&_42);
	ZVAL_UNDEF(&_45);
	ZVAL_UNDEF(&_53);
	ZVAL_UNDEF(&_54);
	ZVAL_UNDEF(&_57);
	ZVAL_UNDEF(&_71);
	ZVAL_UNDEF(&_72);
	ZVAL_UNDEF(&_75);
	ZVAL_UNDEF(&_81);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_27$$4);
	ZVAL_UNDEF(&_28$$4);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_14$$5);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_19$$6);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_22$$8);
	ZVAL_UNDEF(&_23$$8);
	ZVAL_UNDEF(&_25$$9);
	ZVAL_UNDEF(&_35$$10);
	ZVAL_UNDEF(&_39$$11);
	ZVAL_UNDEF(&_40$$11);
	ZVAL_UNDEF(&_47$$12);
	ZVAL_UNDEF(&_51$$13);
	ZVAL_UNDEF(&_52$$13);
	ZVAL_UNDEF(&_59$$14);
	ZVAL_UNDEF(&_60$$14);
	ZVAL_UNDEF(&_63$$14);
	ZVAL_UNDEF(&_65$$15);
	ZVAL_UNDEF(&_69$$16);
	ZVAL_UNDEF(&_70$$16);
	ZVAL_UNDEF(&_79$$17);
	ZVAL_UNDEF(&_78$$18);
	ZVAL_UNDEF(&_26$$4);
	ZVAL_UNDEF(&_80$$17);
	ZEND_TLS zend_string *_zephir_interned[22];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 66, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "methodRoutesDirty"), 294, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "rebuildMethodIndex", &_zephir_call_cache[0]);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&dumpedRoutes);
	array_init(&dumpedRoutes);
	ZEPHIR_INIT_VAR(&routeToIdx);
	array_init(&routeToIdx);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &_1, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_6, 0, &_5);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&route);
		ZVAL_COPY_DEREF(&route, _4);
		ZEPHIR_INIT_NVAR(&scalarIdx);
		ZVAL_COPY_VALUE(&scalarIdx, &_5);
			ZEPHIR_CALL_FUNCTION(&_7$$4, "spl_object_id", &_8, 31, &route);
			zephir_check_call_status();
			zephir_array_update_zval(&routeToIdx, &_7$$4, &scalarIdx, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&cb, &route, "getBeforeMatch", &_zephir_call_cache[1]);
			zephir_check_call_status();
			_9$$4 = Z_TYPE_P(&cb) == IS_OBJECT;
			if (_9$$4) {
				_10$$4 = zephir_is_instance_of(&cb, SL("Closure"));
				if (!(_10$$4)) {
					_11$$4 = zephir_instance_of_ev(&cb, phalcon_mvc_router_groupbeforematch_ce);
					if (_11$$4) {
						ZEPHIR_CALL_METHOD_CACHED(&_12$$4, &cb, "hasClosure", &_zephir_call_cache[2]);
						zephir_check_call_status();
						_11$$4 = zephir_is_true(&_12$$4);
					}
					_10$$4 = _11$$4;
				}
				_9$$4 = _10$$4;
			}
			if (_9$$4) {
				ZEPHIR_INIT_NVAR(&_13$$5);
				object_init_ex(&_13$$5, phalcon_mvc_router_exception_ce);
				zephir_constructor_start(&_13$$5);
				ZEPHIR_CALL_METHOD_CACHED(&_14$$5, &route, "getRouteId", &_zephir_call_cache[3]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_15$$5);
				ZEPHIR_CONCAT_SVS(&_15$$5, "Cannot cache router: route id '", &_14$$5, "' has a Closure beforeMatch - only string/array callables are cacheable");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$5, "__construct", &_zephir_call_cache[4], &_15$$5);
				zephir_check_call_status();
				zephir_constructor_finish(&_13$$5);
				zephir_throw_exception_debug(&_13$$5, "phalcon/Mvc/Router.zep", 707);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&converters, &route, "getConverters", &_zephir_call_cache[5]);
			zephir_check_call_status();
			if (Z_TYPE_P(&converters) == IS_ARRAY) {
				ZEPHIR_INIT_NVAR(&_16$$6);
				_17$$6 = zephir_foreach_init(&_16$$6, &converters, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_20$$6 = zephir_foreach_cursor_at(&_16$$6, _17$$6, 0);
				while (1) {
					_18$$6 = zephir_foreach_next(&_16$$6, &_20$$6, 0, &_19$$6);
					if (!_18$$6) {
						break;
					}
					ZEPHIR_INIT_NVAR(&converter);
					ZVAL_COPY_DEREF(&converter, _18$$6);
					ZEPHIR_INIT_NVAR(&convName);
					ZVAL_COPY_VALUE(&convName, &_19$$6);
						if (zephir_is_instance_of(&converter, SL("Closure"))) {
							ZEPHIR_INIT_NVAR(&_21$$8);
							object_init_ex(&_21$$8, phalcon_mvc_router_exception_ce);
							zephir_constructor_start(&_21$$8);
							ZEPHIR_CALL_METHOD_CACHED(&_22$$8, &route, "getRouteId", &_zephir_call_cache[6]);
							zephir_check_call_status();
							ZEPHIR_INIT_NVAR(&_23$$8);
							ZEPHIR_CONCAT_SVSVS(&_23$$8, "Cannot cache router: route id '", &_22$$8, "' has a Closure converter for '", &convName, "' - only string/array callables are cacheable");
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$8, "__construct", &_zephir_call_cache[7], &_23$$8);
							zephir_check_call_status();
							zephir_constructor_finish(&_21$$8);
							zephir_throw_exception_debug(&_21$$8, "phalcon/Mvc/Router.zep", 718);
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_16$$6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_24$$4 = Z_TYPE_P(&cb) == IS_OBJECT;
			if (_24$$4) {
				_24$$4 = zephir_instance_of_ev(&cb, phalcon_mvc_router_groupbeforematch_ce);
			}
			if (_24$$4) {
				ZEPHIR_CALL_METHOD_CACHED(&_25$$9, &cb, "toArray", &_zephir_call_cache[8]);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&cb, &_25$$9);
			}
			ZEPHIR_INIT_NVAR(&_26$$4);
			zephir_create_array(&_26$$4, 9, 0);
			ZEPHIR_INIT_NVAR(&_27$$4);
			zephir_get_class(&_27$$4, &route, 0);
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[2], "class"), &_27$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getPattern", &_zephir_call_cache[9]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[3], "pattern"), &_28$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getPaths", &_zephir_call_cache[10]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[4], "paths"), &_28$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getHttpMethods", &_zephir_call_cache[11]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[5], "methods"), &_28$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getHostname", &_zephir_call_cache[12]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[6], "hostname"), &_28$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getName", &_zephir_call_cache[13]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &_28$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_28$$4, &route, "getRouteId", &_zephir_call_cache[14]);
			zephir_check_call_status();
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[8], "id"), &_28$$4, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[9], "beforeMatch"), &cb, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_26$$4, ZEPHIR_INTERNED(_zephir_interned[10], "converters"), &converters, PH_COPY | PH_SEPARATE);
			zephir_array_append(&dumpedRoutes, &_26$$4, PH_SEPARATE, "phalcon/Mvc/Router.zep", 737);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&methodRoutesScalar);
	array_init(&methodRoutesScalar);
	zephir_read_property_cached(&_29, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "methodRoutes"), 295, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_30);
	_31 = zephir_foreach_init(&_30, &_29, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_34 = zephir_foreach_cursor_at(&_30, _31, 0);
	while (1) {
		_32 = zephir_foreach_next(&_30, &_34, 0, &_33);
		if (!_32) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _32);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_33);
			ZEPHIR_INIT_NVAR(&mostInnerArr);
			array_init(&mostInnerArr);
			ZEPHIR_INIT_NVAR(&_35$$10);
			_36$$10 = zephir_foreach_init(&_35$$10, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_38$$10 = zephir_foreach_cursor_at(&_35$$10, _36$$10, 0);
			while (1) {
				_37$$10 = zephir_foreach_next(&_35$$10, &_38$$10, 0, NULL);
				if (!_37$$10) {
					break;
				}
				ZEPHIR_INIT_NVAR(&scalarVal);
				ZVAL_COPY_DEREF(&scalarVal, _37$$10);
					ZEPHIR_CALL_FUNCTION(&_40$$11, "spl_object_id", &_8, 31, &scalarVal);
					zephir_check_call_status();
					zephir_array_fetch(&_39$$11, &routeToIdx, &_40$$11, PH_NOISY | PH_READONLY, "phalcon/Mvc/Router.zep", 744);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&mostInnerArr, &_39$$11, PH_SEPARATE, "phalcon/Mvc/Router.zep", 744);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_35$$10);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&methodRoutesScalar, &innerKey, &mostInnerArr, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_30);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&candidatesScalar);
	array_init(&candidatesScalar);
	zephir_read_property_cached(&_41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "candidatesByMethod"), 296, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_42);
	_43 = zephir_foreach_init(&_42, &_41, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_46 = zephir_foreach_cursor_at(&_42, _43, 0);
	while (1) {
		_44 = zephir_foreach_next(&_42, &_46, 0, &_45);
		if (!_44) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _44);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_45);
			ZEPHIR_INIT_NVAR(&mostInnerArr);
			array_init(&mostInnerArr);
			ZEPHIR_INIT_NVAR(&_47$$12);
			_48$$12 = zephir_foreach_init(&_47$$12, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_50$$12 = zephir_foreach_cursor_at(&_47$$12, _48$$12, 0);
			while (1) {
				_49$$12 = zephir_foreach_next(&_47$$12, &_50$$12, 0, NULL);
				if (!_49$$12) {
					break;
				}
				ZEPHIR_INIT_NVAR(&scalarVal);
				ZVAL_COPY_DEREF(&scalarVal, _49$$12);
					ZEPHIR_CALL_FUNCTION(&_52$$13, "spl_object_id", &_8, 31, &scalarVal);
					zephir_check_call_status();
					zephir_array_fetch(&_51$$13, &routeToIdx, &_52$$13, PH_NOISY | PH_READONLY, "phalcon/Mvc/Router.zep", 753);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&mostInnerArr, &_51$$13, PH_SEPARATE, "phalcon/Mvc/Router.zep", 753);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_47$$12);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&candidatesScalar, &innerKey, &mostInnerArr, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_42);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&staticScalar);
	array_init(&staticScalar);
	zephir_read_property_cached(&_53, this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "staticByMethod"), 297, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_54);
	_55 = zephir_foreach_init(&_54, &_53, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_58 = zephir_foreach_cursor_at(&_54, _55, 0);
	while (1) {
		_56 = zephir_foreach_next(&_54, &_58, 0, &_57);
		if (!_56) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _56);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_57);
			ZEPHIR_INIT_NVAR(&_59$$14);
			array_init(&_59$$14);
			zephir_array_update_zval(&staticScalar, &innerKey, &_59$$14, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_60$$14);
			_61$$14 = zephir_foreach_init(&_60$$14, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_64$$14 = zephir_foreach_cursor_at(&_60$$14, _61$$14, 0);
			while (1) {
				_62$$14 = zephir_foreach_next(&_60$$14, &_64$$14, 0, &_63$$14);
				if (!_62$$14) {
					break;
				}
				ZEPHIR_INIT_NVAR(&mostInnerVal);
				ZVAL_COPY_DEREF(&mostInnerVal, _62$$14);
				ZEPHIR_INIT_NVAR(&scalarSubKey);
				ZVAL_COPY_VALUE(&scalarSubKey, &_63$$14);
					ZEPHIR_INIT_NVAR(&mostInnerArr);
					array_init(&mostInnerArr);
					ZEPHIR_INIT_NVAR(&_65$$15);
					_66$$15 = zephir_foreach_init(&_65$$15, &mostInnerVal, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_68$$15 = zephir_foreach_cursor_at(&_65$$15, _66$$15, 0);
					while (1) {
						_67$$15 = zephir_foreach_next(&_65$$15, &_68$$15, 0, NULL);
						if (!_67$$15) {
							break;
						}
						ZEPHIR_INIT_NVAR(&scalarVal);
						ZVAL_COPY_DEREF(&scalarVal, _67$$15);
							ZEPHIR_CALL_FUNCTION(&_70$$16, "spl_object_id", &_8, 31, &scalarVal);
							zephir_check_call_status();
							zephir_array_fetch(&_69$$16, &routeToIdx, &_70$$16, PH_NOISY | PH_READONLY, "phalcon/Mvc/Router.zep", 764);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&mostInnerArr, &_69$$16, PH_SEPARATE, "phalcon/Mvc/Router.zep", 764);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_65$$15);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_multi(&staticScalar, &mostInnerArr, SL("zz"), 2, &innerKey, &scalarSubKey);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_60$$14);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_54);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&routeMeta);
	array_init(&routeMeta);
	zephir_read_property_cached(&_71, this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "routeMeta"), 298, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_72);
	_73 = zephir_foreach_init(&_72, &_71, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_76 = zephir_foreach_cursor_at(&_72, _73, 0);
	while (1) {
		_74 = zephir_foreach_next(&_72, &_76, 0, &_75);
		if (!_74) {
			break;
		}
		ZEPHIR_INIT_NVAR(&meta);
		ZVAL_COPY_DEREF(&meta, _74);
		ZEPHIR_INIT_NVAR(&routeId);
		ZVAL_COPY_VALUE(&routeId, &_75);
			ZEPHIR_OBS_NVAR(&cb);
			zephir_array_fetch_key(&cb, &meta, ZEPHIR_INTERNED(_zephir_interned[9], "beforeMatch"), PH_NOISY, "phalcon/Mvc/Router.zep", 775);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_77$$17 = Z_TYPE_P(&cb) == IS_OBJECT;
			if (_77$$17) {
				_77$$17 = zephir_instance_of_ev(&cb, phalcon_mvc_router_groupbeforematch_ce);
			}
			if (_77$$17) {
				ZEPHIR_CALL_METHOD_CACHED(&_78$$18, &cb, "toArray", &_zephir_call_cache[15]);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&cb, &_78$$18);
			}
			ZEPHIR_INIT_NVAR(&_79$$17);
			ZEPHIR_INIT_NVAR(&_80$$17);
			zephir_create_array(&_80$$17, 1, 0);
			zephir_array_update_key(&_80$$17, ZEPHIR_INTERNED(_zephir_interned[9], "beforeMatch"), &cb, PH_COPY | PH_SEPARATE);
			zephir_fast_array_merge(&_79$$17, &meta, &_80$$17);
			zephir_array_update_zval(&routeMeta, &routeId, &_79$$17, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_72);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 12, 0);
	zephir_array_add_key_long(return_value, ZEPHIR_INTERNED(_zephir_interned[15], "version"), 1);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), &dumpedRoutes, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[11], "methodRoutes"), &methodRoutesScalar, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[12], "candidatesByMethod"), &candidatesScalar, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[13], "staticByMethod"), &staticScalar, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "staticShadowedByMethod"), 299, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[16], "staticShadowedByMethod"), &_81, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "hostnameByMethod"), 300, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[17], "hostnameByMethod"), &_81, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "hostnameLessByMethod"), 301, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[18], "hostnameLessByMethod"), &_81, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "combinedRegexByMethod"), 302, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[19], "combinedRegexByMethod"), &_81, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "combinedRegexDisabled"), 303, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[20], "combinedRegexDisabled"), &_81, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_81);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "combinedRegexMarkMap"), 304, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[21], "combinedRegexMarkMap"), &_81, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[14], "routeMeta"), &routeMeta, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Removes all the pre-defined routes
 */
PHP_METHOD(Phalcon_Mvc_Router, clear)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$true, __$false, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	array_init(&_1);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "methodRoutes"), 295, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	array_init(&_2);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "candidatesByMethod"), 296, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	array_init(&_3);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "routeMeta"), 298, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	array_init(&_4);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "staticByMethod"), 297, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	array_init(&_5);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "staticShadowedByMethod"), 299, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	array_init(&_6);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "hostnameByMethod"), 300, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_7);
	array_init(&_7);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "hostnameLessByMethod"), 301, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	array_init(&_8);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "combinedRegexByMethod"), 302, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_9);
	array_init(&_9);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "combinedRegexDisabled"), 303, &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_10);
	array_init(&_10);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "combinedRegexMarkMap"), 304, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "methodRoutesDirty"), 294, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "methodRoutesDirty"), 294, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * File-shaped helper around buildDispatcherDump(). Writes the dump as
 * a `<?php return [...];` file, atomically (temp + rename) so concurrent
 * dumps don't corrupt the result.
 *
 * @throws \Phalcon\Mvc\Router\Exception
 */
PHP_METHOD(Phalcon_Mvc_Router, dumpDispatcher)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zval _2, _3, _9$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval path_zv, dump, php, tmpPath, _0, _1, _4, _7, _5$$3, _6$$3, _8$$4;
	zend_string *path = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&dump);
	ZVAL_UNDEF(&php);
	ZVAL_UNDEF(&tmpPath);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_9$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	ZEPHIR_CALL_METHOD_CACHED(&dump, this_ptr, "buildDispatcherDump", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_var_export_ex(&_0, &dump);
	ZEPHIR_INIT_VAR(&php);
	ZEPHIR_CONCAT_SVS(&php, "<?php\nreturn ", &_0, ";\n");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(&_1, "getmypid", NULL, 80);
	zephir_check_call_status();
	zephir_cast_to_string(&_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_VSV(&_3, &path_zv, ".tmp.", &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&tmpPath, &_3);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "phpFilePutContents", &_zephir_call_cache[1], &tmpPath, &php);
	zephir_check_call_status();
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_4)) {
		ZEPHIR_INIT_VAR(&_5$$3);
		object_init_ex(&_5$$3, phalcon_mvc_router_exception_ce);
		zephir_constructor_start(&_5$$3);
		ZEPHIR_INIT_VAR(&_6$$3);
		ZEPHIR_CONCAT_SV(&_6$$3, "Failed to write router cache temp file: ", &tmpPath);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$3, "__construct", &_zephir_call_cache[2], &_6$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$3);
		zephir_throw_exception_debug(&_5$$3, "phalcon/Mvc/Router.zep", 834);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(&_7, "rename", NULL, 81, &tmpPath, &path_zv);
	zephir_check_call_status();
	if (!(zephir_is_true(&_7))) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "phpUnlink", &_zephir_call_cache[3], &tmpPath);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_8$$4);
		object_init_ex(&_8$$4, phalcon_mvc_router_exception_ce);
		zephir_constructor_start(&_8$$4);
		ZEPHIR_INIT_VAR(&_9$$4);
		ZEPHIR_CONCAT_SV(&_9$$4, "Failed to commit router cache: ", &path_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$4, "__construct", &_zephir_call_cache[4], &_9$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_8$$4);
		zephir_throw_exception_debug(&_8$$4, "phalcon/Mvc/Router.zep", 839);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns the processed action name
 */
PHP_METHOD(Phalcon_Mvc_Router, getActionName)
{

	RETURN_MEMBER_TYPED(getThis(), "action", IS_STRING);
}

/**
 * Returns the processed controller name
 */
PHP_METHOD(Phalcon_Mvc_Router, getControllerName)
{

	RETURN_MEMBER_TYPED(getThis(), "controller", IS_STRING);
}

/**
 * Returns an array of default parameters
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Router, getDefaults)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_create_array(return_value, 5, 0);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultNamespace"), 305, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "namespace"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "defaultModule"), 306, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "module"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "defaultController"), 307, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "controller"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "defaultAction"), 308, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "action"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "defaultParams"), 309, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[9], "params"), &_0, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Returns the internal event manager
 */
PHP_METHOD(Phalcon_Mvc_Router, getEventsManager)
{

	RETURN_MEMBER(getThis(), "eventsManager");
}

/**
 * @phpstan-return array<array-key, int|string>
 */
PHP_METHOD(Phalcon_Mvc_Router, getKeyRouteIds)
{

	RETURN_MEMBER_TYPED(getThis(), "keyRouteIds", IS_ARRAY);
}

/**
 * @phpstan-return array<string, int|string>
 */
PHP_METHOD(Phalcon_Mvc_Router, getKeyRouteNames)
{

	RETURN_MEMBER_TYPED(getThis(), "keyRouteNames", IS_ARRAY);
}

/**
 * Returns the route that matches the handled URI
 */
PHP_METHOD(Phalcon_Mvc_Router, getMatchedRoute)
{

	RETURN_MEMBER(getThis(), "matchedRoute");
}

/**
 * Returns the sub expressions in the regular expression matched
 *
 * @phpstan-return mvc_router_matches
 */
PHP_METHOD(Phalcon_Mvc_Router, getMatches)
{

	RETURN_MEMBER_TYPED(getThis(), "matches", IS_ARRAY);
}

/**
 * Returns the routes indexed by HTTP method.
 * Routes with no HTTP constraint are stored under the "*" key.
 *
 * @phpstan-return mvc_router_method_buckets
 */
PHP_METHOD(Phalcon_Mvc_Router, getMethodRoutes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "methodRoutesDirty"), 294, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "rebuildMethodIndex", &_zephir_call_cache[0]);
		zephir_check_call_status();
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "methodRoutes", IS_ARRAY);
}

/**
 * Returns the processed module name
 */
PHP_METHOD(Phalcon_Mvc_Router, getModuleName)
{

	RETURN_MEMBER_TYPED(getThis(), "module", IS_STRING);
}

/**
 * Returns the processed namespace name
 */
PHP_METHOD(Phalcon_Mvc_Router, getNamespaceName)
{

	RETURN_MEMBER_TYPED(getThis(), "namespaceName", IS_STRING);
}

/**
 * Returns the processed parameters
 *
 * @phpstan-return mvc_router_params
 */
PHP_METHOD(Phalcon_Mvc_Router, getParams)
{

	RETURN_MEMBER_TYPED(getThis(), "params", IS_ARRAY);
}

/**
 * Get rewrite info. This info is read from $_GET["_url"].
 * This returns '/' if the rewrite information cannot be read
 */
PHP_METHOD(Phalcon_Mvc_Router, getRewriteUri)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1$$3, _2$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval _GET, _SERVER, url, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_GET);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&url);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[4], "_SERVER"));
	zephir_get_global_fast(&_GET, ZEPHIR_INTERNED(_zephir_interned[3], "_GET"));

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uriSource"), 310, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG_IDENTICAL(&_0, 0)) {
		zephir_memory_observe(&url);
		_1$$3 = zephir_array_isset_key_fetch(&url, &_GET, ZEPHIR_INTERNED(_zephir_interned[1], "_url"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			if (!(ZEPHIR_IS_EMPTY(&url))) {
				ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "extractRealUri", &_zephir_call_cache[0], &url);
				zephir_check_call_status();
				RETURN_MM();
			}
		}
	} else {
		ZEPHIR_OBS_NVAR(&url);
		_2$$6 = zephir_array_isset_key_fetch(&url, &_SERVER, ZEPHIR_INTERNED(_zephir_interned[2], "REQUEST_URI"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$6) {
			if (!(ZEPHIR_IS_EMPTY(&url))) {
				ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "extractRealUri", &_zephir_call_cache[1], &url);
				zephir_check_call_status();
				RETURN_MM();
			}
		}
	}
	RETURN_MM_STRING("/");
}

/**
 * Returns a route object by its id
 *
 * @param mixed $routeId
 *
 * @return RouteInterface|bool
 */
PHP_METHOD(Phalcon_Mvc_Router, getRouteById)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_foreach_cursor _9;
	HashPosition _6;
	zend_bool _1, _10$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *routeId, routeId_sub, localRouteId, route, key, _0, _4, _5, *_7, _8, _2$$3, _3$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routeId_sub);
	ZVAL_UNDEF(&localRouteId);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(routeId)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 1, 0, &routeId);
	zephir_memory_observe(&key);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteIds"), 311, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&key, &_0, routeId, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch(&_3$$3, &_2$$3, &key, PH_NOISY, "phalcon/Mvc/Router.zep", 1001);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_3$$3);
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_5);
	_6 = zephir_foreach_init(&_5, &_4, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_5, _6, 0);
	while (1) {
		_7 = zephir_foreach_next(&_5, &_9, 0, &_8);
		if (!_7) {
			break;
		}
		ZEPHIR_INIT_NVAR(&route);
		ZVAL_COPY_DEREF(&route, _7);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_8);
			ZEPHIR_CALL_METHOD_CACHED(&localRouteId, &route, "getRouteId", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteIds"), 311, &localRouteId, &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_10$$4 = ZEPHIR_IS_EQUAL(&localRouteId, routeId);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_10$$4) {
				RETURN_CCTOR(&route);
			}
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(0);
}

/**
 * Returns a route object by its name
 */
PHP_METHOD(Phalcon_Mvc_Router, getRouteByName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_foreach_cursor _9;
	HashPosition _6;
	zend_bool _1, _10$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, route, routeName, key, _0, _4, _5, *_7, _8, _2$$3, _3$$3;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&routeName);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&key);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteNames"), 312, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&key, &_0, &name_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch(&_3$$3, &_2$$3, &key, PH_NOISY, "phalcon/Mvc/Router.zep", 1024);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_3$$3);
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_5);
	_6 = zephir_foreach_init(&_5, &_4, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_5, _6, 0);
	while (1) {
		_7 = zephir_foreach_next(&_5, &_9, 0, &_8);
		if (!_7) {
			break;
		}
		ZEPHIR_INIT_NVAR(&route);
		ZVAL_COPY_DEREF(&route, _7);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_8);
			ZEPHIR_CALL_METHOD_CACHED(&routeName, &route, "getName", &_zephir_call_cache[0]);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&routeName))) {
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteNames"), 312, &routeName, &key);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_10$$5 = ZEPHIR_IS_EQUAL(&routeName, &name_zv);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_10$$5) {
					RETURN_CCTOR(&route);
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(0);
}

/**
 * Returns all the routes defined in the router
 *
 * @return array
 */
PHP_METHOD(Phalcon_Mvc_Router, getRoutes)
{

	RETURN_MEMBER_TYPED(getThis(), "routes", IS_ARRAY);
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
PHP_METHOD(Phalcon_Mvc_Router, handle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[135];
	zephir_foreach_cursor _45$$18, _62$$29, _75$$30, _90$$44, _105$$63;
	HashPosition _43$$18, _59$$29, _72$$30, _87$$44, _102$$63;
	zend_bool _1, _10, _14, _15, _17, _19, _20, _22, _50, _51, _53, _54, _56, _12$$11, _25$$15, _26$$15, _29$$15, _31$$15, _32$$15, _35$$15, _36$$15, _39$$15, _47$$24, _65$$30, _77$$36, _78$$36, _79$$39, _80$$39, _82$$41, _83$$41, _91$$45, _95$$51, _97$$55, _107$$64, _108$$64, _109$$68, _111$$70, _112$$70, _120$$77, _121$$77, _122$$77, _123$$77, _124$$77;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval uri_zv, __$true, __$false, __$null, action, beforeMatch, candidateMethod, candidateRoutes, container, controller, converter, converters, currentHostName, eventsManager, handledUri, hostname, matched, matches, matchPosition, module, notFoundPaths, params, paramsStr, part, parts, paths, pattern, position, realUri, regexHostName, request, requestMethod, route, routeFound, routeId, routeIdx, routeMeta, staticBeforeMatch, staticBucket, staticBucketMethod, staticHostname, staticHostRegex, staticMatched, staticRoute, strParams, vetoedRoutes, vnamespace, _0, _3, _4, _7, _8, _9, _13, _16, _18, _21, combinedChunks, combinedMarkMaps, combinedChunkIdx, combinedChunk, combinedMatchesLocal, combinedMarkLabel, combinedRouteIdx, combinedRoute, combinedRouteMeta, combinedBeforeMatch, combinedPaths, combinedConverters, combinedPart, combinedPosition, combinedMatchPosition, combinedConverter, _52, _55, _115, _116, _117, _118, _119, _128, _2$$5, _5$$8, _6$$9, _11$$11, _23$$15, _24$$15, _27$$15, _28$$15, _30$$15, _33$$15, _34$$15, _37$$15, _38$$15, _40$$18, _41$$18, _42$$18, *_44$$18, _46$$23, _48$$27, _49$$28, _57$$29, _58$$29, *_60$$29, _61$$29, _63$$30, _64$$30, _66$$30, _67$$30, _71$$30, *_73$$30, _74$$30, _68$$34, _69$$33, _70$$35, _76$$37, _81$$40, _84$$42, _85$$44, _86$$44, *_88$$44, _89$$44, _92$$45, _93$$45, _94$$50, _96$$53, _98$$57, _99$$59, _100$$61, _101$$63, *_103$$63, _104$$63, _106$$65, _110$$69, _113$$71, _114$$75, _125$$83, _126$$85, _127$$87, _129$$88, _130$$88, _131$$88, _132$$88;
	zend_string *uri = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&action);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&candidateMethod);
	ZVAL_UNDEF(&candidateRoutes);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&controller);
	ZVAL_UNDEF(&converter);
	ZVAL_UNDEF(&converters);
	ZVAL_UNDEF(&currentHostName);
	ZVAL_UNDEF(&eventsManager);
	ZVAL_UNDEF(&handledUri);
	ZVAL_UNDEF(&hostname);
	ZVAL_UNDEF(&matched);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&matchPosition);
	ZVAL_UNDEF(&module);
	ZVAL_UNDEF(&notFoundPaths);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&paramsStr);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&paths);
	ZVAL_UNDEF(&pattern);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&realUri);
	ZVAL_UNDEF(&regexHostName);
	ZVAL_UNDEF(&request);
	ZVAL_UNDEF(&requestMethod);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&routeFound);
	ZVAL_UNDEF(&routeId);
	ZVAL_UNDEF(&routeIdx);
	ZVAL_UNDEF(&routeMeta);
	ZVAL_UNDEF(&staticBeforeMatch);
	ZVAL_UNDEF(&staticBucket);
	ZVAL_UNDEF(&staticBucketMethod);
	ZVAL_UNDEF(&staticHostname);
	ZVAL_UNDEF(&staticHostRegex);
	ZVAL_UNDEF(&staticMatched);
	ZVAL_UNDEF(&staticRoute);
	ZVAL_UNDEF(&strParams);
	ZVAL_UNDEF(&vetoedRoutes);
	ZVAL_UNDEF(&vnamespace);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&combinedChunks);
	ZVAL_UNDEF(&combinedMarkMaps);
	ZVAL_UNDEF(&combinedChunkIdx);
	ZVAL_UNDEF(&combinedChunk);
	ZVAL_UNDEF(&combinedMatchesLocal);
	ZVAL_UNDEF(&combinedMarkLabel);
	ZVAL_UNDEF(&combinedRouteIdx);
	ZVAL_UNDEF(&combinedRoute);
	ZVAL_UNDEF(&combinedRouteMeta);
	ZVAL_UNDEF(&combinedBeforeMatch);
	ZVAL_UNDEF(&combinedPaths);
	ZVAL_UNDEF(&combinedConverters);
	ZVAL_UNDEF(&combinedPart);
	ZVAL_UNDEF(&combinedPosition);
	ZVAL_UNDEF(&combinedMatchPosition);
	ZVAL_UNDEF(&combinedConverter);
	ZVAL_UNDEF(&_52);
	ZVAL_UNDEF(&_55);
	ZVAL_UNDEF(&_115);
	ZVAL_UNDEF(&_116);
	ZVAL_UNDEF(&_117);
	ZVAL_UNDEF(&_118);
	ZVAL_UNDEF(&_119);
	ZVAL_UNDEF(&_128);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_5$$8);
	ZVAL_UNDEF(&_6$$9);
	ZVAL_UNDEF(&_11$$11);
	ZVAL_UNDEF(&_23$$15);
	ZVAL_UNDEF(&_24$$15);
	ZVAL_UNDEF(&_27$$15);
	ZVAL_UNDEF(&_28$$15);
	ZVAL_UNDEF(&_30$$15);
	ZVAL_UNDEF(&_33$$15);
	ZVAL_UNDEF(&_34$$15);
	ZVAL_UNDEF(&_37$$15);
	ZVAL_UNDEF(&_38$$15);
	ZVAL_UNDEF(&_40$$18);
	ZVAL_UNDEF(&_41$$18);
	ZVAL_UNDEF(&_42$$18);
	ZVAL_UNDEF(&_46$$23);
	ZVAL_UNDEF(&_48$$27);
	ZVAL_UNDEF(&_49$$28);
	ZVAL_UNDEF(&_57$$29);
	ZVAL_UNDEF(&_58$$29);
	ZVAL_UNDEF(&_61$$29);
	ZVAL_UNDEF(&_63$$30);
	ZVAL_UNDEF(&_64$$30);
	ZVAL_UNDEF(&_66$$30);
	ZVAL_UNDEF(&_67$$30);
	ZVAL_UNDEF(&_71$$30);
	ZVAL_UNDEF(&_74$$30);
	ZVAL_UNDEF(&_68$$34);
	ZVAL_UNDEF(&_69$$33);
	ZVAL_UNDEF(&_70$$35);
	ZVAL_UNDEF(&_76$$37);
	ZVAL_UNDEF(&_81$$40);
	ZVAL_UNDEF(&_84$$42);
	ZVAL_UNDEF(&_85$$44);
	ZVAL_UNDEF(&_86$$44);
	ZVAL_UNDEF(&_89$$44);
	ZVAL_UNDEF(&_92$$45);
	ZVAL_UNDEF(&_93$$45);
	ZVAL_UNDEF(&_94$$50);
	ZVAL_UNDEF(&_96$$53);
	ZVAL_UNDEF(&_98$$57);
	ZVAL_UNDEF(&_99$$59);
	ZVAL_UNDEF(&_100$$61);
	ZVAL_UNDEF(&_101$$63);
	ZVAL_UNDEF(&_104$$63);
	ZVAL_UNDEF(&_106$$65);
	ZVAL_UNDEF(&_110$$69);
	ZVAL_UNDEF(&_113$$71);
	ZVAL_UNDEF(&_114$$75);
	ZVAL_UNDEF(&_125$$83);
	ZVAL_UNDEF(&_126$$85);
	ZVAL_UNDEF(&_127$$87);
	ZVAL_UNDEF(&_129$$88);
	ZVAL_UNDEF(&_130$$88);
	ZVAL_UNDEF(&_131$$88);
	ZVAL_UNDEF(&_132$$88);
	ZEND_TLS zend_string *_zephir_interned[36];
	ZEND_TLS zephir_method_cache _zephir_call_cache[35];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 135, __func__);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	if (!(!(ZEPHIR_IS_EMPTY(&uri_zv)))) {
		ZEPHIR_CALL_METHOD_CACHED(&realUri, this_ptr, "getRewriteUri", &_zephir_call_cache[0]);
		zephir_check_call_status();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&realUri, this_ptr, "extractRealUri", &_zephir_call_cache[1], &uri_zv);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "removeExtraSlashes"), 313, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_is_true(&_0);
	if (_1) {
		_1 = !ZEPHIR_IS_STRING_IDENTICAL(&realUri, "/");
	}
	if (_1) {
		ZEPHIR_INIT_VAR(&_2$$5);
		ZVAL_STRING(&_2$$5, "/");
		ZEPHIR_INIT_VAR(&handledUri);
		zephir_fast_trim(&handledUri, &realUri, &_2$$5, ZEPHIR_TRIM_RIGHT);
	} else {
		ZEPHIR_CPY_WRT(&handledUri, &realUri);
	}
	if (ZEPHIR_IS_EMPTY(&handledUri)) {
		ZEPHIR_INIT_NVAR(&handledUri);
		ZVAL_STRING(&handledUri, "/");
	}
	ZEPHIR_INIT_VAR(&currentHostName);
	ZVAL_NULL(&currentHostName);
	ZEPHIR_INIT_VAR(&routeFound);
	ZVAL_BOOL(&routeFound, 0);
	ZEPHIR_INIT_VAR(&parts);
	array_init(&parts);
	ZEPHIR_INIT_VAR(&params);
	array_init(&params);
	ZEPHIR_INIT_VAR(&matches);
	ZVAL_NULL(&matches);
	ZEPHIR_INIT_VAR(&vetoedRoutes);
	array_init(&vetoedRoutes);
	ZEPHIR_INIT_VAR(&_3);
	array_init(&_3);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "matches"), 314, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "matchedRoute"), 316, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "eventsManager"), 317, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&eventsManager, &_4);
	if (Z_TYPE_P(&eventsManager) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_5$$8);
		ZVAL_STRING(&_5$$8, "router:beforeCheckRoutes");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &eventsManager, "fire", &_zephir_call_cache[2], &_5$$8, this_ptr);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "container"), 318, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&container, &_4);
	if (Z_TYPE_P(&container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_6$$9);
		object_init_ex(&_6$$9, phalcon_mvc_router_exceptions_requestserviceunavailable_ce);
		zephir_constructor_start(&_6$$9);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$9, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$9);
		zephir_throw_exception_debug(&_6$$9, "phalcon/Mvc/Router.zep", 1117);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "request");
	ZEPHIR_CALL_METHOD_CACHED(&_7, &container, "get", &_zephir_call_cache[4], &_8);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&request, &_7);
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "methodRoutesDirty"), 294, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_4)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "rebuildMethodIndex", &_zephir_call_cache[5]);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&requestMethod, &request, "getMethod", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&candidateMethod, &requestMethod);
	ZEPHIR_INIT_VAR(&candidateRoutes);
	array_init(&candidateRoutes);
	ZEPHIR_OBS_NVAR(&candidateRoutes);
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "candidatesByMethod"), 296, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_array_isset_fetch(&candidateRoutes, &_9, &requestMethod, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_10)) {
		ZEPHIR_INIT_NVAR(&candidateMethod);
		ZVAL_STRING(&candidateMethod, "*");
		ZEPHIR_OBS_NVAR(&candidateRoutes);
		zephir_read_property_cached(&_11$$11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "candidatesByMethod"), 296, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_12$$11 = zephir_array_isset_key_fetch(&candidateRoutes, &_11$$11, ZEPHIR_INTERNED(_zephir_interned[8], "*"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(&candidateRoutes) != IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&candidateRoutes);
		array_init(&candidateRoutes);
	}
	zephir_read_property_cached(&_13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "hostnameByMethod"), 300, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_14 = zephir_array_isset_value(&_13, &requestMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_15 = _14;
	if (_15) {
		zephir_read_property_cached(&_16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "hostnameByMethod"), 300, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_17 = zephir_isempty_dim(&_16, &requestMethod);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_15 = !(_17);
	}
	if (_15) {
		ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[7]);
		zephir_check_call_status();
	} else {
		zephir_read_property_cached(&_18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "hostnameByMethod"), 300, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_19 = zephir_array_isset_value_key(&_18, ZEPHIR_INTERNED(_zephir_interned[8], "*"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_20 = _19;
		if (_20) {
			zephir_read_property_cached(&_21, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "hostnameByMethod"), 300, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_22 = zephir_isempty_dim_key(&_21, ZEPHIR_INTERNED(_zephir_interned[8], "*"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_20 = !(_22);
		}
		if (_20) {
			ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[8]);
			zephir_check_call_status();
		}
	}
	if (Z_TYPE_P(&eventsManager) == IS_NULL) {
		ZEPHIR_INIT_VAR(&staticBucketMethod);
		ZVAL_NULL(&staticBucketMethod);
		zephir_read_property_cached(&_23$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "staticByMethod"), 297, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_24$$15);
		zephir_array_fetch(&_24$$15, &_23$$15, &requestMethod, 0, "phalcon/Mvc/Router.zep", 1172);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_25$$15 = zephir_array_isset_value(&_24$$15, &handledUri);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_26$$15 = _25$$15;
		if (_26$$15) {
			zephir_read_property_cached(&_27$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "staticShadowedByMethod"), 299, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_28$$15);
			zephir_array_fetch(&_28$$15, &_27$$15, &requestMethod, 0, "phalcon/Mvc/Router.zep", 1173);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_29$$15 = zephir_array_isset_value(&_28$$15, &handledUri);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_26$$15 = !(_29$$15);
		}
		if (_26$$15) {
			ZEPHIR_CPY_WRT(&staticBucketMethod, &requestMethod);
		} else {
			zephir_read_property_cached(&_30$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "candidatesByMethod"), 296, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_31$$15 = zephir_array_isset_value(&_30$$15, &requestMethod);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_32$$15 = !(_31$$15);
			if (_32$$15) {
				zephir_read_property_cached(&_33$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "staticByMethod"), 297, PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&_34$$15);
				zephir_array_fetch_key(&_34$$15, &_33$$15, ZEPHIR_INTERNED(_zephir_interned[8], "*"), 0, "phalcon/Mvc/Router.zep", 1176);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_35$$15 = zephir_array_isset_value(&_34$$15, &handledUri);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_32$$15 = _35$$15;
			}
			_36$$15 = _32$$15;
			if (_36$$15) {
				zephir_read_property_cached(&_37$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "staticShadowedByMethod"), 299, PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&_38$$15);
				zephir_array_fetch_key(&_38$$15, &_37$$15, ZEPHIR_INTERNED(_zephir_interned[8], "*"), 0, "phalcon/Mvc/Router.zep", 1177);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_39$$15 = zephir_array_isset_value(&_38$$15, &handledUri);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_36$$15 = !(_39$$15);
			}
			if (_36$$15) {
				ZEPHIR_INIT_NVAR(&staticBucketMethod);
				ZVAL_STRING(&staticBucketMethod, "*");
			}
		}
		if (Z_TYPE_P(&staticBucketMethod) != IS_NULL) {
			zephir_read_property_cached(&_40$$18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "staticByMethod"), 297, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_41$$18);
			zephir_array_fetch(&_41$$18, &_40$$18, &staticBucketMethod, PH_NOISY, "phalcon/Mvc/Router.zep", 1187);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&staticBucket);
			zephir_array_fetch(&staticBucket, &_41$$18, &handledUri, PH_NOISY, "phalcon/Mvc/Router.zep", 1187);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_42$$18);
			_43$$18 = zephir_foreach_init(&_42$$18, &staticBucket, ZEPHIR_FOREACH_REVERSE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_45$$18 = zephir_foreach_cursor_at(&_42$$18, _43$$18, 1);
			while (1) {
				_44$$18 = zephir_foreach_next(&_42$$18, &_45$$18, 1, NULL);
				if (!_44$$18) {
					break;
				}
				ZEPHIR_INIT_NVAR(&staticRoute);
				ZVAL_COPY_DEREF(&staticRoute, _44$$18);
					ZEPHIR_CALL_METHOD_CACHED(&staticHostname, &staticRoute, "getHostName", &_zephir_call_cache[9]);
					zephir_check_call_status();
					if (Z_TYPE_P(&staticHostname) != IS_NULL) {
						if (Z_TYPE_P(&currentHostName) == IS_NULL) {
							ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[10]);
							zephir_check_call_status();
						}
						if (!(zephir_is_true(&currentHostName))) {
							continue;
						}
						ZEPHIR_CALL_METHOD_CACHED(&staticHostRegex, &staticRoute, "getCompiledHostName", &_zephir_call_cache[11]);
						zephir_check_call_status();
						if (Z_TYPE_P(&staticHostRegex) != IS_NULL) {
							ZEPHIR_INIT_NVAR(&_46$$23);
							ZEPHIR_INIT_NVAR(&staticMatched);
							zephir_preg_match(&staticMatched, &staticHostRegex, &currentHostName, &_46$$23, 0, NULL, NULL);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							_47$$24 = ZEPHIR_IS_EQUAL(&currentHostName, &staticHostname);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_INIT_NVAR(&staticMatched);
							ZVAL_BOOL(&staticMatched, _47$$24);
						}
						if (!(zephir_is_true(&staticMatched))) {
							continue;
						}
					}
					ZEPHIR_CALL_METHOD_CACHED(&staticBeforeMatch, &staticRoute, "getBeforeMatch", &_zephir_call_cache[12]);
					zephir_check_call_status();
					if (Z_TYPE_P(&staticBeforeMatch) != IS_NULL) {
						if (UNEXPECTED(!(zephir_is_callable(&staticBeforeMatch)))) {
							ZEPHIR_INIT_NVAR(&_48$$27);
							object_init_ex(&_48$$27, phalcon_mvc_router_exceptions_beforematchnotcallable_ce);
							zephir_constructor_start(&_48$$27);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_48$$27, "__construct", &_zephir_call_cache[13]);
							zephir_check_call_status();
							zephir_constructor_finish(&_48$$27);
							zephir_throw_exception_debug(&_48$$27, "phalcon/Mvc/Router.zep", 1218);
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_ZVAL_FUNCTION(&routeFound, &staticBeforeMatch, NULL, 0, &handledUri, &staticRoute, this_ptr);
						zephir_check_call_status();
						if (!(zephir_is_true(&routeFound))) {
							ZEPHIR_CALL_METHOD_CACHED(&_49$$28, &staticRoute, "getRouteId", &_zephir_call_cache[14]);
							zephir_check_call_status();
							zephir_array_update_zval(&vetoedRoutes, &_49$$28, &__$true, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							continue;
						}
					}
					ZEPHIR_INIT_NVAR(&routeFound);
					ZVAL_BOOL(&routeFound, 1);
					ZEPHIR_INIT_NVAR(&matches);
					ZVAL_NULL(&matches);
					ZEPHIR_CALL_METHOD_CACHED(&parts, &staticRoute, "getPaths", &_zephir_call_cache[15]);
					zephir_check_call_status();
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "matchedRoute"), 316, &staticRoute);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					break;
			}
			ZEPHIR_INIT_NVAR(&_42$$18);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	_50 = !zephir_is_true(&routeFound);
	if (_50) {
		_50 = Z_TYPE_P(&eventsManager) == IS_NULL;
	}
	_51 = _50;
	if (_51) {
		zephir_read_property_cached(&_52, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "combinedRegexDisabled"), 303, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_53 = zephir_array_isset_value(&_52, &candidateMethod);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_51 = !(_53);
	}
	_54 = _51;
	if (_54) {
		zephir_memory_observe(&combinedChunks);
		zephir_read_property_cached(&_55, this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "combinedRegexByMethod"), 302, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_56 = zephir_array_isset_fetch(&combinedChunks, &_55, &candidateMethod, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_54 = _56;
	}
	if (_54) {
		zephir_read_property_cached(&_57$$29, this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "combinedRegexMarkMap"), 304, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&combinedMarkMaps);
		zephir_array_fetch(&combinedMarkMaps, &_57$$29, &candidateMethod, PH_NOISY, "phalcon/Mvc/Router.zep", 1261);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_58$$29);
		_59$$29 = zephir_foreach_init(&_58$$29, &combinedChunks, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_62$$29 = zephir_foreach_cursor_at(&_58$$29, _59$$29, 0);
		while (1) {
			_60$$29 = zephir_foreach_next(&_58$$29, &_62$$29, 0, &_61$$29);
			if (!_60$$29) {
				break;
			}
			ZEPHIR_INIT_NVAR(&combinedChunk);
			ZVAL_COPY_DEREF(&combinedChunk, _60$$29);
			ZEPHIR_INIT_NVAR(&combinedChunkIdx);
			ZVAL_COPY_VALUE(&combinedChunkIdx, &_61$$29);
				ZEPHIR_INIT_NVAR(&combinedMatchesLocal);
				array_init(&combinedMatchesLocal);
				ZEPHIR_OBSERVE_IF_UNDEF(&combinedMatchesLocal);
				ZEPHIR_INIT_NVAR(&_63$$30);
				zephir_preg_match(&_63$$30, &combinedChunk, &handledUri, &combinedMatchesLocal, 0, NULL, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(zephir_is_true(&_63$$30))) {
					continue;
				}
				ZEPHIR_OBS_NVAR(&combinedMarkLabel);
				zephir_array_fetch_key(&combinedMarkLabel, &combinedMatchesLocal, ZEPHIR_INTERNED(_zephir_interned[15], "MARK"), PH_NOISY, "phalcon/Mvc/Router.zep", 1270);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&combinedMatchesLocal, ZEPHIR_INTERNED(_zephir_interned[15], "MARK"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&combinedRouteIdx);
				ZEPHIR_OBS_NVAR(&_64$$30);
				zephir_array_fetch(&_64$$30, &combinedMarkMaps, &combinedChunkIdx, 0, "phalcon/Mvc/Router.zep", 1278);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_65$$30 = zephir_array_isset_fetch(&combinedRouteIdx, &_64$$30, &combinedMarkLabel, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_65$$30)) {
					continue;
				}
				ZEPHIR_OBS_NVAR(&combinedRoute);
				zephir_array_fetch(&combinedRoute, &candidateRoutes, &combinedRouteIdx, PH_NOISY, "phalcon/Mvc/Router.zep", 1282);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_66$$30, &combinedRoute, "getRouteId", &_zephir_call_cache[16]);
				zephir_check_call_status();
				zephir_read_property_cached(&_67$$30, this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "routeMeta"), 298, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&combinedRouteMeta);
				zephir_array_fetch(&combinedRouteMeta, &_67$$30, &_66$$30, PH_NOISY, "phalcon/Mvc/Router.zep", 1283);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&combinedBeforeMatch);
				zephir_array_fetch_key(&combinedBeforeMatch, &combinedRouteMeta, ZEPHIR_INTERNED(_zephir_interned[17], "beforeMatch"), PH_NOISY, "phalcon/Mvc/Router.zep", 1285);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&combinedBeforeMatch) != IS_NULL) {
					if (UNEXPECTED(!(zephir_is_callable(&combinedBeforeMatch)))) {
						ZEPHIR_INIT_NVAR(&_68$$34);
						object_init_ex(&_68$$34, phalcon_mvc_router_exceptions_beforematchnotcallable_ce);
						zephir_constructor_start(&_68$$34);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_68$$34, "__construct", &_zephir_call_cache[17]);
						zephir_check_call_status();
						zephir_constructor_finish(&_68$$34);
						zephir_throw_exception_debug(&_68$$34, "phalcon/Mvc/Router.zep", 1289);
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_ZVAL_FUNCTION(&_69$$33, &combinedBeforeMatch, NULL, 0, &handledUri, &combinedRoute, this_ptr);
					zephir_check_call_status();
					if (!(zephir_is_true(&_69$$33))) {
						ZEPHIR_CALL_METHOD_CACHED(&_70$$35, &combinedRoute, "getRouteId", &_zephir_call_cache[18]);
						zephir_check_call_status();
						zephir_array_update_zval(&vetoedRoutes, &_70$$35, &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						break;
					}
				}
				ZEPHIR_CALL_METHOD_CACHED(&combinedPaths, &combinedRoute, "getPaths", &_zephir_call_cache[19]);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&parts, &combinedPaths);
				ZEPHIR_CPY_WRT(&matches, &combinedMatchesLocal);
				ZEPHIR_CALL_METHOD_CACHED(&combinedConverters, &combinedRoute, "getConverters", &_zephir_call_cache[20]);
				zephir_check_call_status();
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "matches"), 314, &combinedMatchesLocal);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "matchedRoute"), 316, &combinedRoute);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&routeFound);
				ZVAL_BOOL(&routeFound, 1);
				ZEPHIR_INIT_NVAR(&_71$$30);
				_72$$30 = zephir_foreach_init(&_71$$30, &combinedPaths, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_75$$30 = zephir_foreach_cursor_at(&_71$$30, _72$$30, 0);
				while (1) {
					_73$$30 = zephir_foreach_next(&_71$$30, &_75$$30, 0, &_74$$30);
					if (!_73$$30) {
						break;
					}
					ZEPHIR_INIT_NVAR(&combinedPosition);
					ZVAL_COPY_DEREF(&combinedPosition, _73$$30);
					ZEPHIR_INIT_NVAR(&combinedPart);
					ZVAL_COPY_VALUE(&combinedPart, &_74$$30);
						if (UNEXPECTED(Z_TYPE_P(&combinedPart) != IS_STRING)) {
							ZEPHIR_INIT_NVAR(&_76$$37);
							object_init_ex(&_76$$37, phalcon_mvc_router_exceptions_wrongpathskey_ce);
							zephir_constructor_start(&_76$$37);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_76$$37, "__construct", &_zephir_call_cache[21], &combinedPart);
							zephir_check_call_status();
							zephir_constructor_finish(&_76$$37);
							zephir_throw_exception_debug(&_76$$37, "phalcon/Mvc/Router.zep", 1314);
							ZEPHIR_MM_RESTORE();
							return;
						}
						_77$$36 = Z_TYPE_P(&combinedPosition) != IS_STRING;
						if (_77$$36) {
							_77$$36 = Z_TYPE_P(&combinedPosition) != IS_LONG;
						}
						if (_77$$36) {
							continue;
						}
						ZEPHIR_OBS_NVAR(&combinedMatchPosition);
						_78$$36 = zephir_array_isset_fetch(&combinedMatchPosition, &combinedMatchesLocal, &combinedPosition, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_78$$36) {
							_79$$39 = Z_TYPE_P(&combinedConverters) == IS_ARRAY;
							if (_79$$39) {
								ZEPHIR_OBS_NVAR(&combinedConverter);
								_80$$39 = zephir_array_isset_fetch(&combinedConverter, &combinedConverters, &combinedPart, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_79$$39 = _80$$39;
							}
							if (_79$$39) {
								ZEPHIR_CALL_ZVAL_FUNCTION(&_81$$40, &combinedConverter, NULL, 0, &combinedMatchPosition);
								zephir_check_call_status();
								zephir_array_update_zval(&parts, &combinedPart, &_81$$40, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								continue;
							}
							zephir_array_update_zval(&parts, &combinedPart, &combinedMatchPosition, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							_82$$41 = Z_TYPE_P(&combinedConverters) == IS_ARRAY;
							if (_82$$41) {
								ZEPHIR_OBS_NVAR(&combinedConverter);
								_83$$41 = zephir_array_isset_fetch(&combinedConverter, &combinedConverters, &combinedPart, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_82$$41 = _83$$41;
							}
							if (_82$$41) {
								ZEPHIR_CALL_ZVAL_FUNCTION(&_84$$42, &combinedConverter, NULL, 0, &combinedPosition);
								zephir_check_call_status();
								zephir_array_update_zval(&parts, &combinedPart, &_84$$42, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else if (Z_TYPE_P(&combinedPosition) == IS_LONG) {
								zephir_array_unset(&parts, &combinedPart, PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
				}
				ZEPHIR_INIT_NVAR(&_71$$30);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				break;
		}
		ZEPHIR_INIT_NVAR(&_58$$29);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!(zephir_is_true(&routeFound))) {
		ZEPHIR_CALL_FUNCTION(&_85$$44, "array_reverse", NULL, 82, &candidateRoutes, &__$true);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_86$$44);
		_87$$44 = zephir_foreach_init(&_86$$44, &_85$$44, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_90$$44 = zephir_foreach_cursor_at(&_86$$44, _87$$44, 0);
		while (1) {
			_88$$44 = zephir_foreach_next(&_86$$44, &_90$$44, 0, &_89$$44);
			if (!_88$$44) {
				break;
			}
			ZEPHIR_INIT_NVAR(&route);
			ZVAL_COPY_DEREF(&route, _88$$44);
			ZEPHIR_INIT_NVAR(&routeIdx);
			ZVAL_COPY_VALUE(&routeIdx, &_89$$44);
				ZEPHIR_CALL_METHOD_CACHED(&routeId, &route, "getRouteId", &_zephir_call_cache[22]);
				zephir_check_call_status();
				_91$$45 = zephir_array_isset_value(&vetoedRoutes, &routeId);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_91$$45) {
					continue;
				}
				zephir_read_property_cached(&_92$$45, this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "routeMeta"), 298, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_93$$45);
				zephir_array_fetch(&_93$$45, &_92$$45, &routeId, PH_NOISY, "phalcon/Mvc/Router.zep", 1357);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&routeMeta, &_93$$45);
				ZEPHIR_INIT_NVAR(&params);
				array_init(&params);
				ZEPHIR_INIT_NVAR(&matches);
				ZVAL_NULL(&matches);
				ZEPHIR_OBS_NVAR(&hostname);
				zephir_array_fetch_key(&hostname, &routeMeta, ZEPHIR_INTERNED(_zephir_interned[18], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 1364);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&hostname) != IS_NULL) {
					if (Z_TYPE_P(&currentHostName) == IS_NULL) {
						ZEPHIR_CALL_METHOD_CACHED(&currentHostName, &request, "getHttpHost", &_zephir_call_cache[23]);
						zephir_check_call_status();
					}
					if (!(zephir_is_true(&currentHostName))) {
						continue;
					}
					ZEPHIR_OBS_NVAR(&regexHostName);
					zephir_array_fetch_key(&regexHostName, &routeMeta, ZEPHIR_INTERNED(_zephir_interned[19], "hostRegex"), PH_NOISY, "phalcon/Mvc/Router.zep", 1384);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (Z_TYPE_P(&regexHostName) != IS_NULL) {
						ZEPHIR_INIT_NVAR(&_94$$50);
						ZEPHIR_INIT_NVAR(&matched);
						zephir_preg_match(&matched, &regexHostName, &currentHostName, &_94$$50, 0, NULL, NULL);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						_95$$51 = ZEPHIR_IS_EQUAL(&currentHostName, &hostname);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&matched);
						ZVAL_BOOL(&matched, _95$$51);
					}
					if (!(zephir_is_true(&matched))) {
						continue;
					}
				}
				if (Z_TYPE_P(&eventsManager) == IS_OBJECT) {
					ZEPHIR_INIT_NVAR(&_96$$53);
					ZVAL_STRING(&_96$$53, "router:beforeCheckRoute");
					ZEPHIR_CALL_METHOD_CACHED(NULL, &eventsManager, "fire", &_zephir_call_cache[24], &_96$$53, this_ptr, &route);
					zephir_check_call_status();
				}
				ZEPHIR_OBS_NVAR(&pattern);
				zephir_array_fetch_key(&pattern, &routeMeta, ZEPHIR_INTERNED(_zephir_interned[20], "pattern"), PH_NOISY, "phalcon/Mvc/Router.zep", 1404);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_93$$45);
				zephir_array_fetch_key(&_93$$45, &routeMeta, ZEPHIR_INTERNED(_zephir_interned[21], "isRegex"), PH_NOISY, "phalcon/Mvc/Router.zep", 1406);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&_93$$45)) {
					ZEPHIR_OBSERVE_IF_UNDEF(&matches);
					ZEPHIR_INIT_NVAR(&routeFound);
					zephir_preg_match(&routeFound, &pattern, &handledUri, &matches, 0, NULL, NULL);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					_97$$55 = ZEPHIR_IS_EQUAL(&pattern, &handledUri);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&routeFound);
					ZVAL_BOOL(&routeFound, _97$$55);
				}
				if (zephir_is_true(&routeFound)) {
					if (Z_TYPE_P(&eventsManager) == IS_OBJECT) {
						ZEPHIR_INIT_NVAR(&_98$$57);
						ZVAL_STRING(&_98$$57, "router:matchedRoute");
						ZEPHIR_CALL_METHOD_CACHED(NULL, &eventsManager, "fire", &_zephir_call_cache[25], &_98$$57, this_ptr, &route);
						zephir_check_call_status();
					}
					ZEPHIR_OBS_NVAR(&beforeMatch);
					zephir_array_fetch_key(&beforeMatch, &routeMeta, ZEPHIR_INTERNED(_zephir_interned[17], "beforeMatch"), PH_NOISY, "phalcon/Mvc/Router.zep", 1420);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
						if (UNEXPECTED(!(zephir_is_callable(&beforeMatch)))) {
							ZEPHIR_INIT_NVAR(&_99$$59);
							object_init_ex(&_99$$59, phalcon_mvc_router_exceptions_beforematchnotcallable_ce);
							zephir_constructor_start(&_99$$59);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_99$$59, "__construct", &_zephir_call_cache[26]);
							zephir_check_call_status();
							zephir_constructor_finish(&_99$$59);
							zephir_throw_exception_debug(&_99$$59, "phalcon/Mvc/Router.zep", 1426);
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_ZVAL_FUNCTION(&routeFound, &beforeMatch, NULL, 0, &handledUri, &route, this_ptr);
						zephir_check_call_status();
					}
				} else {
					if (Z_TYPE_P(&eventsManager) == IS_OBJECT) {
						ZEPHIR_INIT_NVAR(&_100$$61);
						ZVAL_STRING(&_100$$61, "router:notMatchedRoute");
						ZEPHIR_CALL_METHOD_CACHED(&routeFound, &eventsManager, "fire", &_zephir_call_cache[27], &_100$$61, this_ptr, &route);
						zephir_check_call_status();
					}
				}
				if (zephir_is_true(&routeFound)) {
					ZEPHIR_CALL_METHOD_CACHED(&paths, &route, "getPaths", &_zephir_call_cache[28]);
					zephir_check_call_status();
					ZEPHIR_CPY_WRT(&parts, &paths);
					if (Z_TYPE_P(&matches) == IS_ARRAY) {
						ZEPHIR_CALL_METHOD_CACHED(&converters, &route, "getConverters", &_zephir_call_cache[29]);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_101$$63);
						_102$$63 = zephir_foreach_init(&_101$$63, &paths, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_105$$63 = zephir_foreach_cursor_at(&_101$$63, _102$$63, 0);
						while (1) {
							_103$$63 = zephir_foreach_next(&_101$$63, &_105$$63, 0, &_104$$63);
							if (!_103$$63) {
								break;
							}
							ZEPHIR_INIT_NVAR(&position);
							ZVAL_COPY_DEREF(&position, _103$$63);
							ZEPHIR_INIT_NVAR(&part);
							ZVAL_COPY_VALUE(&part, &_104$$63);
								if (UNEXPECTED(Z_TYPE_P(&part) != IS_STRING)) {
									ZEPHIR_INIT_NVAR(&_106$$65);
									object_init_ex(&_106$$65, phalcon_mvc_router_exceptions_wrongpathskey_ce);
									zephir_constructor_start(&_106$$65);
									ZEPHIR_CALL_METHOD_CACHED(NULL, &_106$$65, "__construct", &_zephir_call_cache[30], &part);
									zephir_check_call_status();
									zephir_constructor_finish(&_106$$65);
									zephir_throw_exception_debug(&_106$$65, "phalcon/Mvc/Router.zep", 1459);
									ZEPHIR_MM_RESTORE();
									return;
								}
								_107$$64 = Z_TYPE_P(&position) != IS_STRING;
								if (_107$$64) {
									_107$$64 = Z_TYPE_P(&position) != IS_LONG;
								}
								if (_107$$64) {
									continue;
								}
								ZEPHIR_OBS_NVAR(&matchPosition);
								_108$$64 = zephir_array_isset_fetch(&matchPosition, &matches, &position, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (_108$$64) {
									if (Z_TYPE_P(&converters) == IS_ARRAY) {
										ZEPHIR_OBS_NVAR(&converter);
										_109$$68 = zephir_array_isset_fetch(&converter, &converters, &part, 0);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (_109$$68) {
											ZEPHIR_CALL_ZVAL_FUNCTION(&_110$$69, &converter, NULL, 0, &matchPosition);
											zephir_check_call_status();
											zephir_array_update_zval(&parts, &part, &_110$$69, PH_COPY | PH_SEPARATE);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											continue;
										}
									}
									zephir_array_update_zval(&parts, &part, &matchPosition, PH_COPY | PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									_111$$70 = Z_TYPE_P(&converters) == IS_ARRAY;
									if (_111$$70) {
										ZEPHIR_OBS_NVAR(&converter);
										_112$$70 = zephir_array_isset_fetch(&converter, &converters, &part, 0);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										_111$$70 = _112$$70;
									}
									if (_111$$70) {
										ZEPHIR_CALL_ZVAL_FUNCTION(&_113$$71, &converter, NULL, 0, &position);
										zephir_check_call_status();
										zephir_array_update_zval(&parts, &part, &_113$$71, PH_COPY | PH_SEPARATE);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									} else if (Z_TYPE_P(&position) == IS_LONG) {
										zephir_array_unset(&parts, &part, PH_SEPARATE);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									}
								}
						}
						ZEPHIR_INIT_NVAR(&_101$$63);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "matches"), 314, &matches);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "matchedRoute"), 316, &route);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					break;
				}
		}
		ZEPHIR_INIT_NVAR(&_86$$44);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (zephir_is_true(&routeFound)) {
		if (1) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		if (0) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "wasMatched"), 315, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	if (!(zephir_is_true(&routeFound))) {
		zephir_read_property_cached(&_114$$75, this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "notFoundPaths"), 319, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&notFoundPaths, &_114$$75);
		if (Z_TYPE_P(&notFoundPaths) != IS_NULL) {
			ZEPHIR_CALL_CE_STATIC_CACHED(&parts, phalcon_mvc_router_route_ce, "getRoutePaths", &_zephir_call_cache[31], &notFoundPaths);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&routeFound);
			ZVAL_BOOL(&routeFound, 1);
		}
	}
	zephir_read_property_cached(&_115, this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "defaultNamespace"), 305, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[24], "namespaceName"), 320, &_115);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_116, this_ptr, ZEPHIR_INTERNED(_zephir_interned[25], "defaultModule"), 306, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[26], "module"), 321, &_116);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_117, this_ptr, ZEPHIR_INTERNED(_zephir_interned[27], "defaultController"), 307, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[28], "controller"), 322, &_117);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_118, this_ptr, ZEPHIR_INTERNED(_zephir_interned[29], "defaultAction"), 308, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[30], "action"), 323, &_118);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_119, this_ptr, ZEPHIR_INTERNED(_zephir_interned[31], "defaultParams"), 309, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[32], "params"), 324, &_119);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&routeFound)) {
		zephir_memory_observe(&vnamespace);
		_120$$77 = zephir_array_isset_key_fetch(&vnamespace, &parts, ZEPHIR_INTERNED(_zephir_interned[33], "namespace"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_120$$77) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[24], "namespaceName"), 320, &vnamespace);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[33], "namespace"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&module);
		_121$$77 = zephir_array_isset_key_fetch(&module, &parts, ZEPHIR_INTERNED(_zephir_interned[26], "module"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_121$$77) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[26], "module"), 321, &module);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[26], "module"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&controller);
		_122$$77 = zephir_array_isset_key_fetch(&controller, &parts, ZEPHIR_INTERNED(_zephir_interned[28], "controller"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_122$$77) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[28], "controller"), 322, &controller);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[28], "controller"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&action);
		_123$$77 = zephir_array_isset_key_fetch(&action, &parts, ZEPHIR_INTERNED(_zephir_interned[30], "action"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_123$$77) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[30], "action"), 323, &action);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[30], "action"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_memory_observe(&paramsStr);
		_124$$77 = zephir_array_isset_key_fetch(&paramsStr, &parts, ZEPHIR_INTERNED(_zephir_interned[32], "params"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_124$$77) {
			if (Z_TYPE_P(&paramsStr) == IS_STRING) {
				ZEPHIR_INIT_VAR(&_125$$83);
				ZVAL_STRING(&_125$$83, "/");
				ZEPHIR_INIT_VAR(&strParams);
				zephir_fast_trim(&strParams, &paramsStr, &_125$$83, ZEPHIR_TRIM_BOTH);
				if (!ZEPHIR_IS_STRING_IDENTICAL(&strParams, "")) {
					ZEPHIR_INIT_NVAR(&params);
					zephir_fast_explode_str(&params, SL("/"), &strParams, NULL);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			zephir_array_unset_key(&parts, ZEPHIR_INTERNED(_zephir_interned[32], "params"), PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		if (!(ZEPHIR_IS_EMPTY(&params))) {
			ZEPHIR_INIT_VAR(&_126$$85);
			zephir_fast_array_merge(&_126$$85, &params, &parts);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[32], "params"), 324, &_126$$85);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[32], "params"), 324, &parts);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	if (Z_TYPE_P(&eventsManager) == IS_OBJECT) {
		ZEPHIR_INIT_VAR(&_127$$87);
		ZVAL_STRING(&_127$$87, "router:afterCheckRoutes");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &eventsManager, "fire", &_zephir_call_cache[32], &_127$$87, this_ptr);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_128, this_ptr, ZEPHIR_INTERNED(_zephir_interned[34], "pendingCache"), 325, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_128) != IS_NULL) {
		zephir_memory_observe(&_129$$88);
		zephir_read_property_cached(&_129$$88, this_ptr, ZEPHIR_INTERNED(_zephir_interned[34], "pendingCache"), 325, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(&_129$$88, "set", &_zephir_call_cache[33]);
		zephir_check_call_status();
		zephir_memory_observe(&_130$$88);
		zephir_read_property_cached(&_130$$88, this_ptr, ZEPHIR_INTERNED(_zephir_interned[35], "pendingCacheKey"), 326, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_131$$88, this_ptr, "buildDispatcherDump", &_zephir_call_cache[34]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_129$$88, "set", &_zephir_call_cache[33], &_130$$88, &_131$$88);
		ZEPHIR_INIT_NVAR(&_129$$88);
		zephir_check_call_status();
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[34], "pendingCache"), 325, &__$null);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_132$$88);
		ZEPHIR_INIT_NVAR(&_132$$88);
		ZVAL_STRING(&_132$$88, "");
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[35], "pendingCacheKey"), 326, &_132$$88);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns whether controller name should not be mangled
 */
PHP_METHOD(Phalcon_Mvc_Router, isExactControllerName)
{

	RETURN_BOOL(1);
}

/**
 * File-shaped helper around loadDispatcherFromArray(). Includes the
 * file (opcache-friendly) and forwards the return value.
 *
 * @throws \Phalcon\Mvc\Router\Exception
 */
PHP_METHOD(Phalcon_Mvc_Router, loadDispatcher)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _2$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval path_zv, dump, _0, _3, _1$$3, _4$$4, _5$$4, _6$$4;
	zend_string *path = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&dump);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "phpFileExists", &_zephir_call_cache[0], &path_zv);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_router_exception_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZEPHIR_CONCAT_SV(&_2$$3, "Router cache not found: ", &path_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[1], &_2$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Router.zep", 1630);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBSERVE_OR_NULLIFY_PPZV(&_3);
	if (zephir_require_zval_ret(&_3, &path_zv) == FAILURE) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CPY_WRT(&dump, &_3);
	if (Z_TYPE_P(&dump) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_4$$4);
		object_init_ex(&_4$$4, phalcon_mvc_router_exception_ce);
		zephir_constructor_start(&_4$$4);
		ZEPHIR_INIT_VAR(&_5$$4);
		zephir_gettype(&_5$$4, &dump);
		ZEPHIR_INIT_VAR(&_6$$4);
		ZEPHIR_CONCAT_SVSV(&_6$$4, "Router cache is corrupt or invalid (expected array, got ", &_5$$4, "): ", &path_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[2], &_6$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$4);
		zephir_throw_exception_debug(&_4$$4, "phalcon/Mvc/Router.zep", 1638);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "loadDispatcherFromArray", &_zephir_call_cache[3], &dump);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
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
PHP_METHOD(Phalcon_Mvc_Router, loadDispatcherFromArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[79];
	zend_class_entry *_12$$6;
	zval _4$$4;
	zephir_foreach_cursor _10, _39, _51, _63, _81, _33$$11, _43$$13, _55$$15, _69$$17, _73$$18;
	HashPosition _8, _36, _48, _60, _78, _30$$11, _41$$13, _53$$15, _66$$17, _71$$18;
	zend_bool _0, _5, _24$$6, _25$$6, _82$$20;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, dumpVersion = 0;
	zval *dump_param = NULL, __$true, __$false, routeData, route, routeClass, beforeMatch, converters, convName, converter, rebuiltRoutes, methodRoutesRehydrated, candidatesRehydrated, staticRehydrated, innerKey, innerVal, scalarIdx, scalarSubKey, mostInnerVal, mostInnerArr, beforeMatches, meta, routeId, routeMeta, _1, _6, _7, *_9, _34, _35, *_37, _38, _46, _47, *_49, _50, _58, _59, *_61, _62, _76, _77, *_79, _80, _85, _86, _87, _88, _89, _90, _91, _92, _2$$4, _3$$4, _11$$6, _13$$6, _14$$6, _15$$6, _16$$6, _17$$6, _18$$6, _19$$6, _21$$6, _23$$6, _20$$7, _22$$8, _26$$9, _27$$9, _28$$9, _29$$11, *_31$$11, _32$$11, _40$$13, *_42$$13, _44$$14, _45$$14, _52$$15, *_54$$15, _56$$16, _57$$16, _64$$17, _65$$17, *_67$$17, _68$$17, _70$$18, *_72$$18, _74$$19, _75$$19, _83$$20;
	zval dump, _84$$20;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&dump);
	ZVAL_UNDEF(&_84$$20);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&routeData);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&routeClass);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&converters);
	ZVAL_UNDEF(&convName);
	ZVAL_UNDEF(&converter);
	ZVAL_UNDEF(&rebuiltRoutes);
	ZVAL_UNDEF(&methodRoutesRehydrated);
	ZVAL_UNDEF(&candidatesRehydrated);
	ZVAL_UNDEF(&staticRehydrated);
	ZVAL_UNDEF(&innerKey);
	ZVAL_UNDEF(&innerVal);
	ZVAL_UNDEF(&scalarIdx);
	ZVAL_UNDEF(&scalarSubKey);
	ZVAL_UNDEF(&mostInnerVal);
	ZVAL_UNDEF(&mostInnerArr);
	ZVAL_UNDEF(&beforeMatches);
	ZVAL_UNDEF(&meta);
	ZVAL_UNDEF(&routeId);
	ZVAL_UNDEF(&routeMeta);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_34);
	ZVAL_UNDEF(&_35);
	ZVAL_UNDEF(&_38);
	ZVAL_UNDEF(&_46);
	ZVAL_UNDEF(&_47);
	ZVAL_UNDEF(&_50);
	ZVAL_UNDEF(&_58);
	ZVAL_UNDEF(&_59);
	ZVAL_UNDEF(&_62);
	ZVAL_UNDEF(&_76);
	ZVAL_UNDEF(&_77);
	ZVAL_UNDEF(&_80);
	ZVAL_UNDEF(&_85);
	ZVAL_UNDEF(&_86);
	ZVAL_UNDEF(&_87);
	ZVAL_UNDEF(&_88);
	ZVAL_UNDEF(&_89);
	ZVAL_UNDEF(&_90);
	ZVAL_UNDEF(&_91);
	ZVAL_UNDEF(&_92);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$6);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_17$$6);
	ZVAL_UNDEF(&_18$$6);
	ZVAL_UNDEF(&_19$$6);
	ZVAL_UNDEF(&_21$$6);
	ZVAL_UNDEF(&_23$$6);
	ZVAL_UNDEF(&_20$$7);
	ZVAL_UNDEF(&_22$$8);
	ZVAL_UNDEF(&_26$$9);
	ZVAL_UNDEF(&_27$$9);
	ZVAL_UNDEF(&_28$$9);
	ZVAL_UNDEF(&_29$$11);
	ZVAL_UNDEF(&_32$$11);
	ZVAL_UNDEF(&_40$$13);
	ZVAL_UNDEF(&_44$$14);
	ZVAL_UNDEF(&_45$$14);
	ZVAL_UNDEF(&_52$$15);
	ZVAL_UNDEF(&_56$$16);
	ZVAL_UNDEF(&_57$$16);
	ZVAL_UNDEF(&_64$$17);
	ZVAL_UNDEF(&_65$$17);
	ZVAL_UNDEF(&_68$$17);
	ZVAL_UNDEF(&_70$$18);
	ZVAL_UNDEF(&_74$$19);
	ZVAL_UNDEF(&_75$$19);
	ZVAL_UNDEF(&_83$$20);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zend_string *_zephir_interned[26];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(dump, dump_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 79, __func__);
	zephir_fetch_params(1, 1, 0, &dump_param);
	zephir_get_arrval(&dump, dump_param);
	_0 = zephir_array_isset_value_key(&dump, ZEPHIR_INTERNED(_zephir_interned[0], "version"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exception_ce, "Router cache is missing 'version' field", "phalcon/Mvc/Router.zep", 1663);
		return;
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &dump, ZEPHIR_INTERNED(_zephir_interned[0], "version"), PH_NOISY, "phalcon/Mvc/Router.zep", 1666);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	dumpVersion = zephir_get_intval(&_1);
	if (dumpVersion != 1) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_router_exception_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_INIT_VAR(&_3$$4);
		ZVAL_LONG(&_3$$4, dumpVersion);
		ZEPHIR_INIT_VAR(&_4$$4);
		ZEPHIR_CONCAT_SVS(&_4$$4, "Router cache version ", &_3$$4, " is not supported (this build supports version 1)");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[0], &_4$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Router.zep", 1671);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_array_isset_value_key(&dump, ZEPHIR_INTERNED(_zephir_interned[1], "routes"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_5)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exception_ce, "Router cache is missing 'routes' field", "phalcon/Mvc/Router.zep", 1675);
		return;
	}
	ZEPHIR_INIT_VAR(&beforeMatches);
	array_init(&beforeMatches);
	ZEPHIR_INIT_VAR(&rebuiltRoutes);
	array_init(&rebuiltRoutes);
	zephir_memory_observe(&_6);
	zephir_array_fetch_key(&_6, &dump, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), PH_NOISY, "phalcon/Mvc/Router.zep", 1681);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_7);
	_8 = zephir_foreach_init(&_7, &_6, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_7, _8, 0);
	while (1) {
		_9 = zephir_foreach_next(&_7, &_10, 0, NULL);
		if (!_9) {
			break;
		}
		ZEPHIR_INIT_NVAR(&routeData);
		ZVAL_COPY_DEREF(&routeData, _9);
			ZEPHIR_OBS_NVAR(&routeClass);
			zephir_array_fetch_key(&routeClass, &routeData, ZEPHIR_INTERNED(_zephir_interned[2], "class"), PH_NOISY, "phalcon/Mvc/Router.zep", 1682);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_11$$6);
			_12$$6 = zephir_fetch_class(&routeClass);
			if (!_12$$6) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			object_init_ex(&_11$$6, _12$$6);
			ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(&_11$$6);
			zephir_check_call_status();
			if (zephir_has_constructor(&_11$$6)) {
				zephir_constructor_start(&_11$$6);
				ZEPHIR_OBS_NVAR(&_13$$6);
				zephir_array_fetch_key(&_13$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[3], "pattern"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_14$$6);
				zephir_array_fetch_key(&_14$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[4], "paths"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_15$$6);
				zephir_array_fetch_key(&_15$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[5], "methods"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$6, "__construct", &_zephir_call_cache[1], &_13$$6, &_14$$6, &_15$$6);
				zephir_check_call_status();
				zephir_constructor_finish(&_11$$6);
			} else {
				zephir_constructor_start(&_11$$6);
				ZEPHIR_OBS_NVAR(&_16$$6);
				zephir_array_fetch_key(&_16$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[3], "pattern"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_17$$6);
				zephir_array_fetch_key(&_17$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[4], "paths"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_18$$6);
				zephir_array_fetch_key(&_18$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[5], "methods"), PH_NOISY, "phalcon/Mvc/Router.zep", 1683);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_constructor_finish(&_11$$6);
			}

			ZEPHIR_CPY_WRT(&route, &_11$$6);
			ZEPHIR_INIT_NVAR(&_11$$6);
			ZEPHIR_OBS_NVAR(&_19$$6);
			zephir_array_fetch_key(&_19$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[6], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 1685);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_19$$6) != IS_NULL) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setHostname", &_zephir_call_cache[2]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_20$$7);
				zephir_array_fetch_key(&_20$$7, &routeData, ZEPHIR_INTERNED(_zephir_interned[6], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 1686);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setHostname", &_zephir_call_cache[2], &_20$$7);
				zephir_check_call_status();
			}
			ZEPHIR_OBS_NVAR(&_21$$6);
			zephir_array_fetch_key(&_21$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[7], "name"), PH_NOISY, "phalcon/Mvc/Router.zep", 1689);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_21$$6) != IS_NULL) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setName", &_zephir_call_cache[3]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_22$$8);
				zephir_array_fetch_key(&_22$$8, &routeData, ZEPHIR_INTERNED(_zephir_interned[7], "name"), PH_NOISY, "phalcon/Mvc/Router.zep", 1690);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setName", &_zephir_call_cache[3], &_22$$8);
				zephir_check_call_status();
			}
			ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setRouteId", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_23$$6);
			zephir_array_fetch_key(&_23$$6, &routeData, ZEPHIR_INTERNED(_zephir_interned[8], "id"), PH_NOISY, "phalcon/Mvc/Router.zep", 1693);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setRouteId", &_zephir_call_cache[4], &_23$$6);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&beforeMatch);
			zephir_array_fetch_key(&beforeMatch, &routeData, ZEPHIR_INTERNED(_zephir_interned[9], "beforeMatch"), PH_NOISY, "phalcon/Mvc/Router.zep", 1695);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_24$$6 = Z_TYPE_P(&beforeMatch) == IS_ARRAY;
			if (_24$$6) {
				_25$$6 = zephir_array_isset_value_key(&beforeMatch, ZEPHIR_INTERNED(_zephir_interned[10], "group"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_24$$6 = _25$$6;
			}
			if (_24$$6) {
				ZEPHIR_INIT_NVAR(&_26$$9);
				object_init_ex(&_26$$9, phalcon_mvc_router_groupbeforematch_ce);
				zephir_constructor_start(&_26$$9);
				ZEPHIR_OBS_NVAR(&_27$$9);
				zephir_array_fetch_key(&_27$$9, &beforeMatch, ZEPHIR_INTERNED(_zephir_interned[10], "group"), PH_NOISY, "phalcon/Mvc/Router.zep", 1697);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_28$$9);
				zephir_array_fetch_key(&_28$$9, &beforeMatch, ZEPHIR_INTERNED(_zephir_interned[11], "route"), PH_NOISY, "phalcon/Mvc/Router.zep", 1697);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_26$$9, "__construct", &_zephir_call_cache[5], &_27$$9, &_28$$9);
				zephir_check_call_status();
				zephir_constructor_finish(&_26$$9);
				ZEPHIR_CPY_WRT(&beforeMatch, &_26$$9);
				ZEPHIR_INIT_NVAR(&_26$$9);
			}
			if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "beforeMatch", &_zephir_call_cache[6], &beforeMatch);
				zephir_check_call_status();
			}
			ZEPHIR_OBS_NVAR(&routeId);
			zephir_array_fetch_key(&routeId, &routeData, ZEPHIR_INTERNED(_zephir_interned[8], "id"), PH_NOISY, "phalcon/Mvc/Router.zep", 1704);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&beforeMatches, &routeId, &beforeMatch, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&converters);
			zephir_array_fetch_key(&converters, &routeData, ZEPHIR_INTERNED(_zephir_interned[12], "converters"), PH_NOISY, "phalcon/Mvc/Router.zep", 1707);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&converters) == IS_ARRAY) {
				ZEPHIR_INIT_NVAR(&_29$$11);
				_30$$11 = zephir_foreach_init(&_29$$11, &converters, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_33$$11 = zephir_foreach_cursor_at(&_29$$11, _30$$11, 0);
				while (1) {
					_31$$11 = zephir_foreach_next(&_29$$11, &_33$$11, 0, &_32$$11);
					if (!_31$$11) {
						break;
					}
					ZEPHIR_INIT_NVAR(&converter);
					ZVAL_COPY_DEREF(&converter, _31$$11);
					ZEPHIR_INIT_NVAR(&convName);
					ZVAL_COPY_VALUE(&convName, &_32$$11);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "convert", &_zephir_call_cache[7], &convName, &converter);
						zephir_check_call_status();
				}
				ZEPHIR_INIT_NVAR(&_29$$11);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&rebuiltRoutes, &route, PH_SEPARATE, "phalcon/Mvc/Router.zep", 1714);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, &rebuiltRoutes);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&methodRoutesRehydrated);
	array_init(&methodRoutesRehydrated);
	zephir_memory_observe(&_34);
	zephir_array_fetch_key(&_34, &dump, ZEPHIR_INTERNED(_zephir_interned[13], "methodRoutes"), PH_NOISY, "phalcon/Mvc/Router.zep", 1720);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_35);
	_36 = zephir_foreach_init(&_35, &_34, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_39 = zephir_foreach_cursor_at(&_35, _36, 0);
	while (1) {
		_37 = zephir_foreach_next(&_35, &_39, 0, &_38);
		if (!_37) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _37);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_38);
			ZEPHIR_INIT_NVAR(&mostInnerArr);
			array_init(&mostInnerArr);
			ZEPHIR_INIT_NVAR(&_40$$13);
			_41$$13 = zephir_foreach_init(&_40$$13, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_43$$13 = zephir_foreach_cursor_at(&_40$$13, _41$$13, 0);
			while (1) {
				_42$$13 = zephir_foreach_next(&_40$$13, &_43$$13, 0, NULL);
				if (!_42$$13) {
					break;
				}
				ZEPHIR_INIT_NVAR(&scalarIdx);
				ZVAL_COPY_DEREF(&scalarIdx, _42$$13);
					zephir_read_property_cached(&_44$$14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&_45$$14);
					zephir_array_fetch(&_45$$14, &_44$$14, &scalarIdx, PH_NOISY, "phalcon/Mvc/Router.zep", 1723);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&mostInnerArr, &_45$$14, PH_SEPARATE, "phalcon/Mvc/Router.zep", 1723);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_40$$13);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&methodRoutesRehydrated, &innerKey, &mostInnerArr, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_35);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&candidatesRehydrated);
	array_init(&candidatesRehydrated);
	zephir_memory_observe(&_46);
	zephir_array_fetch_key(&_46, &dump, ZEPHIR_INTERNED(_zephir_interned[14], "candidatesByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1729);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_47);
	_48 = zephir_foreach_init(&_47, &_46, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_51 = zephir_foreach_cursor_at(&_47, _48, 0);
	while (1) {
		_49 = zephir_foreach_next(&_47, &_51, 0, &_50);
		if (!_49) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _49);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_50);
			ZEPHIR_INIT_NVAR(&mostInnerArr);
			array_init(&mostInnerArr);
			ZEPHIR_INIT_NVAR(&_52$$15);
			_53$$15 = zephir_foreach_init(&_52$$15, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_55$$15 = zephir_foreach_cursor_at(&_52$$15, _53$$15, 0);
			while (1) {
				_54$$15 = zephir_foreach_next(&_52$$15, &_55$$15, 0, NULL);
				if (!_54$$15) {
					break;
				}
				ZEPHIR_INIT_NVAR(&scalarIdx);
				ZVAL_COPY_DEREF(&scalarIdx, _54$$15);
					zephir_read_property_cached(&_56$$16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&_57$$16);
					zephir_array_fetch(&_57$$16, &_56$$16, &scalarIdx, PH_NOISY, "phalcon/Mvc/Router.zep", 1732);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&mostInnerArr, &_57$$16, PH_SEPARATE, "phalcon/Mvc/Router.zep", 1732);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_52$$15);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&candidatesRehydrated, &innerKey, &mostInnerArr, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_47);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&staticRehydrated);
	array_init(&staticRehydrated);
	zephir_memory_observe(&_58);
	zephir_array_fetch_key(&_58, &dump, ZEPHIR_INTERNED(_zephir_interned[15], "staticByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1738);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_59);
	_60 = zephir_foreach_init(&_59, &_58, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_63 = zephir_foreach_cursor_at(&_59, _60, 0);
	while (1) {
		_61 = zephir_foreach_next(&_59, &_63, 0, &_62);
		if (!_61) {
			break;
		}
		ZEPHIR_INIT_NVAR(&innerVal);
		ZVAL_COPY_DEREF(&innerVal, _61);
		ZEPHIR_INIT_NVAR(&innerKey);
		ZVAL_COPY_VALUE(&innerKey, &_62);
			ZEPHIR_INIT_NVAR(&_64$$17);
			array_init(&_64$$17);
			zephir_array_update_zval(&staticRehydrated, &innerKey, &_64$$17, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_65$$17);
			_66$$17 = zephir_foreach_init(&_65$$17, &innerVal, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_69$$17 = zephir_foreach_cursor_at(&_65$$17, _66$$17, 0);
			while (1) {
				_67$$17 = zephir_foreach_next(&_65$$17, &_69$$17, 0, &_68$$17);
				if (!_67$$17) {
					break;
				}
				ZEPHIR_INIT_NVAR(&mostInnerVal);
				ZVAL_COPY_DEREF(&mostInnerVal, _67$$17);
				ZEPHIR_INIT_NVAR(&scalarSubKey);
				ZVAL_COPY_VALUE(&scalarSubKey, &_68$$17);
					ZEPHIR_INIT_NVAR(&mostInnerArr);
					array_init(&mostInnerArr);
					ZEPHIR_INIT_NVAR(&_70$$18);
					_71$$18 = zephir_foreach_init(&_70$$18, &mostInnerVal, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_73$$18 = zephir_foreach_cursor_at(&_70$$18, _71$$18, 0);
					while (1) {
						_72$$18 = zephir_foreach_next(&_70$$18, &_73$$18, 0, NULL);
						if (!_72$$18) {
							break;
						}
						ZEPHIR_INIT_NVAR(&scalarIdx);
						ZVAL_COPY_DEREF(&scalarIdx, _72$$18);
							zephir_read_property_cached(&_74$$19, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "routes"), 293, PH_NOISY_CC | PH_READONLY);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_OBS_NVAR(&_75$$19);
							zephir_array_fetch(&_75$$19, &_74$$19, &scalarIdx, PH_NOISY, "phalcon/Mvc/Router.zep", 1743);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&mostInnerArr, &_75$$19, PH_SEPARATE, "phalcon/Mvc/Router.zep", 1743);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_70$$18);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_multi(&staticRehydrated, &mostInnerArr, SL("zz"), 2, &innerKey, &scalarSubKey);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_65$$17);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_59);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&routeMeta);
	array_init(&routeMeta);
	zephir_memory_observe(&_76);
	zephir_array_fetch_key(&_76, &dump, ZEPHIR_INTERNED(_zephir_interned[16], "routeMeta"), PH_NOISY, "phalcon/Mvc/Router.zep", 1750);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_77);
	_78 = zephir_foreach_init(&_77, &_76, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_81 = zephir_foreach_cursor_at(&_77, _78, 0);
	while (1) {
		_79 = zephir_foreach_next(&_77, &_81, 0, &_80);
		if (!_79) {
			break;
		}
		ZEPHIR_INIT_NVAR(&meta);
		ZVAL_COPY_DEREF(&meta, _79);
		ZEPHIR_INIT_NVAR(&routeId);
		ZVAL_COPY_VALUE(&routeId, &_80);
			ZEPHIR_INIT_NVAR(&beforeMatch);
			ZVAL_NULL(&beforeMatch);
			_82$$20 = zephir_array_isset_value(&beforeMatches, &routeId);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_82$$20) {
				ZEPHIR_OBS_NVAR(&beforeMatch);
				zephir_array_fetch(&beforeMatch, &beforeMatches, &routeId, PH_NOISY, "phalcon/Mvc/Router.zep", 1753);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_83$$20);
			ZEPHIR_INIT_NVAR(&_84$$20);
			zephir_create_array(&_84$$20, 1, 0);
			zephir_array_update_key(&_84$$20, ZEPHIR_INTERNED(_zephir_interned[9], "beforeMatch"), &beforeMatch, PH_COPY | PH_SEPARATE);
			zephir_fast_array_merge(&_83$$20, &meta, &_84$$20);
			zephir_array_update_zval(&routeMeta, &routeId, &_83$$20, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_77);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "methodRoutes"), 295, &methodRoutesRehydrated);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "candidatesByMethod"), 296, &candidatesRehydrated);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "staticByMethod"), 297, &staticRehydrated);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_85);
	zephir_array_fetch_key(&_85, &dump, ZEPHIR_INTERNED(_zephir_interned[17], "staticShadowedByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1762);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "staticShadowedByMethod"), 299, &_85);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_86);
	zephir_array_fetch_key(&_86, &dump, ZEPHIR_INTERNED(_zephir_interned[18], "hostnameByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1763);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "hostnameByMethod"), 300, &_86);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_87);
	zephir_array_fetch_key(&_87, &dump, ZEPHIR_INTERNED(_zephir_interned[19], "hostnameLessByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1764);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "hostnameLessByMethod"), 301, &_87);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_88);
	zephir_array_fetch_key(&_88, &dump, ZEPHIR_INTERNED(_zephir_interned[20], "combinedRegexByMethod"), PH_NOISY, "phalcon/Mvc/Router.zep", 1765);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "combinedRegexByMethod"), 302, &_88);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_89);
	zephir_array_fetch_key(&_89, &dump, ZEPHIR_INTERNED(_zephir_interned[21], "combinedRegexDisabled"), PH_NOISY, "phalcon/Mvc/Router.zep", 1766);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "combinedRegexDisabled"), 303, &_89);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_90);
	zephir_array_fetch_key(&_90, &dump, ZEPHIR_INTERNED(_zephir_interned[22], "combinedRegexMarkMap"), PH_NOISY, "phalcon/Mvc/Router.zep", 1767);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "combinedRegexMarkMap"), 304, &_90);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "routeMeta"), 298, &routeMeta);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_91);
	array_init(&_91);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "keyRouteIds"), 311, &_91);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_92);
	array_init(&_92);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[24], "keyRouteNames"), 312, &_92);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[25], "methodRoutesDirty"), 294, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[25], "methodRoutesDirty"), 294, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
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
PHP_METHOD(Phalcon_Mvc_Router, loadFromConfig)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zephir_foreach_cursor _10$$9, _15$$12;
	HashPosition _8$$9, _13$$12;
	zend_bool _3, _5, _6, _11, _16;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *config = NULL, config_sub, routes, routeData, defaults, notFoundPaths, removeExtra, groups, groupData, _0$$4, _1$$3, _2$$5, _4$$6, _7$$9, *_9$$9, _12$$12, *_14$$12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&config_sub);
	ZVAL_UNDEF(&routes);
	ZVAL_UNDEF(&routeData);
	ZVAL_UNDEF(&defaults);
	ZVAL_UNDEF(&notFoundPaths);
	ZVAL_UNDEF(&removeExtra);
	ZVAL_UNDEF(&groups);
	ZVAL_UNDEF(&groupData);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_12$$12);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(config)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 0, &config);
	ZEPHIR_SEPARATE_PARAM(config);
	if (Z_TYPE_P(config) == IS_OBJECT) {
		if (!(zephir_instance_of_ev(config, phalcon_config_configinterface_ce))) {
			ZEPHIR_INIT_VAR(&_0$$4);
			object_init_ex(&_0$$4, phalcon_mvc_router_exceptions_invalidconfigsource_ce);
			zephir_constructor_start(&_0$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$4, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_0$$4);
			zephir_throw_exception_debug(&_0$$4, "phalcon/Mvc/Router.zep", 1803);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, config, "toArray", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(config, &_1$$3);
	}
	if (Z_TYPE_P(config) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_2$$5);
		object_init_ex(&_2$$5, phalcon_mvc_router_exceptions_invalidconfigsource_ce);
		zephir_constructor_start(&_2$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$5);
		zephir_throw_exception_debug(&_2$$5, "phalcon/Mvc/Router.zep", 1809);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value_key(config, ZEPHIR_INTERNED(_zephir_interned[0], "removeExtraSlashes"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		zephir_memory_observe(&removeExtra);
		zephir_array_fetch_key(&removeExtra, config, ZEPHIR_INTERNED(_zephir_interned[0], "removeExtraSlashes"), PH_NOISY, "phalcon/Mvc/Router.zep", 1813);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "removeExtraSlashes", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZVAL_BOOL(&_4$$6, zephir_get_boolval(&removeExtra));
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "removeExtraSlashes", &_zephir_call_cache[3], &_4$$6);
		zephir_check_call_status();
	}
	_5 = zephir_array_isset_value_key(config, ZEPHIR_INTERNED(_zephir_interned[1], "defaults"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		zephir_memory_observe(&defaults);
		zephir_array_fetch_key(&defaults, config, ZEPHIR_INTERNED(_zephir_interned[1], "defaults"), PH_NOISY, "phalcon/Mvc/Router.zep", 1818);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&defaults) != IS_ARRAY) {
			ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_configkeymustbearray_ce, "defaults", "phalcon/Mvc/Router.zep", 1820);
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDefaults", &_zephir_call_cache[4], &defaults);
		zephir_check_call_status();
	}
	zephir_memory_observe(&routes);
	_6 = zephir_array_isset_key_fetch(&routes, config, ZEPHIR_INTERNED(_zephir_interned[2], "routes"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		if (Z_TYPE_P(&routes) != IS_ARRAY) {
			ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_configkeymustbearray_ce, "routes", "phalcon/Mvc/Router.zep", 1827);
			return;
		}
		ZEPHIR_INIT_NVAR(&_7$$9);
		_8$$9 = zephir_foreach_init(&_7$$9, &routes, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_10$$9 = zephir_foreach_cursor_at(&_7$$9, _8$$9, 0);
		while (1) {
			_9$$9 = zephir_foreach_next(&_7$$9, &_10$$9, 0, NULL);
			if (!_9$$9) {
				break;
			}
			ZEPHIR_INIT_NVAR(&routeData);
			ZVAL_COPY_DEREF(&routeData, _9$$9);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "addRouteFromConfig", &_zephir_call_cache[5], &routeData);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_7$$9);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&groups);
	_11 = zephir_array_isset_key_fetch(&groups, config, ZEPHIR_INTERNED(_zephir_interned[3], "groups"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_11) {
		if (Z_TYPE_P(&groups) != IS_ARRAY) {
			ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_configkeymustbearray_ce, "groups", "phalcon/Mvc/Router.zep", 1836);
			return;
		}
		ZEPHIR_INIT_NVAR(&_12$$12);
		_13$$12 = zephir_foreach_init(&_12$$12, &groups, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_15$$12 = zephir_foreach_cursor_at(&_12$$12, _13$$12, 0);
		while (1) {
			_14$$12 = zephir_foreach_next(&_12$$12, &_15$$12, 0, NULL);
			if (!_14$$12) {
				break;
			}
			ZEPHIR_INIT_NVAR(&groupData);
			ZVAL_COPY_DEREF(&groupData, _14$$12);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "mountGroupFromConfig", &_zephir_call_cache[6], &groupData);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_12$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&notFoundPaths);
	_16 = zephir_array_isset_key_fetch(&notFoundPaths, config, ZEPHIR_INTERNED(_zephir_interned[4], "notFound"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_16) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "notFound", &_zephir_call_cache[7], &notFoundPaths);
		zephir_check_call_status();
	}
	RETURN_THIS();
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
PHP_METHOD(Phalcon_Mvc_Router, mount)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[22];
	zval _15$$6;
	zend_bool _14$$6, _12$$10;
	zephir_foreach_cursor _8;
	HashPosition _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *group, group_sub, groupRoutes, beforeMatch, hostname, mounted, mountedRoutes, route, routeCondition, routeHostname, eventsManager, _0, _4, _5, *_7, _1$$3, _2$$4, _3$$5, _9$$6, _16$$6, _10$$7, _11$$7, _13$$12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&group_sub);
	ZVAL_UNDEF(&groupRoutes);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&hostname);
	ZVAL_UNDEF(&mounted);
	ZVAL_UNDEF(&mountedRoutes);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&routeCondition);
	ZVAL_UNDEF(&routeHostname);
	ZVAL_UNDEF(&eventsManager);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_10$$7);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_13$$12);
	ZVAL_UNDEF(&_15$$6);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[18];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(group, phalcon_mvc_router_groupinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 22, __func__);
	zephir_fetch_params(1, 1, 0, &group);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "eventsManager"), 317, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&eventsManager, &_0);
	if (Z_TYPE_P(&eventsManager) == IS_OBJECT) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "router:beforeMount");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &eventsManager, "fire", &_zephir_call_cache[0], &_1$$3, this_ptr, group);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&groupRoutes, group, "getRoutes", &_zephir_call_cache[1]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&groupRoutes))) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_router_exceptions_emptygroupofroutes_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Router.zep", 1873);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&beforeMatch, group, "getBeforeMatch", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&hostname, group, "getHostName", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_read_static_property_cached(&_0, phalcon_mvc_router_ce, phalcon_mvc_router_ce, SL("mountedRoutes"), &_zephir_sprop_cache[0], PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, zephir_get_internal_ce(SL("weakmap")));
		if (zephir_has_constructor(&_3$$5)) {
			zephir_constructor_start(&_3$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_constructor_finish(&_3$$5);
		}

		zephir_update_static_property_cached(phalcon_mvc_router_ce, phalcon_mvc_router_ce, SL("mountedRoutes"), &_zephir_sprop_cache[1], &_3$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_4);
	zephir_read_static_property_cached(&_4, phalcon_mvc_router_ce, phalcon_mvc_router_ce, SL("mountedRoutes"), &_zephir_sprop_cache[2], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&mountedRoutes, &_4);
	ZEPHIR_INIT_NVAR(&_5);
	_6 = zephir_foreach_init(&_5, &groupRoutes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_8 = zephir_foreach_cursor_at(&_5, _6, 0);
	while (1) {
		_7 = zephir_foreach_next(&_5, &_8, 0, NULL);
		if (!_7) {
			break;
		}
		ZEPHIR_INIT_NVAR(&route);
		ZVAL_COPY_DEREF(&route, _7);
			ZEPHIR_CALL_METHOD_CACHED(&routeCondition, &route, "getBeforeMatch", &_zephir_call_cache[6]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&routeHostname, &route, "getHostName", &_zephir_call_cache[7]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_9$$6, &mountedRoutes, "offsetExists", &_zephir_call_cache[8], &route);
			zephir_check_call_status();
			if (zephir_is_true(&_9$$6)) {
				ZEPHIR_CALL_METHOD_CACHED(&mounted, &mountedRoutes, "offsetGet", &_zephir_call_cache[9], &route);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_10$$7);
				zephir_array_fetch_key(&_10$$7, &mounted, ZEPHIR_INTERNED(_zephir_interned[1], "condition"), PH_NOISY, "phalcon/Mvc/Router.zep", 1896);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_IDENTICAL(&routeCondition, &_10$$7)) {
					ZEPHIR_OBS_NVAR(&routeCondition);
					zephir_array_fetch_key(&routeCondition, &mounted, ZEPHIR_INTERNED(_zephir_interned[2], "routeCondition"), PH_NOISY, "phalcon/Mvc/Router.zep", 1897);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_11$$7);
				zephir_array_fetch_key(&_11$$7, &mounted, ZEPHIR_INTERNED(_zephir_interned[3], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 1900);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_IDENTICAL(&routeHostname, &_11$$7)) {
					ZEPHIR_OBS_NVAR(&routeHostname);
					zephir_array_fetch_key(&routeHostname, &mounted, ZEPHIR_INTERNED(_zephir_interned[4], "routeHostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 1901);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			if (Z_TYPE_P(&beforeMatch) != IS_NULL) {
				_12$$10 = Z_TYPE_P(&routeCondition) == IS_NULL;
				if (!(_12$$10)) {
					_12$$10 = ZEPHIR_IS_IDENTICAL(&beforeMatch, &routeCondition);
				}
				if (_12$$10) {
					ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "beforeMatch", &_zephir_call_cache[10], &beforeMatch);
					zephir_check_call_status();
				} else {
					ZEPHIR_RESOLVE_METHOD_CACHED(&route, "beforeMatch", &_zephir_call_cache[11]);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_13$$12);
					object_init_ex(&_13$$12, phalcon_mvc_router_groupbeforematch_ce);
					zephir_constructor_start(&_13$$12);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$12, "__construct", &_zephir_call_cache[12], &beforeMatch, &routeCondition);
					zephir_check_call_status();
					zephir_constructor_finish(&_13$$12);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "beforeMatch", &_zephir_call_cache[11], &_13$$12);
					zephir_check_call_status();
				}
			}
			_14$$6 = Z_TYPE_P(&hostname) != IS_NULL;
			if (_14$$6) {
				_14$$6 = Z_TYPE_P(&routeHostname) == IS_NULL;
			}
			if (_14$$6) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setHostName", &_zephir_call_cache[13], &hostname);
				zephir_check_call_status();
			}
			ZEPHIR_RESOLVE_METHOD_CACHED(&mountedRoutes, "offsetSet", &_zephir_call_cache[14]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_15$$6);
			zephir_create_array(&_15$$6, 4, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_16$$6, &route, "getBeforeMatch", &_zephir_call_cache[15]);
			zephir_check_call_status();
			zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[1], "condition"), &_16$$6, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_16$$6, &route, "getHostName", &_zephir_call_cache[16]);
			zephir_check_call_status();
			zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[3], "hostname"), &_16$$6, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[2], "routeCondition"), &routeCondition, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[4], "routeHostname"), &routeHostname, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &mountedRoutes, "offsetSet", &_zephir_call_cache[14], &route, &_15$$6);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "attach", &_zephir_call_cache[17], &route);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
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
PHP_METHOD(Phalcon_Mvc_Router, notFound)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *paths, paths_sub, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&paths_sub);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(paths)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &paths);
	_0 = Z_TYPE_P(paths) != IS_ARRAY;
	if (_0) {
		_0 = Z_TYPE_P(paths) != IS_STRING;
	}
	if (UNEXPECTED(_0)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_router_exceptions_invalidnotfoundpaths_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Router.zep", 1951);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "notFoundPaths"), 319, paths);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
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
PHP_METHOD(Phalcon_Mvc_Router, removeExtraSlashes)
{
	zval *remove_param = NULL, __$true, __$false;
	zend_bool remove;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(remove)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &remove_param);
	if (remove) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "removeExtraSlashes"), 313, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "removeExtraSlashes"), 313, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	RETURN_THISW();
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
PHP_METHOD(Phalcon_Mvc_Router, setDefaultAction)
{
	zval actionName_zv;
	zend_string *actionName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&actionName_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(actionName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&actionName_zv, actionName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultAction"), 308, &actionName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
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
PHP_METHOD(Phalcon_Mvc_Router, setDefaultController)
{
	zval controllerName_zv;
	zend_string *controllerName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&controllerName_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(controllerName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&controllerName_zv, controllerName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultController"), 307, &controllerName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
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
PHP_METHOD(Phalcon_Mvc_Router, setDefaultModule)
{
	zval moduleName_zv;
	zend_string *moduleName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&moduleName_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(moduleName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&moduleName_zv, moduleName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultModule"), 306, &moduleName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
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
PHP_METHOD(Phalcon_Mvc_Router, setDefaultNamespace)
{
	zval namespaceName_zv;
	zend_string *namespaceName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&namespaceName_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(namespaceName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&namespaceName_zv, namespaceName);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultNamespace"), 305, &namespaceName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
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
PHP_METHOD(Phalcon_Mvc_Router, setDefaults)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _1$$3, _3$$4, _5$$5, _7$$6;
	zend_bool _0, _2, _4, _6, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *defaults_param = NULL, namespaceName, module, controller, action, params;
	zval defaults;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&defaults);
	ZVAL_UNDEF(&namespaceName);
	ZVAL_UNDEF(&module);
	ZVAL_UNDEF(&controller);
	ZVAL_UNDEF(&action);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$6);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(defaults, defaults_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 1, 0, &defaults_param);
	zephir_get_arrval(&defaults, defaults_param);
	zephir_memory_observe(&namespaceName);
	_0 = zephir_array_isset_key_fetch(&namespaceName, &defaults, ZEPHIR_INTERNED(_zephir_interned[0], "namespace"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_cast_to_string(&_1$$3, &namespaceName);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "defaultNamespace"), 305, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&module);
	_2 = zephir_array_isset_key_fetch(&module, &defaults, ZEPHIR_INTERNED(_zephir_interned[2], "module"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		zephir_cast_to_string(&_3$$4, &module);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "defaultModule"), 306, &_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&controller);
	_4 = zephir_array_isset_key_fetch(&controller, &defaults, ZEPHIR_INTERNED(_zephir_interned[4], "controller"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		zephir_cast_to_string(&_5$$5, &controller);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "defaultController"), 307, &_5$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&action);
	_6 = zephir_array_isset_key_fetch(&action, &defaults, ZEPHIR_INTERNED(_zephir_interned[6], "action"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		zephir_cast_to_string(&_7$$6, &action);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "defaultAction"), 308, &_7$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&params);
	_8 = zephir_array_isset_key_fetch(&params, &defaults, ZEPHIR_INTERNED(_zephir_interned[8], "params"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "defaultParams"), 309, &params);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
}

/**
 * Sets the events manager
 *
 * @param ManagerInterface eventsManager
 *
 * @return void
 */
PHP_METHOD(Phalcon_Mvc_Router, setEventsManager)
{
	zval *eventsManager, eventsManager_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&eventsManager_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(eventsManager, phalcon_events_managerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &eventsManager);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "eventsManager"), 317, eventsManager);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @param array $routeIds
 *
 * @return static
 *
 * @phpstan-param array<array-key, int|string> $routeIds
 * @phpstan-return static
 */
PHP_METHOD(Phalcon_Mvc_Router, setKeyRouteIds)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *routeIds_param = NULL;
	zval routeIds;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routeIds);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(routeIds, routeIds_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &routeIds_param);
	zephir_get_arrval(&routeIds, routeIds_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteIds"), 311, &routeIds);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * @param array $routeNames
 *
 * @return static
 *
 * @phpstan-param array<string, int|string> $routeNames
 * @phpstan-return static
 */
PHP_METHOD(Phalcon_Mvc_Router, setKeyRouteNames)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *routeNames_param = NULL;
	zval routeNames;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routeNames);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(routeNames, routeNames_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &routeNames_param);
	zephir_get_arrval(&routeNames, routeNames_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "keyRouteNames"), 312, &routeNames);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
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
PHP_METHOD(Phalcon_Mvc_Router, setUriSource)
{
	zval *uriSource_param = NULL, _0;
	zend_long uriSource;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(uriSource)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &uriSource_param);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, uriSource);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uriSource"), 310, &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Cache-instance convenience wrapper. On cache hit, restores the
 * dispatcher immediately. On miss, defers cache population until the
 * next handle() completes - at which point buildDispatcherDump() is
 * written to the cache key.
 *
 * @throws \Phalcon\Mvc\Router\Exception
 */
PHP_METHOD(Phalcon_Mvc_Router, useCache)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _2$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *key = NULL;
	zval *cache, cache_sub, key_zv, stored, _0, _1$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cache_sub);
	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&stored);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(cache, phalcon_cache_adapter_adapterinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	cache = ZEND_CALL_ARG(execute_data, 1);
	if (!key) {
		key = ZEPHIR_INTERNED(_zephir_interned[2], "phalcon.router.dispatcher");
		ZVAL_STR(&key_zv, key);
	} else {
		zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, cache, "has", &_zephir_call_cache[0], &key_zv);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(&stored, cache, "get", &_zephir_call_cache[1], &key_zv);
		zephir_check_call_status();
		if (Z_TYPE_P(&stored) != IS_ARRAY) {
			ZEPHIR_INIT_VAR(&_1$$4);
			object_init_ex(&_1$$4, phalcon_mvc_router_exception_ce);
			zephir_constructor_start(&_1$$4);
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_CONCAT_SVS(&_2$$4, "Router cache value at key '", &key_zv, "' is not an array");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[2], &_2$$4);
			zephir_check_call_status();
			zephir_constructor_finish(&_1$$4);
			zephir_throw_exception_debug(&_1$$4, "phalcon/Mvc/Router.zep", 2168);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "loadDispatcherFromArray", &_zephir_call_cache[3], &stored);
		zephir_check_call_status();
		RETURN_MM_NULL();
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "pendingCache"), 325, cache);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "pendingCacheKey"), 326, &key_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Checks if the router matches any of the defined routes
 */
PHP_METHOD(Phalcon_Mvc_Router, wasMatched)
{

	RETURN_MEMBER(getThis(), "wasMatched");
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
PHP_METHOD(Phalcon_Mvc_Router, addRouteFromConfig)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _6$$5, _22$$8, _25$$9;
	zend_bool _0, _1, _2, _3, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _20, _23;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *routeData_param = NULL, methodClass, pattern, paths, method, route, _4, _5$$5, _18$$6, _19$$7, _21$$8, _24$$9;
	zval routeData;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routeData);
	ZVAL_UNDEF(&methodClass);
	ZVAL_UNDEF(&pattern);
	ZVAL_UNDEF(&paths);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_18$$6);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_24$$9);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_22$$8);
	ZVAL_UNDEF(&_25$$9);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(routeData, routeData_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_fetch_params(1, 1, 0, &routeData_param);
	zephir_get_arrval(&routeData, routeData_param);
	ZEPHIR_INIT_VAR(&method);
	ZVAL_STRING(&method, "");
	ZEPHIR_INIT_VAR(&route);
	ZVAL_NULL(&route);
	zephir_memory_observe(&pattern);
	_0 = zephir_array_isset_key_fetch(&pattern, &routeData, ZEPHIR_INTERNED(_zephir_interned[0], "pattern"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_missingrouteconfigkey_ce, "pattern", "phalcon/Mvc/Router.zep", 2203);
		return;
	}
	zephir_memory_observe(&paths);
	_1 = zephir_array_isset_key_fetch(&paths, &routeData, ZEPHIR_INTERNED(_zephir_interned[1], "paths"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_missingrouteconfigkey_ce, "paths", "phalcon/Mvc/Router.zep", 2207);
		return;
	}
	_2 = zephir_array_isset_value_key(&routeData, ZEPHIR_INTERNED(_zephir_interned[2], "method"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = _2;
	if (_3) {
		zephir_memory_observe(&_4);
		zephir_array_fetch_key(&_4, &routeData, ZEPHIR_INTERNED(_zephir_interned[2], "method"), PH_NOISY, "phalcon/Mvc/Router.zep", 2210);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3 = Z_TYPE_P(&_4) != IS_NULL;
	}
	if (_3) {
		zephir_memory_observe(&_5$$5);
		zephir_array_fetch_key(&_5$$5, &routeData, ZEPHIR_INTERNED(_zephir_interned[2], "method"), PH_NOISY, "phalcon/Mvc/Router.zep", 2211);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_6$$5, &_5$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&method);
		zephir_fast_strtolower(&method, &_6$$5);
	}
	_7 = ZEPHIR_IS_STRING(&method, "");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) { goto zephir_switch_0_clause_0; }
	_8 = ZEPHIR_IS_STRING(&method, "connect");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) { goto zephir_switch_0_clause_1; }
	_9 = ZEPHIR_IS_STRING(&method, "delete");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) { goto zephir_switch_0_clause_2; }
	_10 = ZEPHIR_IS_STRING(&method, "get");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_10) { goto zephir_switch_0_clause_3; }
	_11 = ZEPHIR_IS_STRING(&method, "head");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_11) { goto zephir_switch_0_clause_4; }
	_12 = ZEPHIR_IS_STRING(&method, "options");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_12) { goto zephir_switch_0_clause_5; }
	_13 = ZEPHIR_IS_STRING(&method, "patch");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_13) { goto zephir_switch_0_clause_6; }
	_14 = ZEPHIR_IS_STRING(&method, "post");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_14) { goto zephir_switch_0_clause_7; }
	_15 = ZEPHIR_IS_STRING(&method, "purge");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_15) { goto zephir_switch_0_clause_8; }
	_16 = ZEPHIR_IS_STRING(&method, "put");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_16) { goto zephir_switch_0_clause_9; }
	_17 = ZEPHIR_IS_STRING(&method, "trace");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_17) { goto zephir_switch_0_clause_10; }
	goto zephir_switch_0_clause_11;
	zephir_switch_0_clause_0: ;
	zephir_switch_0_clause_1: ;
	zephir_switch_0_clause_2: ;
	zephir_switch_0_clause_3: ;
	zephir_switch_0_clause_4: ;
	zephir_switch_0_clause_5: ;
	zephir_switch_0_clause_6: ;
	zephir_switch_0_clause_7: ;
	zephir_switch_0_clause_8: ;
	zephir_switch_0_clause_9: ;
	zephir_switch_0_clause_10: ;
		ZEPHIR_INIT_VAR(&_18$$6);
		zephir_ucfirst(&_18$$6, &method);
		ZEPHIR_INIT_VAR(&methodClass);
		ZEPHIR_CONCAT_SV(&methodClass, "add", &_18$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_ZVAL(&route, this_ptr, &methodClass, NULL, 0, &pattern, &paths);
		zephir_check_call_status();
		goto zephir_switch_0_end;
	zephir_switch_0_clause_11: ;
		ZEPHIR_INIT_VAR(&_19$$7);
		object_init_ex(&_19$$7, phalcon_mvc_router_exceptions_unknownhttpmethod_ce);
		zephir_constructor_start(&_19$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_19$$7, "__construct", &_zephir_call_cache[0], &method);
		zephir_check_call_status();
		zephir_constructor_finish(&_19$$7);
		zephir_throw_exception_debug(&_19$$7, "phalcon/Mvc/Router.zep", 2230);
		ZEPHIR_MM_RESTORE();
		return;
	zephir_switch_0_end: ;

	_20 = zephir_array_isset_value_key(&routeData, ZEPHIR_INTERNED(_zephir_interned[3], "name"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_20) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setName", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_memory_observe(&_21$$8);
		zephir_array_fetch_key(&_21$$8, &routeData, ZEPHIR_INTERNED(_zephir_interned[3], "name"), PH_NOISY, "phalcon/Mvc/Router.zep", 2234);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_22$$8, &_21$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setName", &_zephir_call_cache[1], &_22$$8);
		zephir_check_call_status();
	}
	_23 = zephir_array_isset_value_key(&routeData, ZEPHIR_INTERNED(_zephir_interned[4], "hostname"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_23) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setHostname", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_memory_observe(&_24$$9);
		zephir_array_fetch_key(&_24$$9, &routeData, ZEPHIR_INTERNED(_zephir_interned[4], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 2237);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_25$$9, &_24$$9);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setHostname", &_zephir_call_cache[2], &_25$$9);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Phalcon_Mvc_Router, extractRealUri)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval uri_zv, urlParts, realUri, _0;
	zend_string *uri = NULL;

	ZVAL_UNDEF(&uri_zv);
	ZVAL_UNDEF(&urlParts);
	ZVAL_UNDEF(&realUri);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	ZVAL_LONG(&_0, 2);
	ZEPHIR_INIT_VAR(&urlParts);
	zephir_fast_explode_str(&urlParts, SL("?"), &uri_zv, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&realUri);
	zephir_array_fetch_long(&realUri, &urlParts, 0, PH_NOISY, "phalcon/Mvc/Router.zep", 2246);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&realUri);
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
PHP_METHOD(Phalcon_Mvc_Router, mountGroupFromConfig)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zval _4$$4, _7$$5, _19$$11, _35$$14;
	zephir_foreach_cursor _12;
	HashPosition _10;
	zend_bool _0, _2, _5, _8, _13$$8, _14$$8, _15$$8, _16$$8, _20$$8, _21$$8, _22$$8, _23$$8, _24$$8, _25$$8, _26$$8, _27$$8, _28$$8, _29$$8, _30$$8, _33$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *groupData_param = NULL, group, paths, routes, routeData, method, methodClass, pattern, routePaths, route, _1, *_11, _3$$4, _6$$5, _9$$7, _17$$8, _18$$11, _31$$12, _32$$13, _34$$14;
	zval groupData;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&groupData);
	ZVAL_UNDEF(&group);
	ZVAL_UNDEF(&paths);
	ZVAL_UNDEF(&routes);
	ZVAL_UNDEF(&routeData);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&methodClass);
	ZVAL_UNDEF(&pattern);
	ZVAL_UNDEF(&routePaths);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_17$$8);
	ZVAL_UNDEF(&_18$$11);
	ZVAL_UNDEF(&_31$$12);
	ZVAL_UNDEF(&_32$$13);
	ZVAL_UNDEF(&_34$$14);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_19$$11);
	ZVAL_UNDEF(&_35$$14);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(groupData, groupData_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	zephir_fetch_params(1, 1, 0, &groupData_param);
	zephir_get_arrval(&groupData, groupData_param);
	ZEPHIR_INIT_VAR(&route);
	ZVAL_NULL(&route);
	ZEPHIR_INIT_VAR(&paths);
	ZVAL_NULL(&paths);
	_0 = zephir_array_isset_value_key(&groupData, ZEPHIR_INTERNED(_zephir_interned[0], "paths"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_OBS_NVAR(&paths);
		zephir_array_fetch_key(&paths, &groupData, ZEPHIR_INTERNED(_zephir_interned[0], "paths"), PH_NOISY, "phalcon/Mvc/Router.zep", 2267);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, phalcon_mvc_router_group_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0], &paths);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_CPY_WRT(&group, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_array_isset_value_key(&groupData, ZEPHIR_INTERNED(_zephir_interned[1], "prefix"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&group, "setPrefix", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_memory_observe(&_3$$4);
		zephir_array_fetch_key(&_3$$4, &groupData, ZEPHIR_INTERNED(_zephir_interned[1], "prefix"), PH_NOISY, "phalcon/Mvc/Router.zep", 2273);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_4$$4, &_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &group, "setPrefix", &_zephir_call_cache[1], &_4$$4);
		zephir_check_call_status();
	}
	_5 = zephir_array_isset_value_key(&groupData, ZEPHIR_INTERNED(_zephir_interned[2], "hostname"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&group, "setHostname", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_memory_observe(&_6$$5);
		zephir_array_fetch_key(&_6$$5, &groupData, ZEPHIR_INTERNED(_zephir_interned[2], "hostname"), PH_NOISY, "phalcon/Mvc/Router.zep", 2277);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_7$$5, &_6$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &group, "setHostname", &_zephir_call_cache[2], &_7$$5);
		zephir_check_call_status();
	}
	zephir_memory_observe(&routes);
	_8 = zephir_array_isset_key_fetch(&routes, &groupData, ZEPHIR_INTERNED(_zephir_interned[3], "routes"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_8)) {
		ZEPHIR_INIT_NVAR(&routes);
		array_init(&routes);
	}
	if (Z_TYPE_P(&routes) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_9$$7);
		object_init_ex(&_9$$7, phalcon_mvc_router_exceptions_grouproutesmustbearray_ce);
		zephir_constructor_start(&_9$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$7, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$7);
		zephir_throw_exception_debug(&_9$$7, "phalcon/Mvc/Router.zep", 2285);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_10 = zephir_foreach_init(&_1, &routes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_1, _10, 0);
	while (1) {
		_11 = zephir_foreach_next(&_1, &_12, 0, NULL);
		if (!_11) {
			break;
		}
		ZEPHIR_INIT_NVAR(&routeData);
		ZVAL_COPY_DEREF(&routeData, _11);
			ZEPHIR_OBS_NVAR(&pattern);
			_13$$8 = zephir_array_isset_key_fetch(&pattern, &routeData, ZEPHIR_INTERNED(_zephir_interned[4], "pattern"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_13$$8)) {
				ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_missinggrouproutekey_ce, "pattern", "phalcon/Mvc/Router.zep", 2290);
				return;
			}
			ZEPHIR_OBS_NVAR(&routePaths);
			_14$$8 = zephir_array_isset_key_fetch(&routePaths, &routeData, ZEPHIR_INTERNED(_zephir_interned[0], "paths"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_14$$8)) {
				ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_router_exceptions_missinggrouproutekey_ce, "paths", "phalcon/Mvc/Router.zep", 2293);
				return;
			}
			ZEPHIR_INIT_NVAR(&method);
			ZVAL_STRING(&method, "");
			_15$$8 = zephir_array_isset_value_key(&routeData, ZEPHIR_INTERNED(_zephir_interned[5], "method"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_16$$8 = _15$$8;
			if (_16$$8) {
				ZEPHIR_OBS_NVAR(&_17$$8);
				zephir_array_fetch_key(&_17$$8, &routeData, ZEPHIR_INTERNED(_zephir_interned[5], "method"), PH_NOISY, "phalcon/Mvc/Router.zep", 2297);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_16$$8 = Z_TYPE_P(&_17$$8) != IS_NULL;
			}
			if (_16$$8) {
				ZEPHIR_OBS_NVAR(&_18$$11);
				zephir_array_fetch_key(&_18$$11, &routeData, ZEPHIR_INTERNED(_zephir_interned[5], "method"), PH_NOISY, "phalcon/Mvc/Router.zep", 2298);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_19$$11, &_18$$11);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&method);
				zephir_fast_strtolower(&method, &_19$$11);
			}
			_20$$8 = ZEPHIR_IS_STRING(&method, "");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_20$$8) { goto zephir_switch_0_clause_0; }
			_21$$8 = ZEPHIR_IS_STRING(&method, "connect");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_21$$8) { goto zephir_switch_0_clause_1; }
			_22$$8 = ZEPHIR_IS_STRING(&method, "delete");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_22$$8) { goto zephir_switch_0_clause_2; }
			_23$$8 = ZEPHIR_IS_STRING(&method, "get");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_23$$8) { goto zephir_switch_0_clause_3; }
			_24$$8 = ZEPHIR_IS_STRING(&method, "head");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_24$$8) { goto zephir_switch_0_clause_4; }
			_25$$8 = ZEPHIR_IS_STRING(&method, "options");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_25$$8) { goto zephir_switch_0_clause_5; }
			_26$$8 = ZEPHIR_IS_STRING(&method, "patch");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_26$$8) { goto zephir_switch_0_clause_6; }
			_27$$8 = ZEPHIR_IS_STRING(&method, "post");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_27$$8) { goto zephir_switch_0_clause_7; }
			_28$$8 = ZEPHIR_IS_STRING(&method, "purge");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_28$$8) { goto zephir_switch_0_clause_8; }
			_29$$8 = ZEPHIR_IS_STRING(&method, "put");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_29$$8) { goto zephir_switch_0_clause_9; }
			_30$$8 = ZEPHIR_IS_STRING(&method, "trace");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_30$$8) { goto zephir_switch_0_clause_10; }
			goto zephir_switch_0_clause_11;
			zephir_switch_0_clause_0: ;
			zephir_switch_0_clause_1: ;
			zephir_switch_0_clause_2: ;
			zephir_switch_0_clause_3: ;
			zephir_switch_0_clause_4: ;
			zephir_switch_0_clause_5: ;
			zephir_switch_0_clause_6: ;
			zephir_switch_0_clause_7: ;
			zephir_switch_0_clause_8: ;
			zephir_switch_0_clause_9: ;
			zephir_switch_0_clause_10: ;
				ZEPHIR_INIT_NVAR(&_31$$12);
				zephir_ucfirst(&_31$$12, &method);
				ZEPHIR_INIT_NVAR(&methodClass);
				ZEPHIR_CONCAT_SV(&methodClass, "add", &_31$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_ZVAL(&route, &group, &methodClass, NULL, 0, &pattern, &routePaths);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_11: ;
				ZEPHIR_INIT_NVAR(&_32$$13);
				object_init_ex(&_32$$13, phalcon_mvc_router_exceptions_unknownhttpmethod_ce);
				zephir_constructor_start(&_32$$13);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_32$$13, "__construct", &_zephir_call_cache[4], &method);
				zephir_check_call_status();
				zephir_constructor_finish(&_32$$13);
				zephir_throw_exception_debug(&_32$$13, "phalcon/Mvc/Router.zep", 2317);
				ZEPHIR_MM_RESTORE();
				return;
			zephir_switch_0_end: ;

			_33$$8 = zephir_array_isset_value_key(&routeData, ZEPHIR_INTERNED(_zephir_interned[6], "name"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_33$$8) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&route, "setName", &_zephir_call_cache[5]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_34$$14);
				zephir_array_fetch_key(&_34$$14, &routeData, ZEPHIR_INTERNED(_zephir_interned[6], "name"), PH_NOISY, "phalcon/Mvc/Router.zep", 2321);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_35$$14, &_34$$14);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setName", &_zephir_call_cache[5], &_35$$14);
				zephir_check_call_status();
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "mount", &_zephir_call_cache[6], &group);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Rebuilds the HTTP-method index from the current routes array.
 * Routes with no HTTP method constraint are filed under "*".
 */
PHP_METHOD(Phalcon_Mvc_Router, rebuildMethodIndex)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[100];
	zval _87$$35;
	zval _7$$3;
	zephir_foreach_cursor _5, _19, _33, _59, _71, _13$$10, _26$$13, _38$$21, _52$$26, _66$$29, _76$$33, _97$$42;
	HashPosition _2, _16, _30, _56, _68, _11$$10, _23$$13, _35$$21, _49$$26, _63$$29, _73$$33, _95$$42;
	zend_bool isRegex = 0, _14, _20$$13, _27$$15, _28$$15, _40$$23, _41$$23, _43$$23, _47$$25, _88$$33, _104$$33, _77$$35, _78$$35, _79$$35, _80$$35, _84$$35;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_90 = NULL, *_93 = NULL;
	zval __$true, __$false, route, methods, method, methodSpecific, starRoutes, candidates, candidatePattern, bucketRoute, bucketPattern, staticUri, staticBucket, staticRoutesList, shadowBucket, bucket, methodRoutes, candidatesByMethod, routeMeta, staticByMethod, staticShadowedByMethod, hostnameByMethod, hostnameLessByMethod, combinedRegexByMethod, combinedRegexMarkMap, combinedRegexDisabled, routePatterns, routeHosts, candidateHost, routeData, routeMethods, routeIndex, starPositions, positions, positionsByMethod, bucketIdx, _0, _1, *_3, _4, _15, *_17, _18, _29, *_31, _32, bucketHostname, _55, *_57, _58, combinedAlternatives, combinedMark, combinedBody, hostnameBucketRef, _67, *_69, _70, _6$$3, _8$$3, _9$$3, _10$$10, *_12$$10, _21$$13, _22$$13, *_24$$13, _25$$13, _34$$21, *_36$$21, _37$$21, _39$$23, _42$$23, _44$$23, _45$$23, _46$$23, _48$$26, *_50$$26, _51$$26, _53$$27, _54$$27, _60$$29, _61$$29, _62$$29, *_64$$29, _65$$29, _72$$33, *_74$$33, _75$$33, chunkedPatterns$$33, chunkedMarkMaps$$33, chunkOffset$$33, chunkSlice$$33, chunkSliceMap$$33, chunkMarkSubset$$33, reversedMarkIds$$33, chunkMarkId$$33, chunkPattern$$33, _89$$33, _91$$33, _81$$35, _82$$35, _83$$35, _85$$35, _86$$35, _92$$42, _94$$42, *_96$$42, _99$$42, _100$$42, _101$$42, _102$$42, _103$$42, _98$$43;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&methods);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&methodSpecific);
	ZVAL_UNDEF(&starRoutes);
	ZVAL_UNDEF(&candidates);
	ZVAL_UNDEF(&candidatePattern);
	ZVAL_UNDEF(&bucketRoute);
	ZVAL_UNDEF(&bucketPattern);
	ZVAL_UNDEF(&staticUri);
	ZVAL_UNDEF(&staticBucket);
	ZVAL_UNDEF(&staticRoutesList);
	ZVAL_UNDEF(&shadowBucket);
	ZVAL_UNDEF(&bucket);
	ZVAL_UNDEF(&methodRoutes);
	ZVAL_UNDEF(&candidatesByMethod);
	ZVAL_UNDEF(&routeMeta);
	ZVAL_UNDEF(&staticByMethod);
	ZVAL_UNDEF(&staticShadowedByMethod);
	ZVAL_UNDEF(&hostnameByMethod);
	ZVAL_UNDEF(&hostnameLessByMethod);
	ZVAL_UNDEF(&combinedRegexByMethod);
	ZVAL_UNDEF(&combinedRegexMarkMap);
	ZVAL_UNDEF(&combinedRegexDisabled);
	ZVAL_UNDEF(&routePatterns);
	ZVAL_UNDEF(&routeHosts);
	ZVAL_UNDEF(&candidateHost);
	ZVAL_UNDEF(&routeData);
	ZVAL_UNDEF(&routeMethods);
	ZVAL_UNDEF(&routeIndex);
	ZVAL_UNDEF(&starPositions);
	ZVAL_UNDEF(&positions);
	ZVAL_UNDEF(&positionsByMethod);
	ZVAL_UNDEF(&bucketIdx);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&bucketHostname);
	ZVAL_UNDEF(&_55);
	ZVAL_UNDEF(&_58);
	ZVAL_UNDEF(&combinedAlternatives);
	ZVAL_UNDEF(&combinedMark);
	ZVAL_UNDEF(&combinedBody);
	ZVAL_UNDEF(&hostnameBucketRef);
	ZVAL_UNDEF(&_67);
	ZVAL_UNDEF(&_70);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$10);
	ZVAL_UNDEF(&_21$$13);
	ZVAL_UNDEF(&_22$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&_34$$21);
	ZVAL_UNDEF(&_37$$21);
	ZVAL_UNDEF(&_39$$23);
	ZVAL_UNDEF(&_42$$23);
	ZVAL_UNDEF(&_44$$23);
	ZVAL_UNDEF(&_45$$23);
	ZVAL_UNDEF(&_46$$23);
	ZVAL_UNDEF(&_48$$26);
	ZVAL_UNDEF(&_51$$26);
	ZVAL_UNDEF(&_53$$27);
	ZVAL_UNDEF(&_54$$27);
	ZVAL_UNDEF(&_60$$29);
	ZVAL_UNDEF(&_61$$29);
	ZVAL_UNDEF(&_62$$29);
	ZVAL_UNDEF(&_65$$29);
	ZVAL_UNDEF(&_72$$33);
	ZVAL_UNDEF(&_75$$33);
	ZVAL_UNDEF(&chunkedPatterns$$33);
	ZVAL_UNDEF(&chunkedMarkMaps$$33);
	ZVAL_UNDEF(&chunkOffset$$33);
	ZVAL_UNDEF(&chunkSlice$$33);
	ZVAL_UNDEF(&chunkSliceMap$$33);
	ZVAL_UNDEF(&chunkMarkSubset$$33);
	ZVAL_UNDEF(&reversedMarkIds$$33);
	ZVAL_UNDEF(&chunkMarkId$$33);
	ZVAL_UNDEF(&chunkPattern$$33);
	ZVAL_UNDEF(&_89$$33);
	ZVAL_UNDEF(&_91$$33);
	ZVAL_UNDEF(&_81$$35);
	ZVAL_UNDEF(&_82$$35);
	ZVAL_UNDEF(&_83$$35);
	ZVAL_UNDEF(&_85$$35);
	ZVAL_UNDEF(&_86$$35);
	ZVAL_UNDEF(&_92$$42);
	ZVAL_UNDEF(&_94$$42);
	ZVAL_UNDEF(&_99$$42);
	ZVAL_UNDEF(&_100$$42);
	ZVAL_UNDEF(&_101$$42);
	ZVAL_UNDEF(&_102$$42);
	ZVAL_UNDEF(&_103$$42);
	ZVAL_UNDEF(&_98$$43);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_87$$35);
	ZEND_TLS zend_string *_zephir_interned[19];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 100, __func__);

	ZEPHIR_INIT_VAR(&methodRoutes);
	array_init(&methodRoutes);
	ZEPHIR_INIT_VAR(&candidatesByMethod);
	array_init(&candidatesByMethod);
	ZEPHIR_INIT_VAR(&positionsByMethod);
	array_init(&positionsByMethod);
	ZEPHIR_INIT_VAR(&staticByMethod);
	array_init(&staticByMethod);
	ZEPHIR_INIT_VAR(&staticShadowedByMethod);
	array_init(&staticShadowedByMethod);
	ZEPHIR_INIT_VAR(&routeMethods);
	ZVAL_NULL(&routeMethods);
	ZEPHIR_INIT_VAR(&starPositions);
	ZVAL_NULL(&starPositions);
	ZEPHIR_INIT_VAR(&routeMeta);
	array_init(&routeMeta);
	ZEPHIR_INIT_VAR(&routePatterns);
	array_init(&routePatterns);
	ZEPHIR_INIT_VAR(&routeHosts);
	array_init(&routeHosts);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_5, 0, &_4);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&route);
		ZVAL_COPY_DEREF(&route, _3);
		ZEPHIR_INIT_NVAR(&routeIndex);
		ZVAL_COPY_VALUE(&routeIndex, &_4);
			ZEPHIR_CALL_METHOD_CACHED(&routeData, &route, "getIndexData", &_zephir_call_cache[0]);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&methods);
			zephir_array_fetch_long(&methods, &routeData, 0, PH_NOISY, "phalcon/Mvc/Router.zep", 2370);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&candidatePattern);
			zephir_array_fetch_long(&candidatePattern, &routeData, 1, PH_NOISY, "phalcon/Mvc/Router.zep", 2371);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&candidateHost);
			zephir_array_fetch_long(&candidateHost, &routeData, 2, PH_NOISY, "phalcon/Mvc/Router.zep", 2372);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			isRegex = 0;
			if (zephir_memnstr_str(&candidatePattern, SL("^"), "phalcon/Mvc/Router.zep", 2375)) {
				isRegex = 1;
			}
			ZEPHIR_OBS_NVAR(&_6$$3);
			zephir_array_fetch_long(&_6$$3, &routeData, 5, PH_NOISY, "phalcon/Mvc/Router.zep", 2379);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_7$$3);
			zephir_create_array(&_7$$3, 5, 0);
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[1], "pattern"), &candidatePattern, PH_COPY | PH_SEPARATE);
			ZEPHIR_INIT_NVAR(&_8$$3);
			ZVAL_BOOL(&_8$$3, isRegex);
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[2], "isRegex"), &_8$$3, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[3], "hostname"), &candidateHost, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_long(&_9$$3, &routeData, 3, PH_NOISY, "phalcon/Mvc/Router.zep", 2383);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[4], "hostRegex"), &_9$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_long(&_9$$3, &routeData, 4, PH_NOISY, "phalcon/Mvc/Router.zep", 2385);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[5], "beforeMatch"), &_9$$3, PH_COPY | PH_SEPARATE);
			zephir_array_update_zval(&routeMeta, &_6$$3, &_7$$3, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&routePatterns, &routeIndex, &candidatePattern, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&routeHosts, &routeIndex, &candidateHost, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&methods) == IS_NULL) {
				if (Z_TYPE_P(&starPositions) == IS_NULL) {
					ZEPHIR_INIT_NVAR(&starPositions);
					array_init(&starPositions);
				}
				zephir_array_update_multi(&methodRoutes, &route, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[6], "*"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&starPositions, &routeIndex, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2396);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				if (Z_TYPE_P(&routeMethods) == IS_NULL) {
					ZEPHIR_INIT_NVAR(&routeMethods);
					array_init(&routeMethods);
				}
				zephir_array_update_zval(&routeMethods, &routeIndex, &methods, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&methods) == IS_STRING) {
					zephir_array_update_multi(&methodRoutes, &route, SL("za"), 2, &methods);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_10$$10);
					_11$$10 = zephir_foreach_init(&_10$$10, &methods, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_13$$10 = zephir_foreach_cursor_at(&_10$$10, _11$$10, 0);
					while (1) {
						_12$$10 = zephir_foreach_next(&_10$$10, &_13$$10, 0, NULL);
						if (!_12$$10) {
							break;
						}
						ZEPHIR_INIT_NVAR(&method);
						ZVAL_COPY_DEREF(&method, _12$$10);
							zephir_array_update_multi(&methodRoutes, &route, SL("za"), 2, &method);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_10$$10);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&starRoutes);
	_14 = zephir_array_isset_key_fetch(&starRoutes, &methodRoutes, ZEPHIR_INTERNED(_zephir_interned[6], "*"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_14)) {
		ZEPHIR_INIT_NVAR(&starRoutes);
		array_init(&starRoutes);
	}
	ZEPHIR_INIT_NVAR(&_15);
	_16 = zephir_foreach_init(&_15, &methodRoutes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_19 = zephir_foreach_cursor_at(&_15, _16, 0);
	while (1) {
		_17 = zephir_foreach_next(&_15, &_19, 0, &_18);
		if (!_17) {
			break;
		}
		ZEPHIR_INIT_NVAR(&methodSpecific);
		ZVAL_COPY_DEREF(&methodSpecific, _17);
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_VALUE(&method, &_18);
			_20$$13 = ZEPHIR_IS_STRING(&method, "*");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_20$$13) {
				zephir_array_update_key(&candidatesByMethod, ZEPHIR_INTERNED(_zephir_interned[6], "*"), &starRoutes, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&positionsByMethod, ZEPHIR_INTERNED(_zephir_interned[6], "*"), &starPositions, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
			ZEPHIR_INIT_NVAR(&bucket);
			array_init(&bucket);
			ZEPHIR_INIT_NVAR(&positions);
			array_init(&positions);
			zephir_read_property_cached(&_21$$13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "routes"), 293, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_22$$13);
			_23$$13 = zephir_foreach_init(&_22$$13, &_21$$13, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_26$$13 = zephir_foreach_cursor_at(&_22$$13, _23$$13, 0);
			while (1) {
				_24$$13 = zephir_foreach_next(&_22$$13, &_26$$13, 0, &_25$$13);
				if (!_24$$13) {
					break;
				}
				ZEPHIR_INIT_NVAR(&route);
				ZVAL_COPY_DEREF(&route, _24$$13);
				ZEPHIR_INIT_NVAR(&routeIndex);
				ZVAL_COPY_VALUE(&routeIndex, &_25$$13);
					ZEPHIR_OBS_NVAR(&methods);
					_27$$15 = zephir_array_isset_fetch(&methods, &routeMethods, &routeIndex, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_27$$15)) {
						ZEPHIR_INIT_NVAR(&methods);
						ZVAL_NULL(&methods);
					}
					if (Z_TYPE_P(&methods) == IS_NULL) {
						zephir_array_append(&bucket, &route, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2446);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&positions, &routeIndex, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2447);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else if (Z_TYPE_P(&methods) == IS_STRING) {
						if (ZEPHIR_IS_IDENTICAL(&methods, &method)) {
							zephir_array_append(&bucket, &route, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2450);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&positions, &routeIndex, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2451);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					} else {
						_28$$15 = zephir_fast_in_array(&method, &methods);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_28$$15) {
							zephir_array_append(&bucket, &route, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2454);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&positions, &routeIndex, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2455);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_22$$13);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&candidatesByMethod, &method, &bucket, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&positionsByMethod, &method, &positions, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_29);
	_30 = zephir_foreach_init(&_29, &candidatesByMethod, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_33 = zephir_foreach_cursor_at(&_29, _30, 0);
	while (1) {
		_31 = zephir_foreach_next(&_29, &_33, 0, &_32);
		if (!_31) {
			break;
		}
		ZEPHIR_INIT_NVAR(&candidates);
		ZVAL_COPY_DEREF(&candidates, _31);
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_VALUE(&method, &_32);
			ZEPHIR_OBS_NVAR(&positions);
			zephir_array_fetch(&positions, &positionsByMethod, &method, PH_NOISY, "phalcon/Mvc/Router.zep", 2471);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_34$$21);
			_35$$21 = zephir_foreach_init(&_34$$21, &candidates, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_38$$21 = zephir_foreach_cursor_at(&_34$$21, _35$$21, 0);
			while (1) {
				_36$$21 = zephir_foreach_next(&_34$$21, &_38$$21, 0, &_37$$21);
				if (!_36$$21) {
					break;
				}
				ZEPHIR_INIT_NVAR(&bucketRoute);
				ZVAL_COPY_DEREF(&bucketRoute, _36$$21);
				ZEPHIR_INIT_NVAR(&bucketIdx);
				ZVAL_COPY_VALUE(&bucketIdx, &_37$$21);
					ZEPHIR_OBS_NVAR(&routeIndex);
					zephir_array_fetch(&routeIndex, &positions, &bucketIdx, PH_NOISY, "phalcon/Mvc/Router.zep", 2474);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&bucketPattern);
					zephir_array_fetch(&bucketPattern, &routePatterns, &routeIndex, PH_NOISY, "phalcon/Mvc/Router.zep", 2475);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(zephir_memnstr_str(&bucketPattern, SL("^"), "phalcon/Mvc/Router.zep", 2477))) {
						zephir_array_update_multi(&staticByMethod, &bucketRoute, SL("zza"), 3, &method, &bucketPattern);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_fetch(&_39$$23, &staticShadowedByMethod, &method, PH_READONLY, "phalcon/Mvc/Router.zep", 2488);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_40$$23 = zephir_array_isset_value(&_39$$23, &bucketPattern);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_41$$23 = _40$$23;
						if (_41$$23) {
							zephir_array_fetch(&_42$$23, &routeHosts, &routeIndex, PH_NOISY | PH_READONLY, "phalcon/Mvc/Router.zep", 2489);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_41$$23 = Z_TYPE_P(&_42$$23) == IS_NULL;
						}
						_43$$23 = _41$$23;
						if (_43$$23) {
							ZEPHIR_CALL_METHOD_CACHED(&_44$$23, &bucketRoute, "getRouteId", &_zephir_call_cache[1]);
							zephir_check_call_status();
							zephir_array_fetch(&_45$$23, &routeMeta, &_44$$23, PH_NOISY | PH_READONLY, "phalcon/Mvc/Router.zep", 2490);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_OBS_NVAR(&_46$$23);
							zephir_array_fetch_key(&_46$$23, &_45$$23, ZEPHIR_INTERNED(_zephir_interned[5], "beforeMatch"), PH_NOISY, "phalcon/Mvc/Router.zep", 2490);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_43$$23 = Z_TYPE_P(&_46$$23) == IS_NULL;
						}
						if (_43$$23) {
							ZEPHIR_OBS_NVAR(&shadowBucket);
							zephir_array_fetch(&shadowBucket, &staticShadowedByMethod, &method, PH_NOISY, "phalcon/Mvc/Router.zep", 2495);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_unset(&shadowBucket, &bucketPattern, PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&staticShadowedByMethod, &method, &shadowBucket, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					} else {
						ZEPHIR_OBS_NVAR(&staticBucket);
						_47$$25 = zephir_array_isset_fetch(&staticBucket, &staticByMethod, &method, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_47$$25) {
							ZEPHIR_INIT_NVAR(&_48$$26);
							_49$$26 = zephir_foreach_init(&_48$$26, &staticBucket, 0);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_52$$26 = zephir_foreach_cursor_at(&_48$$26, _49$$26, 0);
							while (1) {
								_50$$26 = zephir_foreach_next(&_48$$26, &_52$$26, 0, &_51$$26);
								if (!_50$$26) {
									break;
								}
								ZEPHIR_INIT_NVAR(&staticRoutesList);
								ZVAL_COPY_DEREF(&staticRoutesList, _50$$26);
								ZEPHIR_INIT_NVAR(&staticUri);
								ZVAL_COPY_VALUE(&staticUri, &_51$$26);
									ZEPHIR_INIT_NVAR(&_53$$27);
									ZEPHIR_INIT_NVAR(&_54$$27);
									zephir_preg_match(&_54$$27, &bucketPattern, &staticUri, &_53$$27, 0, NULL, NULL);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									if (zephir_is_true(&_54$$27)) {
										zephir_array_update_multi(&staticShadowedByMethod, &__$true, SL("zz"), 2, &method, &staticUri);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									}
							}
							ZEPHIR_INIT_NVAR(&_48$$26);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_34$$21);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&hostnameByMethod);
	array_init(&hostnameByMethod);
	ZEPHIR_INIT_VAR(&hostnameLessByMethod);
	array_init(&hostnameLessByMethod);
	ZEPHIR_INIT_NVAR(&_55);
	_56 = zephir_foreach_init(&_55, &positionsByMethod, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_59 = zephir_foreach_cursor_at(&_55, _56, 0);
	while (1) {
		_57 = zephir_foreach_next(&_55, &_59, 0, &_58);
		if (!_57) {
			break;
		}
		ZEPHIR_INIT_NVAR(&positions);
		ZVAL_COPY_DEREF(&positions, _57);
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_VALUE(&method, &_58);
			ZEPHIR_INIT_NVAR(&_60$$29);
			array_init(&_60$$29);
			zephir_array_update_zval(&hostnameByMethod, &method, &_60$$29, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_61$$29);
			array_init(&_61$$29);
			zephir_array_update_zval(&hostnameLessByMethod, &method, &_61$$29, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_62$$29);
			_63$$29 = zephir_foreach_init(&_62$$29, &positions, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_66$$29 = zephir_foreach_cursor_at(&_62$$29, _63$$29, 0);
			while (1) {
				_64$$29 = zephir_foreach_next(&_62$$29, &_66$$29, 0, &_65$$29);
				if (!_64$$29) {
					break;
				}
				ZEPHIR_INIT_NVAR(&routeIndex);
				ZVAL_COPY_DEREF(&routeIndex, _64$$29);
				ZEPHIR_INIT_NVAR(&bucketIdx);
				ZVAL_COPY_VALUE(&bucketIdx, &_65$$29);
					ZEPHIR_OBS_NVAR(&bucketHostname);
					zephir_array_fetch(&bucketHostname, &routeHosts, &routeIndex, PH_NOISY, "phalcon/Mvc/Router.zep", 2528);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (Z_TYPE_P(&bucketHostname) == IS_NULL) {
						zephir_array_update_multi(&hostnameLessByMethod, &bucketIdx, SL("za"), 2, &method);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_array_update_multi(&hostnameByMethod, &bucketIdx, SL("zza"), 3, &method, &bucketHostname);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_62$$29);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_55);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&combinedRegexByMethod);
	array_init(&combinedRegexByMethod);
	ZEPHIR_INIT_VAR(&combinedRegexMarkMap);
	array_init(&combinedRegexMarkMap);
	ZEPHIR_INIT_VAR(&combinedRegexDisabled);
	array_init(&combinedRegexDisabled);
	ZEPHIR_INIT_NVAR(&_67);
	_68 = zephir_foreach_init(&_67, &positionsByMethod, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_71 = zephir_foreach_cursor_at(&_67, _68, 0);
	while (1) {
		_69 = zephir_foreach_next(&_67, &_71, 0, &_70);
		if (!_69) {
			break;
		}
		ZEPHIR_INIT_NVAR(&positions);
		ZVAL_COPY_DEREF(&positions, _69);
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_VALUE(&method, &_70);
			ZEPHIR_OBS_NVAR(&hostnameBucketRef);
			zephir_array_fetch(&hostnameBucketRef, &hostnameByMethod, &method, PH_NOISY, "phalcon/Mvc/Router.zep", 2553);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(ZEPHIR_IS_EMPTY(&hostnameBucketRef))) {
				zephir_array_update_zval(&combinedRegexDisabled, &method, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
			ZEPHIR_INIT_NVAR(&combinedAlternatives);
			array_init(&combinedAlternatives);
			ZEPHIR_INIT_NVAR(&combinedMark);
			array_init(&combinedMark);
			ZEPHIR_INIT_NVAR(&_72$$33);
			_73$$33 = zephir_foreach_init(&_72$$33, &positions, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_76$$33 = zephir_foreach_cursor_at(&_72$$33, _73$$33, 0);
			while (1) {
				_74$$33 = zephir_foreach_next(&_72$$33, &_76$$33, 0, &_75$$33);
				if (!_74$$33) {
					break;
				}
				ZEPHIR_INIT_NVAR(&routeIndex);
				ZVAL_COPY_DEREF(&routeIndex, _74$$33);
				ZEPHIR_INIT_NVAR(&bucketIdx);
				ZVAL_COPY_VALUE(&bucketIdx, &_75$$33);
					ZEPHIR_OBS_NVAR(&bucketPattern);
					zephir_array_fetch(&bucketPattern, &routePatterns, &routeIndex, PH_NOISY, "phalcon/Mvc/Router.zep", 2564);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(zephir_memnstr_str(&bucketPattern, SL("^"), "phalcon/Mvc/Router.zep", 2566))) {
						continue;
					}
					_77$$35 = !(zephir_start_with_str(&bucketPattern, SL("#^")));
					if (!(_77$$35)) {
						_77$$35 = !(zephir_end_with_str(&bucketPattern, SL("$#u")));
					}
					if (_77$$35) {
						zephir_array_update_zval(&combinedRegexDisabled, &method, &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&combinedAlternatives);
						array_init(&combinedAlternatives);
						break;
					}
					ZEPHIR_INIT_NVAR(&combinedBody);
					zephir_substr(&combinedBody, &bucketPattern, 2 , -3 , 0);
					_78$$35 = ZEPHIR_IS_STRING_IDENTICAL(&combinedBody, "");
					if (!(_78$$35)) {
						_78$$35 = zephir_memnstr_str(&combinedBody, SL("\n"), "phalcon/Mvc/Router.zep", 2592);
					}
					_79$$35 = _78$$35;
					if (!(_79$$35)) {
						_80$$35 = zephir_memnstr_str(&combinedBody, SL("(?"), "phalcon/Mvc/Router.zep", 2592);
						if (_80$$35) {
							ZEPHIR_INIT_NVAR(&_81$$35);
							ZEPHIR_INIT_NVAR(&_82$$35);
							ZEPHIR_INIT_NVAR(&_83$$35);
							ZVAL_INTERNED_STR(&_83$$35, ZEPHIR_INTERNED(_zephir_interned[7], "/\\(\\?(?:P?<[^=!]|')/"));
							zephir_preg_match(&_82$$35, &_83$$35, &combinedBody, &_81$$35, 0, NULL, NULL);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_80$$35 = zephir_is_true(&_82$$35);
						}
						_79$$35 = _80$$35;
					}
					if (_79$$35) {
						zephir_array_update_zval(&combinedRegexDisabled, &method, &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&combinedAlternatives);
						array_init(&combinedAlternatives);
						break;
					}
					_84$$35 = zephir_memnstr_str(&combinedBody, SL("|"), "phalcon/Mvc/Router.zep", 2603);
					if (_84$$35) {
						ZEPHIR_CALL_METHOD_CACHED(&_85$$35, this_ptr, "hasTopLevelAlternation", &_zephir_call_cache[2], &combinedBody);
						zephir_check_call_status();
						_84$$35 = zephir_is_true(&_85$$35);
					}
					if (_84$$35) {
						zephir_array_update_zval(&combinedRegexDisabled, &method, &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&combinedAlternatives);
						array_init(&combinedAlternatives);
						break;
					}
					ZEPHIR_INIT_NVAR(&_86$$35);
					ZEPHIR_CONCAT_VSVS(&_86$$35, &combinedBody, "(*:", &bucketIdx, ")");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&combinedAlternatives, &_86$$35, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2609);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_cast_to_string(&_87$$35, &bucketIdx);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_zval(&combinedMark, &_87$$35, &bucketIdx, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_72$$33);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_88$$33 = zephir_array_isset_value(&combinedRegexDisabled, &method);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_88$$33) {
				continue;
			}
			if (ZEPHIR_IS_EMPTY(&combinedAlternatives)) {
				continue;
			}
			ZEPHIR_CALL_FUNCTION(&_89$$33, "array_reverse", &_90, 82, &combinedAlternatives);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&combinedAlternatives, &_89$$33);
			ZEPHIR_INIT_NVAR(&_91$$33);
			zephir_array_keys(&_91$$33, &combinedMark);
			ZEPHIR_CALL_FUNCTION(&reversedMarkIds$$33, "array_reverse", &_90, 82, &_91$$33);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&chunkedPatterns$$33);
			array_init(&chunkedPatterns$$33);
			ZEPHIR_INIT_NVAR(&chunkedMarkMaps$$33);
			array_init(&chunkedMarkMaps$$33);
			ZEPHIR_INIT_NVAR(&chunkOffset$$33);
			ZVAL_LONG(&chunkOffset$$33, 0);
			while (1) {
				if (!(ZEPHIR_LT_LONG(&chunkOffset$$33, zephir_fast_count_int(&combinedAlternatives)))) {
					break;
				}
				ZVAL_LONG(&_92$$42, 10);
				ZEPHIR_CALL_FUNCTION(&chunkSlice$$33, "array_slice", &_93, 83, &combinedAlternatives, &chunkOffset$$33, &_92$$42);
				zephir_check_call_status();
				ZVAL_LONG(&_92$$42, 10);
				ZEPHIR_CALL_FUNCTION(&chunkMarkSubset$$33, "array_slice", &_93, 83, &reversedMarkIds$$33, &chunkOffset$$33, &_92$$42);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&chunkSliceMap$$33);
				array_init(&chunkSliceMap$$33);
				ZEPHIR_INIT_NVAR(&_94$$42);
				_95$$42 = zephir_foreach_init(&_94$$42, &chunkMarkSubset$$33, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_97$$42 = zephir_foreach_cursor_at(&_94$$42, _95$$42, 0);
				while (1) {
					_96$$42 = zephir_foreach_next(&_94$$42, &_97$$42, 0, NULL);
					if (!_96$$42) {
						break;
					}
					ZEPHIR_INIT_NVAR(&chunkMarkId$$33);
					ZVAL_COPY_DEREF(&chunkMarkId$$33, _96$$42);
						ZEPHIR_OBS_NVAR(&_98$$43);
						zephir_array_fetch(&_98$$43, &combinedMark, &chunkMarkId$$33, PH_NOISY, "phalcon/Mvc/Router.zep", 2645);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&chunkSliceMap$$33, &chunkMarkId$$33, &_98$$43, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_94$$42);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_99$$42);
				zephir_fast_join_str(&_99$$42, SL("|"), &chunkSlice$$33);
				ZEPHIR_INIT_NVAR(&chunkPattern$$33);
				ZEPHIR_CONCAT_SVS(&chunkPattern$$33, "#^(?|", &_99$$42, ")$#u");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_100$$42);
				ZEPHIR_INIT_NVAR(&_101$$42);
				ZEPHIR_INIT_NVAR(&_102$$42);
				ZVAL_STRING(&_102$$42, "");
				zephir_preg_match(&_101$$42, &chunkPattern$$33, &_102$$42, &_100$$42, 0, NULL, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_101$$42)) {
					zephir_array_update_zval(&combinedRegexDisabled, &method, &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					break;
				}
				zephir_array_append(&chunkedPatterns$$33, &chunkPattern$$33, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2663);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&chunkedMarkMaps$$33, &chunkSliceMap$$33, PH_SEPARATE, "phalcon/Mvc/Router.zep", 2664);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_103$$42);
				zephir_add_zval_long(&_103$$42, &chunkOffset$$33, 10);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&chunkOffset$$33, &_103$$42);
			}
			_104$$33 = zephir_array_isset_value(&combinedRegexDisabled, &method);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_104$$33) {
				continue;
			}
			zephir_array_update_zval(&combinedRegexByMethod, &method, &chunkedPatterns$$33, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&combinedRegexMarkMap, &method, &chunkedMarkMaps$$33, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "methodRoutes"), 295, &methodRoutes);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "candidatesByMethod"), 296, &candidatesByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "routeMeta"), 298, &routeMeta);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "staticByMethod"), 297, &staticByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "staticShadowedByMethod"), 299, &staticShadowedByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "hostnameByMethod"), 300, &hostnameByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[14], "hostnameLessByMethod"), 301, &hostnameLessByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "combinedRegexByMethod"), 302, &combinedRegexByMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "combinedRegexMarkMap"), 304, &combinedRegexMarkMap);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "combinedRegexDisabled"), 303, &combinedRegexDisabled);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "methodRoutesDirty"), 294, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "methodRoutesDirty"), 294, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Checks if a regular expression body has a "|" outside a group. The
 * check skips escaped characters and character classes.
 */
PHP_METHOD(Phalcon_Mvc_Router, hasTopLevelAlternation)
{
	zend_long _0;
	zend_long classLength, depth;
	zend_bool classNegated, escaped, inClass, _1$$7, _2$$7, _3$$7, _4$$3;
	char ch = 0;
	zval body_zv;
	zend_string *body = NULL;

	ZVAL_UNDEF(&body_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(body)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&body_zv, body);
	classNegated = 0;
	escaped = 0;
	inClass = 0;
	classLength = 0;
	depth = 0;
	for (_0 = 0; _0 < Z_STRLEN_P(&body_zv); _0++) {
		ch = ZEPHIR_STRING_OFFSET(&body_zv, _0);
		if (escaped) {
			escaped = 0;
			if (inClass) {
				classLength++;
			}
			continue;
		}
		if (ch == '\\') {
			escaped = 1;
			continue;
		}
		if (inClass) {
			_1$$7 = ch == '^';
			if (_1$$7) {
				_1$$7 = classLength == 0;
			}
			_2$$7 = _1$$7;
			if (_2$$7) {
				_2$$7 = !classNegated;
			}
			if (_2$$7) {
				classNegated = 1;
			} else {
				_3$$7 = ch == ']';
				if (_3$$7) {
					_3$$7 = classLength > 0;
				}
				if (_3$$7) {
					inClass = 0;
				} else {
					classLength++;
				}
			}
			continue;
		}
		if (ch == '[') {
			inClass = 1;
			classLength = 0;
			classNegated = 0;
		} else if (ch == '(') {
			depth++;
		} else if (ch == ')') {
			depth--;
		} else {
			_4$$3 = ch == '|';
			if (_4$$3) {
				_4$$3 = depth == 0;
			}
			if (_4$$3) {
				RETURN_BOOL(1);
			}
		}
	}
	RETURN_BOOL(0);
}

/**
 * Closes an open file pointer
 *
 * @link https://php.net/manual/en/function.fclose.php
 *
 * @param resource $handle
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFclose)
{
	zval *handle, handle_sub;

	ZVAL_UNDEF(&handle_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handle)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handle);
	RETURN_BOOL(zephir_fclose(handle));
}

/**
 * Gets line from file pointer and parse for CSV fields
 *
 * @param resource $stream
 * @param int      $length
 * @param string   $separator
 * @param string   $enclosure
 * @param string   $escape
 *
 * @return array<array-key, mixed>|false
 *
 * @link https://php.net/manual/en/function.fgetcsv.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFgetCsv)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *separator = NULL;
	zend_long length = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *stream, stream_sub, *length_param = NULL, separator_zv, *enclosure = NULL, enclosure_sub, *escape = NULL, escape_sub, __$null, _0;

	ZVAL_UNDEF(&stream_sub);
	ZVAL_UNDEF(&separator_zv);
	ZVAL_UNDEF(&enclosure_sub);
	ZVAL_UNDEF(&escape_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 5)
		Z_PARAM_ZVAL(stream)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(length)
		Z_PARAM_STR(separator)
		Z_PARAM_ZVAL_OR_NULL(enclosure)
		Z_PARAM_ZVAL_OR_NULL(escape)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	stream = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 1) {
		length_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 3) {
		enclosure = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		escape = ZEND_CALL_ARG(execute_data, 5);
	}
	if (!separator) {
		separator = ZEPHIR_INTERNED(_zephir_interned[0], ",");
		ZVAL_STR(&separator_zv, separator);
	} else {
		zephir_memory_observe(&separator_zv);
	ZVAL_STR_COPY(&separator_zv, separator);
	}
	if (!enclosure) {
		enclosure = &enclosure_sub;
		ZEPHIR_CPY_WRT(enclosure, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(enclosure);
	}
	if (!escape) {
		escape = &escape_sub;
		ZEPHIR_CPY_WRT(escape, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(escape);
	}
	if (Z_TYPE_P(enclosure) == IS_NULL) {
		ZEPHIR_INIT_NVAR(enclosure);
		ZVAL_STRING(enclosure, "\"");
	}
	if (Z_TYPE_P(escape) == IS_NULL) {
		ZEPHIR_INIT_NVAR(escape);
		ZVAL_STRING(escape, "\\");
	}
	ZVAL_LONG(&_0, length);
	ZEPHIR_RETURN_CALL_FUNCTION("fgetcsv", NULL, 44, stream, &_0, &separator_zv, enclosure, escape);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.file-exists.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFileExists)
{
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&filename_zv, filename);
	RETURN_BOOL((zephir_file_exists(&filename_zv) == SUCCESS));
}

/**
 * @param string        $filename
 * @param bool          $useIncludePath
 * @param resource|null $context
 * @param int           $offset
 * @param int|null      $length
 *
 * @return false|string
 *
 * @link https://php.net/manual/en/function.file-get-contents.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFileGetContents)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_2 = NULL;
	zend_long offset = 0, length = 0, ZEPHIR_LAST_CALL_STATUS;
	zend_bool useIncludePath = 0;
	zval filename_zv, *useIncludePath_param = NULL, *context = NULL, context_sub, *offset_param = NULL, *length_param = NULL, __$null, _0$$3, _1$$3, _3, _4, _5;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 5)
		Z_PARAM_STR(filename)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(useIncludePath)
		Z_PARAM_ZVAL_OR_NULL(context)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG_OR_NULL(length, is_null_true)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		useIncludePath_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		context = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		offset_param = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		length_param = ZEND_CALL_ARG(execute_data, 5);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	if (0 == (length != 0)) {
		ZVAL_BOOL(&_0$$3, (useIncludePath ? 1 : 0));
		ZVAL_LONG(&_1$$3, offset);
		ZEPHIR_RETURN_CALL_FUNCTION("file_get_contents", &_2, 45, &filename_zv, &_0$$3, context, &_1$$3);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZVAL_BOOL(&_3, (useIncludePath ? 1 : 0));
	ZVAL_LONG(&_4, offset);
	ZVAL_LONG(&_5, length);
	ZEPHIR_RETURN_CALL_FUNCTION("file_get_contents", &_2, 45, &filename_zv, &_3, context, &_4, &_5);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string   $filename
 * @param mixed    $data
 * @param int      $flags
 * @param resource $context
 *
 * @return false|int
 *
 * @link https://php.net/manual/en/function.file-put-contents.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFilePutContents)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long flags = 0, ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv, *data, data_sub, *flags_param = NULL, *context = NULL, context_sub, __$null, _0;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&data_sub);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_STR(filename)
		Z_PARAM_ZVAL(data)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(flags)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	data = ZEND_CALL_ARG(execute_data, 2);
	if (ZEND_NUM_ARGS() > 2) {
		flags_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_LONG(&_0, flags);
	ZEPHIR_RETURN_CALL_FUNCTION("file_put_contents", NULL, 46, &filename_zv, data, &_0, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string        $filename
 * @param string        $mode
 * @param bool          $useIncludePath
 * @param resource|null $context
 *
 * @return resource|false
 *
 * @link https://php.net/manual/en/function.fopen.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFopen)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool useIncludePath = 0;
	zval filename_zv, mode_zv, *useIncludePath_param = NULL, *context = NULL, context_sub, __$null, _0;
	zend_string *filename = NULL, *mode = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&mode_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_STR(filename)
		Z_PARAM_STR(mode)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(useIncludePath)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		useIncludePath_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	zephir_memory_observe(&mode_zv);
	ZVAL_STR_COPY(&mode_zv, mode);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_BOOL(&_0, (useIncludePath ? 1 : 0));
	ZEPHIR_RETURN_CALL_FUNCTION("fopen", NULL, 47, &filename_zv, &mode_zv, &_0, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Binary-safe file write
 *
 * @link https://php.net/manual/en/function.fwrite.php
 *
 * @param resource $handle
 * @param string   $data
 * @param int|null $length
 *
 * @return false|int
 */
PHP_METHOD(Phalcon_Mvc_Router, phpFwrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_1 = NULL;
	zend_long length = 0, ZEPHIR_LAST_CALL_STATUS;
	zend_string *data = NULL;
	zval *handle, handle_sub, data_zv, *length_param = NULL, _0;

	ZVAL_UNDEF(&handle_sub);
	ZVAL_UNDEF(&data_zv);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_ZVAL(handle)
		Z_PARAM_STR(data)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(length, is_null_true)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handle = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		length_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&data_zv);
	ZVAL_STR_COPY(&data_zv, data);
	if (0 == (length != 0)) {
		zephir_fwrite(return_value, handle, &data_zv);
		RETURN_MM();
	}
	ZVAL_LONG(&_0, length);
	ZEPHIR_RETURN_CALL_FUNCTION("fwrite", &_1, 48, handle, &data_zv, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Tells whether the filename is a directory
 *
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.is-dir.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpIsDir)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	ZEPHIR_RETURN_CALL_FUNCTION("is_dir", NULL, 49, &filename_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Tells whether the filename is writable
 *
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.is-writable.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpIsWritable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	ZEPHIR_RETURN_CALL_FUNCTION("is_writable", NULL, 50, &filename_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Makes a directory
 *
 * @param string        $directory
 * @param int           $permissions
 * @param bool          $recursive
 * @param resource|null $context
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.mkdir.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpMkdir)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool recursive = 0;
	zend_long permissions = 0777, ZEPHIR_LAST_CALL_STATUS;
	zval directory_zv, *permissions_param = NULL, *recursive_param = NULL, *context = NULL, context_sub, __$null, _0, _1;
	zend_string *directory = NULL;

	ZVAL_UNDEF(&directory_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(directory)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(permissions)
		Z_PARAM_BOOL(recursive)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		permissions_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		recursive_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&directory_zv);
	ZVAL_STR_COPY(&directory_zv, directory);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_LONG(&_0, permissions);
	ZVAL_BOOL(&_1, (recursive ? 1 : 0));
	ZEPHIR_RETURN_CALL_FUNCTION("mkdir", NULL, 51, &directory_zv, &_0, &_1, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string        $filename
 * @param resource|null $context
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.unlink.php
 */
PHP_METHOD(Phalcon_Mvc_Router, phpUnlink)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv, *context = NULL, context_sub, __$null;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(filename)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		context = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZEPHIR_RETURN_CALL_FUNCTION("unlink", NULL, 52, &filename_zv, context);
	zephir_check_call_status();
	RETURN_MM();
}

