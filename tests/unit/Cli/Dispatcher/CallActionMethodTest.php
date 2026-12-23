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

namespace Phalcon\Tests\Unit\Cli\Dispatcher;

use Phalcon\Cli\Dispatcher;
use Phalcon\Cli\Task;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Tasks\MainTask;
use PHPUnit\Framework\Attributes\DataProvider;
use TypeError;

final class CallActionMethodTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{string, array, array, string}>
     */
    public static function getExamplesOptions(): array
    {
        return [
            'option the action does not declare' => [
                'mainAction',
                [],
                ['foo' => 'bar'],
                'mainAction',
            ],
            'option for a parameter that a parameter fills' => [
                'helloAction',
                ['Sid'],
                ['world' => 'Max'],
                'Hello Sid!',
            ],
            'option for a free parameter' => [
                'helloAction',
                ['Sid'],
                ['symbol' => '?', 'foo' => 'bar'],
                'Hello Sid?',
            ],
            'option with an integer key' => [
                'helloAction',
                ['Sid'],
                [1 => '?'],
                'Hello Sid?',
            ],
            'option with an integer key before an option with a name' => [
                'helloAction',
                ['Sid'],
                [1 => true, 'symbol' => '?'],
                'Hello Sid1',
            ],
            'option with an integer key after an option with a name' => [
                'helloAction',
                ['Sid'],
                ['symbol' => '?', 1 => true],
                'Hello Sid1',
            ],
        ];
    }

    /**
     * @author Sid Roberts <https://github.com/SidRoberts>
     * @since  2019-06-24
     */
    public function testCliDispatcherCallActionMethod(): void
    {
        $dispatcher = new Dispatcher();

        $task = new MainTask();

        $returnedValue = $dispatcher->callActionMethod(
            $task,
            'helloAction',
            [
                'Sid',
                '.',
            ]
        );

        $expected = 'Hello Sid.';
        $actual   = $returnedValue;
        $this->assertSame($expected, $actual);
    }

    /**
     * An action that cannot be called throws the TypeError of
     * call_user_func_array().
     *
     * @issue  https://github.com/phalcon/phalcon/issues/815
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testCliDispatcherCallActionMethodNotCallable(): void
    {
        $dispatcher = new Dispatcher();
        $task       = new MainTask();

        $this->expectException(TypeError::class);
        $this->expectExceptionMessage(
            'call_user_func_array(): Argument #1 ($callback) must be a valid callback, '
            . 'class ' . MainTask::class . ' does not have a method "unknownAction"'
        );

        $dispatcher->callActionMethod($task, 'unknownAction', []);
    }

    /**
     * An option goes to the action by name only if the action can accept
     * that name. The dispatcher removes the other options.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17846
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-23
     */
    #[DataProvider('getExamplesOptions')]
    public function testCliDispatcherCallActionMethodOptions(
        string $method,
        array $params,
        array $options,
        string $expected
    ): void {
        $dispatcher = new Dispatcher();
        $dispatcher->setOptions($options);

        $actual = $dispatcher->callActionMethod(new MainTask(), $method, $params);
        $this->assertSame($expected, $actual);
    }

    /**
     * An action that __call() handles gets all the options. The options with
     * an integer key go after the parameters, and the options with a name go
     * last.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17846
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-23
     */
    public function testCliDispatcherCallActionMethodOptionsMagicCall(): void
    {
        $dispatcher = new Dispatcher();
        $dispatcher->setOptions(['foo' => 'bar', 2 => 'c']);

        $task = new class extends Task {
            public function __call(string $name, array $arguments): array
            {
                return $arguments;
            }
        };

        $expected = [0 => 'a', 1 => 'c', 'foo' => 'bar'];
        $actual   = $dispatcher->callActionMethod($task, 'listAction', ['a']);
        $this->assertSame($expected, $actual);
    }

    /**
     * A variadic action gets the options that do not match a filled
     * parameter, with their names as keys.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17846
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-23
     */
    public function testCliDispatcherCallActionMethodOptionsVariadic(): void
    {
        $dispatcher = new Dispatcher();
        $dispatcher->setOptions(['name' => 'Max', 'foo' => 'bar']);

        $task = new class extends Task {
            public function listAction(string $name, mixed ...$options): array
            {
                return [$name, $options];
            }
        };

        $expected = ['Sid', ['foo' => 'bar']];
        $actual   = $dispatcher->callActionMethod($task, 'listAction', ['Sid']);
        $this->assertSame($expected, $actual);
    }
}
