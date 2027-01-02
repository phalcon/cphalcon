
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Config;

use Phalcon\Config\Exceptions\InvalidMergeData;
use Phalcon\Contracts\Config\ConfigTypes;
use Phalcon\Support\Collection;

/**
 * `Phalcon\Config` is designed to simplify the access to, and the use of,
 * configuration data within applications. It provides a nested object property
 * based user interface for accessing this configuration data within application
 * code.
 *
 *```php
 * $config = new \Phalcon\Config\Config(
 *     [
 *         "database" => [
 *             "adapter"  => "Mysql",
 *             "host"     => "localhost",
 *             "username" => "scott",
 *             "password" => "cheetah",
 *             "dbname"   => "test_db",
 *         ],
 *         "phalcon" => [
 *             "controllersDir" => "../app/controllers/",
 *             "modelsDir"      => "../app/models/",
 *             "viewsDir"       => "../app/views/",
 *         ],
 *     ]
 * );
 *```
 *
 * @extends Collection<mixed>
 *
 * @phpstan-import-type config_data from ConfigTypes
 */
class Config extends Collection implements ConfigInterface
{
    /**
     * @var string
     */
    const DEFAULT_PATH_DELIMITER = ".";

    /**
     * @var string
     */
    protected pathDelimiter = self::DEFAULT_PATH_DELIMITER;

    /**
     * Gets the default path delimiter
     *
     * @return string
     */
    public function getPathDelimiter() -> string
    {
        return this->pathDelimiter;
    }

    /**
     * Merges a configuration into the current one
     *
     *```php
     * $appConfig = new \Phalcon\Config\Config(
     *     [
     *         "database" => [
     *             "host" => "localhost",
     *         ],
     *     ]
     * );
     *
     * $globalConfig->merge($appConfig);
     *```
     *
     * @phpstan-param config_data|ConfigInterface $toMerge
     *
     * @throws Exception
     */
    public function merge(var toMerge) -> <ConfigInterface>
    {
        var result, source,
            target = null;

        if typeof toMerge === "array" {
            let target = toMerge;
        } elseif typeof toMerge === "object" && toMerge instanceof ConfigInterface {
            let target = toMerge->toArray();
        } else {
            throw new InvalidMergeData();
        }

        let source = this->toArray();

        this->clear();

        let result = this->internalMerge(source, target);

        this->init(result);

        return this;
    }

    /**
     * Returns a value from current config using a dot separated path.
     *
     *```php
     * echo $config->path("unknown.path", "default", ".");
     *```
     */
    public function path(
        string path,
        var defaultValue = null,
        string delimiter = null
    ) -> var {
        var config, key, keys, pathDelimiter, value;
        int index = 0, last;

        if (true === this->has(path)) {
            return this->get(path);
        }

        let pathDelimiter = delimiter;
        if (true === empty(pathDelimiter)) {
            let pathDelimiter = this->pathDelimiter;
        }

        let config = clone this,
            keys   = explode(pathDelimiter, path),
            last   = count(keys) - 1;

        /**
         * get() gives null for a missing key. Before the last key, a
         * missing key or an empty value gives the default value.
         */
        while (index < last) {
            let config = config->get(keys[index]);

            if (true === empty(config)) {
                return defaultValue;
            }

            let index++;
        }

        let key   = keys[last],
            value = config->get(key);

        /**
         * get() gives null for a missing key and for a null value. Only a
         * missing key gives the default value.
         */
        if (null === value && null !== defaultValue && true !== config->has(key)) {
            return defaultValue;
        }

        return value;
    }

    /**
     * Sets the default path delimiter
     */
    public function setPathDelimiter(string delimiter = null) -> <ConfigInterface>
    {
        let this->pathDelimiter = delimiter;

        return this;
    }

    /**
     * Converts recursively the object to an array
     *
     *```php
     * print_r(
     *     $config->toArray()
     * );
     *```
     *
     * @return array
     */
    public function toArray() -> array
    {
        var data, key, value;
        array results;

        let results = [],
            data    = parent::toArray();

        for key, value in data {
            if (
                typeof value === "object" &&
                true === method_exists(value, "toArray")
            ) {
                let value = value->toArray();
            }

            let results[key] = value;
        }

        return results;
    }

    /**
     * Builds a new collection with the given data, carrying over the
     * configuration of the current one. Clone-based instead of
     * constructor-based: adapter subclasses (Ini, Json, Php, Yaml, Grouped)
     * define file-loading constructors that are incompatible with the
     * parent's `(array $data, ...)` signature, so `filter()`, `map()`,
     * `sort()` and `where()` would otherwise fail on any adapter instance.
     *
     * @param array<int|string, mixed> $data
     */
    protected function cloneEmpty(array data = []) -> <static>
    {
        var copy, key, value;

        let copy = clone this;

        if (null === this->type) {
            copy->replace(data);

            return copy;
        }

        copy->clear();

        /**
         * A nested config checked its values when it was built. Thus only the
         * other values need the type check.
         */
        for key, value in data {
            if (typeof value === "object" && value instanceof ConfigInterface) {
                let copy->type = null;
            } else {
                let copy->type = this->type;
            }

            copy->setData(key, value);
        }

        let copy->type = this->type;

        return copy;
    }

    /**
     * Performs a merge recursively
     *
     * @param array<array-key, mixed> $source
     * @param array<array-key, mixed> $target
     *
     * @return array<array-key, mixed>
     */
    final protected function internalMerge(array source, array target) -> array
    {
        var key, value;

        for key, value in target {
            if (
                typeof value === "array" &&
                true === isset(source[key]) &&
                typeof source[key] === "array"
            ) {
                let source[key] = this->internalMerge(source[key], value);

                continue;
            }

            let source[key] = value;
        }

        return source;
    }

    /**
     * Sets the collection data
     *
     * Array values become nested Config objects carrying the `insensitive`,
     * `strictNull` and `type` flags of this instance. The `type` guard is
     * applied to leaf values only - arrays are not validated themselves;
     * the nested Config validates its own leaves.
     */
    protected function setData(var element, var value) -> void
    {
        var key;

        /**
         * validateType() does nothing when there is no type.
         */
        if typeof value !== "array" && null !== this->type {
            this->validateType(value);
        }

        let element = (string) element,
            key     = (this->insensitive) ? mb_strtolower(element) : element;

        let this->lowerKeys[key] = element;

        if typeof value === "array" {
            let this->data[element] = new Config(
                value,
                this->insensitive,
                this->strictNull,
                this->type
            );
        } else {
            let this->data[element] = value;
        }
    }
}
