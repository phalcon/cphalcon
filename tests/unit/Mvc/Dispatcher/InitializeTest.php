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

namespace Phalcon\Tests\Unit\Mvc\Dispatcher;

use Error;
use Exception;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Mvc\Dispatcher\Helper\StepsTrait;
use PHPUnit\Framework\Attributes\DataProvider;

/**
 * `initialize()` runs one time for each handler object
 */
final class InitializeTest extends AbstractUnitTestCase
{
    use StepsTrait;

    /**
     * @return array<string, array{array<string, string>|null, array<int, string>}>
     */
    public static function providerExceptionListeners(): array
    {
        return [
            'forward'     => [['controller' => 'two'], ['one:initialize', 'two:initialize', 'two:index']],
            'handled'     => [[], ['one:initialize']],
            'not handled' => [null, ['one:initialize']],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeAfterNotFoundSameHandler(): void
    {
        $this->manager->attach(
            'dispatch:beforeNotFoundAction',
            function () {
                $this->dispatcher->forward(['action' => 'other']);

                return false;
            }
        );

        $this->dispatcher->setControllerName('one');
        $this->dispatcher->setActionName('unknown');
        $this->dispatcher->dispatch();

        $this->assertSame(['one:initialize', 'one:other'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeAfterRefusalAndForwards(): void
    {
        $last = 10;
        for ($number = 1; $number <= $last; $number++) {
            $next = ['controller' => 'step' . ($number + 1)];
            $this->addHandler(
                'step' . $number,
                fn () => $number < $last ? $this->dispatcher->forward($next) : null
            );
        }

        // The first five handlers are refused
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                $number = (int) substr($this->dispatcher->getControllerName(), 4);
                if ($number <= 5) {
                    $this->dispatcher->forward(['controller' => 'step' . ($number + 1)]);
                }
            }
        );

        $this->dispatch('step1');

        $expected = [];
        for ($number = 6; $number <= $last; $number++) {
            $expected[] = 'step' . $number . ':initialize';
            $expected[] = 'step' . $number . ':index';
        }

        $this->assertSame($expected, $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeAfterRefusalSameHandler(): void
    {
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                if ('index' === $this->dispatcher->getActionName()) {
                    $this->dispatcher->forward(['action' => 'other']);
                }
            }
        );

        $this->dispatch('one');

        $this->assertSame(['one:initialize', 'one:other'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeErrorNextDispatch(): void
    {
        $fail = true;
        $this->addHandler(
            'one',
            null,
            function () use (&$fail) {
                if ($fail) {
                    throw new Error('not today');
                }
            }
        );

        try {
            $this->dispatch('one');
            $this->fail('The error must reach the caller');
        } catch (Error $error) {
            $this->assertSame('not today', $error->getMessage());
        }

        $fail = false;
        $this->dispatch('one');
        $this->assertSame(['one:initialize', 'one:initialize', 'one:index'], $this->takeSteps());
    }

    /**
     * The action of the next request does not run without `initialize()`
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerExceptionListeners')]
    public function testMvcDispatcherInitializeExceptionNextDispatch(?array $forward, array $expected): void
    {
        $fail = true;
        $this->addHandler(
            'one',
            null,
            function () use (&$fail) {
                if ($fail) {
                    throw new Exception('not today');
                }
            }
        );
        $this->manager->attach(
            'dispatch:beforeException',
            function () use ($forward) {
                if ([] !== $forward && null !== $forward) {
                    $this->dispatcher->forward($forward);
                }

                return null === $forward;
            }
        );

        try {
            $this->dispatch('one');
            $this->assertNotNull($forward);
        } catch (Exception $exception) {
            $this->assertNull($forward);
            $this->assertSame('not today', $exception->getMessage());
        }

        $this->assertSame($expected, $this->takeSteps());

        $fail = false;
        $this->dispatch('one');
        $this->assertSame(['one:initialize', 'one:index'], $this->takeSteps());

        $this->dispatch('one');
        $this->assertSame(['one:index'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeExceptionRunsOnce(): void
    {
        $this->addHandler('one', null, fn () => throw new Exception('not today'));
        $this->manager->attach(
            'dispatch:beforeException',
            function () {
                $this->dispatcher->forward(['action' => 'other']);

                return false;
            }
        );

        $this->dispatch('one');

        $this->assertSame(['one:initialize', 'one:other'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherInitializeForNewObjectsOnly(): void
    {
        $this->dispatch('one');
        $this->dispatch('one');
        $this->assertSame(['one:initialize', 'one:index', 'one:index'], $this->takeSteps());

        $this->container->removeShared('Steps\OneController');

        $this->dispatch('one');
        $this->assertSame(['one:initialize', 'one:index'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherRefusalKeepsTheDefinition(): void
    {
        $refuse = true;
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () use (&$refuse) {
                return !$refuse;
            }
        );

        $this->dispatch('one');
        $this->assertSame([], $this->takeSteps());
        $this->assertTrue($this->container->has('Steps\OneController'));

        $refuse = false;
        $this->dispatch('one');
        $this->assertSame(['one:initialize', 'one:index'], $this->takeSteps());
    }
}
