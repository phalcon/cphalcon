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

namespace Phalcon\Tests\Database\Db\Dialect;

use PDO;
use Phalcon\Db\Column;
use Phalcon\Db\Dialect\Mysql;
use Phalcon\Db\Dialect\Postgresql;
use Phalcon\Db\Dialect\Sqlite;
use Phalcon\Tests\AbstractDatabaseTestCase;
use PHPUnit\Framework\Attributes\Group;

final class TableCommentTest extends AbstractDatabaseTestCase
{
    #[Group('mysql')]
    public function testMysqlCreateTableComment(): void
    {
        $sql = (new Mysql())->createTable(
            'robots',
            '',
            $this->definition(['TABLE_COMMENT' => "it's a robot"])
        );

        $this->assertStringContainsString("COMMENT='it''s a robot'", $sql);
    }

    /**
     * The comment stays in the quotes, and the server gives the same text
     */
    #[Group('mysql')]
    public function testMysqlCreateTableCommentBackslash(): void
    {
        $comment = "x\\' ENGINE=MEMORY, COMMENT='y\\";
        $dialect = new Mysql();
        $pdo     = $this->getPdoConnection();

        $pdo->exec('DROP TABLE IF EXISTS `dialect_comment`');
        $pdo->exec($dialect->createTable('dialect_comment', '', $this->definition(['TABLE_COMMENT' => $comment])));
        $options = $pdo->query($dialect->tableOptions('dialect_comment'))->fetch(PDO::FETCH_ASSOC);
        $pdo->exec('DROP TABLE `dialect_comment`');

        $this->assertSame($comment, $options['table_comment']);
    }

    #[Group('mysql')]
    public function testMysqlTableOptionsSelectsComment(): void
    {
        $sql = (new Mysql())->tableOptions('robots', 'phalcon');

        $this->assertStringContainsString('TABLES.TABLE_COMMENT AS table_comment', $sql);
    }

    #[Group('pgsql')]
    public function testPostgresqlColumnCommentEscaped(): void
    {
        $definition = [
            'columns' => [
                new Column(
                    'name',
                    ['type' => Column::TYPE_VARCHAR, 'size' => 70, 'comment' => "it's"]
                ),
            ],
        ];

        $sql = (new Postgresql())->createTable('robots', '', $definition);

        $this->assertStringContainsString("IS 'it''s';", $sql);
    }

    #[Group('pgsql')]
    public function testPostgresqlCreateTableComment(): void
    {
        $sql = (new Postgresql())->createTable(
            'robots',
            '',
            $this->definition(['TABLE_COMMENT' => "it's a robot"])
        );

        $this->assertStringContainsString(
            'COMMENT ON TABLE "robots" IS \'it\'\'s a robot\';',
            $sql
        );
    }

    #[Group('pgsql')]
    public function testPostgresqlTableOptionsObjDescription(): void
    {
        $sql = (new Postgresql())->tableOptions('robots', 'reporting');

        $this->assertStringContainsString("obj_description(c.oid, 'pg_class')", $sql);
        $this->assertStringContainsString("n.nspname = 'reporting'", $sql);
    }

    #[Group('sqlite')]
    public function testSqliteIgnoresComment(): void
    {
        $sql = (new Sqlite())->createTable(
            'robots',
            '',
            $this->definition(['TABLE_COMMENT' => 'ignored'])
        );

        $this->assertStringNotContainsString('COMMENT', $sql);
    }

    private function definition(array $options = []): array
    {
        return [
            'columns' => [
                new Column('id', ['type' => Column::TYPE_INTEGER, 'notNull' => true]),
            ],
            'options' => $options,
        ];
    }
}
