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
use Phalcon\Forms\Element\Hidden;
use Phalcon\Forms\Element\Radio;
use Phalcon\Forms\Element\Select;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Form;
use Phalcon\Html\Escaper;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Forms\Fake\FakeFormCustomValue;
use PHPUnit\Framework\Attributes\BackupGlobals;
use PHPUnit\Framework\Attributes\DataProvider;

/**
 * Class GetValueTest extends AbstractUnitTestCase
 */
#[BackupGlobals(true)]
final class GetValueTest extends AbstractUnitTestCase
{
    /**
     * @return array<int, array<int, string>>
     */
    public static function getTagFactoryNames(): array
    {
        return [
            ['tagFactory'],
            ['tagfactory'],
            ['TAGFACTORY'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormGetValueCustomValueMethod(): void
    {
        $form = new FakeFormCustomValue();
        $form->add(new Text('username'));

        $actual = $form->getValue('username');
        $this->assertSame('custom-username', $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormGetValueDifferentName(): void
    {
        $form = new Form();
        $form->add((new Text('user_email', ['name' => 'email']))->setDefault('default'));

        $_POST = ['user_email' => 'post, element'];
        $this->assertSame('default', $form->getValue('user_email'));

        $_POST['email'] = 'post, attribute';
        $this->assertSame('post, attribute', $form->getValue('user_email'));

        $form->bind(['user_email' => 'data, element', 'email' => 'data, attribute']);
        $this->assertSame('data, attribute', $form->getValue('user_email'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsFormGetValueForbiddenNameReturnsNull(): void
    {
        $form = new Form();
        $form->add(new Text('action'));

        $actual = $form->getValue('action');
        $this->assertNull($actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17727
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-04
     */
    #[DataProvider('getTagFactoryNames')]
    public function testFormsFormGetValueForbiddenTagFactoryReturnsNull(string $name): void
    {
        $form = new Form();
        $form->setTagFactory(new TagLocator(new Escaper()));

        $actual = $form->getValue($name);
        $this->assertNull($actual);
    }

    /**
     * An input element has one value, a select element can have a list
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormGetValueList(): void
    {
        $check  = (new Check('role', ['name' => 'roles[]']))->setDefault('admin');
        $select = new Select('groups', ['one' => '1', 'two' => '2'], ['name' => 'group_list[]']);
        $form   = new Form();
        $form->setTagFactory(new TagLocator(new Escaper()));
        $form->add($check);
        $form->add($select);

        $form->bind(['roles' => ['admin', 'user'], 'group_list' => ['two']]);

        $this->assertSame(['admin', 'user'], $form->getValue('role'));
        $this->assertSame(['two'], $form->getValue('groups'));
        $this->assertStringContainsString('value="admin"', $check->render());
        $this->assertStringContainsString('selected="selected" value="two"', $select->render());
    }

    /**
     * The submitted value of a group is not the value of each of its elements
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFormsFormGetValueSameName(): void
    {
        $form = new Form();
        $form->add((new Radio('small', ['name' => 'size']))->setDefault('s'));
        $form->add((new Radio('large', ['name' => 'size']))->setDefault('l'));
        $form->add((new Hidden('news_no', ['name' => 'news']))->setDefault('0'));
        $form->add((new Check('news_yes', ['name' => 'news']))->setDefault('1'));

        $expected = ['small' => 's', 'large' => 'l', 'news_no' => '0', 'news_yes' => '1'];
        $values   = fn () => array_map(fn ($element) => $element->getValue(), $form->getElements());
        $this->assertSame($expected, $values());

        $_POST = ['size' => 'l', 'news' => '1', 'small' => 'other'];
        $this->assertSame($expected, $values());

        $form->bind(['size' => 'l', 'news' => '1', 'small' => 'other']);
        $this->assertSame($expected, $values());
    }
}
