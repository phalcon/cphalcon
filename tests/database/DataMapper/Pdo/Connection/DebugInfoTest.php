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

namespace Phalcon\Tests\Database\DataMapper\Pdo\Connection;

use PDO;
use Phalcon\DataMapper\Pdo\Connection;
use Phalcon\Tests\AbstractDatabaseTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class DebugInfoTest extends AbstractDatabaseTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-01-25
     */
    public function testDMPdoConnectionDebugInfo(): void
    {
        /** @var Connection $connection */
        $connection = self::getDataMapperConnection();

        $expected = [
            'arguments' => [
                self::getDatabaseDsn(),
                '****',
                '****',
                [
                    PDO::ATTR_ERRMODE => PDO::ERRMODE_EXCEPTION,
                ],
                [],
            ],
        ];
        $this->assertEquals($expected, $connection->__debugInfo());
    }

    /**
     * @return array<string, array{string, string}>
     */
    public static function providerDsn(): array
    {
        return [
            'no password'        => ['pgsql:host=db;dbname=test', 'pgsql:host=db;dbname=test'],
            'at the end'         => ['pgsql:host=db;user=ann;password=s p', 'pgsql:host=db;user=ann;password=****'],
            'between'            => ['pgsql:host=db;password=secret;port=1', 'pgsql:host=db;password=****;port=1'],
            'spaces'             => ['pgsql:host=db password = secret', 'pgsql:host=db password = ****'],
            'upper case'         => ['mysql:host=db;PASSWORD=secret', 'mysql:host=db;PASSWORD=****'],
            'semicolon in MySQL' => ['mysql:password=sec;;ret;host=db', 'mysql:password=****;host=db'],
            'more than one'      => ['pgsql:password=a;password=b', 'pgsql:password=****;password=****'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerDsn')]
    public function testDMPdoConnectionDebugInfoPassword(string $dsn, string $expected): void
    {
        $connection = new Connection($dsn);

        $this->assertSame($expected, $connection->__debugInfo()['arguments'][0]);
    }
}
