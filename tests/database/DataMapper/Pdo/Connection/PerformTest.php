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
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Database\DataMapper\Fake\RowsTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;
use TypeError;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class PerformTest extends AbstractDatabaseTestCase
{
    use RowsTrait;

    /**
     * A request can send `?owner[0]=ann&owner[1]=0`
     *
     * @return array<string, array{array<int|string, mixed>}>
     */
    public static function providerTypes(): array
    {
        return [
            'text'         => [['ann', '0']],
            'text, number' => [['ann', '2']],
            'text, name'   => [['ann', 'type' => '0']],
            'null'         => [['ann', null]],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testDMPdoConnectionPerformValueWithType(): void
    {
        $connection = $this->getConnectionWithRows([[1, 'ann', null], [2, 'bob', null]]);

        $expected = [['id' => 2]];
        $actual   = $connection->fetchAll(
            'SELECT id FROM dm_rows WHERE id = :id AND owner = :owner',
            ['id' => [2, PDO::PARAM_INT], 'owner' => ['bob']]
        );
        $this->assertEquals($expected, $actual);
    }

    /**
     * @param array<int|string, mixed> $value
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerTypes')]
    public function testDMPdoConnectionPerformValueWithTypeNotInteger(array $value): void
    {
        $connection = $this->getConnectionWithRows([[1, 'ann', null]]);

        $this->expectException(TypeError::class);

        $connection->fetchAll('SELECT id FROM dm_rows WHERE owner = :owner', ['owner' => $value]);
    }
}
