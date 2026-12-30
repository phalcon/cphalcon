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
use Phalcon\Logger\Adapter\Stream;
use Phalcon\Logger\AdapterFactory;
use Phalcon\Logger\Formatter\Line;
use Phalcon\Logger\Logger;
use Phalcon\Logger\LoggerFactory;
use Phalcon\Logger\LoggerInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Time\Clock\FrozenClock;

use function file_get_contents;

/**
 * Class NewInstanceTest extends AbstractUnitTestCase
 *
 * @package Phalcon\Tests\Unit\Logger\LoggerFactory
 */
final class NewInstanceTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testLoggerLoggerFactoryNewInstance(): void
    {
        $logPath  = Talon::settings()->outputPath('tests/logs/');
        $fileName = $this->getNewFileName('log', 'log');
        $adapter  = new Stream($logPath . $fileName);
        $factory  = new LoggerFactory(new AdapterFactory());
        $logger   = $factory->newInstance(
            'my-logger',
            [
                'one' => $adapter,
            ]
        );

        $this->assertInstanceOf(LoggerInterface::class, $logger);
        $this->assertInstanceOf(Logger::class, $logger);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17881
     */
    public function testLoggerLoggerFactoryNewInstanceWithClock(): void
    {
        $fileName   = $this->getNewFileName('log', 'log');
        $outputPath = Talon::settings()->outputPath('tests/logs/' . $fileName);
        $adapter    = new Stream($outputPath);
        $adapter->setFormatter(new Line('[%date%] %message%', 'Y-m-d H:i:s e'));

        $factory = new LoggerFactory(new AdapterFactory());
        $logger  = $factory->newInstance(
            'my-logger',
            [
                'one' => $adapter,
            ],
            new DateTimeZone('America/New_York'),
            new FrozenClock(new DateTimeImmutable('2026-01-02 03:04:05 UTC'))
        );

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
     * @since  2020-09-09
     */
    public function testLoggerLoggerFactoryNewInstanceWithTimezone(): void
    {
        $timezone = new DateTimeZone('America/New_York');
        $factory  = new LoggerFactory(new AdapterFactory());
        $logger   = $factory->newInstance('my-logger', [], $timezone);

        $this->assertInstanceOf(LoggerInterface::class, $logger);
        $this->assertInstanceOf(Logger::class, $logger);
        $this->assertSame('my-logger', $logger->getName());
    }
}
