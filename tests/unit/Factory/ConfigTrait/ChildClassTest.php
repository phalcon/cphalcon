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

namespace Phalcon\Tests\Unit\Factory\ConfigTrait;

use Phalcon\Cache\AdapterFactory as CacheAdapterFactory;
use Phalcon\Cache\CacheFactory;
use Phalcon\Cache\Exception\Exception as CacheException;
use Phalcon\Logger\AdapterFactory as LoggerAdapterFactory;
use Phalcon\Logger\Exception as LoggerException;
use Phalcon\Logger\LoggerFactory;
use Phalcon\Mvc\Router\Exceptions\InvalidRouterFactoryConfig;
use Phalcon\Mvc\Router\RouterFactory;
use Phalcon\Queue\Exceptions\Exception as QueueException;
use Phalcon\Queue\QueueFactory;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class ChildClassTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{CacheFactory|LoggerFactory|QueueFactory|RouterFactory, class-string}>
     */
    public static function childFactoryProvider(): array
    {
        return [
            'cache'  => [
                new class (new CacheAdapterFactory(new SerializerFactory())) extends CacheFactory {
                    public function getName(): string
                    {
                        return $this->getExceptionClass();
                    }
                },
                CacheException::class,
            ],
            'logger' => [
                new class (new LoggerAdapterFactory()) extends LoggerFactory {
                    public function getName(): string
                    {
                        return $this->getExceptionClass();
                    }
                },
                LoggerException::class,
            ],
            'queue'  => [
                new class () extends QueueFactory {
                    public function getName(): string
                    {
                        return $this->getExceptionClass();
                    }
                },
                QueueException::class,
            ],
            'router' => [
                new class () extends RouterFactory {
                    public function getName(): string
                    {
                        return $this->getExceptionClass();
                    }
                },
                InvalidRouterFactoryConfig::class,
            ],
        ];
    }

    /**
     * A child of a factory can use the exception of the factory.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('childFactoryProvider')]
    public function testFactoryConfigTraitChildException(
        CacheFactory | LoggerFactory | QueueFactory | RouterFactory $factory,
        string $expected
    ): void {
        $actual = $factory->getName();
        $this->assertSame($expected, $actual);
    }

    /**
     * A child of a factory can use the methods of the trait.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFactoryConfigTraitChildMethods(): void
    {
        $factory = new class () extends QueueFactory {
            /**
             * @param array<string, mixed> $config
             *
             * @return array<int, mixed>
             */
            public function getAll(array $config): array
            {
                return [
                    $this->checkConfig($config),
                    $this->checkConfigElement($config, 'type'),
                    $this->getNameAndOptions($config, 'type'),
                ];
            }
        };
        $config  = ['type' => 'memory', 'options' => ['one' => 1]];

        $expected = [$config, $config, ['memory', ['one' => 1]]];
        $actual   = $factory->getAll($config);
        $this->assertSame($expected, $actual);
    }
}
