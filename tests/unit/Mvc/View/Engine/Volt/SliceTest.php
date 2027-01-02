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

namespace Phalcon\Tests\Unit\Mvc\View\Engine\Volt;

use ArrayIterator;
use ArrayObject;
use Countable;
use IteratorAggregate;
use Phalcon\Mvc\View;
use Phalcon\Mvc\View\Engine\Volt;
use Phalcon\Support\Collection;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use Traversable;

class SliceTest extends AbstractUnitTestCase
{
    /**
     * @return array<int, array{0: mixed, 1: int, 2: int|null, 3: mixed}>
     */
    public static function provideSlice(): array
    {
        /**
         * The iterator of this object is an aggregate too
         */
        $nested = new class implements Countable, IteratorAggregate {
            public function count(): int
            {
                return 4;
            }

            public function getIterator(): Traversable
            {
                return new ArrayObject([0, 1, 2, 3]);
            }
        };

        /**
         * The object is countable but its iterator is not
         */
        $generator = new class implements Countable, IteratorAggregate {
            public function count(): int
            {
                return 4;
            }

            public function getIterator(): Traversable
            {
                yield from [0, 1, 2, 3];
            }
        };

        return [
            ['hello', 1, null, 'ello'],
            ['hello', 0, 2, 'hel'],
            [[0, 1, 2, 3], 1, 2, [1, 2]],
            [new ArrayIterator([0, 1, 2, 3]), 1, 2, [1, 2]],
            [new ArrayObject([0, 1, 2, 3]), 1, 2, [1, 2]],
            [new ArrayObject([0, 1, 2, 3]), 1, null, [1, 2, 3]],
            [new Collection([0, 1, 2, 3]), 1, 2, [1, 2]],
            [$nested, 1, 2, [1, 2]],
            [$generator, 1, null, [1, 2, 3]],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    #[DataProvider('provideSlice')]
    public function testMvcViewEngineVoltSlice(mixed $value, int $start, int | null $end, mixed $expected): void
    {
        $volt = new Volt(new View());
        $this->assertSame($expected, $volt->slice($value, $start, $end));
    }
}
