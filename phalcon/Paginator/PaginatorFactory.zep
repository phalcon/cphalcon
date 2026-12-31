
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Paginator;

use Phalcon\Config\Config;
use Phalcon\Config\ConfigInterface;
use Phalcon\Contracts\Paginator\PaginatorTypes;
use Phalcon\Factory\AbstractFactory;
use Phalcon\Factory\Traits\ConfigTrait;
use Phalcon\Paginator\Adapter\AdapterInterface;
use Phalcon\Paginator\Adapter\Model;
use Phalcon\Paginator\Adapter\NativeArray;
use Phalcon\Paginator\Adapter\QueryBuilder;
use Phalcon\Paginator\Adapter\QueryBuilderCursor;

/**
 * @phpstan-import-type paginator_config from PaginatorTypes
 * @phpstan-import-type paginator_factory_options from PaginatorTypes
 * @phpstan-import-type paginator_services from PaginatorTypes
 */
class PaginatorFactory extends AbstractFactory
{
    use ConfigTrait;

    /**
     * AdapterFactory constructor.
     *
     * @param paginator_services $services
     */
    public function __construct(array services = [])
    {
        this->init(services);
    }

    /**
     * Factory to create an instance from a Config object
     *
     *```php
     * use Phalcon\Paginator\PaginatorFactory;
     *
     * $builder = $this
     *      ->modelsManager
     *      ->createBuilder()
     *      ->columns("inv_id, inv_title")
     *      ->from(Invoices::class)
     *      ->orderBy("inv_title");
     *
     * $options = [
     *     "adapter" => "queryBuilder",
     *     "options" => [
     *         "builder" => $builder,
     *         "limit"   => 20,
     *         "page"    => 1,
     *     ],
     * ];
     *
     * $paginator = (new PaginatorFactory())->load($options);
     *```
     *
     * @param Config|paginator_factory_options $config
     */
    public function load(var config) -> <AdapterInterface>
    {
        var nameAndOptions;

        let nameAndOptions = this->getNameAndOptions(config);

        return this->newInstance(nameAndOptions[0], nameAndOptions[1]);
    }

    /**
     * Create a new instance of the adapter
     *
     * @param paginator_config $options
     */
    public function newInstance(string name,  array options = []) -> <AdapterInterface>
    {
        var definition;

        let definition = this->getService(name);

        return create_instance_params(
            definition,
            [
                options
            ]
        );
    }

    /**
     * @return class-string<\Exception>
     */
    protected function getExceptionClass() -> string
    {
        return Exception::class;
    }

    /**
     * Returns the available adapters
     *
     * @return paginator_services
     */
    protected function getServices() -> array
    {
        return [
            "model"               : Model::class,
            "nativeArray"         : NativeArray::class,
            "queryBuilder"        : QueryBuilder::class,
            "queryBuilderCursor"  : QueryBuilderCursor::class
        ];
    }
}
