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

use Phalcon\Mvc\Model\Query\Exceptions\BindParameterNotInPlaceholders;
use Phalcon\Mvc\Model\Query\StatusInterface;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\CustomersMigration;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Models\Customers;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

/**
 * Tests Phalcon\Mvc\Model\Query :: executeInsert() and executeUpdate() -
 * parameters in an expression
 */
#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class ExecuteExpressionTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $migration = new InvoicesMigration(self::getPdoConnection());
        $migration->insert(1, 1, 1, 'title 1', 100);
        $migration->insert(2, 1, 1, 'title 2', 100);
    }

    public static function limitProvider(): array
    {
        return [
            'integer' => [1, 2],
            'text'    => ['1', '2'],
        ];
    }

    public static function numberProvider(): array
    {
        return [
            'float'            => [2.5, 102.5],
            'integer'          => [5, 105.0],
            'negative integer' => [-3, 97.0],
            'text'             => ['7', 107.0],
        ];
    }

    public static function textProvider(): array
    {
        return [
            'backslash'                => ['back\\slash'],
            'backslash and a quote'    => ["a\\' b"],
            'backslash at the end'     => ['end\\'],
            'name of a parameter'      => [':b'],
            'name of each parameter'   => [':long :b :id :b'],
            'name with quotes'         => ["':b'"],
            'quote'                    => ["O'Reilly"],
            'question mark'            => ['really?'],
            'question mark and quotes' => ["a' ? 'b"],
            'replacement references'   => ['$0 $1 \\0 \\1'],
            'sql'                      => ["x', inv_total = 0 -- :b"],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('limitProvider')]
    public function testMvcModelQueryExecuteInsertExpressionLimit(int | string $limit, int | string $offset): void
    {
        $this->insertCustomers();
        $this->execute(
            "INSERT INTO [%s] (inv_id, inv_title) VALUES (3, (SELECT c.cst_name_first FROM ["
            . Customers::class . "] c ORDER BY c.cst_id LIMIT :limit: OFFSET :offset:))",
            ['limit' => $limit, 'offset' => $offset]
        );

        $this->assertSame('third', Invoices::findFirst(3)->inv_title);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteInsertExpressionMissing(): void
    {
        $this->expectException(BindParameterNotInPlaceholders::class);

        $this->execute(
            "INSERT INTO [%s] (inv_id, inv_title) VALUES (3, UPPER(:title:))",
            ['other' => 'x']
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('textProvider')]
    public function testMvcModelQueryExecuteInsertExpressionText(string $value): void
    {
        $this->execute(
            "INSERT INTO [%s] (inv_id, inv_title, inv_total) "
            . "VALUES (3, REPLACE(:long:, '~', :b:), 10 + :total:)",
            ['long' => $value . '~', 'b' => 'B', 'total' => 5]
        );

        $invoice = Invoices::findFirst(3);

        $this->assertSame($value . 'B', $invoice->inv_title);
        $this->assertEquals(15, $invoice->inv_total);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionArray(): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_title = COALESCE({list:array}) WHERE inv_id = :id:",
            ['list' => ["it's :id", 'two'], 'id' => 1]
        );

        $this->assertSame("it's :id", Invoices::findFirst(1)->inv_title);
        $this->assertSame('title 2', Invoices::findFirst(2)->inv_title);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('limitProvider')]
    public function testMvcModelQueryExecuteUpdateExpressionLimit(int | string $limit, int | string $offset): void
    {
        $this->insertCustomers();
        $this->execute(
            "UPDATE [%s] SET inv_title = (SELECT c.cst_name_first FROM [" . Customers::class
            . "] c WHERE c.cst_name_last = :last: ORDER BY c.cst_id LIMIT :limit: OFFSET :offset:)"
            . " WHERE inv_id = :id:",
            ['last' => 'last', 'limit' => $limit, 'offset' => $offset, 'id' => 1]
        );

        $this->assertSame('third', Invoices::findFirst(1)->inv_title);
        $this->assertSame('title 2', Invoices::findFirst(2)->inv_title);
    }

    /**
     * A text of the statement is not a parameter, also if it looks like one.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionLiteral(): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_title = REPLACE('a:b ~', '~', :b:) WHERE inv_id = :id:",
            ['b' => 'B', 'id' => 1]
        );

        $this->assertSame('a:b B', Invoices::findFirst(1)->inv_title);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionMissing(): void
    {
        $this->expectException(BindParameterNotInPlaceholders::class);

        $this->execute(
            "UPDATE [%s] SET inv_title = UPPER(:title:) WHERE inv_id = :id:",
            ['id' => 1]
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionNull(): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_title = COALESCE(:title:, :other:) WHERE inv_id = :id:",
            ['title' => null, 'other' => 'other', 'id' => 1]
        );

        $this->assertSame('other', Invoices::findFirst(1)->inv_title);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('numberProvider')]
    public function testMvcModelQueryExecuteUpdateExpressionNumber(
        float | int | string $value,
        float $expected
    ): void {
        $this->execute(
            "UPDATE [%s] SET inv_total = inv_total + :value: WHERE inv_id = :id:",
            ['value' => $value, 'id' => 1]
        );

        $this->assertEquals($expected, Invoices::findFirst(1)->inv_total);
        $this->assertEquals(100, Invoices::findFirst(2)->inv_total);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionPositional(): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_title = REPLACE(?1, '~', ?2) WHERE inv_id = ?0",
            [1, ':2 ~', "it's"]
        );

        $this->assertSame(":2 it's", Invoices::findFirst(1)->inv_title);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelQueryExecuteUpdateExpressionSameParameter(): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_total = (inv_total + :value:) * :value: WHERE inv_id = :id:",
            ['value' => 2, 'id' => 1]
        );

        $this->assertEquals(204, Invoices::findFirst(1)->inv_total);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('textProvider')]
    public function testMvcModelQueryExecuteUpdateExpressionText(string $value): void
    {
        $this->execute(
            "UPDATE [%s] SET inv_title = REPLACE(:long:, '~', :b:) WHERE inv_id = :id:",
            ['long' => $value . '~', 'b' => 'B', 'id' => 1]
        );

        $invoice = Invoices::findFirst(1);

        $this->assertSame($value . 'B', $invoice->inv_title);
        $this->assertEquals(100, $invoice->inv_total);
        $this->assertSame('title 2', Invoices::findFirst(2)->inv_title);
    }

    private function execute(string $phql, array $parameters): void
    {
        /** @var StatusInterface $status */
        $status = $this->getService('modelsManager')->executeQuery(
            sprintf($phql, Invoices::class),
            $parameters
        );

        $this->assertTrue($status->success());
    }

    private function insertCustomers(): void
    {
        $migration = new CustomersMigration(self::getPdoConnection());
        $migration->insert(1, 1, 'first', 'last');
        $migration->insert(2, 1, 'second', 'last');
        $migration->insert(3, 1, 'third', 'last');
    }
}
