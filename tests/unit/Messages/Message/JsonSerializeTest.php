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

use ArrayObject;
use JsonSerializable;
use Phalcon\Messages\Message;
use Phalcon\Messages\Messages;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use stdClass;

use function json_encode;

final class JsonSerializeTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessageJsonSerialize(): void
    {
        $message = new Message(
            'This is a message #1',
            'MyField',
            'MyType',
            111,
            [
                'My1' => 'Metadata1',
            ]
        );


        $this->assertInstanceOf(JsonSerializable::class, $message);

        $expected = [
            'field'    => 'MyField',
            'message'  => 'This is a message #1',
            'type'     => 'MyType',
            'code'     => 111,
            'metaData' => [
                'My1' => 'Metadata1',
            ],
        ];
        $actual   = $message->jsonSerialize();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMessagesMessageJsonSerializeObjects(): void
    {
        $record    = new class () extends ArrayObject implements JsonSerializable {
            public string $password = 'secret';

            public function jsonSerialize(): array
            {
                return ['password' => $this->password];
            }
        };
        $plain     = new stdClass();
        $plain->id = 1;
        $metaData  = [
            'count'  => 2,
            'nested' => ['deep' => ['plain' => $plain], 'text' => 'one'],
            'record' => $record,
        ];

        $message  = new Message('The record is not valid', 'id', 'Invalid', 1, $metaData);
        $expected = [
            'count'  => 2,
            'nested' => ['deep' => ['plain' => 'stdClass'], 'text' => 'one'],
            'record' => 'ArrayObject@anonymous',
        ];

        $this->assertSame($expected, $message->jsonSerialize()['metaData']);
        $this->assertSame($metaData, $message->getMetaData());
        $this->assertStringNotContainsString('secret', (string) json_encode(new Messages([$message])));
    }
}
