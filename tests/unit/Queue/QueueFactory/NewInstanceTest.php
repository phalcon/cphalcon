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

namespace Phalcon\Tests\Unit\Queue\QueueFactory;

use Phalcon\Queue\Adapter\Memory\MemoryConnectionFactory;
use Phalcon\Queue\Adapter\Memory\MemoryContext;
use Phalcon\Queue\AdapterFactory;
use Phalcon\Queue\QueueFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

final class NewInstanceTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testQueueQueueFactoryNewInstance(): void
    {
        $actual = (new QueueFactory())->newInstance('memory');

        $this->assertInstanceOf(MemoryContext::class, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testQueueQueueFactoryNewInstanceCustomAdapterFactory(): void
    {
        $factory = new QueueFactory(
            new AdapterFactory(['custom' => MemoryConnectionFactory::class])
        );

        $actual = $factory->newInstance('custom');

        $this->assertInstanceOf(MemoryContext::class, $actual);
    }
}
