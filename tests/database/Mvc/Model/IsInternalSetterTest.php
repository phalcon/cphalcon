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

use Phalcon\Mvc\Model;
use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Models\Invoices;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use PHPUnit\Framework\Attributes\Group;

#[Group('mysql')]
#[Group('pgsql')]
#[Group('sqlite')]
final class IsInternalSetterTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();
    }

    /**
     * @return array<string, array{string, bool}>
     */
    public static function getExamples(): array
    {
        return [
            'setConnectionService'      => ['setConnectionService', true],
            'setDI'                     => ['setDI', true],
            'setDirtyState'             => ['setDirtyState', true],
            'setEventsManager'          => ['setEventsManager', true],
            'setOldSnapshotData'        => ['setOldSnapshotData', true],
            'setReadConnectionService'  => ['setReadConnectionService', true],
            'setRelated'                => ['setRelated', true],
            'setSchema'                 => ['setSchema', true],
            'setSnapshotData'           => ['setSnapshotData', true],
            'setSource'                 => ['setSource', true],
            'setSync'                   => ['setSync', true],
            'setTransaction'            => ['setTransaction', true],
            'setup'                     => ['setup', true],
            'setWriteConnectionService' => ['setWriteConnectionService', true],
            'different case'            => ['setconnectionSERVICE', true],
            'setter of the record'      => ['setSecretValue', false],
            'no setter'                 => ['setUnknown', false],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('getExamples')]
    public function testMvcModelIsInternalSetter(string $setter, bool $expected): void
    {
        $actual = (new Invoices())->isInternalSetter($setter);

        $this->assertSame($expected, $actual);
    }

    /**
     * A new method of the model that starts with "set" must be in the list
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcModelIsInternalSetterEachMethod(): void
    {
        $invoice = new Invoices();

        foreach (get_class_methods(Model::class) as $name) {
            $expected = str_starts_with(strtolower($name), 'set');

            $this->assertSame($expected, $invoice->isInternalSetter($name), $name);
        }
    }
}
