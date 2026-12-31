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

namespace Phalcon\Tests\Unit\ADR\Container\AdrProvider;

use Phalcon\ADR\Container\AdrProvider;
use Phalcon\ADR\Dispatcher;
use Phalcon\ADR\Emitter\SapiEmitter;
use Phalcon\ADR\Responder\JsonResponder;
use Phalcon\ADR\Router\AttributeFilter;
use Phalcon\ADR\Router\Router;
use Phalcon\Container\Container;
use Phalcon\Container\ContainerFactory;
use Phalcon\Contracts\ADR\Responder\Responder;
use Phalcon\Contracts\Container\Service\Provider;
use Phalcon\Contracts\Logger\Logger as LoggerContract;
use Phalcon\Contracts\Time\Clock\Clock as ClockContract;
use Phalcon\Events\Manager as EventsManager;
use Phalcon\Html\Escaper;
use Phalcon\Html\TagLocator;
use Phalcon\Http\Request;
use Phalcon\Http\Response;
use Phalcon\Logger\Logger;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Time\Clock\SystemClock;

use function date_default_timezone_get;
use function date_default_timezone_set;

final class ProvideTest extends AbstractUnitTestCase
{
    private Container $container;

    protected function setUp(): void
    {
        $this->container = (new ContainerFactory())
            ->addProvider(new AdrProvider())
            ->newContainer();
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - the class name gives the service
     */
    public function testAdrContainerAdrProviderProvideClassAndAliasReturnSameInstance(): void
    {
        $classes = [
            AttributeFilter::class => 'attributeFilter',
            Dispatcher::class      => 'dispatcher',
            Escaper::class         => 'escaper',
            EventsManager::class   => 'eventsManager',
            JsonResponder::class   => 'responder',
            Logger::class          => LoggerContract::class,
            Request::class         => 'request',
            Response::class        => 'response',
            Router::class          => 'router',
            SapiEmitter::class     => 'emitter',
            SystemClock::class     => ClockContract::class,
            TagLocator::class      => 'tag',
        ];

        foreach ($classes as $class => $name) {
            $this->assertSame(
                $this->container->get($name),
                $this->container->get($class),
                "Class '{$class}' should give the '{$name}' service"
            );
        }
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - the clock is in UTC
     */
    public function testAdrContainerAdrProviderProvideClockUsesUtc(): void
    {
        $timezone = date_default_timezone_get();
        date_default_timezone_set('Europe/Athens');

        try {
            $clock = $this->container->get(ClockContract::class);

            $this->assertInstanceOf(SystemClock::class, $clock);
            $this->assertSame('UTC', $clock->now()->getTimezone()->getName());
        } finally {
            date_default_timezone_set($timezone);
        }
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - registers aliases
     */
    public function testAdrContainerAdrProviderProvideRegistersAliases(): void
    {
        $names = [
            'dispatcher',
            'emitter',
            'eventsManager',
            'request',
            'responder',
            'response',
            'router',
            'tag',
        ];

        foreach ($names as $name) {
            $this->assertTrue(
                $this->container->has($name),
                "Service '{$name}' should be resolvable"
            );
        }
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - registers contracts
     */
    public function testAdrContainerAdrProviderProvideRegistersContracts(): void
    {
        $contracts = [
            'Phalcon\\Contracts\\ADR\\Dispatcher',
            'Phalcon\\Contracts\\ADR\\Emitter\\Emitter',
            'Phalcon\\Contracts\\ADR\\Responder\\Responder',
            'Phalcon\\Contracts\\ADR\\Router\\Router',
            'Phalcon\\Contracts\\Events\\Manager',
            'Phalcon\\Contracts\\Html\\TagLocator',
            'Phalcon\\Contracts\\Http\\AttributeRequest',
            'Phalcon\\Contracts\\Logger\\Logger',
            'Phalcon\\Contracts\\Time\\Clock\\Clock',
            'Phalcon\\Http\\ResponseInterface',
        ];

        foreach ($contracts as $contract) {
            $this->assertTrue(
                $this->container->has($contract),
                "Contract '{$contract}' should be resolvable"
            );
        }
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - default logger
     */
    public function testAdrContainerAdrProviderProvideResolvesDefaultLogger(): void
    {
        $this->assertInstanceOf(
            Logger::class,
            $this->container->get('Phalcon\\Contracts\\Logger\\Logger')
        );
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: provide() - default responder
     */
    public function testAdrContainerAdrProviderProvideResolvesDefaultResponder(): void
    {
        $this->assertInstanceOf(
            JsonResponder::class,
            $this->container->get(Responder::class)
        );
    }

    /**
     * Unit Tests Phalcon\ADR\Container\AdrProvider :: implements Provider
     */
    public function testAdrContainerAdrProviderProvideYieldsProvider(): void
    {
        $this->assertInstanceOf(Provider::class, new AdrProvider());
    }
}
