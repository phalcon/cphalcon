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

namespace Phalcon\Tests\Database\DataMapper\Query\Update;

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
    public function testDMQueryUpdateGetBindValues(): void
    {
        $connection = self::getDataMapperConnection();
        $factory    = new QueryFactory();
        $update     = $factory->newUpdate($connection);

        $expected = [];
        $actual   = $update->getBindValues();
        $this->assertEquals($expected, $actual);

        $update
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
        $actual   = $update->getBindValues();
        $this->assertEquals($expected, $actual);

        $update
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
        $actual   = $update->getBindValues();
        $this->assertEquals($expected, $actual);
    }

    /**
     * A value of bindValue() is not from the last row
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryUpdateGetBindValuesBeforeColumn(): void
    {
        $update = (new QueryFactory())->newUpdate(self::getDataMapperConnection());

        $update->bindValue('note', 'text')->column('note');
        $this->assertSame(['note' => ['text', PDO::PARAM_STR]], $update->getBindValues());

        $update->bindValue('note', 'next')->column('note');
        $this->assertSame(['note' => ['next', PDO::PARAM_STR]], $update->getBindValues());

        $update->column('note', 'private');
        $update->bindValue('note', 'one')->column('note');
        $this->assertSame(['note' => ['one', PDO::PARAM_STR]], $update->getBindValues());

        $update->column('note', 'private');
        $update->bindValues(['note' => 'two'])->column('note');
        $this->assertSame(['note' => ['two', PDO::PARAM_STR]], $update->getBindValues());
    }

    /**
     * set() removes the value, and a column with no value does not bind one
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryUpdateGetBindValuesAfterSet(): void
    {
        $update = (new QueryFactory())->newUpdate(self::getDataMapperConnection());

        $update->column('note', 'private')->set('note', 'NOW()')->column('note');
        $this->assertSame([], $update->getBindValues());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryUpdateGetBindValuesNull(): void
    {
        $update = (new QueryFactory())->newUpdate(self::getDataMapperConnection());

        $update->columns(['id' => 1, 'note' => null]);
        $this->assertSame(
            ['id' => [1, PDO::PARAM_INT], 'note' => [null, PDO::PARAM_NULL]],
            $update->getBindValues()
        );

        // A column with no value is for bindValue()
        $update->columns(['owner']);
        $this->assertArrayNotHasKey('owner', $update->getBindValues());
    }

    /**
     * A `null` does not keep the value of the row before
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMQueryUpdateGetBindValuesSecondRow(): void
    {
        $update = (new QueryFactory())->newUpdate(self::getDataMapperConnection());

        $update->from('dm_rows')->columns(['id' => 1, 'note' => 'private']);
        $update->columns(['id' => 2, 'note' => null]);
        $this->assertSame([null, PDO::PARAM_NULL], $update->getBindValues()['note']);

        $update->column('note', 'private');
        $update->column('note', null);
        $this->assertSame([null, PDO::PARAM_NULL], $update->getBindValues()['note']);

        $update->column('note', 'private');
        $update->reset();
        $update->column('note', null);
        $this->assertSame([null, PDO::PARAM_NULL], $update->getBindValues()['note']);
    }
}
