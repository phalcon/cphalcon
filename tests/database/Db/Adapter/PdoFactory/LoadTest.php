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

namespace Phalcon\Tests\Database\Db\Adapter\PdoFactory;

use Phalcon\Config\Config;
use Phalcon\Db\Adapter\Pdo\Mysql;
use Phalcon\Db\Adapter\Pdo\Postgresql;
use Phalcon\Db\Adapter\Pdo\Sqlite;
use Phalcon\Db\Adapter\PdoFactory;
use Phalcon\Db\Exception;
use Phalcon\Talon\Talon;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Traits\FactoryTrait;
use PHPUnit\Framework\Attributes\Group;

use function array_intersect_assoc;

final class LoadTest extends AbstractDatabaseTestCase
{
    use FactoryTrait;

    public function setUp(): void
    {
        $this->init();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-05
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testDbAdapterPdoFactoryLoadException(): void
    {
        $factory = new PdoFactory();

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            "You must provide the 'adapter' option in the factory config parameter."
        );

        $factory->load([]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-05
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testDbAdapterPdoFactoryLoadExceptionInvalidConfig(): void
    {
        $factory = new PdoFactory();

        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            'Config must be array or Phalcon\Config\Config object'
        );

        $factory->load(1234);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testDbAdapterPdoFactoryLoadExceptionInvalidOptions(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage(
            "The 'options' element of the factory config parameter must be an array."
        );

        (new PdoFactory())->load(['adapter' => 'sqlite', 'options' => 'abc']);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('mysql')]
    public function testDbAdapterPdoFactoryLoadMysql(): void
    {
        $options = $this->config->database;
        $data    = $options->toArray();

        $this->runTests(Mysql::class, $options, $data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('mysql')]
    public function testDbAdapterPdoFactoryLoadMysqlArray(): void
    {
        $options = $this->arrayConfig['database'];
        $data    = $options;

        $this->runTests(Mysql::class, $options, $data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('pgsql')]
    public function testDbAdapterPdoFactoryLoadPgsql(): void
    {
        $data    = $this->getPostgresqlData();
        $options = new Config($data);

        $this->runTests(Postgresql::class, $options, $data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('pgsql')]
    public function testDbAdapterPdoFactoryLoadPgsqlArray(): void
    {
        $data = $this->getPostgresqlData();

        $this->runTests(Postgresql::class, $data, $data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoFactoryLoadSqlite(): void
    {
        $data    = $this->getSqliteData();
        $options = new Config($data);

        $this->runTests(Sqlite::class, $options, $data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-19
     */
    #[Group('sqlite')]
    public function testDbAdapterPdoFactoryLoadSqliteArray(): void
    {
        $data = $this->getSqliteData();

        $this->runTests(Sqlite::class, $data, $data);
    }

    private function getPostgresqlData(): array
    {
        return [
            'adapter' => 'postgresql',
            'options' => Talon::settings()->getDatabaseOptions('pgsql'),
        ];
    }

    private function getSqliteData(): array
    {
        return [
            'adapter' => 'sqlite',
            'options' => Talon::settings()->getDatabaseOptions('sqlite'),
        ];
    }

    private function runTests(string $class, mixed $options, array $data): void
    {
        $factory = new PdoFactory();
        $adapter = $factory->load($options);

        $this->assertInstanceOf($class, $adapter);

        $expected = array_intersect_assoc(
            $adapter->getDescriptor(),
            $data['options']
        );

        $this->assertEquals($expected, $adapter->getDescriptor());
    }
}
