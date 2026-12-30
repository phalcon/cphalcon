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

namespace Phalcon\Tests\Unit\Support\Collection;

use Phalcon\Support\Collection;
use stdClass;

final class ColumnTest extends AbstractCollectionTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionColumnExtractsFromArrays(): void
    {
        $collection = new Collection([
            'a' => ['name' => 'Alice', 'age' => 30],
            'b' => ['name' => 'Bob',   'age' => 25],
        ]);

        $this->assertSame(
            ['a' => 'Alice', 'b' => 'Bob'],
            $collection->column('name')
        );
    }

    /**
     * A key of a nested collection comes before a method with the same name.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testSupportCollectionColumnExtractsFromCollectionKey(): void
    {
        $collection = new Collection([
            'a' => new Collection(['name' => 'Alice', 'count' => 30]),
            'b' => new Collection(['name' => 'Bob',   'count' => 25]),
        ]);

        $this->assertSame(['a' => 'Alice', 'b' => 'Bob'], $collection->column('name'));
        $this->assertSame(['a' => 30, 'b' => 25], $collection->column('count'));
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testSupportCollectionColumnExtractsFromCollectionMethod(): void
    {
        $collection = new Collection([
            'a' => new Collection(['x' => 1, 'y' => 2]),
            'b' => new Collection(),
        ]);

        $this->assertSame(['a' => 2, 'b' => 0], $collection->column('count'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionColumnExtractsFromObjectMethod(): void
    {
        $obj = new class () {
            public function name(): string
            {
                return 'X';
            }
        };

        $collection = new Collection(['a' => $obj]);

        $this->assertSame(['a' => 'X'], $collection->column('name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionColumnExtractsFromObjectProperty(): void
    {
        $row1       = new stdClass();
        $row1->name = 'Alice';
        $row2       = new stdClass();
        $row2->name = 'Bob';

        $collection = new Collection(['a' => $row1, 'b' => $row2]);

        $this->assertSame(
            ['a' => 'Alice', 'b' => 'Bob'],
            $collection->column('name')
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionColumnReturnsNullWhenMissing(): void
    {
        $collection = new Collection(['a' => ['x' => 1]]);

        $this->assertSame(['a' => null], $collection->column('missing'));
    }
}
