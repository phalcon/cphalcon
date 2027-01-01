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

namespace Phalcon\Tests\Unit\Messages\Messages;

use ArrayIterator;
use ArrayObject;
use IteratorAggregate;
use IteratorIterator;
use Phalcon\Messages\Exception;
use Phalcon\Messages\Message;
use Phalcon\Messages\Messages;
use Phalcon\Support\Collection;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use Traversable;

use function array_column;

final class AppendMessagesTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{0: Traversable<array-key, Message>}>
     */
    public static function provideTraversables(): array
    {
        $data = [new Message('one'), new Message('two')];

        return [
            'iterator'           => [new ArrayIterator($data)],
            'generator'          => [(static fn () => yield from $data)()],
            'same keys'          => [
                (static function () use ($data) {
                    yield 0 => $data[0];
                    yield 0 => $data[1];
                })(),
            ],
            'array object'       => [new ArrayObject($data)],
            'phalcon collection' => [new Collection($data)],
            'nested aggregate'   => [
                new class ($data) implements IteratorAggregate {
                    /**
                     * @param array<int, Message> $data
                     */
                    public function __construct(private array $data)
                    {
                    }

                    public function getIterator(): Traversable
                    {
                        return new ArrayObject($this->data);
                    }
                },
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessagesAppendMessagesArray(): void
    {
        $messages = new Messages();

        $messages->appendMessage(
            new Message(
                'This is a message #3',
                'MyField3',
                'MyType3',
                111
            )
        );

        $this->assertCount(1, $messages);

        $newMessages = new Messages();

        $newMessages->appendMessage(
            new Message(
                'This is a message #1',
                'MyField1',
                'MyType1',
                111
            )
        );

        $newMessages->appendMessage(
            new Message(
                'This is a message #2',
                'MyField2',
                'MyType2',
                222
            )
        );

        $this->assertCount(2, $newMessages);

        $messages->appendMessages($newMessages);

        $this->assertCount(3, $messages);

        /**
         * Array of messages
         */
        $arrayMessages = [
            new Message(
                'This is a message #10',
                'MyField10',
                'MyType10',
                1010
            ),
            new Message(
                'This is a message #11',
                'MyField11',
                'MyType11',
                1111
            ),
            new Message(
                'This is a message #12',
                'MyField12',
                'MyType12',
                1212
            ),
        ];

        $messages->appendMessages($arrayMessages);
        $this->assertCount(6, $messages);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessagesAppendMessagesException(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('The messages must be iterable');

        (new Messages())->appendMessages(true);
    }

    /**
     * @see https://github.com/phalcon/cphalcon/issues/17863
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     */
    #[DataProvider('provideTraversables')]
    public function testMessagesMessagesAppendMessagesTraversable(Traversable $source): void
    {
        $messages = new Messages([new Message('zero')]);

        $messages->appendMessages($source);

        $actual = [];
        foreach ($messages as $message) {
            $actual[] = $message->getMessage();
        }

        $this->assertSame(['zero', 'one', 'two'], $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     * @issue  https://github.com/phalcon/cphalcon/issues/17940
     */
    public function testMessagesMessagesAppendMessagesItself(): void
    {
        $messages = new Messages([new Message('one'), new Message('two')]);

        $messages->appendMessages($messages);

        $actual = array_column($messages->jsonSerialize(), 'message');
        $this->assertSame(['one', 'two', 'one', 'two'], $actual);

        /**
         * An iterator that reads the same collection
         */
        $messages = new Messages([new Message('one'), new Message('two')]);

        $messages->appendMessages(new IteratorIterator($messages));

        $actual = array_column($messages->jsonSerialize(), 'message');
        $this->assertSame(['one', 'two', 'one', 'two'], $actual);
    }
}
