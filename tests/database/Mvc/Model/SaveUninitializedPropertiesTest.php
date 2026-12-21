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

namespace Phalcon\Tests\Database\Mvc\Model;

use Phalcon\Mvc\Model\Exceptions\PrimaryKeyAttributeNotSet;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Models\InvoicesTypedUninitialized;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\Group;

use function implode;

/**
 * A typed property with no default value stays uninitialized until the code
 * sets it. The model reads such a property as not set, and does not throw a
 * PHP Error.
 */
final class SaveUninitializedPropertiesTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    private InvoicesMigration $migration;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $this->migration = new InvoicesMigration(self::getPdoConnection());
    }

    public function tearDown(): void
    {
        $this->tearDownDatabase();
    }

    /**
     * The identity and the other columns are not set.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testMvcModelCreateWithUninitializedProperties(): void
    {
        $invoice            = new InvoicesTypedUninitialized();
        $invoice->inv_title = 'Uninitialized';

        $result = $invoice->create();

        $this->assertTrue($result, implode(', ', $invoice->getMessages()));
        $this->assertGreaterThan(0, $invoice->inv_id);

        $stored = $this->findInvoice($invoice->inv_id);

        $this->assertSame('Uninitialized', $stored->inv_title);
        $this->assertNull($stored->inv_cst_id);
    }

    /**
     * delete() needs the primary key. A key that was never set is not set.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testMvcModelDeleteWithUninitializedPrimaryKey(): void
    {
        $this->expectException(PrimaryKeyAttributeNotSet::class);
        $this->expectExceptionMessage(
            "Cannot delete the record because the primary key attribute: "
            . "'inv_id' was not set in '" . InvoicesTypedUninitialized::class . "'"
        );

        $invoice = new InvoicesTypedUninitialized();
        $invoice->delete();
    }

    /**
     * A dynamic update compares the properties with the snapshot. A property
     * that was never set is not part of the update, so its column keeps the
     * stored value.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testMvcModelDynamicUpdateWithUninitializedProperties(): void
    {
        $this->migration->insert(4, 1, 0, 'Original', 10);

        $invoice = new InvoicesTypedUninitialized();
        $manager = $invoice->getModelsManager();
        $manager->keepSnapshots($invoice, true);
        $manager->useDynamicUpdate($invoice, true);

        $invoice->setSnapshotData(
            [
                'inv_id'          => 4,
                'inv_cst_id'      => 1,
                'inv_status_flag' => 0,
                'inv_title'       => 'Original',
                'inv_total'       => 10,
                'inv_created_at'  => null,
            ]
        );

        $invoice->inv_id    = 4;
        $invoice->inv_title = 'Updated';

        $result = $invoice->update();

        $this->assertTrue($result, implode(', ', $invoice->getMessages()));

        $stored = $this->findInvoice(4);

        $this->assertSame('Updated', $stored->inv_title);
        $this->assertSame(1, $stored->inv_cst_id);
    }

    /**
     * A property that was never set is changed, as a property that does not
     * exist.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testMvcModelGetChangedFieldsWithUninitializedProperties(): void
    {
        $invoice = new InvoicesTypedUninitialized();
        $invoice->getModelsManager()->keepSnapshots($invoice, true);

        $invoice->setSnapshotData(
            [
                'inv_id'          => 4,
                'inv_cst_id'      => 1,
                'inv_status_flag' => 0,
                'inv_title'       => 'Original',
                'inv_total'       => 10,
                'inv_created_at'  => null,
            ]
        );

        $invoice->inv_id    = 4;
        $invoice->inv_title = 'Updated';

        $expected = [
            'inv_cst_id',
            'inv_status_flag',
            'inv_title',
            'inv_total',
            'inv_created_at',
        ];

        $this->assertSame($expected, $invoice->getChangedFields());
        $this->assertTrue($invoice->hasChanged('inv_cst_id'));
        $this->assertFalse($invoice->hasChanged('inv_id'));
    }

    /**
     * A full update writes all the columns that have a value. A property that
     * was never set is not part of the update, so its column keeps the stored
     * value.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('mysql')]
    #[Group('pgsql')]
    #[Group('sqlite')]
    public function testMvcModelUpdateWithUninitializedProperties(): void
    {
        $this->migration->insert(4, 1, 0, 'Original', 10);

        $invoice            = new InvoicesTypedUninitialized();
        $invoice->inv_id    = 4;
        $invoice->inv_title = 'Updated';

        $result = $invoice->update();

        $this->assertTrue($result, implode(', ', $invoice->getMessages()));

        $stored = $this->findInvoice(4);

        $this->assertSame('Updated', $stored->inv_title);
        $this->assertSame(1, $stored->inv_cst_id);
    }

    private function findInvoice(int $invoiceId): InvoicesTypedUninitialized
    {
        $stored = InvoicesTypedUninitialized::findFirst(
            [
                'conditions' => 'inv_id = :id:',
                'bind'       => ['id' => $invoiceId],
            ]
        );

        $this->assertInstanceOf(InvoicesTypedUninitialized::class, $stored);

        return $stored;
    }
}
