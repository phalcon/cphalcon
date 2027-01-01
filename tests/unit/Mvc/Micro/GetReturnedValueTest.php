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

namespace Phalcon\Tests\Unit\Mvc\Micro;

use Phalcon\Mvc\Micro;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\BackupGlobals;

#[BackupGlobals(true)]
class GetReturnedValueTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcMicroGetReturnedValue(): void
    {
        $micro = new Micro();
        $this->assertNull($micro->getReturnedValue());
    }

    /**
     * The second request has no route. It does not get the value and the
     * handler of the first one.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcMicroGetReturnedValueNextRequest(): void
    {
        $_SERVER['REQUEST_METHOD'] = 'GET';

        $micro = new Micro();
        $micro->get('/first', fn (): array => ['first']);

        $actual = null;
        $micro->notFound(
            function () use ($micro, &$actual): bool {
                $actual = [$micro->getReturnedValue(), $micro->getActiveHandler()];

                return false;
            }
        );

        $micro->handle('/first');
        $this->assertSame(['first'], $micro->getReturnedValue());
        $this->assertNotNull($micro->getActiveHandler());

        $micro->handle('/missing');
        $this->assertSame([null, null], $actual);
        $this->assertNull($micro->getReturnedValue());
        $this->assertNull($micro->getActiveHandler());
    }
}
