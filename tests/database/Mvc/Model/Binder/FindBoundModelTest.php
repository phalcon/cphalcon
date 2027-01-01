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

namespace Phalcon\Tests\Database\Mvc\Model\Binder;

use Phalcon\Mvc\Model\Binder;
use Phalcon\Mvc\Model\Query\Exceptions\Builder\NoPrimaryKey;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Migrations\NoPrimaryKeyMigration;
use Phalcon\Tests\Support\Migrations\StringPrimaryMigration;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Models\InvoicesMap;
use Phalcon\Tests\Support\Models\ModelWithoutPrimary;
use Phalcon\Tests\Support\Models\ModelWithStringPrimary;
use Phalcon\Tests\Support\Models\ModelWithStringPrimaryMap;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class FindBoundModelTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    private const UUID_ONE = '5741bfd7-6870-40b7-adf6-cbacb515b9a9';
    private const UUID_TWO = '1c53079c-249e-0c63-af8d-52413bfa2a2b';

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $connection = self::getPdoConnection();

        $invoices = new InvoicesMigration($connection);
        $invoices->insert(1, 1, 1, 'title 1', 101);
        $invoices->insert(2, 1, 1, 'title 2', 102);

        $strings = new StringPrimaryMigration($connection);
        $strings->insert(self::UUID_ONE, 1);
        $strings->insert(self::UUID_TWO, 2);
    }

    public static function numericKeyProvider(): array
    {
        return [
            'integer'          => [2],
            'text with number' => ['2'],
        ];
    }

    public static function textProvider(): array
    {
        return [
            'always true'             => ['1=1'],
            'column'                  => ['inv_id=inv_id'],
            'condition for a record'  => ['inv_id = 1'],
            'empty'                   => [''],
            'number and a condition'  => ['1 OR 1=1'],
            'number and a letter'     => ['1abc'],
            'subselect'               => [
                'EXISTS(SELECT[i].[inv_id]FROM[' . Invoices::class . '][i])',
            ],
            'text'                    => ['abc'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderFindBoundModelArray(): void
    {
        $handler = new class () {
            public function action(Invoices $invoice): void
            {
            }
        };

        $parameters = [
            'conditions' => 'inv_title = :title:',
            'bind'       => ['title' => 'title 2'],
        ];

        $bound = (new Binder())->bindToHandler($handler, [$parameters], 'array', 'action');

        $this->assertInstanceOf(Invoices::class, $bound[0]);
        $this->assertEquals(2, $bound[0]->inv_id);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderFindBoundModelNoPrimaryKey(): void
    {
        new NoPrimaryKeyMigration(self::getPdoConnection());

        $handler = new class () {
            public function action(ModelWithoutPrimary $model): void
            {
            }
        };

        $this->expectException(NoPrimaryKey::class);

        (new Binder())->bindToHandler($handler, ['abc'], 'no-key', 'action');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderFindBoundModelNull(): void
    {
        $handler = new class () {
            public function action(Invoices | null $invoice): void
            {
            }
        };

        $binder = new Binder();
        $bound  = $binder->bindToHandler($handler, [null], 'null', 'action');

        $this->assertSame([null], $bound);
        $this->assertSame([null], $binder->getBoundModels());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('numericKeyProvider')]
    public function testMvcModelBinderFindBoundModelNumericKey(int | string $value): void
    {
        $handler = new class () {
            public function action(Invoices $invoice, InvoicesMap $mapped): void
            {
            }
        };

        $bound = (new Binder())->bindToHandler($handler, [$value, $value], 'number', 'action');

        $this->assertInstanceOf(Invoices::class, $bound[0]);
        $this->assertEquals(2, $bound[0]->inv_id);
        $this->assertInstanceOf(InvoicesMap::class, $bound[1]);
        $this->assertEquals(2, $bound[1]->id);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('textProvider')]
    public function testMvcModelBinderFindBoundModelNumericKeyText(string $value): void
    {
        $handler = new class () {
            public function action(Invoices $invoice): void
            {
            }
        };

        $binder = new Binder();
        $bound  = $binder->bindToHandler($handler, [$value], 'text', 'action');

        $this->assertSame([null], $bound);
        $this->assertSame([null], $binder->getBoundModels());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderFindBoundModelTextKey(): void
    {
        $handler = new class () {
            public function action(
                ModelWithStringPrimary $model,
                ModelWithStringPrimaryMap $mapped
            ): void {
            }
        };

        $binder = new Binder();

        /**
         * The second call uses the classes that the first call found
         */
        $first  = $binder->bindToHandler($handler, [self::UUID_ONE, self::UUID_TWO], 'key', 'action');
        $second = $binder->bindToHandler($handler, [self::UUID_TWO, self::UUID_ONE], 'key', 'action');

        $this->assertSame(self::UUID_ONE, $first[0]->uuid);
        $this->assertSame(self::UUID_TWO, $first[1]->code);
        $this->assertSame(self::UUID_TWO, $second[0]->uuid);
        $this->assertSame(self::UUID_ONE, $second[1]->code);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('textProvider')]
    public function testMvcModelBinderFindBoundModelTextKeyText(string $value): void
    {
        $handler = new class () {
            public function action(ModelWithStringPrimary $model): void
            {
            }
        };

        $binder = new Binder();
        $bound  = $binder->bindToHandler($handler, [$value], 'key-text', 'action');

        $this->assertSame([null], $bound);
        $this->assertSame([null], $binder->getBoundModels());
    }
}
