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

namespace Phalcon\Tests\Unit\Messages\Message;

use Phalcon\Messages\Message;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

final class ConstructTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessageConstruct(): void
    {
        $message = new Message(
            'This is a message #1',
            'MyField',
            'MyType',
            111
        );

        $this->assertSame(
            'This is a message #1',
            $message->getMessage()
        );

        $this->assertSame(
            'MyField',
            $message->getField()
        );

        $this->assertSame(
            'MyType',
            $message->getType()
        );

        $this->assertSame(
            111,
            $message->getCode()
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessageConstructChain(): void
    {
        $message = new Message('This is a message #1');

        $message
            ->setField('MyField')
            ->setType('MyType')
            ->setCode(111)
        ;

        $this->assertSame(
            'This is a message #1',
            $message->getMessage()
        );

        $this->assertSame(
            'MyField',
            $message->getField()
        );

        $this->assertSame(
            'MyType',
            $message->getType()
        );

        $this->assertSame(
            111,
            $message->getCode()
        );
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     * @issue  https://github.com/phalcon/cphalcon/issues/17940
     */
    public function testMessagesMessageConstructDefaults(): void
    {
        $message = new Message('This is a message #1');

        $this->assertSame('', $message->getField());
        $this->assertSame('', $message->getType());
        $this->assertSame(0, $message->getCode());
        $this->assertSame([], $message->getMetaData());
    }
}
