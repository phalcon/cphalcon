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

namespace Phalcon\Tests\Unit\Auth\Internal;

use Phalcon\Auth\Access\Auth as AuthGate;
use Phalcon\Auth\Internal\ContainerResolver;
use Phalcon\Container\Container;
use Phalcon\Container\Exceptions\Exception as ContainerException;
use Phalcon\Di\Di;
use Phalcon\Http\RequestInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Auth\Fake\FakeRequest;
use stdClass;
use TypeError;

final class ContainerResolverTest extends AbstractUnitTestCase
{
    public function testEnsureContainerRejectsForeignObject(): void
    {
        $this->expectException(TypeError::class);

        ContainerResolver::ensureContainer(new stdClass());
    }

    public function testRequireServiceFallsBackToShortNameOnDi(): void
    {
        $di = new Di();
        $di->set('request', fn () => new FakeRequest());

        $service = ContainerResolver::requireService(
            $di,
            ['Phalcon\\Http\\RequestInterface', 'request'],
            'Session guard'
        );

        $this->assertInstanceOf(FakeRequest::class, $service);
    }

    public function testRequireServiceThrowsContainerExceptionWhenNoCandidate(): void
    {
        $this->expectException(ContainerException::class);
        $this->expectExceptionMessage('Session guard requires service');

        ContainerResolver::requireService(
            new Container(),
            ['Phalcon\\Http\\RequestInterface', 'request'],
            'Session guard'
        );
    }

    public function testResolveFreshBuildsUnregisteredExistingClassOnDi(): void
    {
        $instance = ContainerResolver::resolveFresh(new Di(), AuthGate::class);

        $this->assertInstanceOf(AuthGate::class, $instance);
    }

    public function testResolveFreshBypassesSharedServiceOnDi(): void
    {
        $di = new Di();
        $di->setShared(AuthGate::class, AuthGate::class);

        $first  = ContainerResolver::resolveFresh($di, AuthGate::class);
        $second = ContainerResolver::resolveFresh($di, AuthGate::class);

        $this->assertInstanceOf(AuthGate::class, $first);
        $this->assertNotSame($first, $second);
        $this->assertNotSame($first, $di->getShared(AuthGate::class));
    }

    public function testResolveFreshThrowsContainerExceptionForUnknownClassOnDi(): void
    {
        $this->expectException(ContainerException::class);

        ContainerResolver::resolveFresh(new Di(), 'NoSuch\\Class\\AtAll');
    }

    /**
     * A non-shared service whose definition is a built object gives back the
     * same object each time, thus it cannot be fresh.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17806
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-26
     */
    public function testResolveFreshThrowsForInstanceDefinitionOnDi(): void
    {
        $di = new Di();
        $di->set('gate', new AuthGate());

        $this->expectException(ContainerException::class);
        $this->expectExceptionMessage(
            "Cannot resolve a fresh 'gate': it is registered in the Di as an instance"
        );

        ContainerResolver::resolveFresh($di, 'gate');
    }

    public function testResolveFreshThrowsForSharedInstanceDefinitionOnDi(): void
    {
        $di = new Di();
        $di->setShared('gate', new AuthGate());

        $this->expectException(ContainerException::class);
        $this->expectExceptionMessage('registered in the Di as a shared instance');

        ContainerResolver::resolveFresh($di, 'gate');
    }

    public function testResolveFreshYieldsFreshInstanceOnContainer(): void
    {
        $container = new Container();

        $this->assertNotSame(
            ContainerResolver::resolveFresh($container, AuthGate::class),
            ContainerResolver::resolveFresh($container, AuthGate::class)
        );
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testResolveOptionalHonorsOverride(): void
    {
        $named     = new FakeRequest();
        $container = new Container();
        $container->set(RequestInterface::class, fn () => new FakeRequest());
        $container->set('my_request', fn () => $named);

        $actual = ContainerResolver::resolveOptional(
            $container,
            ['services' => ['request' => 'my_request']],
            'request',
            RequestInterface::class,
            'Session guard'
        );

        $this->assertSame($named, $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testResolveOptionalRejectsForeignObject(): void
    {
        $this->expectException(TypeError::class);

        ContainerResolver::resolveOptional(
            new stdClass(),
            [],
            'request',
            RequestInterface::class,
            'Session guard'
        );
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testResolveOptionalResolvesInterface(): void
    {
        $request   = new FakeRequest();
        $container = new Container();
        $container->set(RequestInterface::class, fn () => $request);

        $actual = ContainerResolver::resolveOptional(
            $container,
            [],
            'request',
            RequestInterface::class,
            'Session guard'
        );

        $this->assertSame($request, $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testResolveOptionalReturnsNullWhenNotBound(): void
    {
        $actual = ContainerResolver::resolveOptional(
            new Container(),
            [],
            'request',
            RequestInterface::class,
            'Session guard'
        );

        $this->assertNull($actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17882
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testResolveOptionalThrowsWhenOverrideNotBound(): void
    {
        $container = new Container();
        $container->set(RequestInterface::class, fn () => new FakeRequest());

        $this->expectException(ContainerException::class);
        $this->expectExceptionMessage(
            'Auth Session guard requires service. None of the following are '
            . 'bound in the container: my_request'
        );

        ContainerResolver::resolveOptional(
            $container,
            ['services' => ['request' => 'my_request']],
            'request',
            RequestInterface::class,
            'Session guard'
        );
    }

    public function testServiceCandidatesDefaultsToFqnThenShortName(): void
    {
        $this->assertSame(
            ['Phalcon\\Http\\RequestInterface', 'request'],
            ContainerResolver::serviceCandidates(
                [],
                'request',
                'Phalcon\\Http\\RequestInterface',
                'request'
            )
        );
    }

    public function testServiceCandidatesHonorsOverride(): void
    {
        $this->assertSame(
            ['my_request'],
            ContainerResolver::serviceCandidates(
                ['services' => ['request' => 'my_request']],
                'request',
                'Phalcon\\Http\\RequestInterface',
                'request'
            )
        );
    }
}
