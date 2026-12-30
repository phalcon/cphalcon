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

use DateTimeImmutable;
use Phalcon\Auth\Adapter\Config\MemoryAdapterConfig;
use Phalcon\Auth\Adapter\Memory;
use Phalcon\Auth\Guard\Session;
use Phalcon\Container\Container;
use Phalcon\Container\Exceptions\Exception as ContainerException;
use Phalcon\Contracts\Time\Clock\Clock;
use Phalcon\Di\Di;
use Phalcon\Encryption\Security;
use Phalcon\Http\RequestInterface;
use Phalcon\Http\Response\CookiesInterface;
use Phalcon\Session\ManagerInterface as SessionManagerInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Auth\Fake\FakeAuthUserModel;
use Phalcon\Tests\Unit\Auth\Fake\FakeCookies;
use Phalcon\Tests\Unit\Auth\Fake\FakeRememberAdapter;
use Phalcon\Tests\Unit\Auth\Fake\FakeRequest;
use Phalcon\Tests\Unit\Auth\Fake\FakeSessionManager;
use Phalcon\Time\Clock\FrozenClock;

use function time;

final class SessionFromOptionsTest extends AbstractUnitTestCase
{
    private Memory $adapter;

    private Container $container;

    protected function setUp(): void
    {
        $this->adapter = new Memory(
            new Security(),
            new MemoryAdapterConfig([])
        );

        $this->container = new Container();
        $this->container->set(RequestInterface::class, fn () => new FakeRequest());
        $this->container->set(CookiesInterface::class, fn () => new FakeCookies());
        $this->container->set(SessionManagerInterface::class, fn () => new FakeSessionManager());
    }

    public function testFromOptionsAppliesNameAndRememberName(): void
    {
        $guard = Session::fromOptions(
            $this->adapter,
            $this->container,
            [
                'name'         => 'session_admin',
                'rememberName' => 'rmem_admin',
            ]
        );

        $this->assertSame('session_admin', $guard->getName());
        $this->assertSame('rmem_admin', $guard->getRememberName());
    }

    public function testFromOptionsAppliesRememberSecure(): void
    {
        $guard = Session::fromOptions(
            $this->adapter,
            $this->container,
            ['rememberSecure' => false]
        );

        $this->assertFalse($guard->getConfig()->getRememberSecure());

        $guard = Session::fromOptions($this->adapter, $this->container, []);

        $this->assertTrue($guard->getConfig()->getRememberSecure());
    }

    public function testFromOptionsAppliesSuffix(): void
    {
        $guard = Session::fromOptions(
            $this->adapter,
            $this->container,
            ['suffix' => 'web']
        );

        $this->assertSame('auth_web', $guard->getName());
        $this->assertSame('remember_web', $guard->getRememberName());
    }

    public function testFromOptionsFallsBackToShortNamesOnDi(): void
    {
        $di = new Di();
        $di->set('request', fn () => new FakeRequest());
        $di->set('cookies', fn () => new FakeCookies());
        $di->set('session', fn () => new FakeSessionManager());

        $guard = Session::fromOptions($this->adapter, $di, []);

        $this->assertInstanceOf(Session::class, $guard);
    }

    public function testFromOptionsResolvesServicesFromContainer(): void
    {
        $guard = Session::fromOptions($this->adapter, $this->container, []);

        $this->assertInstanceOf(Session::class, $guard);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFromOptionsThrowsWhenClockOptionNotBound(): void
    {
        $this->expectException(ContainerException::class);
        $this->expectExceptionMessage(
            'Auth Session guard requires service. None of the following are '
            . 'bound in the container: my_clock'
        );

        Session::fromOptions(
            $this->adapter,
            $this->container,
            ['services' => ['clock' => 'my_clock']]
        );
    }

    public function testFromOptionsThrowsWhenCookiesMissing(): void
    {
        $this->expectException(ContainerException::class);
        $this->expectExceptionMessageMatches('/Session guard requires service.*CookiesInterface/');

        $emptyContainer = new Container();
        $emptyContainer->set(RequestInterface::class, fn () => new FakeRequest());

        Session::fromOptions($this->adapter, $emptyContainer, []);
    }

    public function testFromOptionsThrowsWhenRequestMissing(): void
    {
        $this->expectException(ContainerException::class);
        $this->expectExceptionMessageMatches('/Session guard requires service.*RequestInterface/');

        Session::fromOptions($this->adapter, new Container(), []);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFromOptionsUsesClockContractFromContainer(): void
    {
        $this->container->set(
            Clock::class,
            fn () => new FrozenClock(new DateTimeImmutable('@1700000000'))
        );

        $actual = $this->getRememberExpiration($this->container, []);

        $this->assertSame(1700003600, $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFromOptionsUsesClockContractFromDi(): void
    {
        $di = new Di();
        $di->set('request', fn () => new FakeRequest());
        $di->setShared(CookiesInterface::class, fn () => new FakeCookies());
        $di->set('session', fn () => new FakeSessionManager());
        $di->set(
            Clock::class,
            fn () => new FrozenClock(new DateTimeImmutable('@1700000000'))
        );

        $actual = $this->getRememberExpiration($di, []);

        $this->assertSame(1700003600, $actual);
    }

    /**
     * The clock that the options name goes before the clock contract.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFromOptionsUsesClockOption(): void
    {
        $this->container->set(
            Clock::class,
            fn () => new FrozenClock(new DateTimeImmutable('@1700000000'))
        );
        $this->container->set(
            'my_clock',
            fn () => new FrozenClock(new DateTimeImmutable('@1600000000'))
        );

        $actual = $this->getRememberExpiration(
            $this->container,
            ['services' => ['clock' => 'my_clock']]
        );

        $this->assertSame(1600003600, $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFromOptionsUsesSystemClockWithoutClock(): void
    {
        $before = time();
        $actual = $this->getRememberExpiration($this->container, []);
        $after  = time();

        $this->assertGreaterThanOrEqual($before + 3600, $actual);
        $this->assertLessThanOrEqual($after + 3600, $actual);
    }

    /**
     * Logs a user in with a remember cookie that is valid for one hour and
     * returns the expiration of the cookie.
     *
     * @param array<string, mixed> $options
     */
    private function getRememberExpiration(Container | Di $container, array $options): int
    {
        $adapter = new FakeRememberAdapter(
            new Security(),
            new MemoryAdapterConfig(
                [['id' => 1, 'email' => 'alice@example.com']],
                FakeAuthUserModel::class
            )
        );

        $guard = Session::fromOptions(
            $adapter,
            $container,
            ['rememberTtl' => 3600] + $options
        );

        $guard->login($adapter->retrieveById(1), true);

        return $container
            ->get(CookiesInterface::class)
            ->get($guard->getRememberName())
            ->getExpiration()
        ;
    }
}
