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

namespace Phalcon\Tests\Unit\Filter\Validation;

use Phalcon\Filter\Validation;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;

/**
 * An entity can have getters and setters for its own state
 */
final class InternalFieldTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationInternalFieldBind(): void
    {
        $entity     = $this->getEntity();
        $validation = new Validation();
        $validation->bind($entity, ['name' => 'new', 'source' => 'other']);

        $this->assertSame('new', $entity->name);
        $this->assertSame('table', $entity->getSource());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationInternalFieldGetValue(): void
    {
        $entity     = $this->getEntity();
        $validation = new Validation();
        $validation->setFilters('source', ['upper']);
        $validation->bind($entity, ['source' => 'other']);

        $this->assertSame('OTHER', $validation->getValue('source'));
        $this->assertSame('table', $entity->getSource());
    }

    private function getEntity(): object
    {
        return new class () {
            public string $name = 'name';
            private string $state = 'table';

            public function getSource(): string
            {
                return $this->state;
            }

            public function isInternalSetter(string $setter): bool
            {
                return 'setSource' === $setter;
            }

            public function setSource(string $source): void
            {
                $this->state = $source;
            }

            public function writeAttribute(string $attribute, mixed $value): void
            {
                if ('name' === $attribute) {
                    $this->name = $value;
                }
            }
        };
    }
}
