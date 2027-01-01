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

namespace Phalcon\Tests\Unit\Mvc\Dispatcher\Helper;

use ArrayObject;
use Closure;
use Phalcon\Di\Di;
use Phalcon\Events\Manager;
use Phalcon\Http\Response;
use Phalcon\Mvc\Dispatcher;

/**
 * A dispatcher with the handlers `one`, `two` and `three`
 */
trait StepsTrait
{
    private Di $container;

    private Dispatcher $dispatcher;

    private Manager $manager;

    private ArrayObject $steps;

    public function setUp(): void
    {
        parent::setUp();

        Di::reset();

        $this->container  = new Di();
        $this->dispatcher = new Dispatcher();
        $this->manager    = new Manager();
        $this->steps      = new ArrayObject();

        $this->container->setShared('response', new Response());

        $this->dispatcher->setDI($this->container);
        $this->dispatcher->setDefaultNamespace('Steps');
        $this->dispatcher->setEventsManager($this->manager);

        $this->addHandler('one');
        $this->addHandler('two');
        $this->addHandler('three');
    }

    /**
     * Replaces the definition of a handler in the container
     */
    private function addHandler(string $name, ?Closure $action = null, ?Closure $initialize = null): void
    {
        $steps = $this->steps;

        $this->container->setShared(
            'Steps\\' . ucfirst($name) . 'Controller',
            function () use ($steps, $name, $action, $initialize) {
                return new StepsHandler($steps, $name, $action, $initialize);
            }
        );
    }

    private function dispatch(string $controller): mixed
    {
        $this->dispatcher->setControllerName($controller);
        $this->dispatcher->setActionName('index');

        return $this->dispatcher->dispatch();
    }

    /**
     * @return array<int, string>
     */
    private function takeSteps(): array
    {
        return $this->steps->exchangeArray([]);
    }
}
