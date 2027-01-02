
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Http;

use Phalcon\Contracts\Http\AttributeRequest;
use Phalcon\Contracts\Http\HttpTypes;
use Phalcon\Di\AbstractInjectionAware;
use Phalcon\Di\DiInterface;
use Phalcon\Events\ManagerInterface;
use Phalcon\Events\Traits\EventsAwareTrait;
use Phalcon\Filter\FilterInterface;
use Phalcon\Http\Message\RequestMethodInterface;
use Phalcon\Http\Request\Bag\AttributeBag;
use Phalcon\Http\Request\Exception;
use Phalcon\Http\Request\Exceptions\FilterServiceUnavailable;
use Phalcon\Http\Request\Exceptions\InvalidHost;
use Phalcon\Http\Request\Exceptions\InvalidHttpMethod;
use Phalcon\Http\Request\Exceptions\MissingFilters;
use Phalcon\Http\Request\Exceptions\SanitizerNotFound;
use Phalcon\Http\Request\File;
use Phalcon\Http\Request\FileInterface;
use Phalcon\Support\Helper\Json\Decode;
use Phalcon\Traits\Php\FileTrait;
use stdClass;

/**
 * Encapsulates request information for easy and secure access from application
 * controllers.
 *
 * The request object is a simple value object that is passed between the
 * dispatcher and controller classes. It packages the HTTP request environment.
 *
 *```php
 * use Phalcon\Http\Request;
 *
 * $request = new Request();
 *
 * if ($request->isPost() && $request->isAjax()) {
 *     echo "Request was made using POST and AJAX";
 * }
 *
 * // Retrieve SERVER variables
 * $request->getServer("HTTP_HOST");
 *
 * // GET, POST, PUT, DELETE, HEAD, OPTIONS, PATCH, PURGE, TRACE, CONNECT
 * $request->getMethod();
 *
 * // An array of languages the client accepts
 * $request->getLanguages();
 *```
 *
 * @phpstan-import-type http_basic_auth from HttpTypes
 * @phpstan-import-type http_digest_auth from HttpTypes
 * @phpstan-import-type http_form_data from HttpTypes
 * @phpstan-import-type http_parameter_filters from HttpTypes
 * @phpstan-import-type http_php_files from HttpTypes
 * @phpstan-import-type http_quality_part from HttpTypes
 * @phpstan-import-type http_request_headers from HttpTypes
 * @phpstan-import-type http_smooth_file from HttpTypes
 * @phpstan-import-type http_uploaded_file from HttpTypes
 * @phpstan-import-type http_uploaded_files from HttpTypes
 */
class Request extends AbstractInjectionAware implements RequestInterface, RequestMethodInterface, AttributeRequest
{
    use EventsAwareTrait;
    use FileTrait;

    protected ?<AttributeBag> attributes = null;
    protected ?<FilterInterface> filterService = null;
    protected bool methodOverride = false;
    /**
     * @var array|null
     *
     * @phpstan-var http_form_data|null
     */
    protected postCache = null;
    /**
     * @var array
     */
    protected queryFilters = [];
    protected string rawBody = "";
    protected bool strictHostCheck = false;
    /**
     * @var array
     */
    protected trustedProxies = [];
    protected string trustedProxyHeader = "";

    /**
     * Gets a variable from the $_REQUEST superglobal applying filters if
     * needed. If no parameters are given the $_REQUEST superglobal is returned
     *
     *```php
     * // Returns value from $_REQUEST["user_email"] without sanitizing
     * $userEmail = $request->get("user_email");
     *
     * // Returns value from $_REQUEST["user_email"] with sanitizing
     * $userEmail = $request->get("user_email", "email");
     *```
     *
     * @todo check the filters
     */
    public function get(
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getHelper(
            _REQUEST,
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets an array with mime/types and their quality accepted by the
     * browser/client from _SERVER["HTTP_ACCEPT"]
     *
     * @phpstan-return list<http_quality_part>
     */
    public function getAcceptableContent() -> array
    {
        return this->getQualityHeader("HTTP_ACCEPT", "accept");
    }

    /**
     * Returns the request attributes bag. Attributes are arbitrary,
     * application-defined values attached to the request during its
     * lifecycle (router, dispatcher, security components etc.). The bag
     * is created empty on first access and the same instance is returned
     * on every subsequent call.
     *
     *```php
     * $request->getAttributes()->set("user", $user);
     *
     * $user = $request->getAttributes()->get("user");
     *```
     */
    public function getAttributes() -> <AttributeBag>
    {
        if null === this->attributes {
            let this->attributes = new AttributeBag();
        }

        return this->attributes;
    }

    /**
     * Gets auth info accepted by the browser/client from
     * $_SERVER["PHP_AUTH_USER"]
     *
     * @phpstan-return http_basic_auth|null
     */
    public function getBasicAuth() -> array | null
    {
        var password, server, username;

        let server = _SERVER;

        if !fetch username, server["PHP_AUTH_USER"] {
            return null;
        }

        if !fetch password, server["PHP_AUTH_PW"] {
            let password = null;
        }

        return [
            "username": username,
            "password": password
        ];
    }

    /**
     * Gets best mime/type accepted by the browser/client from
     * _SERVER["HTTP_ACCEPT"]
     */
    public function getBestAccept() -> string
    {
        return this->getBestQuality(this->getAcceptableContent(), "accept");
    }

    /**
     * Gets best charset accepted by the browser/client from
     * _SERVER["HTTP_ACCEPT_CHARSET"]
     */
    public function getBestCharset() -> string
    {
        return this->getBestQuality(this->getClientCharsets(), "charset");
    }

    /**
     * Gets the best language accepted by the browser/client from
     * _SERVER["HTTP_ACCEPT_LANGUAGE"]
     */
    public function getBestLanguage() -> string
    {
        return this->getBestQuality(this->getLanguages(), "language");
    }

    /**
     * Gets most possible client IP Address. This method searches in
     * `$_SERVER["REMOTE_ADDR"]` and optionally in
     * `$_SERVER["HTTP_X_FORWARDED_FOR"]` and returns the first non-private or non-reserved IP address
     *
     * The user provided trusted header takes priority before checking X-Forwarded-For header.
     *
     * Using trusted proxies list, user has to provide a trusted list of proxy IPs
     * ```
     * $request
     *     ->setTrustedProxies($trustedProxies)
     *     ->getClientAddress(true);
     * ```
     * Using user provided trusted header, header should only ever contain 1 IP address, eg. HTTP_CLIENT_IP
     * ```
     * $request
     *     ->setTrustedProxyHeader('HTTP_CLIENT_IP')
     *     ->setTrustedProxies($trustedProxies)
     *     ->getClientAddress(true);
     * ```
     */
    public function getClientAddress(bool trustForwardedHeader = false) -> bool | string
    {
        var server, address, trustedProxyHeaderIp,
            forwarded, forwardedIps, reverseForwardedIps, forwardedIp,
            filteredIp;

        let server = _SERVER;

        fetch address, server["REMOTE_ADDR"];

        if !is_string(address) {
            return false;
        }

        // if trustForwardedHeader == true, the $address is deemed a proxy IP, or we get it from a trusted header
        if trustForwardedHeader {
            // if $this->trustedProxies is not empty, we verify if the REMOTE_ADDR is a trusted proxy,
            // and if not, we do not read the proxy headers, return REMOTE_ADDR directly
            if !empty(this->trustedProxies) && !this->isProxyTrusted(address) {
                return address;
            }
            // If trustedProxyHeader is not empty, it takes priority before we check for X-Forwarded-For.
            // The client can write X-Forwarded-For, so it does not replace a value that is not an address
            if this->trustedProxyHeader !== "" {
                if fetch trustedProxyHeaderIp, server[this->trustedProxyHeader] {
                    let trustedProxyHeaderIp = filter_var(trustedProxyHeaderIp, FILTER_VALIDATE_IP);
                    if trustedProxyHeaderIp === false {
                        return address;
                    }

                    return trustedProxyHeaderIp;
                }
            }
            // if either trustedProxies are empty or we trust the proxy, parse the header HTTP_X_FORWARDED_FOR
            fetch forwarded, server["HTTP_X_FORWARDED_FOR"];
            if !empty(forwarded) {
                // X-Forwarded-For contains ips, we continue parsing the header
                let forwardedIps        = array_map("trim", explode(",", forwarded));
                let reverseForwardedIps = array_reverse(forwardedIps);
                for forwardedIp in reverseForwardedIps {
                    // skip if the IP is one of our own trusted proxy
                    if !empty(this->trustedProxies) && this->isProxyTrusted(forwardedIp) {
                        continue;
                    }

                    // return the first public, non-private and non-reserved IP
                    let filteredIp = this->isValidPublicIp(forwardedIp);
                    if filteredIp {
                        return filteredIp;
                    }
                }
            }
        }

        return address;
    }

    /**
     * Gets a charsets array and their quality accepted by the browser/client
     * from _SERVER["HTTP_ACCEPT_CHARSET"]
     *
     * @phpstan-return list<http_quality_part>
     */
    public function getClientCharsets() -> array
    {
        return this->getQualityHeader("HTTP_ACCEPT_CHARSET", "charset");
    }

    /**
     * Gets content type which request has been made
     */
    public function getContentType() -> string | null
    {
        var contentType, server;

        let server = _SERVER;

        if !fetch contentType, server["CONTENT_TYPE"] {
            return null;
        }

        return contentType;
    }

    /**
     * Gets auth info accepted by the browser/client from
     * $_SERVER["PHP_AUTH_DIGEST"]
     *
     * @phpstan-return http_digest_auth
     */
    public function getDigestAuth() -> array
    {
        var digest, matches, match, server;
        array auth = [];

        let server = _SERVER;

        if fetch digest, server["PHP_AUTH_DIGEST"] {
            let matches = [];

            if (
                !preg_match_all(
                    "#(\\w+)=(['\"]?)([^'\" ,]+)\\2#",
                    digest,
                    matches,
                    2
                )
            ) {
                return auth;
            }

            for match in matches {
                let auth[match[1]] = match[3];
            }
        }

        return auth;
    }

    /**
     * Gets filtered data
     */
    public function getFilteredData(
        string methodKey,
        string method,
        string name = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        var filters;

        if !fetch filters, this->queryFilters[methodKey][name] {
            let filters = [];
        }

        return this->{method}(
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Retrieves a patch value always sanitized with the preset filters
     */
    public function getFilteredPatch(
        string name = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getFilteredData(
            self::METHOD_PATCH,
            "getPatch",
            name,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Retrieves a post value always sanitized with the preset filters
     */
    public function getFilteredPost(
        string name = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getFilteredData(
            self::METHOD_POST,
            "getPost",
            name,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Retrieves a put value always sanitized with the preset filters
     */
    public function getFilteredPut(
        string name = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getFilteredData(
            self::METHOD_PUT,
            "getPut",
            name,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Retrieves a query/get value always sanitized with the preset filters
     */
    public function getFilteredQuery(
        string name = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getFilteredData(
            self::METHOD_GET,
            "getQuery",
            name,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets HTTP header from request data
     */
    public function getHeader(string header) -> string
    {
        var value, name, server;

        let name = strtoupper(
            strtr(header, "-", "_")
        );

        let server = _SERVER;

        if fetch value, server[name] {
            return value;
        }

        if fetch value, server["HTTP_" . name] {
            return value;
        }

        return "";
    }

    /**
     * Returns the available headers in the request
     *
     * ```php
     * $_SERVER = [
     *     "PHP_AUTH_USER" => "phalcon",
     *     "PHP_AUTH_PW"   => "secret",
     * ];
     *
     * $headers = $request->getHeaders();
     *
     * echo $headers["Authorization"]; // Basic cGhhbGNvbjpzZWNyZXQ=
     * ```
     *
     * @phpstan-return http_request_headers
     */
    public function getHeaders() -> array
    {
        var name, value, authHeaders, server;

        array headers = [];

        array contentHeaders = [
            "CONTENT_TYPE":   true,
            "CONTENT_LENGTH": true,
            "CONTENT_MD5":    true
        ];

        let server = _SERVER;

        for name, value in server {
            // Note: The starts_with uses case insensitive search here
            if starts_with(name, "HTTP_") {
                let name = ucwords(
                    strtolower(
                        str_replace(
                            "_",
                            " ",
                            substr(name, 5)
                        )
                    )
                );

                let name = str_replace(" ", "-", name);

                let headers[name] = value;

                continue;
            }

            // The "CONTENT_" headers are not prefixed with "HTTP_".
            let name = strtoupper(name);

            if isset contentHeaders[name] {
                let name = ucwords(
                    strtolower(
                        str_replace("_", " ", name)
                    )
                );

                let name = str_replace(" ", "-", name);

                let headers[name] = value;
            }
        }

        let authHeaders = this->resolveAuthorizationHeaders();

        // Protect for future (child classes) changes
        let headers = array_merge(headers, authHeaders);

        return headers;
    }

    /**
     * Gets host name used by the request.
     *
     * `Request::getHttpHost` trying to find host name in following order:
     *
     * - `$_SERVER["HTTP_HOST"]`
     * - `$_SERVER["SERVER_NAME"]`
     * - `$_SERVER["SERVER_ADDR"]`
     *
     * Optionally `Request::getHttpHost` validates and clean host name.
     * The `Request::$strictHostCheck` can be used to validate host name.
     *
     * Note: validation and cleaning have a negative performance impact because
     * they use regular expressions.
     *
     * ```php
     * use Phalcon\Http\Request;
     *
     * $request = new Request;
     *
     * $_SERVER["HTTP_HOST"] = "example.com";
     * $request->getHttpHost(); // example.com
     *
     * $_SERVER["HTTP_HOST"] = "example.com:8080";
     * $request->getHttpHost(); // example.com:8080
     *
     * $request->setStrictHostCheck(true);
     * $_SERVER["HTTP_HOST"] = "ex=am~ple.com";
     * $request->getHttpHost(); // UnexpectedValueException
     *
     * $_SERVER["HTTP_HOST"] = "ExAmPlE.com";
     * $request->getHttpHost(); // example.com
     * ```
     */
    public function getHttpHost() -> string
    {
        var host, strict, cleanHost;

        let strict = this->strictHostCheck;

        /**
         * Get the server name from $_SERVER["HTTP_HOST"]
         */
        let host = this->getServer("HTTP_HOST");

        if !host {
            /**
             * Get the server name from $_SERVER["SERVER_NAME"]
             */
            let host = this->getServer("SERVER_NAME");
            if !host {
                /**
                 * Get the server address from $_SERVER["SERVER_ADDR"]
                 */
                let host = this->getServer("SERVER_ADDR");
            }
        }

        if host && strict {
            /**
             * Cleanup. Force lowercase as per RFC 952/2181
             */
            let cleanHost = strtolower(
                trim(host)
            );

            if memstr(cleanHost, ":") {
                let cleanHost = preg_replace("/:[[:digit:]]+$/", "", cleanHost);
            }

            /**
             * Host may contain only the ASCII letters 'a' through 'z'
             * (in a case-insensitive manner), the digits '0' through '9', and
             * the hyphen ('-') as per RFC 952/2181
             */
            if unlikely ("" !== preg_replace("/[a-z0-9-]+\.?/", "", cleanHost)) {
                throw new InvalidHost(host);
            }
        } else {
            let cleanHost = host;
        }

        return (string) cleanHost;
    }

    /**
     * Return the HTTP method parameter override flag
     *
     * @return bool
     */
    public function getHttpMethodParameterOverride() -> bool
    {
        return this->methodOverride;
    }

    /**
     * Gets web page that refers active request. ie: http://www.google.com
     */
    public function getHTTPReferer() -> string
    {
        var httpReferer, server;

        let server = _SERVER;

        if !fetch httpReferer, server["HTTP_REFERER"] {
            return "";
        }

        return httpReferer;
    }

    /**
     * Gets decoded JSON HTTP raw request body
     *
     * @phpstan-return array<array-key, mixed>|bool|stdClass
     */
    public function getJsonRawBody(bool associative = false) -> array | bool | <\stdClass>
    {
        var rawBody;

        let rawBody = this->getRawBody();

        if typeof rawBody != "string" {
            return false;
        }

        if rawBody == "" {
            let rawBody = "{}";
        }

        return (new Decode())->__invoke(rawBody, associative);
    }

    /**
     * Gets languages array and their quality accepted by the browser/client
     * from _SERVER["HTTP_ACCEPT_LANGUAGE"]
     *
     * @phpstan-return list<http_quality_part>
     */
    public function getLanguages() -> array
    {
        return this->getQualityHeader("HTTP_ACCEPT_LANGUAGE", "language");
    }

    /**
     * Gets HTTP method which request has been made
     *
     * If the X-HTTP-Method-Override header is set, and if the method is a POST,
     * then it is used to determine the "real" intended HTTP method.
     *
     * The _method request parameter can also be used to determine the HTTP
     * method, but only if setHttpMethodParameterOverride(true) has been called.
     *
     * The method is always an uppercased string.
     */
    public function getMethod() -> string
    {
        var overridedMethod, spoofedMethod, requestMethod;
        string returnMethod = "";

        /**
         * Read the key from the superglobal directly, with no copy of the
         * array.
         */
        if likely fetch requestMethod, _SERVER["REQUEST_METHOD"] {
            let returnMethod = strtoupper(requestMethod);
        } else {
            return self::METHOD_GET;
        }

        if self::METHOD_POST === returnMethod {
            let overridedMethod = this->getHeader("X-HTTP-METHOD-OVERRIDE");

            if !empty overridedMethod {
                let returnMethod = strtoupper(overridedMethod);
            } elseif this->methodOverride {
                if fetch spoofedMethod, _REQUEST["_method"] {
                    let returnMethod = strtoupper(spoofedMethod);
                }
            }
        }

        if !this->isValidHttpMethod(returnMethod) {
            return self::METHOD_GET;
        }

        return returnMethod;
    }

    /**
     * Gets a variable from put request
     *
     *```php
     * // Returns value from $_PATCH["user_email"] without sanitizing
     * $userEmail = $request->getPatch("user_email");
     *
     * // Returns value from $_PATCH["user_email"] with sanitizing
     * $userEmail = $request->getPatch("user_email", "email");
     *```
     */
    public function getPatch(
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        let this->postCache = this->getPostData(this->postCache);

        return this->getHelper(
            this->postCache,
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets information about the port on which the request is made.
     */
    public function getPort() -> int
    {
        var host, pos;

        /**
         * Get the server name from $_SERVER["HTTP_HOST"]
         */
        let host = this->getServer("HTTP_HOST");

        if !host {
            return (int) this->getServer("SERVER_PORT");
        }

        if memstr(host, ":") {
            let pos = strrpos(host, ":");

            if false !== pos {
                return (int) substr(host, pos + 1);
            }
        }

        return "https" === this->getScheme() ? 443 : 80;
    }

    /**
     * Gets a variable from the $_POST superglobal applying filters if needed
     * If no parameters are given the $_POST superglobal is returned
     *
     *```php
     * // Returns value from $_POST["user_email"] without sanitizing
     * $userEmail = $request->getPost("user_email");
     *
     * // Returns value from $_POST["user_email"] with sanitizing
     * $userEmail = $request->getPost("user_email", "email");
     *```
     */
    public function getPost(
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        let this->postCache = this->getPostData(_POST);

        return this->getHelper(
            this->postCache,
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets the preferred ISO locale variant.
     *
     * Gets the preferred locale accepted by the client from the
     * "Accept-Language" request HTTP header and returns the
     * base part of it i.e. `en` instead of `en-US`.
     *
     * Note: This method relies on the `$_SERVER["HTTP_ACCEPT_LANGUAGE"]`
     * header.
     *
     * @link https://www.iso.org/standard/50707.html
     */
    public function getPreferredIsoLocaleVariant() -> string
    {
        var language;

        let language = this->getBestLanguage(),
            language = explode("-", language),
            language = language[0],
            language = "*" === language ? "" : language;

        return language;
    }

    /**
     * Gets a variable from put request
     *
     *```php
     * // Returns value from $_PUT["user_email"] without sanitizing
     * $userEmail = $request->getPut("user_email");
     *
     * // Returns value from $_PUT["user_email"] with sanitizing
     * $userEmail = $request->getPut("user_email", "email");
     *```
     */
    public function getPut(
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        let this->postCache = this->getPostData(this->postCache);

        return this->getHelper(
            this->postCache,
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets variable from $_GET superglobal applying filters if needed.
     * If no parameters are given the $_GET superglobal is returned
     *
     *```php
     * // Returns value from $_GET["id"] without sanitizing
     * $id = $request->getQuery("id");
     *
     * // Returns value from $_GET["id"] with sanitizing
     * $id = $request->getQuery("id", "int");
     *
     * // Returns value from $_GET["id"] with a default value
     * $id = $request->getQuery("id", null, 150);
     *```
     */
    public function getQuery(
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        return this->getHelper(
            _GET,
            name,
            filters,
            defaultValue,
            notAllowEmpty,
            noRecursive
        );
    }

    /**
     * Gets HTTP raw request body
     */
    public function getRawBody() -> string
    {
        var rawBody, contents;

        let rawBody = this->rawBody;

        if empty rawBody {
            let contents = this->phpFileGetContents("php://input");

            /**
             * We need store the read raw body because it can't be read again
             */
            let this->rawBody = contents;

            return contents;
        }

        return rawBody;
    }

    /**
     * Gets HTTP schema (http/https)
     */
    public function getScheme() -> string
    {
        var https;

        let https = this->getServer("HTTPS");

        if https && https != "off" {
            return "https";
        }

        return "http";
    }

    /**
     * Gets variable from $_SERVER superglobal
     */
    public function getServer(string name) -> string | null
    {
        var serverValue, server;

        let server = _SERVER;

        if !fetch serverValue, server[name] {
            return null;
        }

        return serverValue;
    }

    /**
     * Gets active server address IP
     */
    public function getServerAddress() -> string
    {
        var serverAddr;

        let serverAddr = this->getServer("SERVER_ADDR");

        if null === serverAddr {
            return gethostbyname("localhost");
        }

        return serverAddr;
    }

    /**
     * Gets active server name
     */
    public function getServerName() -> string
    {
        var serverName;

        let serverName = this->getServer("SERVER_NAME");

        return serverName ? serverName : "localhost";
    }

    /**
     * Gets attached files as Phalcon\Http\Request\File instances
     *
     * @return FileInterface[]
     */
    public function getUploadedFiles(
        bool onlySuccessful = false,
        bool namedKeys = false
    ) -> <FileInterface[]> {
        var superFiles, prefix, input, smoothInput, file, dataFile;
        array files = [];

        let superFiles = _FILES;

        if !empty superFiles {
            for prefix, input in superFiles {
                if typeof input["name"] == "array" {
                    let smoothInput = this->smoothFiles(
                        input["name"],
                        input["type"],
                        input["tmp_name"],
                        input["size"],
                        input["error"],
                        prefix
                    );

                    for file in smoothInput {
                        if onlySuccessful == false || file["error"] == UPLOAD_ERR_OK {
                            let dataFile = [
                                "name":     file["name"],
                                "type":     file["type"],
                                "tmp_name": file["tmp_name"],
                                "size":     file["size"],
                                "error":    file["error"]
                            ];

                            let files = this->processFiles(
                                files,
                                namedKeys,
                                dataFile,
                                file["key"]
                            );
                        }
                    }
                } else {
                    if onlySuccessful == false || input["error"] == UPLOAD_ERR_OK {
                        let files = this->processFiles(
                            files,
                            namedKeys,
                            input,
                            prefix
                        );
                    }
                }
            }
        }

        return files;
    }

    /**
     * Gets HTTP URI which request has been made to
     *
     *```php
     * // Returns /some/path?with=queryParams
     * $uri = $request->getURI();
     *
     * // Returns /some/path
     * $uri = $request->getURI(true);
     *```
     */
    public function getURI(bool onlyPath = false) -> string
    {
        var requestURI;

        let requestURI = this->getServer("REQUEST_URI");
        if null === requestURI {
            return "";
        }

        if onlyPath {
            let requestURI = explode('?', requestURI)[0];
        }

        return requestURI;
    }

    /**
     * Gets HTTP user agent used to make the request
     */
    public function getUserAgent() -> string
    {
        var userAgent;

        let userAgent = this->getServer("HTTP_USER_AGENT");
        if null === userAgent {
            return "";
        }

        return userAgent;
    }

    /**
     * Checks whether $_REQUEST superglobal has certain index
     */
    public function has(string name) -> bool
    {
        return array_key_exists(name, _REQUEST);
    }

    /**
     * Returns if the request has files or not
     */
    public function hasFiles() -> bool
    {
        return this->numFiles(true) > 0;
    }

    /**
     * Checks whether headers has certain index
     */
    final public function hasHeader(string header) -> bool
    {
        var name;

        let name = strtoupper(strtr(header, "-", "_"));

        return this->hasServer(name) || this->hasServer("HTTP_" . name);
    }

    /**
     * Checks whether the PATCH data has certain index
     */
    public function hasPatch(string name) -> bool
    {
        var patch;

        let patch = this->getPatch();

        return array_key_exists(name, patch);
    }

    /**
     * Checks whether $_POST superglobal has certain index
     */
    public function hasPost(string name) -> bool
    {
        var post;

        let post = this->getPost();

        return array_key_exists(name, post);
    }

    /**
     * Checks whether the PUT data has certain index
     */
    public function hasPut(string name) -> bool
    {
        var put;

        let put = this->getPut();

        return array_key_exists(name, put);
    }

    /**
     * Checks whether $_GET superglobal has certain index
     */
    public function hasQuery(string name) -> bool
    {
        return array_key_exists(name, _GET);
    }

    /**
     * Checks whether $_SERVER superglobal has certain index
     */
    final public function hasServer(string name) -> bool
    {
        var server;

        let server = _SERVER;

        return array_key_exists(name, server);
    }

    /**
     * Checks whether request has been made using ajax
     */
    public function isAjax() -> bool
    {
        return this->hasServer("HTTP_X_REQUESTED_WITH") &&
            this->getServer("HTTP_X_REQUESTED_WITH") === "XMLHttpRequest";
    }

    /**
     * Checks whether HTTP method is CONNECT.
     * if _SERVER["REQUEST_METHOD"]==="CONNECT"
     */
    public function isConnect() -> bool
    {
        return this->getMethod() === self::METHOD_CONNECT;
    }

    /**
     * Checks whether HTTP method is DELETE.
     * if _SERVER["REQUEST_METHOD"]==="DELETE"
     */
    public function isDelete() -> bool
    {
        return this->getMethod() === self::METHOD_DELETE;
    }

    /**
     * Checks whether HTTP method is GET.
     * if _SERVER["REQUEST_METHOD"]==="GET"
     */
    public function isGet() -> bool
    {
        return this->getMethod() === self::METHOD_GET;
    }

    /**
     * Checks whether HTTP method is HEAD.
     * if _SERVER["REQUEST_METHOD"]==="HEAD"
     */
    public function isHead() -> bool
    {
        return this->getMethod() === self::METHOD_HEAD;
    }

    /**
     * Checks whether request content type contains json data
     */
    public function isJson() -> bool
    {
        return this->hasServer("CONTENT_TYPE") &&
            stripos((string) this->getServer("CONTENT_TYPE"), "json") !== false;
    }

    /**
     * Check if HTTP method match any of the passed methods
     * When strict is true it checks if validated methods are real HTTP methods
     *
     * @todo check the $methods type - refactor this !!
     *
     * @param mixed $methods
     */
    public function isMethod(var methods, bool strict = false) -> bool
    {
        var httpMethod, method;

        let httpMethod = this->getMethod();

        if typeof methods == "string" {
            if unlikely (strict && !this->isValidHttpMethod(methods)) {
                throw new InvalidHttpMethod(methods);
            }

            return methods == httpMethod;
        }

        if typeof methods == "array" {
            for method in methods {
                if this->isMethod(method, strict) {
                    return true;
                }
            }

            return false;
        }

        if unlikely strict {
            throw new InvalidHttpMethod("non-string");
        }

        return false;
    }

    /**
     * Checks whether HTTP method is OPTIONS.
     * if _SERVER["REQUEST_METHOD"]==="OPTIONS"
     */
    public function isOptions() -> bool
    {
        return this->getMethod() === self::METHOD_OPTIONS;
    }

    /**
     * Checks whether HTTP method is PATCH.
     * if _SERVER["REQUEST_METHOD"]==="PATCH"
     */
    public function isPatch() -> bool
    {
        return this->getMethod() === self::METHOD_PATCH;
    }

    /**
     * Checks whether HTTP method is POST.
     * if _SERVER["REQUEST_METHOD"]==="POST"
     */
    public function isPost() -> bool
    {
        return this->getMethod() === self::METHOD_POST;
    }

    /**
     * Checks whether HTTP method is PURGE (Squid and Varnish support).
     * if _SERVER["REQUEST_METHOD"]==="PURGE"
     */
    public function isPurge() -> bool
    {
        return this->getMethod() === self::METHOD_PURGE;
    }

    /**
     * Checks whether HTTP method is PUT.
     * if _SERVER["REQUEST_METHOD"]==="PUT"
     */
    public function isPut() -> bool
    {
        return this->getMethod() === self::METHOD_PUT;
    }

    /**
     * Checks whether request has been made using any secure layer
     */
    public function isSecure() -> bool
    {
        return this->getScheme() === "https";
    }

    /**
     * Checks whether request has been made using SOAP
     */
    public function isSoap() -> bool
    {
        var contentType;

        if this->hasServer("HTTP_SOAPACTION") {
            return true;
        }

        let contentType = this->getContentType();

        if empty contentType {
            return false;
        }

        return memstr(contentType, "application/soap+xml");
    }

    /**
     * Checks if the `Request::getHttpHost` method will be use strict validation
     * of host name or not
     */
    public function isStrictHostCheck() -> bool
    {
        return this->strictHostCheck;
    }

    /**
     * Checks whether HTTP method is TRACE.
     * if _SERVER["REQUEST_METHOD"]==="TRACE"
     */
    public function isTrace() -> bool
    {
        return this->getMethod() === self::METHOD_TRACE;
    }

    /**
     * Checks if a method is a valid HTTP method
     */
    public function isValidHttpMethod(string method) -> bool
    {
        switch strtoupper(method) {
            case self::METHOD_CONNECT:
            case self::METHOD_DELETE:
            case self::METHOD_GET:
            case self::METHOD_HEAD:
            case self::METHOD_OPTIONS:
            case self::METHOD_PATCH:
            case self::METHOD_POST:
            case self::METHOD_PURGE:  // Squid and Varnish support
            case self::METHOD_PUT:
            case self::METHOD_TRACE:
                return true;
        }

        return false;
    }

    /**
     * Returns the number of files available
     */
    public function numFiles(bool onlySuccessful = false) -> long
    {
        var files, file, error;
        int numberFiles = 0;

        let files = _FILES;

        if typeof files != "array" {
            return 0;
        }

        for file in files {
            if fetch error, file["error"] {
                if typeof error != "array" {
                    if !error || !onlySuccessful {
                        let numberFiles++;
                    }
                }

                if typeof error == "array" {
                    let numberFiles += this->hasFileHelper(
                        error,
                        onlySuccessful
                    );
                }
            }
        }

        return numberFiles;
    }

    /**
     * Set the HTTP method parameter override flag
     */
    public function setHttpMethodParameterOverride(bool override) -> <static>
    {
        let this->methodOverride = override;

        return this;
    }

    /**
     * Sets automatic sanitizers/filters for a particular field and for
     * particular methods
     *
     * @phpstan-param list<string> $filters
     * @phpstan-param list<string> $scope
     */
    public function setParameterFilters(
         string name,
        array filters = [],
        array scope = []
    ) -> <static> {
        var filterService, sanitizer, localScope, scopeMethod;

        if unlikely empty filters {
            throw new MissingFilters(name);
        }

        let filterService = this->getFilterService();

        for sanitizer in filters {
            if unlikely true !== filterService->has(sanitizer) {
                throw new SanitizerNotFound(sanitizer);
            }
        }

        if empty scope {
            let localScope = [
                self::METHOD_GET,
                self::METHOD_PATCH,
                self::METHOD_POST,
                self::METHOD_PUT
            ];
        } else {
            let localScope = scope;
        }

        for scopeMethod in localScope {
            let this->queryFilters[strtoupper(scopeMethod)][name] = filters;
        }

        return this;
    }

    /**
     * Sets if the `Request::getHttpHost` method must be use strict validation
     * of host name or not
     */
    public function setStrictHostCheck(bool flag = true) -> <static>
    {
        let this->strictHostCheck = flag;

        return this;
    }

    /**
     * Set a trusted proxy list for X-Forwarded-For header
     *
     * @phpstan-param list<string> $trustedProxies
     */
    public function setTrustedProxies(array trustedProxies) -> <static>
    {
        var filterService, trustedProxy, filtered;

        let filterService = this->getFilterService();

        // sanitize IPs
        for trustedProxy in trustedProxies {
            let filtered = filterService->sanitize(trustedProxy, "ip");
            if filtered !== false {
                let this->trustedProxies[] = filtered;
            }
        }

        return this;
    }

    /**
     * This header takes priority when parsing HTTP headers
     * The header return only 1 single IP address, prefixed with HTTP_ eg. HTTP_CLIENT_IP.
     */
    public function setTrustedProxyHeader(string trustedProxyHeader) -> <static>
    {
        var trustedHeader;

        let trustedHeader = strtoupper(str_replace("-", "_", trustedProxyHeader));
        if (!str_starts_with(trustedHeader, "HTTP_")) {
            let trustedHeader = "HTTP_" . trustedHeader;
        }

        let this->trustedProxyHeader = trustedHeader;

        return this;
    }

    /**
     * Process a request header and return the one with best quality
     *
     * @phpstan-param list<http_quality_part> $qualityParts
     */
    protected function getBestQuality(array qualityParts,  string name) -> string
    {
        int i;
        double quality, acceptQuality;
        var selectedName, accept;

        let i = 0,
            quality = 0.0,
            selectedName = "";

        for accept in qualityParts {
            if !isset accept[name] {
                continue;
            }

            let acceptQuality = 0.0;

            if isset accept["quality"] {
                let acceptQuality = (double) accept["quality"];
            }

            if i == 0 || acceptQuality > quality {
                let quality = acceptQuality,
                    selectedName = accept[name];
            }

            let i++;
        }

        return selectedName;
    }

    /**
     * Helper to get data from superglobals, applying filters if needed.
     * If no parameters are given the superglobal is returned.
     *
     * @phpstan-param http_form_data $source
     */
    protected function getHelper(
        array source,
         string name = null,
        var filters = null,
        var defaultValue = null,
        bool notAllowEmpty = false,
        bool noRecursive = false
    ) -> var {
        var value, filterService;

        if name === null {
            return source;
        }

        if !fetch value, source[name] {
            return defaultValue;
        }

        if !is_numeric(value) && empty value && notAllowEmpty {
            return defaultValue;
        }

        if filters !== null {
            let filterService = this->getFilterService(),
                value         = filterService->sanitize(value, filters, noRecursive);

            /**
             * @todo Leave this here for PHP 7.4/8.0. Remove when appropriate.
             * Some filters use filter_var which can return `false`
             */
            if value === false {
                return defaultValue;
            }
        }

        return value;
    }

    /**
     * Process a request header and return an array of values with their
     * qualities
     *
     * @phpstan-return list<http_quality_part>
     */
    protected function getQualityHeader(string serverIndex, string name) -> array
    {
        var headerPart, headerParts, headerSplit, part, parts, returnedParts, serverValue, split;

        let returnedParts = [],
            serverValue   = this->getServer(serverIndex);

        let serverValue = (null === serverValue) ? "" : serverValue;

        let parts = preg_split(
            "/,\\s*/",
            serverValue,
            -1,
            PREG_SPLIT_NO_EMPTY
        );

        for part in parts {
            let headerParts = [],
                headerSplit = preg_split("/\s*;\s*/", trim(part), -1, PREG_SPLIT_NO_EMPTY);

            for headerPart in headerSplit {
                if strpos(headerPart, "=") !== false {
                    let split = explode("=", headerPart, 2);

                    if split[0] === "q" {
                        let headerParts["quality"] = (double) split[1];
                    } else {
                        let headerParts[split[0]] = split[1];
                    }
                } else {
                    let headerParts[name] = headerPart;
                    let headerParts["quality"] = 1.0;
                }
            }

            let returnedParts[] = headerParts;
        }

        return returnedParts;
    }

    /**
     * Recursively counts file in an array of files
     */
    protected function hasFileHelper(var data, bool onlySuccessful) -> long
    {
        var value;
        int numberFiles = 0;

        if typeof data !== "array" {
            return 1;
        }

        for value in data {
            if typeof value !== "array" {
                if !value || !onlySuccessful {
                    let numberFiles++;
                }
            }

            if typeof value === "array" {
                let numberFiles += this->hasFileHelper(value, onlySuccessful);
            }
        }

        return numberFiles;
    }

    /**
     * Check if an IP address exists in CIDR range
     */
    protected function isIpAddressInCIDR(string ip, string cidr) -> bool
    {
        var parts, maskBytes, mask, tempMask, remainingBits,
            subnet, maskLength, ipBin, subnetBin, ipBits, subnetBits, ipByte, subnetByte;

        let parts       = explode('/', cidr),
            subnet      = parts[0],
            maskLength  = (int) parts[1];

        let ipBin     = inet_pton(ip),
            subnetBin = inet_pton(subnet);

        if ipBin === false || subnetBin === false || strlen(ipBin) !== strlen(subnetBin) {
            return false; // Invalid IP
        }

        let ipBits        = unpack("H*", ipBin),
            subnetBits    = unpack("H*", subnetBin);

        let ipBits     = ipBits[1],
            subnetBits = subnetBits[1];

        // Convert hex string to binary string
        let ipBits     = hex2bin(str_pad(ipBits, strlen(ipBits), "0")),
            subnetBits = hex2bin(str_pad(subnetBits, strlen(subnetBits), "0"));

        let maskBytes     = (int)floor(maskLength / 8);
        let remainingBits = maskLength % 8;

        // Compare full bytes
        if strncmp(ipBits, subnetBits, maskBytes) !== 0 {
            return false;
        }

        if remainingBits === 0 {
            return true;
        }

        let ipByte     = ord(ipBits[maskBytes]),
            subnetByte = ord(subnetBits[maskBytes]);

        let tempMask = (1 << (8 - remainingBits)) - 1;
        let mask = 0xFF ^ tempMask;

        return (ipByte & mask) === (subnetByte & mask);
    }

    /**
     * Resolve authorization headers.
     *
     * @phpstan-return http_request_headers
     */
    protected function resolveAuthorizationHeaders() -> array
    {
        var container, digest, exploded, resolved, server,
            authHeader       = null,
            eventsManager    = null,
            hasEventsManager = false;
        array headers = [];

        let container = <DiInterface> this->getDI(),
            server    = _SERVER;

        // TODO: Make Request implements EventsAwareInterface for v4.0.0
        if container !== null {
            let hasEventsManager = container->has("eventsManager");

            if hasEventsManager {
                let eventsManager = <ManagerInterface> container->getShared("eventsManager");
            }
        }

        if hasEventsManager && typeof eventsManager === "object" {
            let resolved = eventsManager->fire(
                "request:beforeAuthorizationResolve",
                this,
                [
                    "server": server
                ]
            );

            if typeof resolved === "array" {
                let headers = array_merge(headers, resolved);
            }
        }

        if this->hasServer("PHP_AUTH_USER") && this->hasServer("PHP_AUTH_PW") {
            let headers["Php-Auth-User"] = this->getServer("PHP_AUTH_USER"),
                headers["Php-Auth-Pw"]   = this->getServer("PHP_AUTH_PW");
        } else {
            if this->hasServer("HTTP_AUTHORIZATION") {
                let authHeader = this->getServer("HTTP_AUTHORIZATION");
            } elseif this->hasServer("REDIRECT_HTTP_AUTHORIZATION") {
                let authHeader = this->getServer("REDIRECT_HTTP_AUTHORIZATION");
            }

            if authHeader {
                if stripos(authHeader, "basic ") === 0 {
                    let exploded = explode(
                        ":",
                        base64_decode(
                            substr(authHeader, 6)
                        ),
                        2
                    );

                    if count(exploded) == 2 {
                        let headers["Php-Auth-User"] = exploded[0],
                            headers["Php-Auth-Pw"]   = exploded[1];
                    }
                } elseif stripos(authHeader, "digest ") === 0 && !this->hasServer("PHP_AUTH_DIGEST") {
                    let headers["Php-Auth-Digest"] = authHeader;
                } elseif stripos(authHeader, "bearer ") === 0 {
                    let headers["Authorization"] = authHeader;
                }
            }
        }

        if !isset headers["Authorization"] {
            if isset headers["Php-Auth-User"] {
                let headers["Authorization"] = "Basic " . base64_encode(headers["Php-Auth-User"] . ":" . headers["Php-Auth-Pw"]);
            } elseif fetch digest, headers["Php-Auth-Digest"] {
                let headers["Authorization"] = digest;
            }
        }

        if hasEventsManager && typeof eventsManager === "object" {
            let resolved = eventsManager->fire(
                "request:afterAuthorizationResolve",
                this,
                [
                    "headers": headers,
                    "server":  server
                ]
            );

            if typeof resolved === "array" {
                let headers = array_merge(headers, resolved);
            }
        }

        return headers;
    }

    /**
     * Smooth out $_FILES to have plain array with all files uploaded
     *
     * @phpstan-param  array<array-key, mixed> $names
     * @phpstan-param  array<array-key, mixed> $types
     * @phpstan-param  array<array-key, mixed> $tmp_names
     * @phpstan-param  array<array-key, mixed> $sizes
     * @phpstan-param  array<array-key, mixed> $errors
     * @phpstan-return list<http_smooth_file>
     */
    protected function smoothFiles(
        array names,
        array types,
        array tmp_names,
        array sizes,
        array errors,
        string prefix
    ) -> array {
        var idx, name, file, files, parentFiles, p;

        let files = [];

        for idx, name in names {
            let p = prefix . "." . idx;

            if typeof name === "string" {
                let files[] = [
                    "name":     name,
                    "type":     types[idx],
                    "tmp_name": tmp_names[idx],
                    "size":     sizes[idx],
                    "error":    errors[idx],
                    "key":      p
                ];
            }

            if typeof name === "array" {
                let parentFiles = this->smoothFiles(
                    names[idx],
                    types[idx],
                    tmp_names[idx],
                    sizes[idx],
                    errors[idx],
                    p
                );

                for file in parentFiles {
                    let files[] = file;
                }
            }
        }

        return files;
    }

    /**
     * Checks the filter service and assigns it to the class parameter
     */
    private function getFilterService() -> <FilterInterface>
    {
        var container, filterService;

        let filterService = this->filterService;

        if typeof filterService != "object" {
            let container = <DiInterface> this->container;

            if container === null {
                throw new FilterServiceUnavailable();
            }

            let filterService       = <FilterInterface> container->getShared("filter"),
                this->filterService = filterService;
        }

        return this->filterService;
    }

    /**
     * Parses multipart/form-data from the raw body.
     *
     * @phpstan-return http_form_data
     */
    private function getFormData() -> array
    {
        var boundary, matches;

        preg_match("/boundary=(.*)$/is", (string) this->getContentType(), matches);

        if !fetch boundary, matches[1] {
            let boundary = "";
        }

        var bodyParts;

        let bodyParts = preg_split("/\\R?-+" . preg_quote(boundary, "/") . "/s", this->getRawBody());

        array_pop(bodyParts);

        array dataset = [];
        var bodyPart;

        for bodyPart in bodyParts {
            if empty(bodyPart) {
                continue;
            }

            var splited;
            let splited = preg_split("/\\R\\R/", bodyPart, 2);

            array headers = [];
            var headerParts, headerPart;

            let headerParts = preg_split("/\\R/s", splited[0], -1, PREG_SPLIT_NO_EMPTY);

            for headerPart in headerParts {
                if (strpos(headerPart, ":") === false) {
                    continue;
                }

                var exploded, headerName, headerValue;

                let exploded = explode(":", headerPart, 2),
                    headerName = strtolower(trim(exploded[0])),
                    headerValue = trim(exploded[1]);

                if strpos(headerValue, ";") !== false {
                    var explodedHeader, part;
                    let explodedHeader = explode(";", headerValue);

                    for part in explodedHeader  {
                        let part = preg_replace("/\"/", "", trim(part));

                        if strpos(part, "=") !== false {
                             var explodedPart, namePart, valuePart;
                             let explodedPart = explode("=", part, 2),
                                 namePart = strtolower(trim(explodedPart[0])),
                                 valuePart =  trim(trim(explodedPart[1]), '"'),
                                 headers[headerName][namePart] = valuePart;

                        } else {
                            let headers[headerName][] = part;
                        }
                    }
                } else {
                    let headers[headerName] = headerValue;
                }
            }

            var disposition, dispositionName;

            if !fetch disposition, headers["content-disposition"] {
                let disposition = [];
            }

            if !fetch dispositionName, disposition["name"] {
                let dispositionName = "";
            }

            let dataset[dispositionName] = splited[1];
        }

        return dataset;
    }

    /**
     * Return post data from rawBody, form data, or urlencoded form data
     *
     * @phpstan-param  http_form_data|null $data
     * @phpstan-return http_form_data
     */
    private function getPostData(var data) -> array
    {
        var result;

        if empty data {
            if this->isJson() {
                let result = this->getJsonRawBody(true);
            } elseif this->getContentType() && stripos(this->getContentType(), "multipart/form-data") !== false {
                let result = this->getFormData();
            } else {
                // this is more like a fallback to application/x-www-form-urlencoded parsing raw body
                // the web server should technically take care of adding these to $_POST, but who knows...
                let result = [];
                parse_str(this->getRawBody(), result);
            }
        } else {
            let result = data;
        }

        // sanity check, if after all parsing is not an array, set an empty one
        if typeof result != "array" {
            let result = [];
        }

        return result;
    }

    /**
     * Verify if given IP address is trusted
     */
    private function isProxyTrusted(string ip) -> bool
    {
        var trusted;

        for trusted in this->trustedProxies {
            if (strpos(trusted, '/') !== false) {
                if this->isIpAddressInCIDR(ip, trusted) {
                    return true;
                }
            } else {
                if ip === trusted {
                    return true;
                }
            }
        }

        return false;
    }

    /**
     * Verify if given IP address is public, eg. not private or reserved IP
     */
    private function isValidPublicIp(string forwardedIp) -> false | string
    {
        var filterService, filtered;

        let filterService = this->getFilterService();
        let filtered = filterService->sanitize(forwardedIp, [
            "ip" : [
                "filter" : FILTER_FLAG_NO_PRIV_RANGE | FILTER_FLAG_NO_RES_RANGE
            ]
        ]);

        return filtered;
    }

    /**
     * Helper to build the uploaded files array
     *
     * @phpstan-param  http_uploaded_files $files
     * @phpstan-param  http_uploaded_file  $input
     * @phpstan-return http_uploaded_files
     */
    private function processFiles(
        array files,
        bool namedKeys,
        array input,
        string key
    ) -> array {
        if namedKeys == true {
            let files[key] = new File(input, key);
        } else {
            let files[] = new File(input, key);
        }

        return files;
    }
}
