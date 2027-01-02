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

namespace Phalcon\Tests\Database\Filter\Validation;

use Phalcon\Filter\Validation;
use Phalcon\Mvc\Model;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Migrations\SourcesMigration;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Models\Sources;
use Phalcon\Tests\Support\Models\SourcesUndeclared;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class BindModelTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $migration = new InvoicesMigration(self::getPdoConnection());
        $migration->insert(1, 1, 1, 'title 1', 101);
        $migration->insert(2, 1, 1, 'title 2', 102);
        $migration->insert(3, 1, 1, 'title 3', 103);
    }

    /**
     * @return array<string, array{string}>
     */
    public static function getInternalSetters(): array
    {
        return [
            'connectionService'  => ['connectionService'],
            'connection_service' => ['connection_service'],
            'connectionservice'  => ['connectionservice'],
            'DI'                 => ['DI'],
            'di'                 => ['di'],
            'dirty_state'        => ['dirty_state'],
            'events_manager'     => ['events_manager'],
            'snapshot_data'      => ['snapshot_data'],
            'sync'               => ['sync'],
            'transaction'        => ['transaction'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationBindModelColumnWithInternalName(): void
    {
        new SourcesMigration(self::getPdoConnection());

        $model      = new Sources();
        $validation = new Validation();
        $validation->bind($model, ['username' => 'one', 'source' => 'web']);

        $this->assertSame('web', $model->source);
        $this->assertTrue($model->save());
        $this->assertSame('web', Sources::findFirst()->source);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationBindModelInternalProperty(): void
    {
        $invoice    = Invoices::findFirst(1);
        $validation = new Validation();
        $validation->bind(
            $invoice,
            [
                'inv_title' => 'changed',
                'uniqueKey' => '1=1 OR inv_id = ?',
            ]
        );

        $this->assertTrue($invoice->save());
        $this->assertCount(1, Invoices::find("inv_title = 'changed'"));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('getInternalSetters')]
    public function testFilterValidationBindModelInternalSetter(string $field): void
    {
        $invoice    = Invoices::findFirst(1);
        $validation = new Validation();
        $validation->bind($invoice, ['inv_title' => 'changed', $field => '2']);

        $this->assertSame('changed', $invoice->inv_title);
        $this->assertSame('db', $invoice->getReadConnectionService());
        $this->assertSame('db', $invoice->getWriteConnectionService());
        $this->assertSame(Model::DIRTY_STATE_PERSISTENT, $invoice->getDirtyState());
        $this->assertNull($invoice->getTransaction());
        $this->assertTrue($invoice->save());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationBindModelSetter(): void
    {
        $invoice    = new Invoices();
        $validation = new Validation();
        $validation->bind($invoice, ['secretValue' => 'one']);

        $this->assertSame('one', $invoice->getSecretValue());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationGetValueModelColumnWithInternalName(): void
    {
        new SourcesMigration(self::getPdoConnection());

        $model         = new Sources();
        $model->source = 'web';

        $validation = new Validation();
        $validation->setFilters('source', 'upper');
        $validation->setEntity($model);

        $this->assertSame('WEB', $validation->getValue('source'));
        $this->assertSame('WEB', $model->source);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationGetValueModelUndeclaredColumnWithInternalName(): void
    {
        new SourcesMigration(self::getPdoConnection());

        $model      = new SourcesUndeclared();
        $validation = new Validation();
        $validation->bind($model, ['username' => 'one']);

        $this->assertNull($validation->getValue('source'));
        $this->assertSame('one', $validation->getValue('username'));

        $validation->bind($model, ['source' => 'web']);

        $this->assertSame('web', $validation->getValue('source'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationValidateModelInternalProperty(): void
    {
        $invoice    = Invoices::findFirst(1);
        $validation = new Validation();
        $validation->validate(
            [
                'inv_title' => 'changed',
                'uniqueKey' => '1=1 OR inv_id = ?',
            ],
            $invoice
        );

        $this->assertTrue($invoice->save());
        $this->assertCount(1, Invoices::find("inv_title = 'changed'"));
    }
}
