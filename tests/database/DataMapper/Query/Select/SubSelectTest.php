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

namespace Phalcon\Tests\Database\DataMapper\Query\Select;

use Phalcon\DataMapper\Pdo\Exception\InnerSelectHasValues;
use Phalcon\DataMapper\Query\QueryFactory;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Database\DataMapper\Fake\RowsTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

use function preg_replace;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class SubSelectTest extends AbstractDatabaseTestCase
{
    use RowsTrait;

    /**
     * @return array<string, array{string}>
     */
    public static function providerJoinMethods(): array
    {
        return [
            'appendJoin' => ['appendJoin'],
            'join'       => ['join'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerJoinMethods')]
    public function testDMQuerySelectJoinInnerSelectWithValues(string $method): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $inner      = $factory->newSelect($connection);
        $select     = $factory->newSelect($connection);

        $inner->columns(['cst_id'])->from('co_customers')->where('cst_status_flag = ', 5);
        $select->from('co_invoices');

        $this->expectException(InnerSelectHasValues::class);

        if ('join' === $method) {
            $select->join($select::JOIN_LEFT, 'co_customers', 'cst_id IN ', $inner);
        } else {
            $select->join($select::JOIN_LEFT, 'co_customers', 'cst_id = inv_cst_id');
            $select->appendJoin(' AND cst_id IN ', $inner);
        }
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQuerySelectJoinSubSelectWithValues(): void
    {
        $select = (new QueryFactory())->newSelect(self::getDataMapperConnection());
        $inner  = $select->subSelect();

        $inner->columns(['cst_id'])->from('co_customers')->where('cst_status_flag = ', 5);
        $select
            ->from('co_invoices')
            ->join($select::JOIN_LEFT, 'co_customers', 'cst_id IN ', $inner)
            ->where('inv_id > ', 2)
        ;

        $this->assertSame([5, 2], array_column(array_values($select->getBindValues()), 0));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-01-20
     */
    public function testDMQuerySelectSubSelect(): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $select     = $factory->newSelect($connection);

        $select
            ->from(
                $select
                    ->subSelect()
                    ->columns(['inv_id'])
                    ->from('co_invoices')
                    ->asAlias('inv')
                    ->getStatement()
            );

        $expected = "SELECT * FROM (SELECT inv_id FROM co_invoices) AS inv";
        $actual   = $select->getStatement();
        $this->assertEquals($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQuerySelectInnerSelectWithoutValues(): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $inner      = $factory->newSelect($connection);
        $select     = $factory->newSelect($connection);

        $inner->columns(['inv_id'])->from('co_invoices')->where('inv_status_flag = 1');
        $select->from('co_invoices')->where('inv_id > ', 2)->where('inv_id IN ', $inner);

        $this->assertStringContainsString(
            'inv_id IN (SELECT inv_id FROM co_invoices WHERE inv_status_flag = 1)',
            (string) preg_replace('/\s+/', ' ', $select->getStatement())
        );
    }

    /**
     * The placeholders of the two queries have the same names
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQuerySelectInnerSelectWithValues(): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $inner      = $factory->newSelect($connection);
        $select     = $factory->newSelect($connection);

        $inner->columns(['inv_id'])->from('co_invoices')->where('inv_cst_id = ', 5);
        $select->from('co_invoices')->where('inv_id > ', 2);

        $this->expectException(InnerSelectHasValues::class);
        $this->expectExceptionMessage(
            'The inner select has its own values. Make it with subSelect() of the outer query'
        );

        $select->where('inv_id IN ', $inner);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQuerySelectSubSelectWithValues(): void
    {
        $connection = $this->getConnectionWithRows([[1, 'ann', null], [2, 'bob', null], [3, 'ann', null]]);
        $select     = (new QueryFactory())->newSelect($connection);

        $select
            ->columns(['id'])
            ->from('dm_rows')
            ->where('id > ', 1)
            ->where(
                'id IN ',
                $select->subSelect()->columns(['row_id'])->from('dm_owners')->where('name = ', 'ann')
            )
        ;

        $this->assertEquals([['id' => 3]], $select->fetchAll());
    }
}
