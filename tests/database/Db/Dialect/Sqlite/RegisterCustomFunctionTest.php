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

namespace Phalcon\Tests\Database\Db\Dialect\Sqlite;

use Phalcon\Db\Dialect;
use Phalcon\Db\Dialect\Sqlite;
use Phalcon\Tests\AbstractDatabaseTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;
use stdClass;
use Throwable;
use TypeError;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class RegisterCustomFunctionTest extends AbstractDatabaseTestCase
{
    /**
     * A value that cannot be called and its type.
     *
     * @return array<string, array{0: mixed, 1: string}>
     */
    public static function getNotCallableValues(): array
    {
        return [
            'string' => ['nope', 'string'],
            'array'  => [[new stdClass(), 'missing'], 'array'],
            'object' => [new stdClass(), 'stdClass'],
            'int'    => [5, 'int'],
        ];
    }

    /**
     * Tests Phalcon\Db\Dialect\Sqlite :: registerCustomFunction()
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testDbDialectSqliteRegisterCustomFunction(): void
    {
        $dialect = new Sqlite();

        $returned = $dialect->registerCustomFunction(
            'MYFUNC',
            function ($dialect, $expression) {
                return 'MYFUNC()';
            }
        );

        $this->assertSame($dialect, $returned);

        $functions = $dialect->getCustomFunctions();

        $this->assertArrayHasKey('MYFUNC', $functions);
        $this->assertIsCallable($functions['MYFUNC']);
    }

    /**
     * With no escape character, the custom function gets null, also for a
     * function call in an expression, the same as cphalcon.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/821
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-17
     */
    public function testDbDialectSqliteRegisterCustomFunctionNoEscapeChar(): void
    {
        $dialect = new Sqlite();
        $dialect->registerCustomFunction(
            'FOO',
            function ($dialect, $expression, $escapeChar) {
                return 'FOO(' . var_export($escapeChar, true) . ')';
            }
        );

        $actual = $dialect->getSqlExpression(
            [
                'type' => 'functionCall',
                'name' => 'FOO',
            ]
        );
        $this->assertSame('FOO(NULL)', $actual);

        $actual = $dialect->getSqlExpression(
            [
                'type'  => 'binary-op',
                'op'    => '=',
                'left'  => [
                    'type' => 'qualified',
                    'name' => 'a',
                ],
                'right' => [
                    'type' => 'functionCall',
                    'name' => 'FOO',
                ],
            ]
        );
        $this->assertSame('"a" = FOO(NULL)', $actual);
    }

    /**
     * A custom function that cannot be called throws TypeError.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    #[DataProvider('getNotCallableValues')]
    public function testDbDialectSqliteRegisterCustomFunctionNotCallable(
        mixed $value,
        string $type
    ): void {
        $dialect = new Sqlite();

        $actual = null;
        try {
            $dialect->registerCustomFunction('FOO', $value);
        } catch (Throwable $ex) {
            $actual = [$ex::class, $ex->getMessage()];
        }

        $this->assertSame(
            [
                TypeError::class,
                Dialect::class . '::registerCustomFunction(): Argument #2 ($customFunction) '
                . 'must be of type callable, ' . $type . ' given',
            ],
            $actual
        );
    }
}
