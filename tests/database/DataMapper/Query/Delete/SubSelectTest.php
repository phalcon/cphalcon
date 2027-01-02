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

namespace Phalcon\Tests\Database\DataMapper\Query\Delete;

use Phalcon\DataMapper\Pdo\Exception\InnerSelectHasValues;
use Phalcon\DataMapper\Query\QueryFactory;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Database\DataMapper\Fake\RowsTrait;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class SubSelectTest extends AbstractDatabaseTestCase
{
    use RowsTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryDeleteInnerSelectWithValues(): void
    {
        $connection = $this->getConnectionWithRows();
        $factory    = new QueryFactory();
        $inner      = $factory->newSelect($connection);
        $delete     = $factory->newDelete($connection);

        $inner->columns(['id'])->from('dm_rows')->where('owner = ', 'ann');

        $this->expectException(InnerSelectHasValues::class);

        $delete->where('id IN ', $inner);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryDeleteSubSelectWithValues(): void
    {
        $connection = $this->getConnectionWithRows([[1, 'ann', null], [2, 'bob', null], [3, 'ann', null]]);
        $delete = (new QueryFactory())->newDelete($connection);
        $delete
            ->from('dm_rows')
            ->where('id > ', 1)
            ->where(
                'id IN ',
                $delete->subSelect()->columns(['row_id'])->from('dm_owners')->where('name = ', 'ann')
            )
            ->perform()
        ;

        $this->assertEquals(
            [
                ['id' => 1, 'owner' => 'ann', 'note' => null],
                ['id' => 2, 'owner' => 'bob', 'note' => null],
            ],
            $this->getRows($connection)
        );
    }
}
