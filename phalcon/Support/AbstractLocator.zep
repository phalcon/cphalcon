
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by sinbadxiii/cphalcon-auth
 * @link    https://github.com/sinbadxiii/cphalcon-auth
 */

namespace Phalcon\Support;

use Throwable;

/**
 * Abstract base class for service locators.
 *
 * Keeps a map of names and class names, and validates each class name. It does
 * not create objects: a locator that does, adds its own method for that. See
 * `Auth\Access\AccessLocator`.
 *
 * @template T of object
 */
abstract class AbstractLocator
{
    /**
     * @phpstan-var array<string, class-string<T>>
     */
    protected array services = [];

    /**
     * @phpstan-param array<string, class-string<T>> $services
     */
    public function __construct(array services = [])
    {
        var definition, name;

        let this->services = this->getServices();

        for name, definition in services {
            this->register(name, definition);
        }
    }

    /**
     * Returns the full registered service map (defaults plus any added via
     * register()).
     *
     * @return array<string, class-string<T>>
     */
    public function getAll() -> array
    {
        return this->services;
    }

    /**
     * Returns the class-string registered under the given name.
     *
     * @return class-string<T>
     *
     * @throws Exception
     */
    public function getClass(string name) -> string
    {
        return this->getService(name);
    }

    /**
     * Whether a service with the given name is registered.
     */
    public function has(string name) -> bool
    {
        return isset(this->services[name]);
    }

    /**
     * Register a service or override an existing one.
     *
     * @phpstan-param class-string<T> $definition
     *
     * @throws Exception
     */
    public function register(string name, string definition) -> <static>
    {
        var exceptionClass, interfaceClass;

        let interfaceClass = this->getInterfaceClass();

        if (! is_subclass_of(definition, interfaceClass)) {
            let exceptionClass = this->getExceptionClass();
            throw new {exceptionClass}(
                "Definition " . definition
                . " must implement " . interfaceClass
            );
        }

        let this->services[name] = definition;

        return this;
    }

    /**
     * Get the exception class to throw on errors.
     *
     * @return class-string<Throwable>
     */
    abstract protected function getExceptionClass() -> string;

    /**
     * Get the interface/class that all registered services must implement.
     * This allows different locators to enforce different contracts.
     *
     * @return class-string
     */
    abstract protected function getInterfaceClass() -> string;

    /**
     * Get the service class name for a given name.
     *
     * @return class-string<T>
     *
     * @throws Exception
     */
    protected function getService(string name) -> string
    {
        var exceptionClass;

        if (! isset(this->services[name])) {
            let exceptionClass = this->getExceptionClass();
            throw new {exceptionClass}(
                "Service " . name . " is not registered"
            );
        }

        return this->services[name];
    }

    /**
     * Get the default services for this locator.
     *
     * @return array<string, class-string<T>>
     */
    abstract protected function getServices() -> array;
}
