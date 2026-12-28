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
use Throwable;
use TypeError;

final class ReduceTest extends AbstractCollectionTestCase
{
    /**
     * A callback that cannot be called throws TypeError.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testSupportCollectionReduceNotCallable(): void
    {
        $collection = new Collection(['a' => 1]);

        $actual = null;
        try {
            $collection->reduce('nope');
        } catch (Throwable $ex) {
            $actual = [$ex::class, $ex->getMessage()];
        }

        $this->assertSame(
            [
                TypeError::class,
                'Phalcon\Support\Collection::reduce(): Argument #1 ($callback) '
                . 'must be of type callable, string given',
            ],
            $actual
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionReducePassesKeyToCallback(): void
    {
        $collection = new Collection(['a' => 1, 'b' => 2]);

        $result = $collection->reduce(
            static fn ($acc, $v, $k) => $acc . $k . $v,
            ''
        );

        $this->assertSame('a1b2', $result);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionReduceReturnsInitialWhenEmpty(): void
    {
        $collection = new Collection();

        $this->assertSame(
            'seed',
            $collection->reduce(static fn ($a, $v) => $v, 'seed')
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-12
     */
    public function testSupportCollectionReduceSumsValues(): void
    {
        $collection = new Collection(['a' => 1, 'b' => 2, 'c' => 3]);

        $sum = $collection->reduce(static fn ($acc, $v) => $acc + $v, 0);

        $this->assertSame(6, $sum);
    }
}
