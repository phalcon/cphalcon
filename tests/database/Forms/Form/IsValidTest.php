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

namespace Phalcon\Tests\Database\Forms\Form;

use Phalcon\Filter\Validation\Validator\PresenceOf;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Form;
use Phalcon\Support\Settings;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Migrations\SourcesMigration;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Models\Sources;
use Phalcon\Tests\Support\Models\SourcesUndeclared;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class IsValidTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidModelColumnWithInternalName(): void
    {
        new SourcesMigration(self::getPdoConnection());

        $model = new Sources();
        $form  = new Form($model);
        $form->add(new Text('source'));

        $this->assertTrue($form->isValid(['source' => 'web']));
        $this->assertSame('web', $model->source);
        $this->assertSame('web', $form->getValue('source'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidModelInternalProperty(): void
    {
        $migration = new InvoicesMigration(self::getPdoConnection());
        $migration->insert(1, 1, 1, 'title 1', 101);
        $migration->insert(2, 1, 1, 'title 2', 102);
        $migration->insert(3, 1, 1, 'title 3', 103);

        $invoice = Invoices::findFirst(1);
        $form    = new Form();
        $form->add(new Text('inv_title'));

        $actual = $form->isValid(
            [
                'inv_title' => 'changed',
                'uniqueKey' => '1=1 OR inv_id = ?',
            ],
            $invoice
        );

        $this->assertTrue($actual);
        $this->assertTrue($invoice->save());
        $this->assertCount(1, Invoices::find("inv_title = 'changed'"));
    }

    /**
     * The name of the setter of the key is `setUp`
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidModelSetup(): void
    {
        $form = new Form();
        $form->add(new Text('inv_title'));

        $form->isValid(['inv_title' => 'one', 'up' => ['events' => '0']], new Invoices());

        $actual = Settings::get('orm.events');
        Settings::reset();

        $this->assertTrue($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidModelUndeclaredColumnWithInternalName(): void
    {
        new SourcesMigration(self::getPdoConnection());

        $model = new SourcesUndeclared();
        $form  = new Form($model);
        $form->add((new Text('source'))->addValidator(new PresenceOf()));

        $this->assertNull($form->getValue('source'));
        $this->assertFalse($form->isValid(['username' => 'one']));
        $this->assertCount(1, $form->getMessagesFor('source'));

        $this->assertTrue($form->isValid(['username' => 'one', 'source' => 'web']));
        $this->assertSame('web', $form->getValue('source'));
        $this->assertTrue($model->save());
        $this->assertSame('web', $form->getValue('source'));
        $this->assertCount(1, SourcesUndeclared::find("source = 'web'"));
    }
}
