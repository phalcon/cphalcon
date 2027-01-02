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

namespace Phalcon\Tests\Unit\Forms\Form;

use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Form;
use Phalcon\Support\Settings;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

/**
 * An entity can have getters and setters for its own state
 */
final class InternalFieldTest extends AbstractUnitTestCase
{
    public function tearDown(): void
    {
        Settings::reset();

        parent::tearDown();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormInternalFieldBind(): void
    {
        Settings::set('form.strict_entity_property_check', true);

        $entity = $this->getEntity();
        $form   = new Form();
        $form->add(new Text('name'));
        $form->add(new Text('source'));

        $form->bind(['name' => 'new', 'source' => 'other'], $entity);

        $this->assertSame('new', $entity->name);
        $this->assertSame('table', $entity->getSource());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormInternalFieldGetValue(): void
    {
        $form = new Form($this->getEntity());
        $form->add((new Text('source'))->setDefault('default'));

        $this->assertSame('default', $form->getValue('source'));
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
