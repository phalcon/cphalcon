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

namespace Phalcon\Tests\Unit\Support\Helper\Arr;

use Phalcon\Support\Helper\Arr\Order;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

final class OrderTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperArrOrder(): void
    {
        $object     = new Order();
        $collection = [
            [
                'id'   => 2,
                'name' => 'Paul',
            ],
            [
                'id'   => 3,
                'name' => 'Peter',
            ],
            [
                'id'   => 1,
                'name' => 'John',
            ],
        ];

        $expected = [
            [
                'id'   => 1,
                'name' => 'John',
            ],
            [
                'id'   => 2,
                'name' => 'Paul',
            ],
            [
                'id'   => 3,
                'name' => 'Peter',
            ],
        ];
        $actual = $object($collection, 'id');
        $this->assertSame($expected, $actual);

        $expected = [
            [
                'id'   => 3,
                'name' => 'Peter',
            ],
            [
                'id'   => 2,
                'name' => 'Paul',
            ],
            [
                'id'   => 1,
                'name' => 'John',
            ],
        ];
        $actual = $object($collection, 'id', $object::ORDER_DESC);
        $this->assertSame($expected, $actual);

        $collection = [
            (object)[
                'id'   => 2,
                'name' => 'Paul',
            ],
            (object)[
                'id'   => 3,
                'name' => 'Peter',
            ],
            (object)[
                'id'   => 1,
                'name' => 'John',
            ],
        ];

        $expected = [
            (object)[
                'id'   => 1,
                'name' => 'John',
            ],
            (object)[
                'id'   => 2,
                'name' => 'Paul',
            ],
            (object)[
                'id'   => 3,
                'name' => 'Peter',
            ],
        ];
        $actual = $object($collection, 'id');
        $this->assertEquals($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testSupportHelperArrOrderEqualValues(): void
    {
        $object = new Order();
        $paul   = ['name' => 'Paul', 'age' => 30];
        $anna   = ['name' => 'Anna', 'age' => 25];
        $john   = ['name' => 'John', 'age' => 30];

        $expected = [$anna, $paul, $john];
        $actual   = $object([$paul, $anna, $john], 'age');
        $this->assertSame($expected, $actual);

        $expected = [$paul, $john, $anna];
        $actual   = $object([$paul, $anna, $john], 'age', $object::ORDER_DESC);
        $this->assertSame($expected, $actual);

        $paul = (object) $paul;
        $anna = (object) $anna;
        $john = (object) $john;

        $expected = [$anna, $paul, $john];
        $actual   = $object(['p' => $paul, 'a' => $anna, 'j' => $john], 'age');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testSupportHelperArrOrderFlags(): void
    {
        $object = new Order();
        $ten    = ['file' => 'img10'];
        $two    = ['file' => 'img2'];

        $expected = [$ten, $two];
        $actual   = $object([$two, $ten], 'file');
        $this->assertSame($expected, $actual);

        $expected = [$two, $ten];
        $actual   = $object([$ten, $two], 'file', $object::ORDER_ASC, SORT_NATURAL);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testSupportHelperArrOrderFloatValues(): void
    {
        $object = new Order();
        $first  = ['name' => 'first', 'price' => 1.9];
        $second = ['name' => 'second', 'price' => 1.2];
        $third  = ['name' => 'third', 'price' => 2.5];

        $expected = [$second, $first, $third];
        $actual   = $object([$first, $second, $third], 'price');
        $this->assertSame($expected, $actual);

        $expected = [$third, $first, $second];
        $actual   = $object([$first, $second, $third], 'price', $object::ORDER_DESC);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testSupportHelperArrOrderNullValues(): void
    {
        $object = new Order();
        $zero   = ['score' => 0];
        $minus  = ['score' => -5];
        $null   = ['score' => null];

        $expected = [$null, $minus, $zero];
        $actual   = $object([$zero, $minus, $null], 'score');
        $this->assertSame($expected, $actual);

        $actual = $object([$null, $zero, $minus], 'score');
        $this->assertSame($expected, $actual);
    }
}
