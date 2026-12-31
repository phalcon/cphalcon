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

namespace Phalcon\Tests\Unit\Mvc\Router\RouterFactory;

use Phalcon\Config\Config;
use Phalcon\Mvc\Router;
use Phalcon\Mvc\Router\Exceptions\InvalidRouterFactoryConfig;
use Phalcon\Mvc\Router\RouterFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;

final class LoadTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{mixed}>
     */
    public static function invalidConfigProvider(): array
    {
        return [
            'object' => [new stdClass()],
            'string' => ['whatever'],
        ];
    }

    public function testLoadAcceptsConfigObject(): void
    {
        $config = new Config([
            'defaultRoutes' => false,
            'routes'        => [
                ['method' => 'get', 'pattern' => '/about', 'paths' => 'About::index'],
            ],
        ]);

        $router = (new RouterFactory())->load($config);
        $this->assertCount(1, $router->getRoutes());
    }

    public function testLoadFromArrayDefaultsToDefaultRoutesTrue(): void
    {
        $router = (new RouterFactory())->load([
            'routes' => [
                ['method' => 'get', 'pattern' => '/x', 'paths' => 'X::y'],
            ],
        ]);

        $this->assertCount(3, $router->getRoutes());
    }

    public function testLoadFromArrayWithoutDefaultRoutes(): void
    {
        $router = (new RouterFactory())->load([
            'defaultRoutes' => false,
            'routes'        => [
                ['method' => 'get', 'pattern' => '/about', 'paths' => 'About::index'],
            ],
        ]);

        $this->assertInstanceOf(Router::class, $router);
        $this->assertCount(1, $router->getRoutes());
        $this->assertSame('/about', $router->getRoutes()[0]->getPattern());
    }

    public function testLoadFromArrayWithoutDefaultRoutesInt(): void
    {
        $router = (new RouterFactory())->load(['defaultRoutes' => 0]);

        $this->assertCount(0, $router->getRoutes());
    }

    #[DataProvider('invalidConfigProvider')]
    public function testLoadRejectsNonArrayNonConfig(mixed $config): void
    {
        $this->expectException(InvalidRouterFactoryConfig::class);
        $this->expectExceptionMessage(
            'Config must be array or Phalcon\Config\Config object'
        );

        (new RouterFactory())->load($config);
    }
}
