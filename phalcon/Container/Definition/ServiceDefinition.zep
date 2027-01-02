
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been heavily influenced by CapsulePHP.
 * Additionally, there are implementations from ioc-interop, which is a
 * Composer dependency, and from service-interop and resolver-interop. The
 * latter two are copied and re-implemented here: service-interop is not yet
 * published on Packagist, and resolver-interop requires PHP 8.4 (this project
 * targets PHP 8.1). Once both packages become available and compatible, the
 * copies will be replaced with the actual Composer dependencies.
 *
 * @link    https://github.com/capsulephp/di
 * @license https://github.com/capsulephp/di/blob/3.x/LICENSE.md
 *
 * @link    https://github.com/ioc-interop/interface
 * @license https://github.com/ioc-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/service-interop/interface
 * @license https://github.com/service-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/resolver-interop/interface/tree/1.x
 * @license https://github.com/resolver-interop/interface/blob/1.x/LICENSE.md
 */

namespace Phalcon\Container\Definition;

use Phalcon\Container\Exceptions\FrozenDefinition;
use Phalcon\Container\Exceptions\InvalidExtender;
use Phalcon\Container\Exceptions\NoClassSet;
use Phalcon\Container\Exceptions\NoFactorySet;
use Phalcon\Contracts\Container\ContainerTypes;
use Phalcon\Contracts\Container\Ioc\IocContainer;
use Phalcon\Contracts\Container\Resolver\Resolvable;
use Phalcon\Contracts\Container\Service\Collection;
use ReflectionClass;
use ReflectionException;
use Throwable;

/**
 * @phpstan-import-type container_arguments from ContainerTypes
 * @phpstan-import-type container_extenders from ContainerTypes
 * @phpstan-import-type container_tags from ContainerTypes
 */
class ServiceDefinition
{
    /**
     * @phpstan-var container_arguments
     */
    protected arguments = [];
    protected ?string className = null;
    /**
     * @phpstan-var container_arguments
     */
    protected array constructorArgs = [];
    /**
     * The parameters of the constructor, if the container resolves them
     *
     * @var array | null
     *
     * @phpstan-var list<\ReflectionParameter>|null
     */
    protected constructorParams = null;
    /**
     * @var object | null
     */
    protected container = null;
    /**
     * @phpstan-var container_extenders
     */
    protected array extenders  = [];
    /**
     * @var callable | null
     */
    protected factory = null;
    protected bool frozen = false;
    protected bool isCacheable = false;
    /**
     * @var string
     */
    protected lifetime = ServiceLifetime::SCOPED;
    /**
     *  @var mixed
     */
    protected raw = null;
    protected string serviceName;
    /**
     * @phpstan-var container_tags
     */
    protected array tags = [];
    protected string type;

    public function __construct(
        string serviceName,
        string type,
        var raw = null
    ) {
        let this->serviceName = serviceName;
        let this->type = type;
        let this->raw = raw;
    }

    /**
     * Adds an extender
     *
     * @throws FrozenDefinition
     */
    public function addExtender(callable extender) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->extenders[] = extender;

        return this;
    }

    /**
     * Adds a tag
     *
     * @throws FrozenDefinition
     */
    public function addTag(string tag) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }

        if (!in_array(tag, this->tags, true)) {
            let this->tags[] = tag;
        }

        if (
            this->container !== null
            && method_exists(this->container, "setTag")
        ) {
            this->container->setTag(tag, this->serviceName);
        }

        return this;
    }

    /**
     * Builds a service and returns the instance back
     *
     * @throws ReflectionException
     */
    public function buildService(object container) -> object
    {
        var args, className, exception, extender, factory, instance, reflection;

        if (this->hasFactory()) {
            /** @var callable $factory */
            let factory  = this->factory;
            /** @var object $instance */
            let instance = {factory}(container);
        } else {
            /** @var class-string $className */
            let className  = this->className !== null ? this->className : this->serviceName;
            let args       = this->constructorArgs;

            /**
             * Each build gets its values from the container. An object of an
             * earlier build can have the data of a different request.
             */
            if (this->constructorParams !== null) {
                try {
                    /** @var Collection $container */
                    let args = container->getResolver()->resolveParameters(
                        container,
                        this->constructorParams,
                        args
                    );
                } catch Throwable, exception {
                    // The application can correct the definition
                    let this->frozen = false;

                    throw exception;
                }
            }

            let args       = this->resolveArgs(container, args);
            let reflection = new ReflectionClass(className);
            let instance   = reflection->newInstanceArgs(args);
        }

        for extender in this->extenders {
            /** @var object $instance */
            let instance = {extender}(instance, container);
        }

        return instance;
    }

    /**
     * Freezes the definition. The values of the constructor are not resolved
     * here, but in each build.
     *
     * @throws ReflectionException
     */
    public function freeze(object container) -> void
    {
        var className, constructor, params, reflection;

        if (this->frozen) {
            return;
        }

        if (
            this->type === DefinitionType::STRING_TYPE &&
            method_exists(container, "isAutowireEnabled") &&
            container->isAutowireEnabled()
        ) {
            /** @var class-string $className */
            let className   = this->className !== null ? this->className : this->serviceName;
            let reflection  = new ReflectionClass(className);
            let constructor = reflection->getConstructor();
            let params      = constructor !== null ? constructor->getParameters() : [];

            if (method_exists(container, "getResolver")) {
                let this->constructorArgs   = this->arguments;
                let this->constructorParams = params;
            }
        } elseif (this->type === DefinitionType::STRING_TYPE && !empty(this->arguments)) {
            let this->constructorArgs = this->arguments;
        }

        let this->frozen = true;
    }

    /**
     * Returns the arguments
     *
     * @phpstan-return container_arguments
     */
    public function getArguments() -> array
    {
        return this->arguments;
    }

    /**
     * Returns the class
     *
     * @throws NoClassSet
     */
    public function getClass() -> string
    {
        if (this->className === null) {
            throw new NoClassSet(this->serviceName);
        }

        return this->className;
    }

    /**
     * Returns the constructor arguments
     *
     * @phpstan-return container_arguments
     */
    public function getConstructorArgs() -> array
    {
        return this->constructorArgs;
    }

    /**
     * Returns the extenders
     *
     * @phpstan-return container_extenders
     */
    public function getExtenders() -> array
    {
        return this->extenders;
    }

    /**
     * Returns the factory
     *
     * @throws NoFactorySet
     */
    public function getFactory() -> callable
    {
        if (this->factory === null) {
            throw new NoFactorySet(this->serviceName);
        }

        return this->factory;
    }

    /**
     * Returns the lifetime
     */
    public function getLifetime() -> string
    {
        return this->lifetime;
    }

    /**
     * Returns the name of the service
     */
    public function getServiceName() -> string
    {
        return this->serviceName;
    }

    /**
     * Returns the tags
     *
     * @phpstan-return container_tags
     */
    public function getTags() -> array
    {
        return this->tags;
    }

    /**
     * Returns the type
     */
    public function getType() -> string
    {
        return this->type;
    }

    /**
     * Does it have a class
     */
    public function hasClass() -> bool
    {
        return this->className !== null;
    }

    /**
     * Do we have extenders
     */
    public function hasExtenders() -> bool
    {
        return !empty(this->extenders);
    }

    /**
     * Does it have a factory
     */
    public function hasFactory() -> bool
    {
        return this->factory !== null;
    }

    /**
     * Is it cacheable
     */
    public function isCacheable() -> bool
    {
        return this->isCacheable && this->frozen;
    }

    /**
     * Is it frozen
     */
    public function isFrozen() -> bool
    {
        return this->frozen;
    }

    /**
     * Set an argument
     *
     * @param int|string $param
     * @param mixed      $value
     *
     * @throws FrozenDefinition
     */
    public function setArgument(var param, var value) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->arguments[param] = value;

        return this;
    }

    /**
     * Set a class
     *
     * @param string $className
     *
     * @throws FrozenDefinition
     */
    public function setClass(string className) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->className = className;

        return this;
    }

    /**
     * Set the container
     */
    public function setContainer(object container) -> <static>
    {
        let this->container = container;

        return this;
    }

    /**
     * Set extenders
     *
     * @phpstan-param container_arguments $extenders
     *
     * @throws FrozenDefinition
     * @throws InvalidExtender
     */
    public function setExtenders(array extenders) -> <static>
    {
        var extender, key;

        if (this->frozen) {
            this->checkFrozen();
        }

        for key, extender in extenders {
            if (!is_callable(extender)) {
                throw new InvalidExtender(this->serviceName, (string) key);
            }
        }

        /** @var container_extenders $extenders */
        let this->extenders = extenders;

        return this;
    }

    /**
     * Set a factory
     *
     * @throws FrozenDefinition
     */
    public function setFactory(callable factory) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->factory = factory;

        return this;
    }

    /**
     * Set cachable
     *
     * @throws FrozenDefinition
     */
    public function setIsCacheable(bool isCacheable) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->isCacheable = isCacheable;

        return this;
    }

    /**
     * Set lifetime
     *
     * @throws FrozenDefinition
     */
    public function setLifetime(string lifetime) -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->lifetime = lifetime;

        return this;
    }

    /**
     * Unset class
     *
     * @throws FrozenDefinition
     */
    public function unsetClass() -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->className = null;

        return this;
    }

    /**
     * Unset extenders
     *
     * @throws FrozenDefinition
     */
    public function unsetExtenders() -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->extenders = [];

        return this;
    }

    /**
     * Unset the factory
     *
     * @throws FrozenDefinition
     */
    public function unsetFactory() -> <static>
    {
        if (this->frozen) {
            this->checkFrozen();
        }
        let this->factory = null;

        return this;
    }

    /**
     * Check if frozen. The setters call this method only when the
     * definition is frozen: the method call costs more than the check.
     *
     * @throws FrozenDefinition
     */
    protected function checkFrozen() -> void
    {
        if (this->frozen) {
            throw new FrozenDefinition(this->serviceName);
        }
    }

    /**
     * Resolve arguments
     *
     * @phpstan-param  container_arguments $args
     * @phpstan-return container_arguments
     */
    private function resolveArgs(object container, array args) -> array
    {
        var resolved, key, argument;

        let resolved = [];

        for key, argument in args {
            /**
             * Only a genuine lazy value (Resolvable) is resolved here. A plain
             * object that merely exposes a resolve() method - the container
             * itself, whose resolve() is private - must be passed through
             * untouched, otherwise that private resolve() would be called from
             * this scope.
             */
            if (typeof argument == "object" && argument instanceof Resolvable) {
                /** @var IocContainer $container */
                let resolved[key] = argument->resolve(container);
            } else {
                let resolved[key] = argument;
            }
        }

        return resolved;
    }
}
