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

use Phalcon\Forms\Element\Check;
use Phalcon\Forms\Element\Radio;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Exception;
use Phalcon\Forms\Exceptions\InvalidEntity;
use Phalcon\Forms\Form;
use Phalcon\Support\Settings;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Forms\ContactFormTypedProperties;
use Phalcon\Tests\Support\Traits\DiTrait;
use Phalcon\Tests\Unit\Forms\Fake\FakeFormAfterBind;
use Phalcon\Tests\Unit\Forms\Fake\FakeFormBeforeBind;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;
use TypeError;

/**
 * Class BindTest extends AbstractUnitTestCase
 */
final class BindTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function tearDown(): void
    {
        Settings::reset();

        parent::tearDown();
    }

    /**
     * @return array<string, array{0: mixed}>
     */
    public static function getInvalidEntities(): array
    {
        return [
            'missing class'     => ['Invoices'],
            'class with setter' => [ContactFormTypedProperties::class],
            'class'             => [stdClass::class],
            'empty string'      => [''],
            'false'             => [false],
            'true'              => [true],
            'int'               => [5],
            'array'             => [[]],
        ];
    }

    public function testBindWhitelist(): void
    {
        $form = new Form();
        $form->add(new Text('nameFirst'));
        $form->add(new Text('nameLast'));

        $data = [
            'test1'     => 'test1',
            'nameFirst' => 'nameFirst',
            'nameLast'  => 'nameLast',
        ];

        $entity    = new stdClass();
        $whiteList = ['nameFirst', 'nameLast'];
        $form->bind($data, $entity, $whiteList);

        $this->assertEquals("nameFirst", $form->getValue("nameFirst"));
        $this->assertEquals("nameLast", $form->getValue("nameLast"));
        $this->assertNull($form->getValue("test1"));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testFormsFormBind(): void
    {
        $form = new Form();
        $form->add(new Text('test1'));

        $data = [
            'test1' => 'test1',
        ];

        $form->bind($data, new stdClass());

        $this->assertEquals("test1", $form->getValue("test1"));
    }

    /**
     * Tests that the afterBind() hook is invoked after bind() assigns data.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/14598
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-06-05
     */
    public function testFormsFormBindAfterBindCalled(): void
    {
        $form = new FakeFormAfterBind();
        $form->add(new Text('name'));

        $form->bind(['name' => 'test'], new stdClass());

        $this->assertTrue($form->afterBindCalled);
    }

    /**
     * Tests that returning false from beforeBind() cancels the bind so the
     * entity is left untouched.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/14598
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-06-05
     */
    public function testFormsFormBindBeforeBindReturnsFalseAbortsBind(): void
    {
        $form = new FakeFormBeforeBind();
        $form->add(new Text('name'));

        $entity       = new stdClass();
        $entity->name = 'original';
        $form->bind(['name' => 'changed'], $entity);

        $this->assertSame('original', $entity->name);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormBindCheckboxDifferentName(): void
    {
        $form = new Form();
        $form->add((new Check('terms_box', ['name' => 'terms']))->setUncheckedValue('0'));

        $entity = new stdClass();
        $form->bind(['terms_box' => '1'], $entity);
        $this->assertSame(['terms_box' => '1'], (array) $entity);
        $this->assertSame('1', $form->getFilteredValue('terms_box'));

        $entity = new stdClass();
        $form->bind(['terms' => '1'], $entity);
        $this->assertSame(['terms' => '1'], (array) $entity);

        $entity = new stdClass();
        $form->bind([], $entity);
        $this->assertSame(['terms' => '0'], (array) $entity);
        $this->assertSame('0', $form->getFilteredValue('terms_box'));
    }

    /**
     * Two elements that use the name of each other
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormBindCheckboxDifferentNameSwapped(): void
    {
        $form = new Form();
        $form->add((new Check('one', ['name' => 'two']))->setUncheckedValue('0'));
        $form->add((new Check('two', ['name' => 'one']))->setUncheckedValue('0'));

        $entity = new stdClass();
        $form->bind(['one' => '1'], $entity);

        $this->assertSame('1', $entity->one);
        $this->assertSame('0', $entity->two);
    }

    /**
     * Issue #16982 - When the checkbox IS submitted, the explicit POST value
     * must win over the registered unchecked value.
     */
    public function testFormsFormBindCheckboxExplicitValueWinsOverUncheckedDefault(): void
    {
        $form = new Form();
        $form->add((new Check('ours'))->setUncheckedValue(0));

        $entity = new stdClass();
        $form->bind(['ours' => 'on'], $entity);

        $this->assertSame('on', $entity->ours);
    }

    /**
     * Issue #16982 - Unchecked checkboxes are absent from POST data so the
     * entity property is never reset. When a Check element has an explicit
     * "unchecked value" registered, bind() must apply it.
     */
    public function testFormsFormBindCheckboxUncheckedAppliesDefault(): void
    {
        $form = new Form();
        $form->add((new Check('ours'))->setUncheckedValue(0));

        $entity       = new stdClass();
        $entity->ours = 1;
        $form->bind([], $entity);

        $this->assertSame(0, $entity->ours);
    }

    /**
     * Issue #16982 - Without setUncheckedValue(), bind() must preserve the
     * pre-existing behavior and leave the entity property untouched.
     */
    public function testFormsFormBindCheckboxWithoutUncheckedValueLeavesEntityAlone(): void
    {
        $form = new Form();
        $form->add(new Check('ours'));

        $entity       = new stdClass();
        $entity->ours = 1;
        $form->bind([], $entity);

        $this->assertSame(1, $entity->ours);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     */
    #[DataProvider('getInvalidEntities')]
    public function testFormsFormBindInvalidEntity(mixed $entity): void
    {
        $form = new Form();
        $form->add(new Text('total'));

        $this->expectException(InvalidEntity::class);
        $this->expectExceptionMessage('The base entity is not valid');

        $form->bind(['total' => '4.5'], $entity);
    }

    /**
     * A call that writes no value does not examine the entity.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     */
    #[DataProvider('getInvalidEntities')]
    public function testFormsFormBindInvalidEntityNoValue(mixed $entity): void
    {
        $form = new Form();
        $form->add(new Text('name'));
        $form->add(new Text('total'));

        $this->assertSame($form, $form->bind([], $entity));
        $this->assertSame($form, $form->bind(['unknown' => 'one'], $entity));
        $this->assertSame($form, $form->bind(['total' => '4.5'], $entity, ['name']));
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     */
    #[DataProvider('getInvalidEntities')]
    public function testFormsFormBindInvalidEntityStrictCheck(mixed $entity): void
    {
        Settings::set('form.strict_entity_property_check', true);

        $form = new Form();
        $form->add(new Text('total'));

        $this->expectException(InvalidEntity::class);
        $this->expectExceptionMessage('The base entity is not valid');

        $form->bind(['total' => '4.5'], $entity);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormBindNoElementsThrows(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('There are no elements in the form');

        $form = new Form();
        $form->bind(['key' => 'value']);
    }

    /**
     * Issue #15957 - Radio elements registered under distinct form-element
     * identifiers but sharing the same HTML "name" attribute must bind to
     * the entity using the HTML name as the property key.
     */
    public function testFormsFormBindRadioWithSharedHtmlName(): void
    {
        $form = new Form();
        $form->add(new Radio('r0', ['name' => 'banned', 'value' => 'no']));
        $form->add(new Radio('r1', ['name' => 'banned', 'value' => 'yes']));

        $entity = new stdClass();
        $form->bind(['banned' => 'yes'], $entity);

        $this->assertEquals('yes', $entity->banned);
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/804
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-14
     */
    public function testFormsFormBindWeakModeFilteredValue(): void
    {
        $this->setNewFactoryDefault();

        $form = new Form();
        $form->add((new Text('code'))->setFilters(['int']));

        $entity = new ContactFormTypedProperties();
        $form->bind(['code' => '42'], $entity);

        $this->assertSame('42', $entity->code);
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/804
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-14
     */
    public function testFormsFormBindWeakModeProperty(): void
    {
        $form = new Form();
        $form->add(new Text('age'));

        $entity = new ContactFormTypedProperties();
        $form->bind(['age' => ' 42 '], $entity);

        $this->assertSame(42, $entity->age);
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/804
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-14
     */
    public function testFormsFormBindWeakModePropertyStrictCheck(): void
    {
        Settings::set('form.strict_entity_property_check', true);

        $form = new Form();
        $form->add(new Text('age'));

        $entity = new ContactFormTypedProperties();
        $form->bind(['age' => ' 42 '], $entity);

        $this->assertSame(42, $entity->age);
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/804
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-14
     */
    public function testFormsFormBindWeakModeRefused(): void
    {
        $this->expectException(TypeError::class);

        $form = new Form();
        $form->add(new Text('age'));

        $form->bind(['age' => 'abc'], new ContactFormTypedProperties());
    }

    /**
     * @issue  https://github.com/phalcon/phalcon/issues/804
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-14
     */
    public function testFormsFormBindWeakModeSetter(): void
    {
        $form = new Form();
        $form->add(new Text('total'));

        $entity = new ContactFormTypedProperties();
        $form->bind(['total' => '4.5'], $entity);

        $this->assertSame(4.5, $entity->getTotal());
    }
}
