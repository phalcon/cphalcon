
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc\Model;

use Closure;
use Phalcon\Cache\Adapter\AdapterInterface;
use Phalcon\Mvc\Controller\BindModelInterface;
use Phalcon\Mvc\Model\Binder\BindableInterface;
use Phalcon\Mvc\Model\Exceptions\HandlerMustImplementBindable;
use Phalcon\Mvc\Model\Exceptions\InvalidGetModelNameReturn;
use Phalcon\Mvc\Model\Exceptions\MissingMethodName;
use Phalcon\Mvc\Model\Exceptions\MissingModelClassName;
use Phalcon\Mvc\Model\Query\Exceptions\Builder\NoPrimaryKey;
use Phalcon\Mvc\Model;
use Phalcon\Mvc\ModelInterface;
use Phalcon\Support\Settings;
use ReflectionFunction;
use ReflectionMethod;
use ReflectionNamedType;

/**
 * This is a class for binding models into params for handler
 */
class Binder implements BinderInterface
{
    /**
     * Array for storing active bound models
     *
     * @phpstan-var array<array-key, ModelInterface>
     */
    protected array boundModels = [];

    /**
     * Cache object used for caching parameters for model binding
     */
    protected ?<AdapterInterface> cache;

    /**
     * Internal cache for caching parameters for model binding during request
     *
     * @phpstan-var array<string, array<array-key, string>>
     */
    protected array internalCache = [];

    /**
     * Array for original values
     *
     * @phpstan-var array<array-key, mixed>
     */
    protected array originalValues = [];

    /**
     * Phalcon\Mvc\Model\Binder constructor
     */
    public function __construct(<AdapterInterface> cache = null)
    {
        let this->cache = cache;
    }

    /**
     * Bind models into params in proper handler
     *
     * @phpstan-param array<array-key, mixed> $params
     * @phpstan-return array<array-key, mixed>
     */
    public function bindToHandler(object handler, array params, string cacheKey,  string methodName = null) -> array
    {
        var paramKey, className, boundModel, paramsCache, paramValue;

        let this->originalValues = [];

        if unlikely (!(handler instanceof Closure) && methodName === null) {
            throw new MissingMethodName();
        }

        let this->boundModels = [];
        let paramsCache = this->getParamsFromCache(cacheKey);

        if typeof paramsCache == "array" {
            for paramKey, className in paramsCache {
                if !array_key_exists(paramKey, params) {
                    continue;
                }

                let paramValue = params[paramKey];
                let boundModel = this->findBoundModel(paramValue, className);
                let this->originalValues[paramKey] = paramValue;
                let params[paramKey] = boundModel;
                let this->boundModels[paramKey] = boundModel;
            }

            return params;
        }

        return this->getParamsFromReflection(
            handler,
            params,
            cacheKey,
            methodName
        );
    }

    /**
     * Return the active bound models
     *
     * @return array
     *
     * @phpstan-return array<array-key, ModelInterface>
     */
    public function getBoundModels() -> array
    {
        return this->boundModels;
    }

    /**
     * Sets cache instance
     */
    public function getCache() -> <AdapterInterface>
    {
        return this->cache;
    }

    /**
     * Return the array for original values
     *
     * @return array
     *
     * @phpstan-return array<array-key, mixed>
     */
    public function getOriginalValues() -> array
    {
        return this->originalValues;
    }

    /**
     * Gets cache instance
     */
    public function setCache(<AdapterInterface> cache) -> <BinderInterface>
    {
        let this->cache = cache;

        return this;
    }

    /**
     * Find the model by param value.
     *
     * A text is the value of the primary key. It can come from the URL, so it
     * is never a condition. To use a condition, the parameter must be an array
     * with the parameters of `findFirst()`.
     *
     * @return mixed
     */
    protected function findBoundModel(var paramValue, string className) -> var | bool | null
    {
        var columnMap, metaData, model, numericTypes, primaryKey, primaryKeys,
            renamedKey;

        if paramValue === null {
            return null;
        }

        if typeof paramValue != "string" || is_numeric(paramValue) {
            return {className}::findFirst(paramValue);
        }

        let model       = new {className}(),
            metaData    = model->getModelsMetaData(),
            primaryKeys = metaData->getPrimaryKeyAttributes(model);

        if unlikely !fetch primaryKey, primaryKeys[0] {
            throw new NoPrimaryKey();
        }

        /**
         * A numeric column cannot have this value. Some databases give an error
         * for the comparison, others use only the digits at the start.
         */
        let numericTypes = metaData->getDataTypesNumeric(model);

        if isset numericTypes[primaryKey] {
            return null;
        }

        /**
         * The PHQL contains the renamed columns if available
         */
        if Settings::get("orm.column_renaming") {
            let columnMap = metaData->getColumnMap(model);

            if typeof columnMap == "array" {
                if fetch renamedKey, columnMap[primaryKey] {
                    let primaryKey = renamedKey;
                }
            }
        }

        return {className}::findFirst(
            [
                "conditions" : "[" . primaryKey . "] = :APK0:",
                "bind"       : ["APK0" : paramValue]
            ]
        );
    }

    /**
     * Get params classes from cache by key
     *
     * @phpstan-return array<array-key, string>|null
     */
    protected function getParamsFromCache(string cacheKey) -> array | null
    {
        var cache, internalParams;

        if fetch internalParams, this->internalCache[cacheKey] {
            return internalParams;
        }

        let cache = this->cache;

        if cache === null || !cache->has(cacheKey) {
            return null;
        }

        let internalParams = cache->get(cacheKey);
        let this->internalCache[cacheKey] = internalParams;

        return internalParams;
    }

    /**
     * Get modified params for handler using reflection
     *
     * @phpstan-param array<array-key, mixed> $params
     * @phpstan-return array<array-key, mixed>
     */
    protected function getParamsFromReflection(object handler, array params, string cacheKey,  string methodName) -> array
    {
        var methodParams, reflection, paramKey, methodParam, className,
            realClasses = null, boundModel = null, cache, handlerClass,
            reflectionClass, paramsKeys, paramValue;
        array paramsCache;
        bool isBaseModel, isComplete = true;

        let paramsCache = [];

        if methodName !== null {
            let reflection = new ReflectionMethod(handler, methodName);
        } else {
            let reflection = new ReflectionFunction(handler);
        }

        let cache = this->cache;

        let methodParams = reflection->getParameters();
        let paramsKeys = array_keys(params);

        for paramKey, methodParam in methodParams {
            let reflectionClass = methodParam->getType();

            if !reflectionClass || !(reflectionClass instanceof ReflectionNamedType) {
                continue;
            }

            let className = reflectionClass->getName();

            let isBaseModel = className == Model::class;

            if !isBaseModel && !is_subclass_of(className, Model::class) {
                continue;
            }

            if !isset params[paramKey] {
                /**
                 * The request does not have this parameter, so its key is not
                 * known. The cache must not get a list without it.
                 */
                if !isset paramsKeys[paramKey] {
                    let isComplete = false;

                    continue;
                }

                let paramKey = paramsKeys[paramKey];
            }

            let paramValue = params[paramKey];

            if isBaseModel {
                if realClasses === null {
                    if handler instanceof BindModelInterface {
                        let handlerClass = get_class(handler);
                        let realClasses = {handlerClass}::getModelName();
                    } elseif handler instanceof BindableInterface {
                        let realClasses = handler->getModelName();
                    } else {
                        throw new HandlerMustImplementBindable();
                    }
                }

                if typeof realClasses == "array" {
                    if unlikely !fetch className, realClasses[paramKey] {
                        throw new MissingModelClassName(paramKey);
                    }

                    let boundModel = this->findBoundModel(paramValue, className);
                } elseif typeof realClasses == "string" {
                    let className = realClasses;
                    let boundModel = this->findBoundModel(paramValue, className);
                } else {
                    throw new InvalidGetModelNameReturn();
                }
            } else {
                let boundModel = this->findBoundModel(paramValue, className);
            }

            /**
             * The cache gets the class also if there is no record for the
             * value of this request
             */
            let this->originalValues[paramKey] = paramValue;
            let params[paramKey] = boundModel;
            let this->boundModels[paramKey] = boundModel;
            let paramsCache[paramKey] = className;
        }

        if isComplete {
            if cache !== null {
                cache->set(cacheKey, paramsCache);
            }

            let this->internalCache[cacheKey] = paramsCache;
        }

        return params;
    }
}
