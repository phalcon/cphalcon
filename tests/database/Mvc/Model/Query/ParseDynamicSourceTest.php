<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

declare(strict_types=1);

namespace Phalcon\Tests\Database\Mvc\Model\Query;

use Phalcon\Mvc\Model\Query;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\CustomersDefaultsMigration;
use Phalcon\Tests\Support\Migrations\CustomersMigration;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Models\CustomersSourceSwitchable;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Models\InvoicesMap;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;
use ReflectionProperty;

use function array_key_first;
use function str_replace;

/**
 * A model can change its source after a statement is in the PHQL cache. The
 * next query must use the new source at each place of the statement.
 */
#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class ParseDynamicSourceTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    private const SOURCE_FIRST  = 'co_customers';
    private const SOURCE_SECOND = 'co_customers_defaults';

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $connection = self::getPdoConnection();
        (new CustomersMigration($connection))->insert(1, 1, 'first');
        (new CustomersDefaultsMigration($connection))->insert(1, 1, 'second');
        (new InvoicesMigration($connection))->insert(1, 1, 1, 'title 1', 100);

        Query::clean();
    }

    public function tearDown(): void
    {
        Query::clean();

        parent::tearDown();
    }

    public static function statementProvider(): array
    {
        return [
            'delete'                     => [
                'DELETE FROM [C] WHERE [C].cst_id = 1',
            ],
            'delete with an alias'       => [
                'DELETE FROM [C] AS c WHERE c.cst_id = 1',
            ],
            'insert'                     => [
                "INSERT INTO [C] (cst_name_first) VALUES ('x')",
            ],
            'join'                       => [
                'SELECT i.inv_id, c.* FROM [I] AS i JOIN [C] AS c ON c.cst_id = i.inv_cst_id',
            ],
            'join with no alias'         => [
                'SELECT [C].cst_id FROM [I] JOIN [C] ON [C].cst_id = [I].inv_cst_id',
            ],
            'select'                     => [
                'SELECT * FROM [C]',
            ],
            'select with a model name'   => [
                'SELECT [C].cst_id FROM [C] WHERE [C].cst_id = 1 ORDER BY [C].cst_id',
            ],
            'select with an alias'       => [
                'SELECT c.cst_id FROM [C] AS c WHERE c.cst_id = 1',
            ],
            'subselect'                  => [
                'SELECT i.inv_id FROM [I] AS i WHERE i.inv_cst_id IN (SELECT c.cst_id FROM [C] AS c)',
            ],
            'subselect with no alias'    => [
                'SELECT [I].inv_id FROM [I] WHERE [I].inv_cst_id IN (SELECT [C].cst_id FROM [C])',
            ],
            'update'                     => [
                "UPDATE [C] SET cst_name_first = 'x' WHERE [C].cst_id = 1",
            ],
            'update with a join'         => [
                "UPDATE [I] AS i JOIN [C] AS c ON c.cst_id = i.inv_cst_id "
                . "SET i.inv_title = 'x' WHERE c.cst_id = 1",
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryParseDynamicSourceExecute(): void
    {
        $manager = $this->getService('modelsManager');
        $phql    = $this->getPhql(
            'SELECT c.cst_name_first FROM [I] AS i JOIN [C] AS c ON c.cst_id = i.inv_cst_id'
        );

        $this->assertSame('first', $manager->executeQuery($phql)->getFirst()->cst_name_first);

        $this->switchSource(self::SOURCE_SECOND);

        $this->assertSame('second', $manager->executeQuery($phql)->getFirst()->cst_name_first);
    }

    /**
     * The relation gives the intermediate model. Its name is not in the
     * statement.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryParseDynamicSourceIntermediateModel(): void
    {
        $this->getService('modelsManager')->addHasManyToMany(
            new Invoices(),
            'inv_cst_id',
            CustomersSourceSwitchable::class,
            'cst_id',
            'cst_status_flag',
            InvoicesMap::class,
            'id',
            ['alias' => InvoicesMap::class]
        );

        $this->checkSources(
            'SELECT i.inv_id FROM [I] AS i JOIN [' . InvoicesMap::class . ']'
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('statementProvider')]
    public function testMvcModelQueryParseDynamicSourceStatement(string $phql): void
    {
        $this->checkSources($phql);
    }

    /**
     * A statement is not prepared again when no source is different.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryParseDynamicSourceUsesCache(): void
    {
        $phql  = $this->getPhql('SELECT * FROM [C]');
        $first = (new Query($phql, $this->container))->parse();

        $property    = new ReflectionProperty(Query::class, 'internalPhqlCache');
        $cache       = $property->getValue();
        $key         = array_key_first($cache);
        $cached      = $first + ['cached' => true];
        $cache[$key] = $cached;
        $property->setValue(null, $cache);

        $this->assertSame($cached, (new Query($phql, $this->container))->parse());
        $this->assertSame($cached, (new Query($phql))->parse());
    }

    private function checkSources(string $statement): void
    {
        $phql  = $this->getPhql($statement);
        $first = (new Query($phql, $this->container))->parse();

        $this->switchSource(self::SOURCE_SECOND);
        $second = (new Query($phql, $this->container))->parse();

        Query::clean();
        $expected = (new Query($phql, $this->container))->parse();

        $this->assertNotSame($first, $expected);
        $this->assertSame($expected, $second);

        /**
         * The new statement is in the cache, and the first source is used
         * again when the model goes back to it
         */
        $this->assertSame($expected, (new Query($phql, $this->container))->parse());

        $this->switchSource(self::SOURCE_FIRST);
        $this->assertSame($first, (new Query($phql, $this->container))->parse());
    }

    private function getPhql(string $statement): string
    {
        return str_replace(
            ['[C]', '[I]'],
            ['[' . CustomersSourceSwitchable::class . ']', '[' . Invoices::class . ']'],
            $statement
        );
    }

    private function switchSource(string $source): void
    {
        $this->getService('modelsManager')
             ->load(CustomersSourceSwitchable::class)
             ->switchSource($source)
        ;
    }
}
