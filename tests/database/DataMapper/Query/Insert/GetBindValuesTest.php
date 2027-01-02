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

namespace Phalcon\Tests\Database\DataMapper\Query\Insert;

use PDO;
use Phalcon\DataMapper\Query\QueryFactory;
use Phalcon\Tests\AbstractDatabaseTestCase;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class GetBindValuesTest extends AbstractDatabaseTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-01-20
     */
    public function testDMQueryInsertGetBindValues(): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $insert     = $factory->newInsert($connection);

        $expected = [];
        $actual   = $insert->getBindValues();
        $this->assertEquals($expected, $actual);

        $insert
            ->bindValues(
                [
                    'one'   => 100,
                    'two'   => null,
                    'three' => true,
                    'four'  => [1, 2, 3],
                ]
            );

        $expected = [
            'one'   => [100, PDO::PARAM_INT],
            'two'   => [null, PDO::PARAM_NULL],
            'three' => [true, PDO::PARAM_BOOL],
            'four'  => [[1, 2, 3], PDO::PARAM_STR],
        ];
        $actual   = $insert->getBindValues();
        $this->assertEquals($expected, $actual);

        $insert
            ->bindValues(
                [
                    'five' => 'active',
                ]
            );

        $expected = [
            'one'   => [100, PDO::PARAM_INT],
            'two'   => [null, PDO::PARAM_NULL],
            'three' => [true, PDO::PARAM_BOOL],
            'four'  => [[1, 2, 3], PDO::PARAM_STR],
            'five'  => ['active', PDO::PARAM_STR],
        ];
        $actual   = $insert->getBindValues();
        $this->assertEquals($expected, $actual);
    }

    /**
     * A value of bindValue() is not from the last row
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryInsertGetBindValuesBeforeColumn(): void
    {
        $insert = (new QueryFactory())->newInsert(self::getDataMapperConnection());

        $insert->bindValue('note', 'text')->column('note');
        $this->assertSame(['note' => ['text', PDO::PARAM_STR]], $insert->getBindValues());

        $insert->bindValue('note', 'next')->column('note');
        $this->assertSame(['note' => ['next', PDO::PARAM_STR]], $insert->getBindValues());

        $insert->column('note', 'private');
        $insert->bindValue('note', 'one')->column('note');
        $this->assertSame(['note' => ['one', PDO::PARAM_STR]], $insert->getBindValues());

        $insert->column('note', 'private');
        $insert->bindValues(['note' => 'two'])->column('note');
        $this->assertSame(['note' => ['two', PDO::PARAM_STR]], $insert->getBindValues());
    }

    /**
     * set() removes the value, and a column with no value does not bind one
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryInsertGetBindValuesAfterSet(): void
    {
        $insert = (new QueryFactory())->newInsert(self::getDataMapperConnection());

        $insert->column('note', 'private')->set('note', 'NOW()')->column('note');
        $this->assertSame([], $insert->getBindValues());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryInsertGetBindValuesNull(): void
    {
        $insert = (new QueryFactory())->newInsert(self::getDataMapperConnection());

        $insert->columns(['id' => 1, 'note' => null]);
        $this->assertSame(
            ['id' => [1, PDO::PARAM_INT], 'note' => [null, PDO::PARAM_NULL]],
            $insert->getBindValues()
        );

        // A column with no value is for bindValue()
        $insert->columns(['owner']);
        $this->assertArrayNotHasKey('owner', $insert->getBindValues());
    }

    /**
     * A `null` does not keep the value of the row before
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryInsertGetBindValuesSecondRow(): void
    {
        $insert = (new QueryFactory())->newInsert(self::getDataMapperConnection());

        $insert->into('dm_rows')->columns(['id' => 1, 'note' => 'private']);
        $insert->columns(['id' => 2, 'note' => null]);
        $this->assertSame([null, PDO::PARAM_NULL], $insert->getBindValues()['note']);

        $insert->column('note', 'private');
        $insert->column('note', null);
        $this->assertSame([null, PDO::PARAM_NULL], $insert->getBindValues()['note']);

        $insert->column('note', 'private');
        $insert->reset();
        $insert->column('note', null);
        $this->assertSame([null, PDO::PARAM_NULL], $insert->getBindValues()['note']);
    }
}
