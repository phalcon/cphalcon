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

use Phalcon\Cache\Adapter\Memory;
use Phalcon\Mvc\Model\Binder;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\InvoicesMigration;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\Group;

use function array_keys;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class BindToHandlerTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $connection = self::getPdoConnection();
        $migration  = new InvoicesMigration($connection);
        $migration->insert(1, 1, 1, 'title 1', 101);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcModelBinderBindToHandler(): void
    {
        $handler = new class () {
            public function action(Invoices $invoice): void
            {
            }
        };

        $binder = new Binder();

        $bound = $binder->bindToHandler(
            $handler,
            [1],
            'bindCacheKey',
            'action'
        );

        $this->assertIsArray($bound);
        $this->assertInstanceOf(Invoices::class, $bound[0]);
        $this->assertEquals(1, $bound[0]->readAttribute('inv_id'));
    }

    /**
     * The record of the first request does not exist. The next request, with an
     * empty or a filled binder, gets its model.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderBindToHandlerFirstRecordNotFound(): void
    {
        $handler = $this->getHandler();
        $cache   = new Memory(new SerializerFactory());
        $binder  = new Binder($cache);

        $bound = $binder->bindToHandler($handler, [99], 'bindCacheKey', 'action');
        $this->assertSame([null], $bound);
        $this->assertSame([99], $binder->getOriginalValues());

        $bound = $binder->bindToHandler($handler, [1], 'bindCacheKey', 'action');
        $this->assertInstanceOf(Invoices::class, $bound[0]);

        $bound = (new Binder($cache))->bindToHandler($handler, [1], 'bindCacheKey', 'action');
        $this->assertInstanceOf(Invoices::class, $bound[0]);
    }

    /**
     * The parameter of the first request is missing
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderBindToHandlerParameterMissing(): void
    {
        $handler = $this->getHandler();
        $binder  = new Binder(new Memory(new SerializerFactory()));

        $this->assertSame([], $binder->bindToHandler($handler, [], 'bindCacheKey', 'action'));

        $bound = $binder->bindToHandler($handler, [1], 'bindCacheKey', 'action');
        $this->assertInstanceOf(Invoices::class, $bound[0]);

        $this->assertSame([], $binder->bindToHandler($handler, [], 'bindCacheKey', 'action'));

        /**
         * The cache has two parameters, the request has only the second one
         */
        $binder->bindToHandler($handler, [1, 1], 'pairCacheKey', 'pair');

        $bound = $binder->bindToHandler($handler, [1 => 1], 'pairCacheKey', 'pair');
        $this->assertSame([1], array_keys($bound));
        $this->assertInstanceOf(Invoices::class, $bound[1]);
    }

    /**
     * A parameter that is not a model stays as it is
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelBinderBindToHandlerText(): void
    {
        $cache  = new Memory(new SerializerFactory());
        $binder = new Binder($cache);

        $bound = $binder->bindToHandler($this->getHandler(), ['abc', 1], 'bindCacheKey', 'text');
        $this->assertSame('abc', $bound[0]);
        $this->assertInstanceOf(Invoices::class, $bound[1]);
        $this->assertSame([1 => Invoices::class], $cache->get('bindCacheKey'));
    }

    private function getHandler(): object
    {
        return new class () {
            public function action(Invoices | null $invoice = null): void
            {
            }

            public function pair(
                Invoices | null $first = null,
                Invoices | null $second = null
            ): void {
            }

            public function text(string $text, Invoices $invoice): void
            {
            }
        };
    }
}
