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

namespace Phalcon\Tests\Unit\Mvc\Application;

use Exception;
use Phalcon\Http\Request;
use Phalcon\Http\Response;
use Phalcon\Mvc\Application;
use Phalcon\Mvc\DispatcherInterface;
use Phalcon\Mvc\Router;
use Phalcon\Mvc\View;
use Phalcon\Mvc\ViewInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Unit\Mvc\Dispatcher\Helper\StepsTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;

/**
 * The view of an action that did not run is not in the answer
 */
final class RefusedActionTest extends AbstractUnitTestCase
{
    use StepsTrait {
        setUp as private setUpSteps;
    }

    private int $outputLevel = 0;

    private View $view;

    public function setUp(): void
    {
        $this->setUpSteps();

        $this->outputLevel = ob_get_level();

        $this->view = new View();
        $this->view->setViewsDir(Talon::settings()->supportPath('assets/views/refused/'));

        $this->container->setShared('dispatcher', $this->dispatcher);
        $this->container->setShared('request', new Request());
        $this->container->setShared('router', new Router());
        $this->container->setShared('view', $this->view);
    }

    public function tearDown(): void
    {
        while (ob_get_level() > $this->outputLevel) {
            ob_end_clean();
        }

        parent::tearDown();
    }

    /**
     * @return array<string, array{string}>
     */
    public static function providerEvents(): array
    {
        return [
            'afterBinding'       => ['dispatch:afterBinding'],
            'afterInitialize'    => ['dispatch:afterInitialize'],
            'beforeDispatch'     => ['dispatch:beforeDispatch'],
            'beforeExecuteRoute' => ['dispatch:beforeExecuteRoute'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationActionRuns(): void
    {
        $this->assertSame('view of the action', $this->handle('/one/index'));
        $this->assertFalse($this->dispatcher->wasCanceled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationActionThrows(): void
    {
        $this->addHandler('one', fn () => throw new Exception('not today'));
        $this->manager->attach('dispatch:beforeException', fn () => false);

        $this->assertSame('view of the action', $this->handle('/one/index'));
        $this->assertFalse($this->dispatcher->wasCanceled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationOtherDispatcher(): void
    {
        $dispatcher = $this->createStub(DispatcherInterface::class);
        $dispatcher->method('dispatch')->willReturn(new stdClass());
        $dispatcher->method('getActionName')->willReturn('index');
        $dispatcher->method('getControllerName')->willReturn('one');
        $this->container->setShared('dispatcher', $dispatcher);

        $this->assertSame('view of the action', $this->handle('/one/index'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationOtherView(): void
    {
        $view = $this->createMock(ViewInterface::class);
        $view->expects($this->never())->method('render');
        $this->container->setShared('view', $view);
        $this->manager->attach('dispatch:beforeExecuteRoute', fn () => false);

        $this->handle('/one/index');

        $this->assertTrue($this->dispatcher->wasCanceled());
    }

    /**
     * The application does not check the interface of the view
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationOtherViewNoInterface(): void
    {
        $view = new class () {
            private string $content = '';

            public function finish(): void
            {
                ob_end_clean();
            }

            public function getContent(): string
            {
                return $this->content;
            }

            public function render(string $controller, string $action): void
            {
                $this->content = $controller . '/' . $action;
            }

            public function setContent(string $content): void
            {
                $this->content = $content;
            }

            public function start(): void
            {
                ob_start();
            }
        };
        $this->container->setShared('view', $view);

        $this->assertSame('one/index', $this->handle('/one/index'));

        $this->manager->attach('dispatch:beforeExecuteRoute', fn () => false);
        $this->assertSame('', $this->handle('/one/index'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerEvents')]
    public function testMvcApplicationRefused(string $event): void
    {
        $this->manager->attach($event, fn () => false);

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertTrue($this->dispatcher->wasCanceled());
        $this->assertNotContains('one:index', $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedAfterForward(): void
    {
        $this->addHandler('one', fn () => $this->dispatcher->forward(['action' => 'other']));
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            fn () => 'other' !== $this->dispatcher->getActionName()
        );

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertSame(['one:initialize', 'one:index'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedBeforeCallAction(): void
    {
        $this->manager->attach('dispatch:beforeCallAction', fn () => throw new Exception('no access'));
        $this->manager->attach('dispatch:beforeException', fn () => false);

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertTrue($this->dispatcher->wasCanceled());
        $this->assertSame(['one:initialize'], $this->takeSteps());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedBeforeLoop(): void
    {
        $this->manager->attach('dispatch:beforeDispatchLoop', fn () => false);

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertTrue($this->dispatcher->wasCanceled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedNoRenderEvent(): void
    {
        $count = 0;
        $this->manager->attach(
            'application:viewRender',
            function () use (&$count) {
                $count++;
            }
        );

        $this->handle('/one/index');
        $this->assertSame(1, $count);

        $this->manager->attach('dispatch:beforeExecuteRoute', fn () => false);

        $this->handle('/one/index');
        $this->assertSame(1, $count);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedPickedView(): void
    {
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                $this->view->pick('errors/show403');

                return false;
            }
        );

        $this->assertFalse($this->view->isPicked());
        $this->assertSame('picked view', $this->handle('/one/index'));
        $this->assertTrue($this->view->isPicked());
        $this->assertTrue($this->dispatcher->wasCanceled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedPrintedText(): void
    {
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                echo 'closed';

                return false;
            }
        );

        $this->assertSame('closed', $this->handle('/one/index'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedReturnedValue(): void
    {
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            function () {
                $this->dispatcher->setReturnedValue('closed');

                return false;
            }
        );

        $this->assertSame('closed', $this->handle('/one/index'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationRefusedWithException(): void
    {
        $this->manager->attach(
            'dispatch:beforeExecuteRoute',
            fn () => throw new Exception('not today')
        );
        $this->manager->attach('dispatch:beforeException', fn () => false);

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertTrue($this->dispatcher->wasCanceled());
    }

    /**
     * Nobody refused this request. Applications use it for static pages.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationUnknownAction(): void
    {
        $this->manager->attach('dispatch:beforeException', fn () => false);
        $this->assertSame('static page', $this->handle('/one/about'));
        $this->assertFalse($this->dispatcher->wasCanceled());

        $this->manager->attach('dispatch:beforeNotFoundAction', fn () => false);
        $this->assertSame('static page', $this->handle('/one/about'));
        $this->assertFalse($this->dispatcher->wasCanceled());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcApplicationUnknownControllerAfterForward(): void
    {
        $this->addHandler('one', fn () => $this->dispatcher->forward(['controller' => 'unknown']));
        $this->manager->attach('dispatch:beforeException', fn () => false);

        $this->assertSame('', $this->handle('/one/index'));
        $this->assertTrue($this->dispatcher->wasCanceled());
    }

    private function handle(string $uri): string
    {
        $this->container->setShared('response', new Response());

        $application = new Application($this->container);
        $application->setEventsManager($this->manager);
        $application->sendCookiesOnHandleRequest(false);
        $application->sendHeadersOnHandleRequest(false);

        return trim((string) $application->handle($uri)->getContent());
    }
}
