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

namespace Phalcon\Tests\Unit\Time\Fake;

use DateTimeImmutable;
use Phalcon\Contracts\Time\Clock\Clock;

/**
 * A clock that only implements the contract, the same as a clock of an
 * application.
 */
final class FakeClock implements Clock
{
    public function __construct(
        private readonly DateTimeImmutable $now
    ) {
    }

    public function now(): DateTimeImmutable
    {
        return $this->now;
    }
}
