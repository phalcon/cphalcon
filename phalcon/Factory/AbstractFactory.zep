
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Factory;

use Phalcon\Contracts\Factory\FactoryTypes;

/**
 * @phpstan-import-type factory_services from FactoryTypes
 */
abstract class AbstractFactory
{
    /**
     * @phpstan-var factory_services
     */
    protected array mapper = [];

    /**
     * Returns the exception class for the factory
     *
     * @return class-string<\Exception>
     */
    abstract protected function getExceptionClass() -> string;

    /**
     * Checks if a service exists and throws an exception
     */
    protected function getService(string name) -> var
    {
        var exceptionClass;

        if unlikely !isset this->mapper[name] {
            let exceptionClass = this->getExceptionClass();
            throw new {exceptionClass}("Service " . name . " is not registered");
        }

        return this->mapper[name];
    }

    /**
     * Returns the adapters for the factory
     *
     * @phpstan-return factory_services
     */
    abstract protected function getServices() -> array;

    /**
     * Initialize services/add new services
     *
     * @phpstan-param factory_services $services
     */
    protected function init(array services = []) -> void
    {
        var adapters;

        let adapters = this->getServices(),
            adapters = array_merge(adapters, services);

        let this->mapper = array_replace(this->mapper, adapters);
    }
}
