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

namespace Phalcon\Tests\Unit\Mvc\Router\Annotations;

use Phalcon\Annotations\Annotation;
use Phalcon\Mvc\Router\Annotations;
use Phalcon\Mvc\Router\RouteInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\BackupGlobals;

use function array_slice;

#[BackupGlobals(true)]
final class HandleTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        parent::setUp();

        $this->newDi();
        $this->setDiService('request');
        $this->setDiService('annotations');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcRouterAnnotationsHandle(): void
    {
        $router = new Annotations(false);
        $router->setDI($this->container);
        $router->setDefaultNamespace('Phalcon\Tests\Support\Controllers');
        $router->addResource('Robots');
        $router->addResource('Products');
        $router->addResource('About');
        $router->addResource('Main');

        $routes = [
            [
                'uri'        => '/products/save',
                'method'     => 'PUT',
                'controller' => 'products',
                'action'     => 'save',
                'params'     => [],
            ],
            [
                'uri'        => '/products/save',
                'method'     => 'POST',
                'controller' => 'products',
                'action'     => 'save',
                'params'     => [],
            ],
            [
                'uri'        => '/products/edit/100',
                'method'     => 'GET',
                'controller' => 'products',
                'action'     => 'edit',
                'params'     => ['id' => '100'],
            ],
            [
                'uri'        => '/products',
                'method'     => 'GET',
                'controller' => 'products',
                'action'     => 'index',
                'params'     => [],
            ],
            [
                'uri'        => '/robots/edit/100',
                'method'     => 'GET',
                'controller' => 'robots',
                'action'     => 'edit',
                'params'     => ['id' => '100'],
            ],
            [
                'uri'        => '/robots',
                'method'     => 'GET',
                'controller' => 'robots',
                'action'     => 'index',
                'params'     => [],
            ],
            [
                'uri'        => '/robots/save',
                'method'     => 'PUT',
                'controller' => 'robots',
                'action'     => 'save',
                'params'     => [],
            ],
            [
                'uri'        => '/about/team',
                'method'     => 'GET',
                'controller' => 'about',
                'action'     => 'team',
                'params'     => [],
            ],
            [
                'uri'        => '/about/team',
                'method'     => 'POST',
                'controller' => 'about',
                'action'     => 'teampost',
                'params'     => [],
            ],
            [
                'uri'        => '/',
                'method'     => 'GET',
                'controller' => 'main',
                'action'     => 'index',
                'params'     => [],
            ],
        ];

        foreach ($routes as $route) {
            $_SERVER['REQUEST_METHOD'] = $route['method'];
            $router->handle($route['uri']);

            $this->assertSame($route['controller'], $router->getControllerName());
            $this->assertSame($route['action'], $router->getActionName());
            $this->assertSame($route['params'], $router->getParams());
            $this->assertTrue($router->isExactControllerName());
        }
    }

    /**
     * Each request has the routes of its own resources one time only, in the
     * same order as in a new router
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterAnnotationsHandleNextRequest(): void
    {
        $router = new Annotations(false);
        $router->setDI($this->container);
        $router->setDefaultNamespace('Phalcon\Tests\Support\Controllers');
        $router->addResource('Products', '/products');
        $router->addResource('Robots', '/');

        $first = $router->add('/first', 'first::index');

        $router->handle('/products');
        $this->assertCount(7, $router->getRoutes());

        /** @var RouteInterface $route */
        $route = $router->getRouteByName('edit-robot');
        $this->assertSame('/robots/edit/{id:[0-9]+}', $route->getPattern());

        $second = $router->add('/second', 'second::index');

        $router->handle('/products');
        $this->assertCount(8, $router->getRoutes());
        $this->assertSame([$first, $second], array_slice($router->getRoutes(), 0, 2));

        /**
         * The routes of the products do not belong to this request
         */
        $router->handle('/robots');
        $this->assertCount(5, $router->getRoutes());
        $this->assertSame('robots', $router->getControllerName());

        $route = $router->getRouteByName('edit-robot');
        $this->assertSame('/robots/edit/{id:[0-9]+}', $route->getPattern());
        $this->assertSame($route, $router->getRouteById($route->getRouteId()));
        $this->assertSame($first, $router->getRouteById($first->getRouteId()));

        $router->handle('/second');
        $this->assertSame('second', $router->getControllerName());
    }

    /**
     * A route that the application makes from an annotation stays
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterAnnotationsHandleKeepsRouteOfApplication(): void
    {
        $router = new Annotations(false);
        $router->setDI($this->container);
        $router->handle('/');

        $router->processActionAnnotation(
            '',
            '',
            'invoices',
            'listAction',
            new Annotation(
                [
                    'name'      => 'Get',
                    'arguments' => [
                        ['expr' => ['type' => 303, 'value' => '/invoices']],
                    ],
                ]
            )
        );

        $router->handle('/invoices');

        $keys = [$router->getRoutes()[0]->getRouteId() => 0];
        $router->setKeyRouteIds($keys);

        $router->handle('/invoices');

        $this->assertCount(1, $router->getRoutes());
        $this->assertSame('invoices', $router->getControllerName());
        $this->assertSame($keys, $router->getKeyRouteIds());
    }

    /**
     * The address of the second request does not have the prefix of the
     * resource, so a new router does not have its routes
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterAnnotationsHandleOtherPrefix(): void
    {
        $router = new Annotations(false);
        $router->setDI($this->container);
        $router->setDefaultNamespace('Phalcon\Tests\Support\Controllers');
        $router->addResource('Robots', '/first');

        $router->handle('/first');
        $this->assertCount(3, $router->getRoutes());

        $router->handle('/robots');
        $this->assertCount(0, $router->getRoutes());
        $this->assertFalse($router->wasMatched());
    }
}
