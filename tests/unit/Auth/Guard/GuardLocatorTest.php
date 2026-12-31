<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by sinbadxiii/cphalcon-auth
 * @link    https://github.com/sinbadxiii/cphalcon-auth
 */

declare(strict_types=1);

namespace Phalcon\Tests\Unit\Auth\Guard;

use Phalcon\Auth\Exception;
use Phalcon\Auth\Guard\GuardLocator;
use Phalcon\Auth\Guard\Session;
use Phalcon\Auth\Guard\Token;
use Phalcon\Contracts\Auth\Guard\Guard;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use stdClass;

final class GuardLocatorTest extends AbstractUnitTestCase
{
    public function testCustomMappingHonored(): void
    {
        $locator = new GuardLocator(['custom' => Session::class]);

        $this->assertSame(Session::class, $locator->getClass('custom'));
    }

    public function testDefaultMapping(): void
    {
        $locator = new GuardLocator();

        $expected = [
            'session' => Session::class,
            'token'   => Token::class,
        ];
        $actual   = $locator->getAll();
        $this->assertSame($expected, $actual);
    }

    public function testRegisterRejectsNonGuardClass(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Definition stdClass must implement ' . Guard::class
        );

        $locator = new GuardLocator();
        $locator->register('bad', stdClass::class);
    }

    public function testUnknownNameThrows(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service unknown_guard is not registered');

        $locator = new GuardLocator();
        $locator->getClass('unknown_guard');
    }
}
