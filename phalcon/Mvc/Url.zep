
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc;

use Phalcon\Contracts\Mvc\MvcTypes;
use Phalcon\Di\AbstractInjectionAware;
use Phalcon\Di\DiInterface;
use Phalcon\Mvc\Router\RouteInterface;
use Phalcon\Mvc\RouterInterface;
use Phalcon\Mvc\Url\Exception;
use Phalcon\Mvc\Url\Exceptions\MissingRouteName;
use Phalcon\Mvc\Url\Exceptions\RouteNotFound;
use Phalcon\Mvc\Url\Exceptions\RouterServiceUnavailable;
use Phalcon\Mvc\Url\UrlInterface;
use Phalcon\Support\Helper\Str\ReduceSlashes;

/**
 * This component helps in the generation of: URIs, URLs and Paths
 *
 *```php
 * // Generate a URL appending the URI to the base URI
 * echo $url->get("products/edit/1");
 *
 * // Generate a URL for a predefined route
 * echo $url->get(
 *     [
 *         "for"   => "blog-post",
 *         "title" => "some-cool-stuff",
 *         "year"  => "2012",
 *     ]
 * );
 *```
 *
 * @phpstan-import-type mvc_router_paths from MvcTypes
 * @phpstan-import-type mvc_router_reversed_paths from MvcTypes
 */
class Url extends AbstractInjectionAware implements UrlInterface
{
    /**
     * @var string | null
     */
    protected basePath = null;

    /**
     * @var string | null
     */
    protected baseUri = null;

    protected ?<RouterInterface> router = null;

    /**
     * @var string | null
     */
    protected staticBaseUri = null;

    public function __construct(<RouterInterface> router = null)
    {
        let this->router = router;
    }

    /**
     * Generates a URL
     *
     *```php
     * // Generate a URL appending the URI to the base URI
     * echo $url->get("products/edit/1");
     *
     * // Generate a URL for a predefined route
     * echo $url->get(
     *     [
     *         "for"   => "blog-post",
     *         "title" => "some-cool-stuff",
     *         "year"  => "2015",
     *     ]
     * );
     *
     * // Generate a URL with GET arguments (/show/products?id=1&name=Carrots)
     * echo $url->get(
     *     "show/products",
     *     [
     *         "id"   => 1,
     *         "name" => "Carrots",
     *     ]
     * );
     *
     * // A URI that already carries a scheme is detected as remote and is
     * // returned untouched. The third parameter is only honored when it is
     * // explicitly true - a false reads the same as leaving it out.
     * echo $url->get(
     *     "https://phalcon.io/",
     *     null,
     *     false
     * );
     *
     * // Override existing query string keys instead of appending duplicates.
     * // Without the fifth argument: "http://example.com?page=1&page=5".
     * // With it set to true:        "http://example.com?page=5".
     * echo $url->get(
     *     "http://example.com?page=1",
     *     ["page" => 5],
     *     null,
     *     null,
     *     true
     * );
     *```
     *
     * @param array|string uri = [
     *     'for' => '',
     * ]
     */
    public function get(
        var uri = null,
        var arguments = null,
        bool local = null,
        var baseUri = null,
        bool replaceArgs = false
    ) -> string {
        string strUri;
        var container, existing, hostname, queryPos, queryString,
            router, routeName, route;

        if local == null {
            if typeof uri == "string" && (memstr(uri, "//") || memstr(uri, ":")) {
                if preg_match("#^((//)|([a-z0-9]+://)|([a-z0-9]+:))#i", uri) {
                    let local = false;
                } else {
                    let local = true;
                }
            } else {
                let local = true;
            }
        }

        if typeof baseUri != "string" {
            let baseUri = this->getBaseUri();
        }

        if typeof uri == "array" {
            if unlikely !fetch routeName, uri["for"] {
                throw new MissingRouteName();
            }

            let router = this->router;

            /**
             * Check if the router has not previously set
             */
            if unlikely !router {
                let container = <DiInterface> this->container;

                if unlikely typeof container != "object" {
                    throw new RouterServiceUnavailable();
                }

                if unlikely !container->has("router") {
                    throw new RouterServiceUnavailable();
                }

                let router       = <RouterInterface> container->getShared("router"),
                    this->router = router;
            }

            /**
             * Every route is uniquely differenced by a name
             */
            let route = <RouteInterface> router->getRouteByName(routeName);

            if unlikely typeof route != "object" {
                throw new RouteNotFound(routeName);
            }

            /**
             * Replace the patterns by its variables
             */
            let uri = phalcon_replace_paths(
                route->getPattern(),
                route->getReversedPaths(),
                uri
            );

            /**
             * If the route has a hostname restriction, prepend it as a
             * protocol-relative URL so the generated link works under
             * both HTTP and HTTPS. The baseUri is not prepended in this
             * case because the hostname already provides the authority.
             */
            let hostname = route->getHostname();

            if hostname !== null && hostname !== "" {
                if substr(uri, 0, 1) !== "/" {
                    let uri = "//" . hostname . "/" . uri;
                } else {
                    let uri = "//" . hostname . uri;
                }

                let local = false;
            }
        }

        if local {
            let strUri = (string) uri;
            let uri = (new ReduceSlashes())->__invoke(baseUri . strUri);

            /**
             * A base URI such as "//cdn.example.com/" has no scheme, and its
             * two leading slashes are not a duplicate
             */
            if preg_match("#^//[^/]#", baseUri) {
                let uri = "/" . uri;
            }
        }

        if arguments {
            let queryPos = strpos(uri, "?");

            if replaceArgs && queryPos !== false {
                let existing = [];

                parse_str(
                    (string) substr(uri, queryPos + 1),
                    existing
                );

                let arguments = array_merge(existing, (array) arguments),
                    uri  = (string) substr(uri, 0, queryPos);

                let queryPos = false;
            }

            let queryString = http_build_query(arguments);

            if typeof queryString == "string" && strlen(queryString) {
                if queryPos !== false {
                    let uri .= "&" . queryString;
                } else {
                    let uri .= "?" . queryString;
                }
            }
        }

        return uri;
    }

    /**
     * Returns the base path
     */
    public function getBasePath() -> string | null
    {
        return this->basePath;
    }

    /**
     * Returns the prefix for all the generated urls. By default /
     */
    public function getBaseUri() -> string
    {
        var baseUri, uri;

        let baseUri = this->baseUri;

        if baseUri === null {
            let uri = this->getScriptDirectory();

            if !uri {
                let baseUri = "/";
            } else {
                let baseUri = "/" . uri ."/";
            }

            let this->baseUri = baseUri;
        }

        return baseUri;
    }

    /**
     * Generates a URL for a static resource
     *
     *```php
     * // Generate a URL for a static resource
     * echo $url->getStatic("img/logo.png");
     *
     * // Generate a URL for a static predefined route
     * echo $url->getStatic(
     *     [
     *         "for" => "logo-cdn",
     *     ]
     * );
     *```
     *
     * @param array|string uri = [
     *     'for' => ''
     * ]
     */
    public function getStatic(var uri = null) -> string
    {
        return this->get(
            uri,
            null,
            null,
            this->getStaticBaseUri()
        );
    }

    /**
     * Returns the prefix for all the generated static urls. By default /
     */
    public function getStaticBaseUri() -> string
    {
        if this->staticBaseUri !== null {
            return this->staticBaseUri;
        }

        return this->getBaseUri();
    }

    /**
     * Generates a local path
     */
    public function path(string path = null) -> string
    {
        return this->basePath . path;
    }

    /**
     * Sets a base path for all the generated paths
     *
     *```php
     * $url->setBasePath("/var/www/htdocs/");
     *```
     */
    public function setBasePath(string basePath) -> <UrlInterface>
    {
        let this->basePath = basePath;

        return this;
    }

    /**
     * Sets a prefix for all the URIs to be generated
     *
     *```php
     * $url->setBaseUri("/invo/");
     *
     * $url->setBaseUri("/invo/index.php/");
     *```
     */
    public function setBaseUri(string baseUri) -> <UrlInterface>
    {
        let this->baseUri = baseUri;

        if this->staticBaseUri === null {
            let this->staticBaseUri = baseUri;
        }

        return this;
    }

    /**
     * Sets a prefix for all static URLs generated
     *
     *```php
     * $url->setStaticBaseUri("/invo/");
     *```
     */
    public function setStaticBaseUri(string staticBaseUri) -> <UrlInterface>
    {
        let this->staticBaseUri = staticBaseUri;

        return this;
    }

    /**
     * Returns the name of the directory of the script. Some servers put the
     * rest of the address, which the client writes, after the file name.
     */
    private function getScriptDirectory() -> string
    {
        var directory, file, name, path, position;

        if !fetch name, _SERVER["SCRIPT_NAME"] {
            return "";
        }

        if !fetch file, _SERVER["SCRIPT_FILENAME"] {
            return "";
        }

        let file     = basename(file),
            position = strpos(name . "/", "/" . file . "/");

        if file === "" || position === false {
            return "";
        }

        let path      = substr(name, 0, position + 1),
            directory = phalcon_get_uri(path);

        return directory;
    }
}
