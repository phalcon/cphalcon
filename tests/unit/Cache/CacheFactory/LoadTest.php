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

namespace Phalcon\Tests\Unit\Cache\CacheFactory;

use Phalcon\Cache\AdapterFactory;
use Phalcon\Cache\Cache;
use Phalcon\Cache\CacheFactory;
use Phalcon\Cache\CacheInterface;
use Phalcon\Cache\Exception\Exception;
use Phalcon\Config\Config;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\FactoryTrait;
use PHPUnit\Framework\Attributes\DataProvider;

final class LoadTest extends AbstractUnitTestCase
{
    use FactoryTrait;

    public function setUp(): void
    {
        $this->init();
    }

    /**
     * @return array<string, array{array<string, mixed>}>
     */
    public static function noOptionsProvider(): array
    {
        return [
            'no options'   => [['adapter' => 'memory']],
            'null options' => [['adapter' => 'memory', 'options' => null]],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-18
     */
    public function testCacheCacheFactoryLoad(): void
    {
        $options = $this->config->cache;
        $this->runTests($options);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-18
     */
    public function testCacheCacheFactoryLoadArray(): void
    {
        $options = $this->arrayConfig['cache'];
        $this->runTests($options);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2022-03-05
     */
    public function testCacheCacheFactoryLoadException(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'You must provide the \'adapter\' option in the factory config parameter.'
        );

        $cacheFactory = new CacheFactory(
            new AdapterFactory(
                new SerializerFactory()
            )
        );

        $cacheFactory->load([]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-05
     */
    public function testCacheCacheFactoryLoadExceptionInvalidConfig(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Config must be array or Phalcon\Config\Config object'
        );

        $cacheFactory = new CacheFactory(
            new AdapterFactory(
                new SerializerFactory()
            )
        );

        $cacheFactory->load(1234);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testCacheCacheFactoryLoadExceptionInvalidOptions(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            "The 'options' element of the factory config parameter must be an array."
        );

        $factory = new CacheFactory(new AdapterFactory(new SerializerFactory()));
        $factory->load(['adapter' => 'memory', 'options' => 'abc']);
    }

    /**
     * @param array<string, mixed> $config
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('noOptionsProvider')]
    public function testCacheCacheFactoryLoadNoOptions(array $config): void
    {
        $this->runTests($config);
    }

    private function runTests(array | Config $options): void
    {
        $cacheFactory = new CacheFactory(
            new AdapterFactory(
                new SerializerFactory()
            )
        );

        $adapter = $cacheFactory->load($options);

        $this->assertInstanceOf(Cache::class, $adapter);
        $this->assertInstanceOf(CacheInterface::class, $adapter);
    }
}
