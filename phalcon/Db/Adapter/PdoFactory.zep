
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Db\Adapter;

use Phalcon\Config\ConfigInterface;
use Phalcon\Contracts\Db\DbTypes;
use Phalcon\Db\Adapter\Pdo\Mysql;
use Phalcon\Db\Adapter\Pdo\Postgresql;
use Phalcon\Db\Adapter\Pdo\Sqlite;
use Phalcon\Db\Exception;
use Phalcon\Factory\AbstractFactory;
use Phalcon\Factory\Traits\ConfigTrait;

/**
 * @phpstan-import-type db_descriptor from DbTypes
 */
class PdoFactory extends AbstractFactory
{
    use ConfigTrait;

    /**
     * Constructor
     *
     * @phpstan-param array<string, class-string<AdapterInterface>> $services
     */
    public function __construct(array services = [])
    {
        this->init(services);
    }

    /**
     * Factory to create an instance from a Config object
     *
     * @param array<string, mixed>|ConfigInterface config = [
     *     'adapter' => 'mysql',
     *     'options' => [
     *         'host' => 'localhost',
     *         'port' => '3306',
     *         'dbname' => 'blog',
     *         'username' => 'sigma'
     *         'password' => 'secret',
     *         'dialectClass' => null,
     *         'options' => [],
     *         'dsn' => null,
     *         'charset' => 'utf8mb4'
     *     ]
     * ]
     */
    public function load(var config) ->  <AdapterInterface>
    {
        var nameAndOptions;

        let nameAndOptions = this->getNameAndOptions(config);

        return this->newInstance(nameAndOptions[0], nameAndOptions[1]);
    }

    /**
     * Create a new instance of the adapter
     *
     * @phpstan-param db_descriptor $options
     */
    public function newInstance(string name,  array options = []) ->  <AdapterInterface>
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
     * @return array<string, string>
     */
    protected function getServices() -> array
    {
        return [
            "mysql"      : Mysql::class,
            "postgresql" : Postgresql::class,
            "sqlite"     : Sqlite::class
        ];
    }
}
