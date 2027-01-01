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

use Phalcon\Messages\Message;
use Phalcon\Messages\Messages;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

use function count;

final class OffsetUnsetTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{0: int|string, 1: array<int|string, string>}>
     */
    public static function getKeyExamples(): array
    {
        return [
            'text key'       => ['database', ['cache' => 'cache', 0 => 'zero', 1 => 'one']],
            'first number'   => [0, ['database' => 'database', 'cache' => 'cache', 0 => 'one']],
            'last number'    => [1, ['database' => 'database', 'cache' => 'cache', 0 => 'zero']],
            'number as text' => ['0', ['database' => 'database', 'cache' => 'cache', 0 => 'one']],
            'does not exist' => [
                'unknown',
                ['database' => 'database', 'cache' => 'cache', 0 => 'zero', 1 => 'one'],
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testMessagesMessagesOffsetUnset(): void
    {
        $messages = new Messages(
            [
                0 => new Message(
                    'This is a message #1',
                    'MyField1',
                    'MyType1',
                    111,
                    [
                        'My1' => 'Metadata1',
                    ]
                ),
                1 => new Message(
                    'This is a message #2',
                    'MyField2',
                    'MyType2',
                    222,
                    [
                        'My2' => 'Metadata2',
                    ]
                ),
            ]
        );

        $this->assertCount(2, $messages);

        $messages->offsetUnset(0);

        /**
         * Unset discards the offset so we need to get 0 again
         */
        $message = $messages->offsetGet(0);

        $this->assertInstanceOf(
            Message::class,
            $message
        );

        $this->assertSame('This is a message #2', $message->getMessage());
        $this->assertSame('MyField2', $message->getField());
        $this->assertSame('MyType2', $message->getType());
        $this->assertSame(222, $message->getCode());
        $this->assertSame(['My2' => 'Metadata2'], $message->getMetaData());
    }

    /**
     * @param array<int|string, string> $expected
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     * @issue  https://github.com/phalcon/cphalcon/issues/17940
     */
    #[DataProvider('getKeyExamples')]
    public function testMessagesMessagesOffsetUnsetRemovesKey(
        int | string $offset,
        array $expected
    ): void {
        $messages = new Messages();

        $messages['database'] = new Message('database');
        $messages[0]          = new Message('zero');
        $messages['cache']    = new Message('cache');
        $messages[1]          = new Message('one');

        unset($messages[$offset]);

        $actual = [];
        foreach (['database', 'cache', 0, 1] as $key) {
            if (isset($messages[$key])) {
                $actual[$key] = $messages[$key]->getMessage();
            }
        }

        $this->assertSame($expected, $actual);
        $this->assertCount(count($expected), $messages);
    }
}
