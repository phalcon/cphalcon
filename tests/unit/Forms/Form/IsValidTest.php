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

use Phalcon\Filter\Filter;
use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\ValidationInterface;
use Phalcon\Filter\Validation\Validator\Alnum;
use Phalcon\Filter\Validation\Validator\Confirmation;
use Phalcon\Filter\Validation\Validator\Email;
use Phalcon\Filter\Validation\Validator\Numericality;
use Phalcon\Filter\Validation\Validator\PresenceOf;
use Phalcon\Filter\Validation\Validator\Regex;
use Phalcon\Forms\Element\Password;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Exceptions\InvalidEntity;
use Phalcon\Forms\Form;
use Phalcon\Messages\Message;
use Phalcon\Messages\Messages;
use Phalcon\Support\Settings;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Forms\ValidationForm;
use Phalcon\Tests\Support\Traits\DiTrait;
use Phalcon\Tests\Unit\Forms\Fake\FakeFormAfterValidation;
use Phalcon\Tests\Unit\Forms\Fake\FakeFormBeforeValidation;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;

final class IsValidTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
    }

    public function tearDown(): void
    {
        Settings::reset();

        parent::tearDown();
    }

    public static function bindOnlyElementsProvider(): array
    {
        return [
            'off' => [false, 'admin'],
            'on'  => [true, 'user'],
        ];
    }

    public static function differentNameProvider(): array
    {
        $examples = [];
        foreach ([false, true] as $setting) {
            $name = $setting ? 'on' : 'off';

            $examples[$name . ', no entity']       = [$setting, null];
            $examples[$name . ', entity']          = [$setting, new stdClass()];
            $examples[$name . ', same properties'] = [
                $setting,
                (object) ['email' => null, 'user_email' => 'old@phalcon.io'],
            ];
        }

        return $examples;
    }

    /**
     * Tests that isValid() validates an empty array, and not the data of the
     * earlier bind().
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testFormsFormIsValidAfterBindWithEmptyData(): void
    {
        $form = new Form();
        $form->add((new Text('name'))->addValidator(new PresenceOf()));

        $form->bind(['name' => 'one']);

        $this->assertFalse($form->isValid([]));
    }

    /**
     * Tests that isValid() uses the data of the earlier bind() if the data
     * parameter is not an array.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testFormsFormIsValidAfterBindWithInvalidData(): void
    {
        $form = new Form();
        $form->add((new Text('name'))->addValidator(new PresenceOf()));

        $form->bind(['name' => 'one']);

        $this->assertTrue($form->isValid('Invoices'));
    }

    /**
     * Tests that bind() + isValid() without parameters correctly uses the
     * entity stored via bind() and that allowEmpty=[null,''] works for a
     * field absent from the submitted data.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/15491
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-22
     */
    public function testFormsFormIsValidAfterBindWithNullEntityProperty(): void
    {
        $entity       = new stdClass();
        $entity->name = null;

        $validator = new Alnum(['allowEmpty' => [null, '']]);
        $form      = new Form();
        $form->add((new Text('name'))->addValidators([$validator]));

        // bind with no 'name' key → entity property stays null
        $form->bind([], $entity);

        // isValid() without params → uses this->data={} and this->entity=$entity
        // getValue('name') → entity->name=null → in allowEmpty list → passes
        $this->assertTrue($form->isValid());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormIsValidAfterValidationCalled(): void
    {
        $form = new FakeFormAfterValidation();
        $form->add(new Text('name'));

        $form->isValid(['name' => 'test']);

        $this->assertTrue($form->afterCalled);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/16936
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-03-22
     */
    public function testFormsFormIsValidAppliesFiltersWithoutValidators(): void
    {
        $entity = new stdClass();

        $fieldNoValidator = new Text('test1');
        $fieldNoValidator->setFilters([Filter::FILTER_TRIM]);

        $fieldWithValidator = new Text('test2');
        $fieldWithValidator->setFilters([Filter::FILTER_TRIM]);
        $fieldWithValidator->addValidator(
            new Numericality(['allowEmpty' => true])
        );

        $form = new Form($entity);
        $form->add($fieldNoValidator);
        $form->add($fieldWithValidator);

        $data = [
            'test1' => '   ',
            'test2' => '   ',
        ];

        $result = $form->isValid($data, $entity);

        $this->assertTrue($result);
        $this->assertEquals('', $entity->test1);
        $this->assertEquals('', $entity->test2);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormIsValidBeforeValidationReturnsFalse(): void
    {
        $form = new FakeFormBeforeValidation();
        $form->add(new Text('name'));

        $actual = $form->isValid(['name' => 'test']);
        $this->assertFalse($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('bindOnlyElementsProvider')]
    public function testFormsFormIsValidBindOnlyElements(bool $setting, string $expected): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity = $this->getEntity();
        $form   = new Form();
        $form->add((new Text('name'))->addValidator(new PresenceOf()));

        $this->assertTrue($form->isValid(['name' => 'one', 'role' => 'admin'], $entity));
        $this->assertSame('one', $entity->name);
        $this->assertSame($expected, $entity->role);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidBindOnlyElementsBeforeBind(): void
    {
        Settings::set('form.bind_only_elements', true);

        $entity = $this->getEntity();
        $form   = new class () extends Form {
            public function beforeBind(): bool
            {
                return false;
            }
        };
        $form->add(new Text('name'));

        $this->assertTrue($form->isValid(['name' => 'one', 'role' => 'admin'], $entity));
        $this->assertNull($entity->name);
        $this->assertSame('user', $entity->role);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidBindOnlyElementsFormAsEntity(): void
    {
        Settings::set('form.bind_only_elements', true);

        $form = new Form();
        $form->setEntity($form);
        $form->setAction('/save');
        $form->add(new Text('name'));

        $data = [
            'action'      => 'https://phalcon.io',
            'userOptions' => ['mode' => 'admin'],
        ];

        $this->assertTrue($form->isValid($data));
        $this->assertSame('/save', $form->getAction());
        $this->assertSame([], $form->getUserOptions());
    }

    /**
     * A validation component of the application decides how it uses the entity.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidBindOnlyElementsOwnValidation(): void
    {
        Settings::set('form.bind_only_elements', true);

        $data       = ['name' => 'one'];
        $entity     = $this->getEntity();
        $validation = $this->createMock(ValidationInterface::class);
        $validation->expects($this->once())
                   ->method('validate')
                   ->with($data, $entity)
        ;
        $validation->method('getMessages')
                   ->willReturn(new Messages())
        ;

        $form = new Form();
        $form->setValidation($validation);
        $form->add(new Text('name'));

        $this->assertTrue($form->isValid($data, $entity));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidBindOnlyElementsPrivateProperty(): void
    {
        Settings::set('form.bind_only_elements', true);

        $entity = $this->getEntity();
        $form   = new Form();
        $form->add(new Text('name'));

        $this->assertTrue($form->isValid(['name' => 'one', 'secret' => 'x'], $entity));
        $this->assertSame('secret', $entity->readSecret());
    }

    /**
     * The validators read the entity, so they see the filtered value.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidBindOnlyElementsValidators(): void
    {
        Settings::set('form.bind_only_elements', true);

        $entity = $this->getEntity();
        $form   = new Form();
        $form->add(
            (new Text('name'))
                ->setFilters([Filter::FILTER_TRIM])
                ->addValidator(new PresenceOf())
        );

        $this->assertFalse($form->isValid(['name' => '  '], $entity));
        $this->assertSame('', $entity->name);
        $this->assertCount(1, $form->getMessagesFor('name'));

        $this->assertTrue($form->isValid(['name' => ' one '], $entity));
        $this->assertSame('one', $entity->name);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('differentNameProvider')]
    public function testFormsFormIsValidDifferentName(bool $setting, object | null $entity): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity = null === $entity ? null : clone $entity;
        $form   = $this->getFormWithDifferentName();

        $this->assertTrue($form->isValid(['email' => 'team@phalcon.io'], $entity));
        $this->assertFalse($form->isValid(['email' => ''], $entity));

        $form = $this->getFormWithDifferentName();

        $this->assertFalse($form->isValid(['email' => 'not an email'], $entity));
        $this->assertCount(1, $form->getMessagesFor('user_email'));
        $this->assertSame('user_email', $form->getMessages()[0]->getField());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidDifferentNameConfirmation(): void
    {
        $form = new Form();
        $form->add(new Password('password', ['name' => 'pwd']));
        $form->add(
            (new Password('confirm', ['name' => 'pwd2']))->addValidator(new Confirmation(['with' => 'password']))
        );

        $this->assertTrue($form->isValid(['pwd' => 'secret', 'pwd2' => 'secret']));
        $this->assertFalse($form->isValid(['pwd' => 'secret', 'pwd2' => 'other']));
        $this->assertCount(1, $form->getMessagesFor('confirm'));
    }

    /**
     * The name of the element is the key if the request does not have the
     * other one.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('bindOnlyElementsProvider')]
    public function testFormsFormIsValidDifferentNameElementName(bool $setting): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity     = new stdClass();
        $validation = new Validation();
        $form       = $this->getFormWithDifferentName();
        $form->setValidation($validation);

        $this->assertTrue($form->isValid(['email' => 'team@phalcon.io'], $entity));
        $this->assertTrue($form->isValid(['user_email' => 'team@phalcon.io'], $entity));
        $this->assertSame('team@phalcon.io', $entity->user_email);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('bindOnlyElementsProvider')]
    public function testFormsFormIsValidDifferentNameFilters(bool $setting): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity = new stdClass();
        $form   = new Form();
        $form->add((new Text('user_email', ['name' => 'email']))->setFilters(['striptags']));

        $this->assertTrue($form->isValid(['email' => '<b>one</b>'], $entity));
        $this->assertSame(['email' => 'one'], (array) $entity);
        $this->assertSame('one', $form->getFilteredValue('user_email'));
    }

    /**
     * The application can set keys for the fields of its own validation
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidDifferentNameKeysOfValidation(): void
    {
        $validation = new Validation();
        $validation->add('code', new PresenceOf());
        $validation->setDataKeys(['code' => 'number']);

        $form = $this->getFormWithDifferentName();
        $form->setValidation($validation);

        $this->assertTrue($form->isValid(['email' => 'team@phalcon.io', 'number' => '1']));
        $this->assertSame('1', $validation->getValue('code'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('bindOnlyElementsProvider')]
    public function testFormsFormIsValidDifferentNameOneProperty(bool $setting): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity = new stdClass();
        $form   = $this->getFormWithDifferentName();

        $this->assertTrue($form->isValid(['email' => 'team@phalcon.io'], $entity));
        $this->assertSame(['email' => 'team@phalcon.io'], (array) $entity);
    }

    /**
     * Two elements that use the name of each other.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidDifferentNameSwapped(): void
    {
        $entity = new stdClass();
        $form   = new Form();
        $form->add((new Text('one', ['name' => 'two']))->addValidator(new PresenceOf()));
        $form->add((new Text('two', ['name' => 'one']))->addValidator(new PresenceOf()));

        $this->assertFalse($form->isValid(['one' => 'x', 'two' => ''], $entity));
        $this->assertCount(1, $form->getMessages());
        $this->assertCount(1, $form->getMessagesFor('one'));
        $this->assertSame(['one' => 'x', 'two' => ''], (array) $entity);
    }

    /**
     * A request with the two names: only the name attribute is used.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('differentNameProvider')]
    public function testFormsFormIsValidDifferentNameTwoKeys(bool $setting, object | null $entity): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $entity   = null === $entity ? new stdClass() : clone $entity;
        $expected = $entity->user_email ?? null;
        $form     = $this->getFormWithDifferentName();

        $data = ['email' => 'not an email', 'user_email' => 'team@phalcon.io'];
        $this->assertFalse($form->isValid($data, $entity));
        $this->assertSame($expected, $entity->user_email ?? null);

        $data = ['user_email' => 'not an email', 'email' => 'team@phalcon.io'];
        $this->assertTrue($form->isValid($data, $entity));
        $this->assertSame('team@phalcon.io', $entity->email);
        $this->assertSame($expected, $entity->user_email ?? null);
    }

    /**
     * The value of the form is the one that the validators got
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidDifferentNameValue(): void
    {
        $form = $this->getFormWithDifferentName();
        $data = ['email' => 'team@phalcon.io', 'user_email' => 'not an email'];

        $this->assertTrue($form->isValid($data));
        $this->assertSame('team@phalcon.io', $form->getValue('user_email'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormIsValidDifferentNameWithBrackets(): void
    {
        $form = new Form();
        $form->add((new Text('roles', ['name' => 'roles[]']))->addValidator(new PresenceOf()));

        $this->assertTrue($form->isValid(['roles' => ['admin']]));
        $this->assertFalse($form->isValid([]));
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     */
    public function testFormsFormIsValidInvalidEntity(): void
    {
        $form = new Form();
        $form->add(new Text('name'));

        $this->expectException(InvalidEntity::class);
        $this->expectExceptionMessage('The base entity is not valid');

        $form->isValid(['name' => 'one'], 'Invoices');
    }

    /**
     * Tests that isValid() uses the entity of the form if the entity parameter
     * is not an object.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testFormsFormIsValidInvalidEntityUsesStoredEntity(): void
    {
        $entity       = new stdClass();
        $entity->name = null;

        $form = new Form($entity);
        $form->add(new Text('name'));

        $this->assertTrue($form->isValid(['name' => 'one'], 'Invoices'));
        $this->assertSame('one', $entity->name);
    }

    /**
     * Tests that isValid() ignores the entity of the form if it is not an
     * object.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17868
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testFormsFormIsValidInvalidStoredEntity(): void
    {
        $form = new Form();
        $form->add(new Text('name'));
        $form->setEntity('Invoices');

        $this->assertTrue($form->isValid(['name' => 'one']));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormIsValidNoElementsReturnsTrue(): void
    {
        $form   = new Form();
        $actual = $form->isValid([]);
        $this->assertTrue($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('bindOnlyElementsProvider')]
    public function testFormsFormIsValidWhitelist(bool $setting): void
    {
        Settings::set('form.bind_only_elements', $setting);

        $data = ['name' => 'new', 'role' => 'admin'];
        $form = new Form();
        $form->add((new Text('name'))->addValidator(new PresenceOf()));
        $form->add((new Text('role'))->addValidator(new PresenceOf()));

        $entity = (object) ['name' => 'old', 'role' => 'user'];
        $this->assertTrue($form->isValid($data, $entity, ['name']));
        $this->assertSame(['name' => 'new', 'role' => 'user'], (array) $entity);

        $entity = (object) ['name' => 'old', 'role' => 'user'];
        $form->setWhitelist(['role']);
        $this->assertTrue($form->isValid($data, $entity));
        $this->assertSame(['name' => 'old', 'role' => 'admin'], (array) $entity);
    }

    /**
     * Tests that isValid() without parameters uses the entity stored at
     * construction time and that allowEmpty=[null,''] skips validation for
     * null and empty-string values even when the form is bound to an entity
     * whose property is null.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/15491
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-22
     */
    public function testFormsFormIsValidWithBoundEntityAndAllowEmptyArray(): void
    {
        $entity       = new stdClass();
        $entity->name = null;

        $validator = new Alnum(['allowEmpty' => [null, '']]);
        $form      = new Form($entity);
        $form->add((new Text('name'))->addValidators([$validator]));

        // null value → in allowEmpty list → skip validator → passes
        $this->assertTrue($form->isValid(['name' => null]));

        // empty string → in allowEmpty list → skip validator → passes
        $this->assertTrue($form->isValid(['name' => '']));

        // valid value → not in allowEmpty list → validator runs → passes
        $this->assertTrue($form->isValid(['name' => 'Acme']));

        // '0' → NOT in [null,''] → validator runs → Alnum passes '0'
        $this->assertTrue($form->isValid(['name' => '0']));
    }

    /**
     * Tests that isValid($data) without an entity parameter uses the entity
     * stored at construction time.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/15491
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-04-22
     */
    public function testFormsFormIsValidWithDataUsesStoredEntity(): void
    {
        $entity       = new stdClass();
        $entity->name = null;

        $validator = new Alnum(['allowEmpty' => [null, '']]);
        $form      = new Form($entity);
        $form->add((new Text('name'))->addValidators([$validator]));

        // Pass data only, no entity → stored $entity should be used automatically
        $this->assertTrue($form->isValid(['name' => null]));
        $this->assertTrue($form->isValid(['name' => '']));
    }

    /**
     * Tests that isValid() with an entity and submitted data containing a
     * numeric (integer) key does not emit a camelize() warning, validates
     * normally and ignores the numeric key when binding to the entity.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17173
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-06-15
     */
    public function testFormsFormIsValidWithEntityAndNumericDataKey(): void
    {
        $form = new Form();
        $name = new Text('name');
        $name->addValidator(
            new PresenceOf(['message' => 'The name is required'])
        );
        $form->add($name);

        $input = [
            0      => 'hacked',
            'name' => 'John',
        ];
        $entity = new stdClass();

        $warnings = [];
        set_error_handler(
            static function (int $number, string $message) use (&$warnings): bool {
                $warnings[] = $message;

                return true;
            },
            E_WARNING | E_USER_WARNING
        );

        try {
            $result = $form->isValid($input, $entity);
        } finally {
            restore_error_handler();
        }

        $this->assertSame([], $warnings);
        $this->assertTrue($result);
        $this->assertObjectNotHasProperty('0', $entity);
        $this->assertEquals('John', $entity->name);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/13149
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testFormsFormRemoveIsValidCancelOnFail(): void
    {
        $form = new ValidationForm();

        $data = [
            'fullname' => '',
            'email'    => '',
            'subject'  => '',
            'message'  => '',
        ];

        $actual = $form->isValid($data);
        $this->assertFalse($actual);

        /**
         * 6 validators in total
         */
        $messages = $form->getMessages();
        $this->assertCount(4, $messages);

        $data = [
            'fullname' => '',
            'email'    => 'team@phalcon.io',
            'subject'  => 'Some subject',
            'message'  => 'Some message',
        ];

        $actual = $form->isValid($data);
        $this->assertFalse($actual);

        $messages = $form->getMessages();
        $this->assertCount(1, $messages);

        $expected = new Messages(
            [
                new Message(
                    'your fullname is required',
                    'fullname',
                    PresenceOf::class
                ),
            ]
        );

        $this->assertEquals($expected, $messages);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/11500
     * @author Mohamad Rostami <rostami@outlook.com>
     */
    public function testMergeValidators(): void
    {
        $telephone = new Text('telephone');
        $telephone->addValidators(
            [
                new PresenceOf(
                    [
                        'message' => 'The telephone is required',
                    ]
                ),
            ]
        );

        $customValidation = new Validation();
        $customValidation->add(
            'telephone',
            new Regex(
                [
                    'pattern' => '/\+44 [0-9]+ [0-9]+/',
                    'message' => 'The telephone has an invalid format',
                ]
            )
        );

        $form = new Form();

        $address = new Text('address');

        $form->add($telephone);
        $form->add($address);

        $form->setValidation($customValidation);

        $this->assertFalse(
            $form->isValid(
                [
                    'address' => 'hello',
                ]
            )
        );

        $this->assertTrue(
            $form->get('telephone')->hasMessages()
        );

        $this->assertFalse(
            $form->get('address')->hasMessages()
        );


        $expected = new Messages(
            [
                new Message(
                    'The telephone has an invalid format',
                    'telephone',
                    Regex::class,
                    0
                ),
                new Message(
                    'The telephone is required',
                    'telephone',
                    PresenceOf::class,
                    0
                ),
            ]
        );

        $this->assertEquals(
            $expected,
            $form->get('telephone')->getMessages()
        );


        $expected = $form->getMessages();

        $this->assertEquals(
            $expected,
            $form->get('telephone')->getMessages()
        );


        $expected = new Messages();

        $this->assertEquals(
            $expected,
            $form->get('address')->getMessages()
        );
    }

    private function getEntity(): object
    {
        return new class () {
            public string | null $name = null;
            public string $role = 'user';
            private string $secret = 'secret';

            public function readSecret(): string
            {
                return $this->secret;
            }
        };
    }

    private function getFormWithDifferentName(): Form
    {
        $form = new Form();
        $form->add(
            (new Text('user_email', ['name' => 'email']))
                ->addValidator(new PresenceOf(['cancelOnFail' => true]))
                ->addValidator(new Email(['allowEmpty' => true]))
        );

        return $form;
    }
}
