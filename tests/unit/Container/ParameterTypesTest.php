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

namespace Phalcon\Tests\Unit\Container;

use ArrayObject;
use Phalcon\Container\Container;
use Phalcon\Container\Definition\ServiceDefinition;
use Phalcon\Container\Resolver\Lazy\GetCall;
use Phalcon\Container\Resolver\Lazy\LazyFactory;
use Phalcon\Container\Resolver\Lazy\NewCall;
use Phalcon\Container\Resolver\Lazy\StaticCall;
use Phalcon\Container\Resolver\Resolver;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;
use Throwable;
use TypeError;

/**
 * A callable parameter throws TypeError for a value that cannot be called. An
 * id or a class name can have any type, and the later call uses it.
 */
final class ParameterTypesTest extends AbstractUnitTestCase
{
    /**
     * A value that cannot be called and its type.
     *
     * @return array<string, array{0: mixed, 1: string}>
     */
    public static function getNotCallableValues(): array
    {
        return [
            'string' => ['nope', 'string'],
            'array'  => [[new stdClass(), 'missing'], 'array'],
            'object' => [new stdClass(), 'stdClass'],
            'int'    => [5, 'int'],
        ];
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testContainerDefinitionAddExtenderNotCallable(mixed $value, string $type): void
    {
        $definition = new ServiceDefinition('stdClass', 'string');

        $actual = $this->getThrown(static fn () => $definition->addExtender($value));

        $this->assertSame(
            [
                TypeError::class,
                ServiceDefinition::class . '::addExtender(): Argument #1 ($extender) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testContainerDefinitionSetFactoryNotCallable(mixed $value, string $type): void
    {
        $definition = new ServiceDefinition('svc', 'closure');

        $actual = $this->getThrown(static fn () => $definition->setFactory($value));

        $this->assertSame(
            [
                TypeError::class,
                ServiceDefinition::class . '::setFactory(): Argument #1 ($factory) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testContainerExtendNotCallable(mixed $value, string $type): void
    {
        $container = new Container();
        $container->set('svc', static fn () => new stdClass());

        $actual = $this->getThrown(static fn () => $container->extend('svc', $value));

        $this->assertSame(
            [
                TypeError::class,
                Container::class . '::extend(): Argument #2 ($callableObject) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testContainerLazyFactoryCallNotCallable(mixed $value, string $type): void
    {
        $actual = $this->getThrown(static fn () => LazyFactory::call($value));

        $this->assertSame(
            [
                TypeError::class,
                LazyFactory::class . '::call(): Argument #1 ($callableObject) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }

    /**
     * An id that is not a string is used as a string, the same as cphalcon.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testContainerLazyGetCallIdNotString(): void
    {
        $lazy = new GetCall(5, 'count', []);

        $this->assertSame(2, $lazy->resolve($this->getNumberContainer()));
    }

    /**
     * An id that is not a string is used as a string, the same as cphalcon.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testContainerLazyNewCallIdNotString(): void
    {
        $lazy = new NewCall(5, 'count', []);

        $this->assertSame(2, $lazy->resolve($this->getNumberContainer()));
    }

    /**
     * A class name that is not a string throws the TypeError of
     * call_user_func_array().
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testContainerLazyStaticCallClassNameNotString(): void
    {
        $lazy      = new StaticCall(5, 'm', []);
        $container = $this->getNumberContainer();

        $this->expectException(TypeError::class);
        $this->expectExceptionMessage(
            'call_user_func_array(): Argument #1 ($callback) must be a valid callback, '
            . 'first array member is not a valid class name or object'
        );

        $lazy->resolve($container);
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testContainerResolverResolveCallNotCallable(mixed $value, string $type): void
    {
        $actual = $this->getThrown(
            static fn () => (new Resolver())->resolveCall(new stdClass(), $value, [])
        );

        $this->assertSame(
            [
                TypeError::class,
                Resolver::class . '::resolveCall(): Argument #2 ($callableObject) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }

    /**
     * A container with the service "5"
     */
    private function getNumberContainer(): Container
    {
        $container = new Container();
        $container->set('5', static fn () => new ArrayObject([1, 2]));

        return $container;
    }

    /**
     * Returns the class and the message of the exception that the callable
     * throws, or null.
     *
     * @return array{0: string, 1: string}|null
     */
    private function getThrown(callable $callable): ?array
    {
        try {
            $callable();
        } catch (Throwable $ex) {
            return [$ex::class, $ex->getMessage()];
        }

        return null;
    }
}
