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

namespace Phalcon\Tests\Unit\Mvc\Router;

use Phalcon\Mvc\Router;
use Phalcon\Mvc\Router\Exceptions\BeforeMatchNotCallable;
use Phalcon\Mvc\Router\Group;
use Phalcon\Mvc\Router\GroupBeforeMatch;
use Phalcon\Mvc\Router\Route;
use Phalcon\Mvc\RouterInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Mvc\Fake\RouterTrait;
use PHPUnit\Framework\Attributes\DataProvider;

final class MountTest extends AbstractUnitTestCase
{
    use RouterTrait;

    public static function accept(): bool
    {
        return true;
    }

    /**
     * @return array<string, array{bool, bool, array<int, string>}>
     */
    public static function providerConditions(): array
    {
        return [
            'both accept'       => [true, true, ['group', 'route']],
            'the group refuses' => [false, true, ['group']],
            'the route refuses' => [true, false, ['group', 'route']],
            'both refuse'       => [false, false, ['group']],
        ];
    }

    /**
     * @return array<string, array{mixed, mixed}>
     */
    public static function providerNotCallable(): array
    {
        return [
            'group' => ['unknownFunction', [self::class, 'accept']],
            'route' => [[self::class, 'accept'], 'unknownFunction'],
        ];
    }

    /**
     * Tests Phalcon\Mvc\Router :: mount()
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcRouterMount(): void
    {
        $router = $this->getRouter(false);
        $group  = new Group();
        $group->setPrefix('/api');
        $group->add('/users', ['controller' => 'users', 'action' => 'index']);
        $result = $router->mount($group);
        $this->assertInstanceOf(RouterInterface::class, $result);
        $this->assertNotEmpty($router->getRoutes());
    }
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerConditions')]
    public function testMvcRouterMountBothConditions(bool $group, bool $route, array $expected): void
    {
        $calls  = [];
        $router = $this->getRouterWithGroup(
            function (...$arguments) use (&$calls, $group) {
                $calls[] = ['group', ...$arguments];

                return $group;
            },
            function (...$arguments) use (&$calls, $route) {
                $calls[] = ['route', ...$arguments];

                return $route;
            }
        );

        $router->handle('/api/users');

        $matchedRoute = $router->getRoutes()[0];
        $this->assertSame($group && $route, $router->wasMatched());
        $this->assertSame($expected, array_column($calls, 0));
        $this->assertSame(['group', '/api/users', $matchedRoute, $router], $calls[0]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterMountConditionOfGroupOnly(): void
    {
        $condition = fn () => false;
        $router    = $this->getRouterWithGroup($condition, null);

        $this->assertSame($condition, $router->getRoutes()[0]->getBeforeMatch());

        $router->handle('/api/users');
        $this->assertFalse($router->wasMatched());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterMountConditionOfRouteOnly(): void
    {
        $condition = fn () => false;
        $router    = $this->getRouterWithGroup(null, $condition);

        $this->assertSame($condition, $router->getRoutes()[0]->getBeforeMatch());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterMountHostname(): void
    {
        $group = new Group();
        $group->setHostname('www.phalcon.io');
        $group->add('/one', 'one::index');
        $group->add('/two', 'two::index')->setHostname('admin.phalcon.io');

        $router = $this->getRouter(false);
        $router->mount($group);

        $this->assertSame('www.phalcon.io', $router->getRoutes()[0]->getHostname());
        $this->assertSame('admin.phalcon.io', $router->getRoutes()[1]->getHostname());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerNotCallable')]
    public function testMvcRouterMountNotCallable(mixed $group, mixed $route): void
    {
        $condition = new GroupBeforeMatch($group, $route);

        $this->expectException(BeforeMatchNotCallable::class);

        $condition('/api/users', new Route('/api/users'), $this->getRouter(false));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterMountTwice(): void
    {
        $count = 0;
        $group = new Group();
        $group->beforeMatch(
            function () use (&$count) {
                $count++;

                return true;
            }
        );
        $group->add('/one', 'one::index');
        $group->add('/two', 'two::index')->beforeMatch(fn () => true);

        $this->getRouter(false)->mount($group);
        $router = $this->getRouter(false);
        $router->mount($group);

        $router->handle('/one');
        $this->assertTrue($router->wasMatched());
        $this->assertSame(1, $count);

        $router->handle('/two');
        $this->assertTrue($router->wasMatched());
        $this->assertSame(2, $count);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcRouterMountTwiceNewValues(): void
    {
        $accept = fn () => true;
        $refuse = fn () => false;
        $group  = new Group();
        $group->add('/one', 'one::index');
        $group->add('/two', 'two::index')->setHostname('admin.phalcon.io')->beforeMatch($accept);

        $group->setHostname('www.phalcon.io');
        $group->beforeMatch($refuse);
        $router = $this->getRouter(false);
        $router->mount($group);

        $router->handle('/one');
        $this->assertFalse($router->wasMatched());

        $group->setHostname('api.phalcon.io');
        $group->beforeMatch($accept);
        $this->getRouter(false)->mount($group);

        [$first, $second] = $group->getRoutes();
        $this->assertSame('api.phalcon.io', $first->getHostname());
        $this->assertSame($accept, $first->getBeforeMatch());
        $this->assertSame('admin.phalcon.io', $second->getHostname());
        $this->assertSame($accept, $second->getBeforeMatch());

        $group->beforeMatch($refuse);
        $this->getRouter(false)->mount($group);

        $condition = $second->getBeforeMatch();
        $this->assertInstanceOf(GroupBeforeMatch::class, $condition);
        $this->assertSame(['group' => $refuse, 'route' => $accept], $condition->toArray());
    }

    private function getRouterWithGroup(mixed $groupCondition, mixed $routeCondition): Router
    {
        $group = new Group();
        $group->setPrefix('/api');
        $route = $group->add('/users', 'users::index');

        if (null !== $groupCondition) {
            $group->beforeMatch($groupCondition);
        }

        if (null !== $routeCondition) {
            $route->beforeMatch($routeCondition);
        }

        $router = $this->getRouter(false);
        $router->mount($group);

        return $router;
    }
}
