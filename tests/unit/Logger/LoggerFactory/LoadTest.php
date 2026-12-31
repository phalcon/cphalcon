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

namespace Phalcon\Tests\Unit\Logger\LoggerFactory;

use DateTimeImmutable;
use DateTimeZone;
use Phalcon\Config\Config;
use Phalcon\Logger\Adapter\Exceptions\InvalidStreamMode;
use Phalcon\Logger\Adapter\Stream;
use Phalcon\Logger\AdapterFactory;
use Phalcon\Logger\Exception as LoggerException;
use Phalcon\Logger\Formatter\Line;
use Phalcon\Logger\Logger;
use Phalcon\Logger\LoggerFactory;
use Phalcon\Logger\LoggerInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Support\Traits\FactoryTrait;
use Phalcon\Time\Clock\FrozenClock;
use PHPUnit\Framework\Attributes\DataProvider;

use function file_get_contents;

final class LoadTest extends AbstractUnitTestCase
{
    use FactoryTrait;

    public function setUp(): void
    {
        $this->init();
    }

    /**
     * @return array<string, array{array<string, mixed>|Config}>
     */
    public static function clockConfigProvider(): array
    {
        $config = [
            'name'     => 'my-logger',
            'timezone' => new DateTimeZone('America/New_York'),
            'clock'    => new FrozenClock(new DateTimeImmutable('2026-01-02 03:04:05 UTC')),
        ];

        return [
            'array'  => [$config],
            'config' => [new Config($config)],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerFactoryLoadExceptionsInvalidConfig(): void
    {
        $factory = new LoggerFactory(new AdapterFactory());

        $this->expectException(LoggerException::class);
        $this->expectExceptionMessage(
            'Config must be array or Phalcon\Config\Config object'
        );

        $factory->load(1234);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testLoggerFactoryLoadExceptionsInvalidOptions(): void
    {
        $this->expectException(LoggerException::class);
        $this->expectExceptionMessage(
            "The 'options' element of the factory config parameter must be an array."
        );

        (new LoggerFactory(new AdapterFactory()))->load(['name' => 'my-logger', 'options' => 'abc']);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerFactoryLoadExceptionsNoName(): void
    {
        $options = $this->arrayConfig['logger'];
        $factory = new LoggerFactory(new AdapterFactory());

        $this->expectException(LoggerException::class);
        $this->expectExceptionMessage(
            "You must provide the 'name' option in the factory config parameter."
        );

        $newOptions = $options;
        unset($newOptions['name']);

        $factory->load($newOptions);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerLoggerFactoryLoad(): void
    {
        $options = $this->config->logger;
        $factory = new LoggerFactory(new AdapterFactory());

        $logger = $factory->load($options);

        $class = Logger::class;
        $this->assertInstanceOf($class, $logger);

        $class = LoggerInterface::class;
        $this->assertInstanceOf($class, $logger);

        $expected = 2;
        $actual   = $logger->getAdapters();
        $this->assertCount($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testLoggerLoggerFactoryLoadAdapterOptions(): void
    {
        $this->expectException(InvalidStreamMode::class);

        $factory = new LoggerFactory(new AdapterFactory());
        $factory->load(
            [
                'name'    => 'my-logger',
                'options' => [
                    'adapters' => [
                        'main' => [
                            'adapter' => 'stream',
                            'name'    => 'php://memory',
                            'options' => ['mode' => 'rb'],
                        ],
                    ],
                ],
            ]
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerLoggerFactoryLoadArray(): void
    {
        $options = $this->arrayConfig['logger'];
        $factory = new LoggerFactory(new AdapterFactory());

        $logger = $factory->load($options);

        $class = Logger::class;
        $this->assertInstanceOf($class, $logger);

        $class = LoggerInterface::class;
        $this->assertInstanceOf($class, $logger);

        $expected = 2;
        $actual   = $logger->getAdapters();
        $this->assertCount($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerLoggerFactoryLoadArrayName(): void
    {
        $options = $this->arrayConfig['logger'];
        $factory = new LoggerFactory(new AdapterFactory());

        $logger = $factory->load($options);

        $class = Logger::class;
        $this->assertInstanceOf($class, $logger);

        $class = LoggerInterface::class;
        $this->assertInstanceOf($class, $logger);

        $expected = 2;
        $actual   = $logger->getAdapters();
        $this->assertCount($expected, $actual);

        $class  = Stream::class;
        $actual = $logger->getAdapter('main');
        $this->assertInstanceOf($class, $actual);

        $class  = Stream::class;
        $actual = $logger->getAdapter('admin');
        $this->assertInstanceOf($class, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17881
     */
    #[DataProvider('clockConfigProvider')]
    public function testLoggerLoggerFactoryLoadWithClock(array | Config $config): void
    {
        $fileName   = $this->getNewFileName('log', 'log');
        $outputPath = Talon::settings()->outputPath('tests/logs/' . $fileName);
        $adapter    = new Stream($outputPath);
        $adapter->setFormatter(new Line('[%date%] %message%', 'Y-m-d H:i:s e'));

        $factory = new LoggerFactory(new AdapterFactory());
        $logger  = $factory->load($config);
        $logger->addAdapter('one', $adapter);

        $logger->info('clock test');

        $contents = file_get_contents($outputPath);
        $this->assertStringContainsString(
            '[2026-01-02 03:04:05 UTC] clock test',
            $contents
        );

        $adapter->close();
        $this->safeDeleteFile($outputPath);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17881
     */
    public function testLoggerLoggerFactoryLoadWithTimezone(): void
    {
        $fileName   = $this->getNewFileName('log', 'log');
        $outputPath = Talon::settings()->outputPath('tests/logs/' . $fileName);
        $adapter    = new Stream($outputPath);
        $adapter->setFormatter(new Line('[%date%] %message%', 'e'));

        $factory = new LoggerFactory(new AdapterFactory());
        $logger  = $factory->load(
            [
                'name'     => 'my-logger',
                'timezone' => new DateTimeZone('America/New_York'),
            ]
        );
        $logger->addAdapter('one', $adapter);

        $logger->info('timezone test');

        $contents = file_get_contents($outputPath);
        $this->assertStringContainsString(
            '[America/New_York] timezone test',
            $contents
        );

        $adapter->close();
        $this->safeDeleteFile($outputPath);
    }
}
