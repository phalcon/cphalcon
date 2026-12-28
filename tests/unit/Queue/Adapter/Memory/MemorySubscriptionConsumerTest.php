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

namespace Phalcon\Tests\Unit\Queue\Adapter\Memory;

use Phalcon\Queue\Adapter\Memory\MemoryConnectionFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use TypeError;

final class MemorySubscriptionConsumerTest extends AbstractUnitTestCase
{
    /**
     * A callback that cannot be called throws TypeError.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testQueueMemorySubscribeNotCallable(): void
    {
        $context = (new MemoryConnectionFactory())->createContext();
        $queue   = $context->createQueue('subscribe');

        $consumer     = $context->createConsumer($queue);
        $subscription = $context->createSubscriptionConsumer();

        $this->expectException(TypeError::class);
        $this->expectExceptionMessage(
            'Phalcon\Queue\Adapter\AbstractSubscriptionConsumer::subscribe(): Argument #2 ($callback) '
            . 'must be of type callable, string given'
        );

        $subscription->subscribe($consumer, 'nope');
    }
}
