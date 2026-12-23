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

namespace Phalcon\Tests\Database\Db\Adapter\Pdo;

use Phalcon\Db\Adapter\Pdo\AbstractPdo;
use Phalcon\Db\Adapter\Pdo\Mysql;
use Phalcon\Db\Adapter\Pdo\Postgresql;
use Phalcon\Db\Adapter\Pdo\Sqlite;
use Phalcon\Db\Column;
use Phalcon\Db\ColumnInterface;
use Phalcon\Db\Enum;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\ComplexDefaultMigration;
use Phalcon\Tests\Support\Migrations\DefaultEscapesMigration;
use Phalcon\Tests\Support\Migrations\DialectMigration;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\Group;

final class DescribeColumnsTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    /**
     * Executed before each test
     */
    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() cross-adapter sanity
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-18
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumns(): void
    {
        $connection = self::getPdoConnection();
        $db         = $this->container->get('db');

        new InvoicesMigration($connection);

        $columns = $db->describeColumns('co_invoices');

        $names = [];
        foreach ($columns as $col) {
            $names[] = $col->getName();
        }
        sort($names);

        $this->assertSame(
            [
                'inv_created_at',
                'inv_cst_id',
                'inv_id',
                'inv_status_flag',
                'inv_title',
                'inv_total',
            ],
            $names
        );

        $byName = [];
        foreach ($columns as $col) {
            $byName[$col->getName()] = $col;
        }

        $this->assertTrue($byName['inv_id']->isPrimary());
        $this->assertTrue($byName['inv_id']->isAutoIncrement());

        $expectedTypes = [
            'mysql' => [
                'inv_id'          => Column::TYPE_INTEGER,
                'inv_cst_id'      => Column::TYPE_INTEGER,
                'inv_status_flag' => Column::TYPE_TINYINTEGER,
                'inv_title'       => Column::TYPE_VARCHAR,
                'inv_total'       => Column::TYPE_FLOAT,
                'inv_created_at'  => Column::TYPE_DATETIME,
            ],
            'pgsql' => [
                'inv_id'          => Column::TYPE_INTEGER,
                'inv_cst_id'      => Column::TYPE_INTEGER,
                'inv_status_flag' => Column::TYPE_SMALLINTEGER,
                'inv_title'       => Column::TYPE_VARCHAR,
                'inv_total'       => Column::TYPE_DECIMAL,
                'inv_created_at'  => Column::TYPE_TIMESTAMP,
            ],
            'sqlite' => [
                'inv_id'          => Column::TYPE_INTEGER,
                'inv_cst_id'      => Column::TYPE_INTEGER,
                'inv_status_flag' => Column::TYPE_INTEGER,
                'inv_title'       => Column::TYPE_TEXT,
                'inv_total'       => Column::TYPE_FLOAT,
                'inv_created_at'  => Column::TYPE_TEXT,
            ],
        ][self::getDatabaseDialect()];

        foreach ($expectedTypes as $col => $type) {
            $this->assertSame(
                $type,
                $byName[$col]->getType(),
                "Column '{$col}' type mismatch"
            );
        }
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns()
     *
     * @author Jeremy PASTOURET <https://github.com/jenovateurs>
     * @since  2020-03-09
     */
    #[Group('pgsql')]
    public function testDbAdapterPdoDescribeColumnsDefaultPostgres(): void
    {
        $db        = $this->container->get('db');
        $now       = date('Y-m-d H:i:s');
        $migration = new ComplexDefaultMigration(self::getPdoConnection());
        $migration->insert(1, $now, $now);

        $columns = $db->describeColumns($migration->getTable());

        $this->assertMatchesRegularExpression('/CURRENT_TIMESTAMP|now\(\)/i', $columns[1]->getDefault());
        $this->assertMatchesRegularExpression('/CURRENT_TIMESTAMP|now\(\)/i', $columns[2]->getDefault());
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - escaped defaults
     *
     * Runs on both engines on purpose: MySQL resolves these literals itself and
     * so pins the true value, MariaDB has to unquote its way back to the same
     * answer.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17417
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-07-30
     */
    #[Group('mysql')]
    public function testDbAdapterPdoDescribeColumnsEscapedDefaults(): void
    {
        $db        = $this->container->get('db');
        $migration = new DefaultEscapesMigration(self::getPdoConnection());

        $columns = [];
        foreach ($db->describeColumns($migration->getTable()) as $column) {
            $columns[$column->getName()] = $column->getDefault();
        }

        $expected = [
            'field_id'         => null,
            'field_quote'      => "it's",
            'field_apostrophe' => "'",
            'field_backslash'  => 'a\\b',
            'field_newline'    => "a\nb",
            'field_tab'        => "a\tb",
            'field_empty'      => '',
            'field_bit'        => "b'1'",
            'field_nullable'   => null,
        ];

        foreach ($expected as $name => $value) {
            $this->assertSame($value, $columns[$name], $name);
        }

        /**
         * A `DEFAULT 'NULL'` string is indistinguishable from `DEFAULT NULL` on
         * MySQL, which resolves both to the bare word. MariaDB quotes the
         * literal and so keeps them apart.
         */
        $this->assertSame(
            $this->isMariaDb() ? 'NULL' : null,
            $columns['field_null_word']
        );
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns()
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-02
     */
    #[Group('mysql')]
    public function testDbAdapterPdoDescribeColumnsOnUpdate(): void
    {
        $db        = $this->container->get('db');
        $now       = date('Y-m-d H:i:s');
        $migration = new ComplexDefaultMigration(self::getPdoConnection());
        $migration->insert(1, $now, $now);

        $columns = $db->describeColumns($migration->getTable());

        if ($this->isMariaDb()) {
            $this->assertSame('current_timestamp() on update current_timestamp()', $columns[2]->getDefault());
            $this->assertSame('NULL on update current_timestamp()', $columns[3]->getDefault());

            return;
        }

        $this->assertSame('CURRENT_TIMESTAMP DEFAULT_GENERATED on update CURRENT_TIMESTAMP', $columns[2]->getDefault());
        $this->assertSame('NULL on update CURRENT_TIMESTAMP', $columns[3]->getDefault());
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - PostgreSQL blob types
     *
     * PostgreSQL has no blob types and `information_schema` reports a domain by
     * its base type. A real column cannot get to these branches. Thus, this test
     * gives the rows to the adapter.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17724
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-03
     */
    #[Group('pgsql')]
    public function testDbAdapterPdoDescribeColumnsPostgresqlBlobTypes(): void
    {
        $descriptor = $this->container->get('db')->getDescriptor();

        $db = new class ($descriptor) extends Postgresql {
            public function fetchAll(
                string $sqlQuery,
                int $fetchMode = Enum::FETCH_ASSOC,
                array $bindParams = [],
                array $bindTypes = []
            ): array {
                $rows = [];
                foreach (['blob', 'longblob', 'mediumblob', 'tinyblob'] as $type) {
                    $rows[] = [$type, $type, null, null, null, 'YES', '', '', 1, null, null, 'NEVER', null];
                }

                return $rows;
            }
        };

        $expected = [
            'blob'       => Column::TYPE_BLOB,
            'longblob'   => Column::TYPE_LONGBLOB,
            'mediumblob' => Column::TYPE_MEDIUMBLOB,
            'tinyblob'   => Column::TYPE_TINYBLOB,
        ];

        $actual = array_map(
            static fn (ColumnInterface $column) => $column->getType(),
            $this->getColumnsByName($db, 'co_blob')
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite blob round trip
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17724
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-03
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteBlobRoundTrip(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);

        $expected = [
            'field_blob'       => Column::TYPE_BLOB,
            'field_longblob'   => Column::TYPE_LONGBLOB,
            'field_mediumblob' => Column::TYPE_MEDIUMBLOB,
            'field_tinyblob'   => Column::TYPE_TINYBLOB,
        ];

        $columns = [];
        foreach ($expected as $name => $type) {
            $columns[] = new Column($name, ['type' => $type]);
        }

        $db->createTable('co_blob', '', ['columns' => $columns]);

        $actual = array_map(
            static fn (ColumnInterface $column) => $column->getType(),
            $this->getColumnsByName($db, 'co_blob')
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite blob types
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17724
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-03
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteBlobTypes(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);
        $db->execute(
            'CREATE TABLE co_blob (
                field_id         INTEGER PRIMARY KEY,
                field_blob       BLOB,
                field_tinyblob   TINYBLOB,
                field_mediumblob MEDIUMBLOB,
                field_longblob   LONGBLOB,
                field_lower      blob,
                field_sized      BLOB(100),
                field_text       TEXT,
                field_other      OTHER
            )'
        );

        $columns = $this->getColumnsByName($db, 'co_blob');

        $expected = [
            'field_blob'       => Column::TYPE_BLOB,
            'field_tinyblob'   => Column::TYPE_TINYBLOB,
            'field_mediumblob' => Column::TYPE_MEDIUMBLOB,
            'field_longblob'   => Column::TYPE_LONGBLOB,
            'field_lower'      => Column::TYPE_BLOB,
            'field_sized'      => Column::TYPE_BLOB,
        ];

        foreach ($expected as $name => $type) {
            $this->assertSame($type, $columns[$name]->getType(), $name);
            $this->assertSame(Column::BIND_PARAM_STR, $columns[$name]->getBindType(), $name);
            $this->assertFalse($columns[$name]->isNumeric(), $name);
        }

        $this->assertSame(100, $columns['field_sized']->getSize());

        /**
         * The types that are not blob types do not change.
         */
        $this->assertSame(Column::TYPE_INTEGER, $columns['field_id']->getType());
        $this->assertSame(Column::TYPE_TEXT, $columns['field_text']->getType());
        $this->assertSame(Column::TYPE_VARCHAR, $columns['field_other']->getType());
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite composite
     * primary key
     *
     * @issue  https://github.com/phalcon/phalcon/issues/940
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteCompositePrimaryKey(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);

        $statements = [
            'CREATE TABLE co_mixed (
                field_store INTEGER NOT NULL,
                field_code  TEXT    NOT NULL,
                PRIMARY KEY (field_store, field_code)
            )',
            'CREATE TABLE co_rowid (
                field_store INTEGER NOT NULL,
                field_sku   INTEGER NOT NULL,
                PRIMARY KEY (field_store, field_sku)
            )',
            'CREATE TABLE co_single (
                field_id   INTEGER PRIMARY KEY,
                field_name TEXT
            )',
            'CREATE TABLE co_three (
                field_store INTEGER NOT NULL,
                field_sku   INTEGER NOT NULL,
                field_line  INTEGER NOT NULL,
                PRIMARY KEY (field_store, field_sku, field_line)
            )',
            'CREATE TABLE co_without_rowid (
                field_store INTEGER NOT NULL,
                field_sku   INTEGER NOT NULL,
                PRIMARY KEY (field_sku, field_store)
            ) WITHOUT ROWID',
        ];

        foreach ($statements as $statement) {
            $db->execute($statement);
        }

        $expected = [
            'co_mixed'         => ['field_store', 'field_code'],
            'co_rowid'         => ['field_store', 'field_sku'],
            'co_three'         => ['field_store', 'field_sku', 'field_line'],
            'co_without_rowid' => ['field_store', 'field_sku'],
        ];

        foreach ($expected as $table => $names) {
            $columns = $this->getColumnsByName($db, $table);

            foreach ($names as $name) {
                $this->assertTrue($columns[$name]->isPrimary(), $table . '.' . $name);
                $this->assertFalse($columns[$name]->isAutoIncrement(), $table . '.' . $name);
            }
        }

        /**
         * A single-column primary key does not change.
         */
        $columns = $this->getColumnsByName($db, 'co_single');

        $this->assertTrue($columns['field_id']->isPrimary());
        $this->assertTrue($columns['field_id']->isAutoIncrement());
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite defaults
     *
     * @issue  https://github.com/phalcon/phalcon/issues/939
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteDefaults(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);
        $db->execute(
            "CREATE TABLE co_defaults (
                field_id     INTEGER PRIMARY KEY,
                field_zero   INTEGER NOT NULL DEFAULT 0,
                field_quoted TEXT    NOT NULL DEFAULT '0',
                field_one    INTEGER NOT NULL DEFAULT 1,
                field_empty  TEXT    NOT NULL DEFAULT '',
                field_null   INTEGER DEFAULT NULL,
                field_none   INTEGER
            )"
        );

        $columns  = $this->getColumnsByName($db, 'co_defaults');
        $expected = [
            'field_id'     => null,
            'field_zero'   => '0',
            'field_quoted' => '0',
            'field_one'    => '1',
            'field_empty'  => '',
            'field_null'   => null,
            'field_none'   => null,
        ];

        foreach ($expected as $name => $value) {
            $this->assertSame($value, $columns[$name]->getDefault(), $name);
        }
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite float bind type
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17724
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-03
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteFloatBindType(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);
        $db->execute(
            'CREATE TABLE co_float (
                field_id    INTEGER PRIMARY KEY,
                field_float FLOAT,
                field_lower float,
                field_sized FLOAT(10, 2),
                field_real  REAL
            )'
        );

        $columns = $this->getColumnsByName($db, 'co_float');

        foreach (['field_float', 'field_lower', 'field_sized', 'field_real'] as $name) {
            $this->assertSame(Column::TYPE_FLOAT, $columns[$name]->getType(), $name);
            $this->assertSame(Column::BIND_PARAM_DECIMAL, $columns[$name]->getBindType(), $name);
            $this->assertTrue($columns[$name]->isNumeric(), $name);
        }

        $this->assertSame(10, $columns['field_sized']->getSize());
        $this->assertSame(2, $columns['field_sized']->getScale());

        /**
         * With the bind type from the column, SQLite must keep the value as a
         * number and not as a blob.
         */
        $db->execute(
            'INSERT INTO co_float (field_float) VALUES (?)',
            [1.5],
            [$columns['field_float']->getBindType()]
        );

        $row = $db->fetchOne(
            'SELECT field_float, typeof(field_float) AS field_storage FROM co_float',
            Enum::FETCH_ASSOC
        );

        $this->assertSame('real', $row['field_storage']);
        $this->assertSame(1.5, (float) $row['field_float']);
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - SQLite tinyint(1)
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17724
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-03
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoDescribeColumnsSqliteTinyintOne(): void
    {
        $db = new Sqlite(['dbname' => ':memory:']);
        $db->execute(
            'CREATE TABLE co_tinyint (
                field_id      INTEGER PRIMARY KEY,
                field_upper   TINYINT(1),
                field_lower   tinyint(1),
                field_tinyint TINYINT,
                field_sized   TINYINT(10),
                field_bigint  BIGINT
            )'
        );

        $columns = $this->getColumnsByName($db, 'co_tinyint');

        foreach (['field_upper', 'field_lower'] as $name) {
            $this->assertSame(Column::TYPE_BOOLEAN, $columns[$name]->getType(), $name);
            $this->assertSame(Column::BIND_PARAM_BOOL, $columns[$name]->getBindType(), $name);
            $this->assertFalse($columns[$name]->isNumeric(), $name);
            $this->assertSame(0, $columns[$name]->getSize(), $name);
        }

        /**
         * The other integer types do not change.
         */
        foreach (['field_id' => 0, 'field_tinyint' => 0, 'field_sized' => 10] as $name => $size) {
            $this->assertSame(Column::TYPE_INTEGER, $columns[$name]->getType(), $name);
            $this->assertSame(Column::BIND_PARAM_INT, $columns[$name]->getBindType(), $name);
            $this->assertTrue($columns[$name]->isNumeric(), $name);
            $this->assertSame($size, $columns[$name]->getSize(), $name);
        }

        $this->assertTrue($columns['field_id']->isAutoIncrement());
        $this->assertSame(Column::TYPE_BIGINTEGER, $columns['field_bigint']->getType());
    }

    /**
     * Tests Phalcon\Db\Adapter\Pdo :: describeColumns() - supported
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-04-20
     */
    #[Group('mysql')]
    public function testDbAdapterPdoDescribeColumnsSupported(): void
    {
        /** @var Mysql $db */
        $db        = $this->container->get('db');
        $migration = new DialectMigration(self::getPdoConnection());
        $columns   = $db->describeColumns($migration->getTable());

        $expected = 40;
        $this->assertCount($expected, $columns);

        $expected = Column::class;
        $actual   = $columns[1];
        $this->assertInstanceOf($expected, $actual);

        foreach ($columns as $index => $column) {
            $expected = $this->getExpected($index);

            if ($this->isMariaDb()) {
                $expected = array_merge($expected, $this->getExpectedMariaDb($index));
            }

            $actual = $this->getActual($column);

            $this->assertSame($expected, $actual);
        }
    }

    private function getActual(Column $column): array
    {
        return [
            'getAfterPosition' => $column->getAfterPosition(),
            'getBindType'      => $column->getBindType(),
            'getComment'       => $column->getComment(),
            'getDefault'       => $column->getDefault(),
            'getName'          => $column->getName(),
            'getScale'         => $column->getScale(),
            'getSize'          => $column->getSize(),
            'getType'          => $column->getType(),
            'getTypeReference' => $column->getTypeReference(),
            'getTypeValues'    => $column->getTypeValues(),
            'hasDefault'       => $column->hasDefault(),
            'isAutoIncrement'  => $column->isAutoIncrement(),
            'isFirst'          => $column->isFirst(),
            'isNotNull'        => $column->isNotNull(),
            'isNumeric'        => $column->isNumeric(),
            'isPrimary'        => $column->isPrimary(),
            'isUnsigned'       => $column->isUnsigned(),
        ];
    }

    /**
     * @return array<string, ColumnInterface>
     */
    private function getColumnsByName(AbstractPdo $db, string $table): array
    {
        $columns = [];
        foreach ($db->describeColumns($table) as $column) {
            $columns[$column->getName()] = $column;
        }

        return $columns;
    }

    private function getExpected(int $index): array
    {
        // 0  getAfterPosition
        // 1  getBindType
        // 2  getComment
        // 3  getDefault
        // 4  getName
        // 5  getScale
        // 6  getSize
        // 7  getType
        // 8  getTypeReference
        // 9  getTypeValues
        // 10 hasDefault
        // 11 isAutoIncrement
        // 12 isFirst
        // 13 isNotNull
        // 14 isNumeric
        // 15 isPrimary
        // 16 isUnsigned

        $metadata = [
            // field_primary            int auto_increment primary key,
            0  => [
                'getAfterPosition' => null,
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_primary field",
                'getDefault'       => null,
                'getName'          => 'field_primary',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_INTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => true,
                'isFirst'          => true,
                'isNotNull'        => true,
                'isNumeric'        => true,
                'isPrimary'        => true,
                'isUnsigned'       => false,
            ],
            // field_blob               blob                                        null,
            1  => [
                'getAfterPosition' => "field_primary",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_blob field",
                'getDefault'       => null,
                'getName'          => 'field_blob',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_BLOB,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_binary             binary(10)                                  null,
            2  => [
                'getAfterPosition' => "field_blob",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_binary field",
                'getDefault'       => null,
                'getName'          => 'field_binary',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_BINARY,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_bit                bit(10)                                     null,
            3  => [
                'getAfterPosition' => "field_binary",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_bit field",
                'getDefault'       => null,
                'getName'          => 'field_bit',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_BIT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_bit_default        bit(10)       default b'1'                  null,
            4  => [
                'getAfterPosition' => "field_bit",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_bit_default field",
                'getDefault'       => "b'1'",
                'getName'          => 'field_bit_default',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_BIT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_bigint             bigint        unsigned                      null,
            5  => [
                'getAfterPosition' => "field_bit_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_bigint field",
                'getDefault'       => null,
                'getName'          => 'field_bigint',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_BIGINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => true,
            ],
            // field_bigint_default     bigint        default 1                     null,
            6  => [
                'getAfterPosition' => "field_bigint",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_bigint_default field",
                'getDefault'       => '1',
                'getName'          => 'field_bigint_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_BIGINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_boolean            tinyint(1)    unsigned                      null,
            7  => [
                'getAfterPosition' => "field_bigint_default",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_boolean field",
                'getDefault'       => null,
                'getName'          => 'field_boolean',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TINYINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => true,
            ],
            // field_boolean_default    tinyint(1)    default 1                     null,
            8  => [
                'getAfterPosition' => "field_boolean",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_boolean_default field",
                'getDefault'       => "1",
                'getName'          => 'field_boolean_default',
                'getScale'         => 0,
                'getSize'          => 1,
                'getType'          => Column::TYPE_TINYINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_char               char(10)                                    null,
            9  => [
                'getAfterPosition' => "field_boolean_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_char field",
                'getDefault'       => null,
                'getName'          => 'field_char',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_CHAR,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_char_default       char(10)      default 'ABC'                 null,
            10 => [
                'getAfterPosition' => "field_char",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_char_default field",
                'getDefault'       => "ABC",
                'getName'          => 'field_char_default',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_CHAR,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_decimal            decimal(10,4)                               null,
            11 => [
                'getAfterPosition' => "field_char_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_decimal field",
                'getDefault'       => null,
                'getName'          => 'field_decimal',
                'getScale'         => 4,
                'getSize'          => 10,
                'getType'          => Column::TYPE_DECIMAL,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_decimal_default    decimal(10,4) default 14.5678               null,
            12 => [
                'getAfterPosition' => "field_decimal",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_decimal_default field",
                'getDefault'       => "14.5678",
                'getName'          => 'field_decimal_default',
                'getScale'         => 4,
                'getSize'          => 10,
                'getType'          => Column::TYPE_DECIMAL,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_enum               enum('xs', 's', 'm', 'l', 'xl', 'internal') null,
            13 => [
                'getAfterPosition' => "field_decimal_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_enum field",
                'getDefault'       => null,
                'getName'          => 'field_enum',
                'getScale'         => 0,
                'getSize'          => "'xs','s','m','l','xl','internal'",
                'getType'          => Column::TYPE_ENUM,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_integer            int(10)                                     null,
            14 => [
                'getAfterPosition' => "field_enum",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_integer field",
                'getDefault'       => null,
                'getName'          => 'field_integer',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_INTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_integer_default    int(10)       default 1                     null,
            15 => [
                'getAfterPosition' => "field_integer",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_integer_default field",
                'getDefault'       => "1",
                'getName'          => 'field_integer_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_INTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_json               json                                        null,
            16 => [
                'getAfterPosition' => "field_integer_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_json field",
                'getDefault'       => null,
                'getName'          => 'field_json',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_JSON,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_float              float(10,4)                                 null,
            17 => [
                'getAfterPosition' => "field_json",
                'getBindType'      => Column::BIND_PARAM_DECIMAL,
                'getComment'       => "field_float field",
                'getDefault'       => null,
                'getName'          => 'field_float',
                'getScale'         => 4,
                'getSize'          => 10,
                'getType'          => Column::TYPE_FLOAT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_float_default      float(10,4)   default 14.5678               null,
            18 => [
                'getAfterPosition' => "field_float",
                'getBindType'      => Column::BIND_PARAM_DECIMAL,
                'getComment'       => "field_float_default field",
                'getDefault'       => "14.5678",
                'getName'          => 'field_float_default',
                'getScale'         => 4,
                'getSize'          => 10,
                'getType'          => Column::TYPE_FLOAT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_date               date                                        null,
            19 => [
                'getAfterPosition' => "field_float_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_date field",
                'getDefault'       => null,
                'getName'          => 'field_date',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_DATE,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_date_default       date          default '2018-10-01'          null,
            20 => [
                'getAfterPosition' => "field_date",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_date_default field",
                'getDefault'       => "2018-10-01",
                'getName'          => 'field_date_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_DATE,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_datetime           datetime                                    null,
            21 => [
                'getAfterPosition' => "field_date_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_datetime field",
                'getDefault'       => null,
                'getName'          => 'field_datetime',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_DATETIME,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_datetime_default   datetime      default '2018-10-01 12:34:56' null,
            22 => [
                'getAfterPosition' => "field_datetime",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_datetime_default field",
                'getDefault'       => "2018-10-01 12:34:56",
                'getName'          => 'field_datetime_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_DATETIME,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_time               time                                        null,
            23 => [
                'getAfterPosition' => "field_datetime_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_time field",
                'getDefault'       => null,
                'getName'          => 'field_time',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TIME,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_time_default       time          default '12:34:56'            null,
            24 => [
                'getAfterPosition' => "field_time",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_time_default field",
                'getDefault'       => "12:34:56",
                'getName'          => 'field_time_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TIME,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_timestamp          timestamp                                   null,
            25 => [
                'getAfterPosition' => "field_time_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_timestamp field",
                'getDefault'       => null,
                'getName'          => 'field_timestamp',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TIMESTAMP,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_timestamp_default timestamp      default '2018-10-01 12:34:56' null,
            26 => [
                'getAfterPosition' => "field_timestamp",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_timestamp_default field",
                'getDefault'       => '2018-10-01 12:34:56',
                'getName'          => 'field_timestamp_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TIMESTAMP,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_mediumint_default  mediumint(10)                            null,
            27 => [
                'getAfterPosition' => "field_timestamp_default",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_mediumint field",
                'getDefault'       => null,
                'getName'          => 'field_mediumint',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_MEDIUMINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => true,
            ],
            // field_mediumint_default  mediumint(10) default 1                     null,
            28 => [
                'getAfterPosition' => "field_mediumint",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_mediumint_default field",
                'getDefault'       => "1",
                'getName'          => 'field_mediumint_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_MEDIUMINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_smallint           smallint(10)  unsigned                      null,
            29 => [
                'getAfterPosition' => "field_mediumint_default",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_smallint field",
                'getDefault'       => null,
                'getName'          => 'field_smallint',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_SMALLINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => true,
            ],
            // field_smallint_default   smallint(10)  default 1                     null,
            30 => [
                'getAfterPosition' => "field_smallint",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_smallint_default field",
                'getDefault'       => "1",
                'getName'          => 'field_smallint_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_SMALLINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_tinyint            tinyint(10)   unsigned                      null,
            31 => [
                'getAfterPosition' => "field_smallint_default",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_tinyint field",
                'getDefault'       => null,
                'getName'          => 'field_tinyint',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TINYINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => true,
            ],
            // field_tinyint_default    tinyint(10)   default 1                     null,
            32 => [
                'getAfterPosition' => "field_tinyint",
                'getBindType'      => Column::BIND_PARAM_INT,
                'getComment'       => "field_tinyint_default field",
                'getDefault'       => "1",
                'getName'          => 'field_tinyint_default',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TINYINTEGER,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => true,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_longtext           longtext                                    null,
            33 => [
                'getAfterPosition' => "field_tinyint_default",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_longtext field",
                'getDefault'       => null,
                'getName'          => 'field_longtext',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_LONGTEXT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_mediumtext         mediumtext                                  null,
            34 => [
                'getAfterPosition' => "field_longtext",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_mediumtext field",
                'getDefault'       => null,
                'getName'          => 'field_mediumtext',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_MEDIUMTEXT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_tinytext           tinytext                                    null,
            35 => [
                'getAfterPosition' => "field_mediumtext",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_tinytext field",
                'getDefault'       => null,
                'getName'          => 'field_tinytext',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TINYTEXT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_text               text                                        null,
            36 => [
                'getAfterPosition' => "field_tinytext",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_text field",
                'getDefault'       => null,
                'getName'          => 'field_text',
                'getScale'         => 0,
                'getSize'          => 0,
                'getType'          => Column::TYPE_TEXT,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_varbinary          varbinary(10)                               null,
            37 => [
                'getAfterPosition' => "field_text",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_varbinary field",
                'getDefault'       => null,
                'getName'          => 'field_varbinary',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_VARBINARY,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_varchar            varchar(10)                                 null,
            38 => [
                'getAfterPosition' => "field_varbinary",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_varchar field",
                'getDefault'       => null,
                'getName'          => 'field_varchar',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_VARCHAR,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => false,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
            // field_varchar_default    varchar(10) 'D'                             null,
            39 => [
                'getAfterPosition' => "field_varchar",
                'getBindType'      => Column::BIND_PARAM_STR,
                'getComment'       => "field_varchar_default field",
                'getDefault'       => "D",
                'getName'          => 'field_varchar_default',
                'getScale'         => 0,
                'getSize'          => 10,
                'getType'          => Column::TYPE_VARCHAR,
                'getTypeReference' => -1,
                'getTypeValues'    => [],
                'hasDefault'       => true,
                'isAutoIncrement'  => false,
                'isFirst'          => false,
                'isNotNull'        => false,
                'isNumeric'        => false,
                'isPrimary'        => false,
                'isUnsigned'       => false,
            ],
        ];

        return $metadata[$index] ?? [];
    }

    /**
     * MariaDB keeps the integer display width MySQL dropped in 8.0.19, and
     * reports `JSON` columns as `LONGTEXT`.
     *
     * @return array<string, int>
     */
    private function getExpectedMariaDb(int $index): array
    {
        $metadata = [
            0  => ['getSize' => 11],
            5  => ['getSize' => 20],
            6  => ['getSize' => 20],
            7  => ['getSize' => 1],
            14 => ['getSize' => 10],
            15 => ['getSize' => 10],
            16 => ['getType' => Column::TYPE_LONGTEXT],
            27 => ['getSize' => 10],
            28 => ['getSize' => 10],
            29 => ['getSize' => 10],
            30 => ['getSize' => 10],
            31 => ['getSize' => 10],
            32 => ['getSize' => 10],
        ];

        return $metadata[$index] ?? [];
    }
}
