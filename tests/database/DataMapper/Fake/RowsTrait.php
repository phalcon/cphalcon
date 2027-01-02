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

namespace Phalcon\Tests\Database\DataMapper\Fake;

use Phalcon\DataMapper\Pdo\Connection;

/**
 * A connection with the temporary tables `dm_rows` and `dm_owners`. They are
 * deleted together with the connection. MySQL cannot open a temporary table two
 * times in one query, so an inner query reads `dm_owners`.
 */
trait RowsTrait
{
    /**
     * @param list<array{int, string, string|null}> $rows
     */
    private function getConnectionWithRows(array $rows = []): Connection
    {
        /** @var Connection $connection */
        $connection = self::getDataMapperConnection();
        $connection->exec(
            'CREATE TEMPORARY TABLE dm_rows (id INT, owner VARCHAR(20), note VARCHAR(20) NULL)'
        );

        $connection->exec('CREATE TEMPORARY TABLE dm_owners (row_id INT, name VARCHAR(20))');

        foreach ($rows as $row) {
            $connection->perform('INSERT INTO dm_rows (id, owner, note) VALUES (?, ?, ?)', $row);
            $connection->perform('INSERT INTO dm_owners (row_id, name) VALUES (?, ?)', [$row[0], $row[1]]);
        }

        return $connection;
    }

    /**
     * @return list<array<string, mixed>>
     */
    private function getRows(Connection $connection): array
    {
        return $connection->fetchAll('SELECT id, owner, note FROM dm_rows ORDER BY id');
    }
}
