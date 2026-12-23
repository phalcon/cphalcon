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

namespace Phalcon\Tests\Database\Mvc\Model\MetaData;

use Phalcon\Mvc\Model\MetaData;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\OrdersProductsMigration;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Models\OrdersProductsRelations;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

final class GetIdentityFieldTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();
    }

    /**
     * @return array[]
     */
    public static function getExamples(): array
    {
        return [
            [
                'metadataMemory',
            ],
            [
                'metadataApcu',
            ],
            [
                'metadataRedis',
            ],
            [
                'metadataLibmemcached',
            ],
        ];
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-02-01
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    #[DataProvider('getExamples')]
    public function testMvcModelMetadataGetIdentityField(
        string $service
    ): void {
        $adapter = $this->newService($service);
        $adapter->setDi($this->container);
        $connection = self::getPdoConnection();

        $adapter->reset();
        $this->assertTrue($adapter->isEmpty());

        $this->container->setShared('modelsMetadata', $adapter);

        /** @var MetaData $metadata */
        $metadata = $this->container->get('modelsMetadata');

        $model    = new Invoices();
        $expected = 'inv_id';
        $actual   = $metadata->getIdentityField($model);
        $this->assertEquals($expected, $actual);

        $this->assertFalse($adapter->isEmpty());

        /**
         * Double check it can get from cache systems and not memory
         */
        $adapter = $this->newService($service);
        $this->container->setShared('modelsMetadata', $adapter);
        $adapter->setDi($this->container);

        $this->assertNotEquals($adapter, $metadata);

        $this->assertTrue($adapter->isEmpty());

        $model    = new Invoices();
        $expected = 'inv_id';
        $actual   = $adapter->getIdentityField($model);
        $this->assertEquals($expected, $actual);
    }

    /**
     * A composite primary key has no identity field. The pgsql schema has
     * no `co_orders_x_products` table without a schema name.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/940
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    #[Group('mysql')]
    #[Group('sqlite')]
    public function testMvcModelMetadataGetIdentityFieldCompositePrimaryKey(): void
    {
        new OrdersProductsMigration(self::getPdoConnection());

        $model    = new OrdersProductsRelations();
        $metadata = $model->getModelsMetaData();

        $this->assertFalse($metadata->getIdentityField($model));
        $this->assertSame(
            ['oxp_ord_id', 'oxp_prd_id'],
            $metadata->getPrimaryKeyAttributes($model)
        );
    }
}
