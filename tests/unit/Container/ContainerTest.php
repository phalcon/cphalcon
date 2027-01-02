<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been heavily influenced by CapsulePHP.
 * Additionally, there are implementations from ioc-interop, which is a
 * Composer dependency, and from service-interop and resolver-interop. The
 * latter two are copied and re-implemented here: service-interop is not yet
 * published on Packagist, and resolver-interop requires PHP 8.4 (this project
 * targets PHP 8.3). Once both packages become available and compatible, the
 * copies will be replaced with the actual Composer dependencies.
 *
 * @link    https://github.com/capsulephp/di
 * @license https://github.com/capsulephp/di/blob/3.x/LICENSE.md
 *
 * @link    https://github.com/ioc-interop/interface
 * @license https://github.com/ioc-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/service-interop/interface
 * @license https://github.com/service-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/resolver-interop/interface/tree/1.x
 * @license https://github.com/resolver-interop/interface/blob/1.x/LICENSE.md
 */

declare(strict_types=1);

namespace Phalcon\Tests\Unit\Container;

use Closure;
use DateTimeZone;
use Phalcon\Container\Container;
use Phalcon\Container\Definition\DefinitionType;
use Phalcon\Container\Definition\ServiceDefinition;
use Phalcon\Container\Definition\ServiceLifetime;
use Phalcon\Container\Exceptions\CannotExtendResolved;
use Phalcon\Container\Exceptions\CannotResolveParameter;
use Phalcon\Container\Exceptions\CircularAliasFound;
use Phalcon\Container\Exceptions\InstanceNotFound;
use Phalcon\Container\Exceptions\NoProcessorFound;
use Phalcon\Container\Exceptions\ParameterNotFound;
use Phalcon\Container\Exceptions\ServiceNotFound;
use Phalcon\Container\Exceptions\ServiceNotRegistered;
use Phalcon\Container\Resolver\Lazy\Env;
use Phalcon\Container\Resolver\Lazy\LazyFactory;
use Phalcon\Contracts\Container\Service\Collection;
use Phalcon\Contracts\Container\Service\Enumerable;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Container\Fake\FakeService;
use Phalcon\Tests\Unit\Container\Fake\FakeServiceWithDependency;
use Phalcon\Tests\Unit\Container\Fake\FakeServiceWithOptionalTimezone;
use Phalcon\Tests\Unit\Container\Fake\FakeServiceWithTimezone;
use PHPUnit\Framework\Attributes\BackupGlobals;
use PHPUnit\Framework\Attributes\DataProvider;

#[BackupGlobals(true)]
final class ContainerTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{0: callable(Container): mixed}>
     */
    public static function getCyclicAliasCalls(): array
    {
        return [
            'extend' => [
                static fn (Container $bucket): mixed => $bucket->extend(
                    'a',
                    static fn (object $svc): object => $svc
                ),
            ],
            'has'    => [static fn (Container $bucket): mixed => $bucket->has('a')],
            'new'    => [static fn (Container $bucket): mixed => $bucket->new('a')],
        ];
    }

    /**
     * @return array<string, array{0: string}>
     */
    public static function getRegisteredTimezoneNames(): array
    {
        return [
            'alias' => ['timezone'],
            'class' => [DateTimeZone::class],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerAliasChainDoesNotFalselyDetectCircular(): void
    {
        $bucket = new Container();
        $bucket->set('a', FakeService::class);
        $bucket->set('b', FakeService::class);
        $bucket->set('c', FakeService::class);
        $bucket->set('d', FakeService::class);
        $bucket->setAlias('a', 'b');
        $bucket->setAlias('b', 'c');
        $bucket->setAlias('c', 'd');
        $this->assertInstanceOf(FakeService::class, $bucket->get('d'));
    }

    /**
     * An alias chain resolves to the service in extend().
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-10-04
     */
    public function testContainerAliasChainResolvesForExtend(): void
    {
        $bucket = new Container();
        $bucket->set('service', FakeService::class);
        $bucket->setAlias('service', 'first');
        $bucket->setAlias('first', 'second');

        $bucket->extend('second', static function (FakeService $svc): FakeService {
            $svc->value = 'extended';

            return $svc;
        });

        $this->assertSame('extended', $bucket->get('service')->value);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerAliasChainResolvesForHasAndNew(): void
    {
        $bucket = new Container();
        $bucket->set('service', FakeService::class);
        $bucket->setAlias('service', 'first');
        $bucket->setAlias('first', 'second');

        $this->assertTrue($bucket->has('second'));
        $this->assertFalse($bucket->has('unknown'));
        $this->assertInstanceOf(FakeService::class, $bucket->new('second'));
        $this->assertNotSame($bucket->new('second'), $bucket->new('second'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerAliasChainWithNumericNames(): void
    {
        $bucket = new Container();
        $bucket->set('1', FakeService::class);
        $bucket->setAlias('1', '2');
        $bucket->setAlias('2', '3');

        $this->assertSame('2', $bucket->getAlias('3'));
        $this->assertTrue($bucket->has('3'));
        $this->assertInstanceOf(FakeService::class, $bucket->get('3'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerAliasResolvesForDefinition(): void
    {
        $bucket = new Container();
        $bucket->set('service', FakeService::class);
        $bucket->setAlias('service', 'alias');

        $this->assertTrue($bucket->hasDefinition('alias'));
        $this->assertSame($bucket->getDefinition('service'), $bucket->getDefinition('alias'));

        $definition = new ServiceDefinition('service', 'string');
        $bucket->setDefinition('alias', $definition);

        $this->assertSame($definition, $bucket->getDefinition('service'));

        $bucket->unsetDefinition('alias');

        $this->assertFalse($bucket->hasDefinition('service'));
        $this->assertFalse($bucket->hasDefinition('alias'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerAliasResolvesForInstance(): void
    {
        $bucket   = new Container();
        $instance = new FakeService();
        $bucket->set('service', FakeService::class);
        $bucket->setAlias('service', 'alias');

        $this->assertFalse($bucket->hasInstance('alias'));

        $bucket->setInstance('alias', $instance, ServiceLifetime::SINGLETON);

        $this->assertTrue($bucket->hasInstance('service'));
        $this->assertTrue($bucket->hasInstance('alias'));
        $this->assertSame($instance, $bucket->getInstance('alias'));
        $this->assertSame($instance, $bucket->get('service'));

        $bucket->unsetInstance('alias');

        $this->assertFalse($bucket->hasInstance('service'));
        $this->assertNotSame($instance, $bucket->get('alias'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerAliasResolvesForSet(): void
    {
        $bucket = new Container();
        $bucket->set('service', FakeService::class);
        $bucket->setAlias('service', 'first');
        $bucket->setAlias('first', 'second');

        $bucket->set('second', FakeServiceWithDependency::class);

        $this->assertInstanceOf(FakeServiceWithDependency::class, $bucket->get('second'));
        $this->assertSame($bucket->get('service'), $bucket->get('second'));
        $this->assertSame(['service', FakeService::class], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerAutowiresConstructorDependencies(): void
    {
        $bucket = new Container();
        $bucket->set(FakeService::class, FakeService::class);
        $bucket->set(FakeServiceWithDependency::class, FakeServiceWithDependency::class);

        $instance = $bucket->get(FakeServiceWithDependency::class);

        $this->assertInstanceOf(FakeServiceWithDependency::class, $instance);
        $this->assertInstanceOf(FakeService::class, $instance->service);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerAutowiresConstructorDependenciesNoDefinitions(): void
    {
        $bucket = new Container();

        $instance = $bucket->get(FakeServiceWithDependency::class);

        $this->assertInstanceOf(FakeServiceWithDependency::class, $instance);
        $this->assertInstanceOf(FakeService::class, $instance->service);
    }

    /**
     * Each build gets its dependencies from the container again
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testContainerBuildsTransientDependencyEachTime(): void
    {
        $bucket = new Container();
        $bucket->set(FakeService::class, FakeService::class)->setLifetime(ServiceLifetime::TRANSIENT);

        $first  = $bucket->new(FakeServiceWithDependency::class);
        $second = $bucket->new(FakeServiceWithDependency::class);

        $this->assertNotSame($first->service, $second->service);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerBindRegistersDefinition(): void
    {
        $bucket = new Container();
        $def    = $bucket->bind('iface', FakeService::class);

        $this->assertInstanceOf(ServiceDefinition::class, $def);
        $this->assertTrue($bucket->has('iface'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerCallableGetReturnsClosure(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $callable = $bucket->callableGet('fake');

        $this->assertInstanceOf(Closure::class, $callable);
        $this->assertInstanceOf(FakeService::class, $callable());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerCallableNewReturnsClosureReturningDifferentInstances(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $callable = $bucket->callableNew('fake');

        $this->assertInstanceOf(Closure::class, $callable);
        $this->assertNotSame($callable(), $callable());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerCircularAliasThrowsForLongChain(): void
    {
        $bucket = new Container();
        $bucket->set('a', FakeService::class);
        $bucket->setAlias('a', 'b');
        $bucket->setAlias('b', 'c');

        $this->expectException(CircularAliasFound::class);
        $this->expectExceptionMessage("Circular alias detected: 'a'");

        $bucket->setAlias('c', 'a');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerCircularAliasThrowsInvalid(): void
    {
        $bucket = new Container();
        $bucket->set('a', FakeService::class);
        $bucket->setAlias('a', 'b');

        $this->expectException(CircularAliasFound::class);

        $bucket->setAlias('b', 'a');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testContainerDefinitionChangeAfterError(): void
    {
        $container = new Container();
        $container->set('service', FakeServiceWithTimezone::class);

        try {
            $container->get('service');
            $this->fail('The parameter has no value');
        } catch (CannotResolveParameter) {
            $this->assertFalse($container->getDefinition('service')->isFrozen());
        }

        $timezone = new DateTimeZone('UTC');
        $container->getDefinition('service')->setArgument('timezone', $timezone);

        $this->assertInstanceOf(FakeServiceWithTimezone::class, $container->get('service'));
        $this->assertTrue($container->getDefinition('service')->isFrozen());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerDetectCircularAliasSeenBreak(): void
    {
        $bucket = new Container();
        // Inject a pre-existing cycle (bypassing setAlias protection)
        $this->setProtectedProperty($bucket, 'aliases', ['b' => 'a', 'a' => 'b']);
        // detectCircularAlias('new_alias', 'a') follows a→b→a and hits the seen break
        $bucket->setAlias('a', 'new_alias');
        // If we reach here without throwing, the break was hit correctly
        $this->assertTrue($bucket->hasAlias('new_alias'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerExtendModifiesService(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->extend('fake', static function (FakeService $svc): FakeService {
            $svc->value = 'extended';

            return $svc;
        });

        $instance = $bucket->get('fake');

        $this->assertSame('extended', $instance->value);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerExtendThrowsForUnregisteredService(): void
    {
        $bucket = new Container();
        $this->expectException(ServiceNotFound::class);
        $bucket->extend('unknown', static function (object $svc, object $c) {
            return $svc;
        });
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerExtendThrowsWhenAlreadyResolved(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->get('fake');

        $this->expectException(CannotExtendResolved::class);

        $bucket->extend('fake', static function (FakeService $svc): FakeService {
            return $svc;
        });
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerFindProcessorChoosesByDefinition(): void
    {
        $bucket    = new Container();
        $invokable = new class () {
            public function __invoke(): string
            {
                return 'invoked';
            }
        };

        $this->assertSame(
            DefinitionType::STRING_TYPE,
            $bucket->set('string', FakeService::class)->getType()
        );
        $this->assertSame(
            DefinitionType::CLOSURE_TYPE,
            $bucket->set('closure', static fn (): FakeService => new FakeService())->getType()
        );
        $this->assertSame(
            DefinitionType::OBJECT_TYPE,
            $bucket->set('object', new FakeService())->getType()
        );
        $this->assertSame(
            DefinitionType::OBJECT_TYPE,
            $bucket->set('invokable', $invokable)->getType()
        );
        $this->assertSame(
            DefinitionType::STRING_TYPE,
            $bucket->set('closureName', Closure::class)->getType()
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerFindProcessorThrowsForArray(): void
    {
        $bucket = new Container();
        $this->expectException(NoProcessorFound::class);
        $bucket->set('svc', [FakeService::class]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerFindProcessorThrowsForUnknownClassString(): void
    {
        $bucket = new Container();
        $this->expectException(NoProcessorFound::class);
        $bucket->set('svc', 'Phalcon\Tests\Unit\Container\Fake\NoSuchClass');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerFindProcessorThrowsForUnprocessable(): void
    {
        $bucket = new Container();
        $this->expectException(NoProcessorFound::class);
        $bucket->set('svc', 42);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetByTagReturnsEmptyArrayForUnknownTag(): void
    {
        $bucket = new Container();

        $this->assertSame([], $bucket->getByTag('unknown-tag'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetByTagReturnsResolvedInstances(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class)->addTag('my-tag');

        $result = $bucket->getByTag('my-tag');

        $this->assertCount(1, $result);
        $this->assertInstanceOf(FakeService::class, $result[0]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetDefinitionReturnsServiceDefinition(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $def = $bucket->getDefinition('fake');

        $this->assertInstanceOf(ServiceDefinition::class, $def);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetDefinitionThrowsForMissing(): void
    {
        $bucket = new Container();

        $this->expectException(ServiceNotFound::class);

        $bucket->getDefinition('missing');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetInstanceThrowsForMissing(): void
    {
        $bucket = new Container();

        $this->expectException(InstanceNotFound::class);

        $bucket->getInstance('missing');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetInvokesClosure(): void
    {
        $bucket = new Container();
        $bucket->set('fake', static function (): FakeService {
            $svc        = new FakeService();
            $svc->value = 'from-closure';

            return $svc;
        });

        $instance = $bucket->get('fake');

        $this->assertInstanceOf(FakeService::class, $instance);
        $this->assertSame('from-closure', $instance->value);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetParameterThrowsForMissing(): void
    {
        $bucket = new Container();

        $this->expectException(ParameterNotFound::class);

        $bucket->getParameter('missing');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetResolvesParameterByName(): void
    {
        $bucket = new Container();
        $bucket->setParameter('app.name', 'Phalcon');

        $this->assertSame('Phalcon', $bucket->get('app.name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetResolvesViaAlias(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->setAlias('fake', 'alias');

        $instance = $bucket->get('alias');

        $this->assertInstanceOf(FakeService::class, $instance);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetReturnsInstance(): void
    {
        $bucket   = new Container();
        $bucket->set('fake', FakeService::class);
        $instance = $bucket->get('fake');

        $this->assertInstanceOf(FakeService::class, $instance);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetReturnsSameInstanceOnSubsequentCalls(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $first  = $bucket->get('fake');
        $second = $bucket->get('fake');

        $this->assertSame($first, $second);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetReturnsSameObjectWhenRegisteredAsObject(): void
    {
        $bucket   = new Container();
        $service  = new FakeService();
        $bucket->set('fake', $service);

        $this->assertSame($service, $bucket->get('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-27
     */
    public function testContainerGetServiceNamesExcludesNonDefinitions(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->setAlias('fake.alias', 'fake');
        $bucket->setInstance('preset', new FakeService(), ServiceLifetime::SINGLETON);
        $bucket->setParameter('db.host', 'localhost');

        $this->assertSame(['fake'], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-27
     */
    public function testContainerGetServiceNamesReturnsDefinitionNames(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->setDefinition('other', new ServiceDefinition('other', 'string'));

        $this->assertSame(['fake', 'other'], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-27
     */
    public function testContainerGetServiceNamesReturnsEmptyArrayWhenNoDefinitions(): void
    {
        $bucket = new Container();

        $this->assertSame([], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-27
     */
    public function testContainerGetServiceNamesSkipsUnsetDefinition(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->set('other', FakeService::class);

        $bucket->unsetDefinition('fake');

        $this->assertSame(['other'], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetServiceReturnsObject(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $instance = $bucket->getService('fake');

        $this->assertInstanceOf(FakeService::class, $instance);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerGetServiceThrowsForNonObjectParameter(): void
    {
        $bucket = new Container();
        $bucket->setParameter('scalar', 'not-an-object');

        $this->expectException(ServiceNotRegistered::class);

        $bucket->getService('scalar');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasAliasTrueAfterSet(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->setAlias('fake', 'alias');

        $this->assertTrue($bucket->hasAlias('alias'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasFalseForUnknown(): void
    {
        $bucket = new Container();

        $this->assertFalse($bucket->has('nonexistent'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasInstanceFalseBeforeSet(): void
    {
        $bucket = new Container();

        $this->assertFalse($bucket->hasInstance('missing'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasInstanceTrueAfterSet(): void
    {
        $bucket   = new Container();
        $instance = new FakeService();
        $bucket->setInstance('fake', $instance, ServiceLifetime::SINGLETON);

        $this->assertTrue($bucket->hasInstance('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasParameterFalseBeforeSet(): void
    {
        $bucket = new Container();

        $this->assertFalse($bucket->hasParameter('missing'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasParameterTrueAfterSet(): void
    {
        $bucket = new Container();
        $bucket->setParameter('key', 'value');

        $this->assertTrue($bucket->hasParameter('key'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasServiceDelegatesToHas(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $this->assertTrue($bucket->hasService('fake'));
        $this->assertFalse($bucket->hasService('nonexistent'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerHasTrueAfterSet(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $this->assertTrue($bucket->has('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerImplementsCollection(): void
    {
        $bucket = new Container();

        $this->assertInstanceOf(Collection::class, $bucket);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-29
     */
    public function testContainerImplementsEnumerable(): void
    {
        $bucket = new Container();

        $this->assertInstanceOf(Enumerable::class, $bucket);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerImplicitAutowiringOfKnownClass(): void
    {
        $bucket   = new Container();
        $instance = $bucket->get(FakeService::class);

        $this->assertInstanceOf(FakeService::class, $instance);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerIsAutowireEnabledDefaultsToTrue(): void
    {
        $bucket = new Container();

        $this->assertTrue($bucket->isAutowireEnabled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testContainerLazyNewInstanceArgumentEachTime(): void
    {
        $bucket = new Container();
        $bucket
            ->set(FakeServiceWithDependency::class, FakeServiceWithDependency::class)
            ->setArgument('service', LazyFactory::newInstance(FakeService::class))
        ;

        $first  = $bucket->new(FakeServiceWithDependency::class);
        $second = $bucket->new(FakeServiceWithDependency::class);

        $this->assertInstanceOf(FakeService::class, $first->service);
        $this->assertNotSame($first->service, $second->service);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerNewDefinitionReturnsServiceDefinition(): void
    {
        $bucket = new Container();
        $def    = $bucket->newDefinition('test');
        $this->assertInstanceOf(ServiceDefinition::class, $def);
        $this->assertSame('test', $def->getServiceName());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerNewReturnsDifferentInstanceEachCall(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);

        $first  = $bucket->new('fake');
        $second = $bucket->new('fake');

        $this->assertNotSame($first, $second);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerOptionalParameterCreatesClass(): void
    {
        $bucket = new Container();
        $actual = $bucket->getResolver()->resolveCall(
            $bucket,
            static fn (?FakeService $service = null): ?FakeService => $service,
            []
        );

        $this->assertInstanceOf(FakeService::class, $actual);
    }

    /**
     * The container does not hide an error in a registered service.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    #[DataProvider('getRegisteredTimezoneNames')]
    public function testContainerOptionalParameterThrowsForRegisteredService(string $name): void
    {
        $bucket = new Container();
        $bucket->set($name, DateTimeZone::class);

        if (DateTimeZone::class !== $name) {
            $bucket->setAlias($name, DateTimeZone::class);
        }

        $this->expectException(CannotResolveParameter::class);
        $this->expectExceptionMessage("Cannot resolve parameter '\$timezone' for 'DateTimeZone'");

        $bucket->get(FakeServiceWithOptionalTimezone::class);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerOptionalParameterUsesDefaultValue(): void
    {
        $bucket = new Container();
        $actual = $bucket->get(FakeServiceWithOptionalTimezone::class);

        $this->assertNull($actual->timezone);
    }

    /**
     * The first failure does not register the classes that the container
     * cannot create.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerOptionalParameterUsesDefaultValueEachTime(): void
    {
        $bucket   = new Container();
        $resolver = $bucket->getResolver();
        $service  = static fn (?FakeServiceWithTimezone $service = null): ?FakeServiceWithTimezone => $service;
        $timezone = static fn (?DateTimeZone $timezone = null): ?DateTimeZone => $timezone;

        $this->assertNull($resolver->resolveCall($bucket, $service, []));
        $this->assertNull($resolver->resolveCall($bucket, $service, []));
        $this->assertNull($resolver->resolveCall($bucket, $timezone, []));
        $this->assertSame([], $bucket->getServiceNames());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerParameterWithLazyEnvValue(): void
    {
        $_ENV['BUCKET_TEST_KEY'] = 'hello-env';

        $bucket = new Container();
        $bucket->setParameter('app.key', new Env('BUCKET_TEST_KEY'));

        $this->assertSame('hello-env', $bucket->getParameter('app.key'));

        unset($_ENV['BUCKET_TEST_KEY']);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     */
    public function testContainerRequiredParameterThrowsWhenNotResolvable(): void
    {
        $bucket = new Container();

        $this->expectException(CannotResolveParameter::class);
        $this->expectExceptionMessage("Cannot resolve parameter '\$timezone' for 'DateTimeZone'");

        $bucket->get(FakeServiceWithTimezone::class);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerResolveAliasThrowsOnCyclicChain(): void
    {
        $bucket = new Container();
        // Inject a pre-existing cycle to trigger the safety-net in resolveAlias()
        $this->setProtectedProperty($bucket, 'aliases', ['a' => 'b', 'b' => 'a']);
        $this->expectException(CircularAliasFound::class);
        $bucket->get('a');
    }

    /**
     * A cycle in the aliases stops has(), new() and extend().
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-10-04
     */
    #[DataProvider('getCyclicAliasCalls')]
    public function testContainerResolveAliasThrowsOnCyclicChainMethods(callable $call): void
    {
        $bucket = new Container();
        $this->setProtectedProperty($bucket, 'aliases', ['a' => 'b', 'b' => 'a']);

        $this->expectException(CircularAliasFound::class);
        $this->expectExceptionMessage("Circular alias detected: 'a'");

        $call($bucket);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-30
     */
    public function testContainerResolveAliasThrowsOnLongCyclicChain(): void
    {
        $bucket = new Container();
        $this->setProtectedProperty($bucket, 'aliases', ['a' => 'b', 'b' => 'c', 'c' => 'a']);

        $this->expectException(CircularAliasFound::class);
        $this->expectExceptionMessage("Circular alias detected: 'b'");

        $bucket->get('b');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetAliasAndGetAlias(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->setAlias('fake', 'alias');

        $this->assertSame('fake', $bucket->getAlias('alias'));
    }

    /**
     * A name cannot be its own alias.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-10-04
     */
    public function testContainerSetAliasToItselfThrows(): void
    {
        $bucket = new Container();
        $bucket->set('a', FakeService::class);

        $this->expectException(CircularAliasFound::class);
        $this->expectExceptionMessage("Circular alias detected: 'a'");

        $bucket->setAlias('a', 'a');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetAutowireFalseDisablesImplicitAutowiring(): void
    {
        $bucket = new Container();
        $bucket->setAutowire(false);

        $this->expectException(ServiceNotFound::class);

        $bucket->get(FakeService::class);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetAutowireFalseReturnsDisabled(): void
    {
        $bucket = new Container();
        $bucket->setAutowire(false);

        $this->assertFalse($bucket->isAutowireEnabled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetDefinitionOverwrites(): void
    {
        $bucket  = new Container();
        $bucket->set('fake', FakeService::class);
        $newDef  = new ServiceDefinition('fake', 'string');
        $bucket->setDefinition('fake', $newDef);

        $this->assertSame($newDef, $bucket->getDefinition('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetInstanceAndGetInstance(): void
    {
        $bucket   = new Container();
        $instance = new FakeService();
        $bucket->setInstance('fake', $instance, ServiceLifetime::SINGLETON);

        $this->assertSame($instance, $bucket->getInstance('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetParameterAndGetParameter(): void
    {
        $bucket = new Container();
        $bucket->setParameter('db.host', 'localhost');

        $this->assertSame('localhost', $bucket->getParameter('db.host'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerSetReturnsServiceDefinition(): void
    {
        $bucket = new Container();
        $def    = $bucket->set('fake', FakeService::class);

        $this->assertInstanceOf(ServiceDefinition::class, $def);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerTransientLifetimeReturnsNewInstanceEachGet(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class)->setLifetime(ServiceLifetime::TRANSIENT);

        $first  = $bucket->get('fake');
        $second = $bucket->get('fake');

        $this->assertNotSame($first, $second);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerUnsetAlias(): void
    {
        $bucket = new Container();
        $bucket->set('original', FakeService::class);
        $bucket->setAlias('original', 'alias');
        $this->assertTrue($bucket->hasAlias('alias'));
        $bucket->unsetAlias('alias');
        $this->assertFalse($bucket->hasAlias('alias'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerUnsetDefinitionRemovesIt(): void
    {
        $bucket = new Container();
        $bucket->set('fake', FakeService::class);
        $bucket->unsetDefinition('fake');

        $this->assertFalse($bucket->hasDefinition('fake'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerUnsetInstanceRemovesIt(): void
    {
        $bucket   = new Container();
        $instance = new FakeService();
        $bucket->setInstance('fake', $instance, ServiceLifetime::SINGLETON);
        $bucket->unsetInstance('fake');

        $this->assertFalse($bucket->hasInstance('fake'));
    }

    /**
     * A process that serves more than one request removes the scoped services
     * after each request. The next object must not have the old dependency.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testContainerUnsetInstancesRemovesDependencies(): void
    {
        $bucket = new Container();
        $first  = $bucket->get(FakeServiceWithDependency::class);

        $this->assertSame($bucket->get(FakeService::class), $first->service);

        $bucket->unsetInstances(ServiceLifetime::SCOPED);

        $second = $bucket->get(FakeServiceWithDependency::class);

        $this->assertNotSame($first->service, $second->service);
        $this->assertSame($bucket->get(FakeService::class), $second->service);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerUnsetInstancesRemovesOnlyMatchingLifetime(): void
    {
        $bucket    = new Container();
        $singleton = new FakeService();
        $scoped    = new FakeService();

        $bucket->setInstance('singleton', $singleton, ServiceLifetime::SINGLETON);
        $bucket->setInstance('scoped', $scoped, ServiceLifetime::SCOPED);

        $bucket->unsetInstances(ServiceLifetime::SCOPED);

        $this->assertTrue($bucket->hasInstance('singleton'));
        $this->assertFalse($bucket->hasInstance('scoped'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-18
     */
    public function testContainerUnsetParameterRemovesIt(): void
    {
        $bucket = new Container();
        $bucket->setParameter('key', 'value');
        $bucket->unsetParameter('key');

        $this->assertFalse($bucket->hasParameter('key'));
    }
}
