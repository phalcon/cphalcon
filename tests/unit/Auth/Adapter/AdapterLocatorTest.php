<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by sinbadxiii/cphalcon-auth
 * @link    https://github.com/sinbadxiii/cphalcon-auth
 */

declare(strict_types=1);

namespace Phalcon\Tests\Unit\Auth\Adapter;

use Phalcon\Auth\Adapter\AdapterLocator;
use Phalcon\Auth\Adapter\Memory;
use Phalcon\Auth\Adapter\Model;
use Phalcon\Auth\Adapter\Stream;
use Phalcon\Auth\Exception;
use Phalcon\Contracts\Auth\Adapter\Adapter;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use stdClass;

final class AdapterLocatorTest extends AbstractUnitTestCase
{
    public function testCustomMappingHonored(): void
    {
        $locator = new AdapterLocator(['custom' => Memory::class]);

        $this->assertSame(Memory::class, $locator->getClass('custom'));
    }

    public function testDefaultMapping(): void
    {
        $locator = new AdapterLocator();

        $expected = [
            'memory' => Memory::class,
            'model'  => Model::class,
            'stream' => Stream::class,
        ];
        $actual   = $locator->getAll();
        $this->assertSame($expected, $actual);
    }

    public function testRegisterAddsMapping(): void
    {
        $locator = new AdapterLocator();
        $locator->register('alt', Memory::class);

        $this->assertSame(Memory::class, $locator->getClass('alt'));
    }

    public function testRegisterRejectsNonAdapterClass(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Definition stdClass must implement ' . Adapter::class
        );

        $locator = new AdapterLocator();
        $locator->register('bad', stdClass::class);
    }

    public function testUnknownNameThrows(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service unknown_adapter is not registered');

        $locator = new AdapterLocator();
        $locator->getClass('unknown_adapter');
    }
}
