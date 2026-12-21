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

use Phalcon\Tests\AbstractDatabaseTestCase;
use Phalcon\Tests\Support\Migrations\PersonasMigration;
use Phalcon\Tests\Support\Models\Personas;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\Group;

use function implode;

final class SaveDefaultZeroTest extends AbstractDatabaseTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
        $this->setDatabase();

        $connection = self::getPdoConnection();
        new PersonasMigration($connection);
    }

    public function tearDown(): void
    {
        $this->tearDownDatabase();
    }

    /**
     * SQLite gives the default of a `DEFAULT 0` column as the string "0".
     * The metadata must keep it, so that create() can leave out the column.
     * Only the SQLite schema of `personas` has `cupo ... DEFAULT 0`.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/939
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-21
     */
    #[Group('sqlite')]
    public function testMvcModelCreateUsesTheSqliteDefaultZero(): void
    {
        $persona                    = new Personas();
        $persona->cedula            = 'C-939';
        $persona->tipo_documento_id = 1;
        $persona->nombres           = 'Default Zero';

        $defaults = $persona->getModelsMetaData()->getDefaultValues($persona);

        $this->assertSame('0', $defaults['cupo'] ?? null);

        $result = $persona->create();

        $this->assertTrue($result, implode(', ', $persona->getMessages()));

        $stored = Personas::findFirst(
            [
                'conditions' => 'cedula = :cedula:',
                'bind'       => ['cedula' => 'C-939'],
            ]
        );

        $this->assertNotNull($stored);
        $this->assertSame(0.0, $stored->cupo);
    }
}
