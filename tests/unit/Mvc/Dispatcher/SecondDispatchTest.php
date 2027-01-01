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
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Mvc\Dispatcher\Helper\StepsTrait;

/**
 * A dispatcher keeps nothing of the last dispatch
 */
final class SecondDispatchTest extends AbstractUnitTestCase
{
    use StepsTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchAfterErrorInInitialize(): void
    {
        $this->addHandler('one', null, fn () => throw new Error('not today'));
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                if ('two' === $this->dispatcher->getControllerName()) {
                    $this->dispatcher->forward(['controller' => 'three']);
                }
            }
        );

        try {
            $this->dispatch('one');
            $this->fail('The error must reach the caller');
        } catch (Error $error) {
            $this->assertSame('not today', $error->getMessage());
        }

        $this->takeSteps();
        $this->dispatch('two');

        $this->assertSame(['three:initialize', 'three:index'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchForwardAfterLoop(): void
    {
        $forward = function () {
            $this->dispatcher->forward(['controller' => 'two']);
        };
        $this->manager->attach('dispatch:afterDispatchLoop', $forward);

        $this->dispatch('one');
        $this->assertTrue($this->dispatcher->wasForwarded());

        $this->manager->detach('dispatch:afterDispatchLoop', $forward);

        $this->dispatch('one');
        $this->assertFalse($this->dispatcher->wasForwarded());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchForwardAndError(): void
    {
        $this->addHandler(
            'one',
            function () {
                $this->dispatcher->forward(['controller' => 'two']);

                throw new Error('not today');
            }
        );

        try {
            $this->dispatch('one');
            $this->fail('The error must reach the caller');
        } catch (Error $error) {
            $this->assertSame('not today', $error->getMessage());
        }

        $this->dispatch('three');
        $this->assertFalse($this->dispatcher->wasForwarded());
        $this->assertSame('', $this->dispatcher->getPreviousControllerName());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchForwardBefore(): void
    {
        $this->dispatch('one');
        $this->dispatcher->forward(['controller' => 'two']);
        $this->dispatcher->dispatch();

        $this->assertTrue($this->dispatcher->wasForwarded());
        $this->assertSame('one', $this->dispatcher->getPreviousControllerName());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchForwardNames(): void
    {
        $wasForwarded = [];
        $this->addHandler('one', fn () => $this->dispatcher->forward(['controller' => 'two']));
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () use (&$wasForwarded) {
                $wasForwarded[] = $this->dispatcher->wasForwarded();
            }
        );

        $this->dispatch('one');
        $this->assertTrue($this->dispatcher->wasForwarded());
        $this->assertSame('one', $this->dispatcher->getPreviousControllerName());
        $this->assertSame('index', $this->dispatcher->getPreviousActionName());
        $this->assertSame('Steps', $this->dispatcher->getPreviousNamespaceName());

        $this->dispatch('three');
        $this->assertSame([false, true, false], $wasForwarded);
        $this->assertSame('', $this->dispatcher->getPreviousControllerName());
        $this->assertSame('', $this->dispatcher->getPreviousActionName());
        $this->assertSame('', $this->dispatcher->getPreviousNamespaceName());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchHandlers(): void
    {
        $this->dispatch('one');
        $this->assertNotNull($this->dispatcher->getLastController());
        $this->assertNotNull($this->dispatcher->getActiveController());

        $this->manager->attach('dispatch:beforeDispatch', fn () => false);
        $this->assertNull($this->dispatch('two'));

        $this->assertNull($this->dispatcher->getLastController());
        $this->assertNull($this->dispatcher->getActiveController());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchNoLoop(): void
    {
        $this->addHandler('one', fn () => 'page of one');
        $this->dispatch('one');
        $this->assertSame('page of one', $this->dispatcher->getReturnedValue());

        $this->manager->attach('dispatch:beforeDispatchLoop', fn () => false);
        $this->assertFalse($this->dispatch('two'));

        $this->assertNull($this->dispatcher->getReturnedValue());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchReturnedValue(): void
    {
        $this->addHandler('one', fn () => 'page of one');
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                return 'one' === $this->dispatcher->getControllerName();
            }
        );

        $this->dispatch('one');
        $this->assertSame('page of one', $this->dispatcher->getReturnedValue());

        $this->dispatch('two');
        $this->assertNull($this->dispatcher->getReturnedValue());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcDispatcherSecondDispatchValueOfListener(): void
    {
        $this->manager->attach(
            'dispatch:beforeDispatchLoop',
            fn () => $this->dispatcher->setReturnedValue('closed')
        );
        $this->manager->attach('dispatch:beforeDispatch', fn () => false);

        $this->dispatch('one');

        $this->assertSame('closed', $this->dispatcher->getReturnedValue());
    }
}
