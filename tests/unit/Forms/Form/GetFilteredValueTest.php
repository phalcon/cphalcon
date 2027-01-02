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

use Phalcon\Forms\Element\CheckGroup;
use Phalcon\Forms\Element\Radio;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Form;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;
use stdClass;

/**
 * Class GetFilteredValueTest extends AbstractUnitTestCase
 */
final class GetFilteredValueTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
    }

    public function tearDown(): void
    {
        $_POST = [];

        parent::tearDown();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueDefault(): void
    {
        $form = new Form();
        $form->add((new Text('name'))->setFilters(['upper'])->setDefault('test'));

        $this->assertSame('test', $form->getFilteredValue('name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueDifferentName(): void
    {
        $form = new Form();
        $form->add((new Text('firstName', ['name' => 'first']))->setFilters(['upper']));

        $form->bind(['first' => 'one']);
        $this->assertSame('ONE', $form->getFilteredValue('firstName'));

        $form->bind(['firstName' => 'two']);
        $this->assertNull($form->getFilteredValue('firstName'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueDifferentNameFromPost(): void
    {
        $_POST = ['first' => 'one', 'firstName' => 'two'];

        $form = new Form();
        $form->add((new Text('firstName', ['name' => 'first']))->setFilters(['upper']));
        $this->assertSame('ONE', $form->getFilteredValue('firstName'));

        $_POST = ['firstName' => 'two'];
        $this->assertNull($form->getFilteredValue('firstName'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueDifferentNameWithBrackets(): void
    {
        $form = new Form();
        $form->add((new CheckGroup('roles'))->setFilters(['upper']));
        $form->bind(['roles' => ['admin', 'user']]);

        $this->assertSame(['ADMIN', 'USER'], $form->getFilteredValue('roles[]'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueFilterGivesNull(): void
    {
        $this->container->getShared('filter')->set('nothing', fn () => null);

        $form = new Form();
        $form->add((new Text('name'))->setFilters(['nothing']));

        $form->bind(['name' => 'test']);
        $_POST = ['name' => 'other'];

        $this->assertNull($form->getFilteredValue('name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueFilterRunsOnce(): void
    {
        $calls = 0;
        $this->container->getShared('filter')->set(
            'count',
            function (string $value) use (&$calls): string {
                $calls++;

                return $value;
            }
        );

        $form = new Form();
        $form->add((new Text('name'))->setFilters(['count']));
        $form->bind(['name' => 'test']);

        $this->assertSame('test', $form->getFilteredValue('name'));
        $this->assertSame(1, $calls);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueNoValue(): void
    {
        $form = new Form();
        $form->add((new Text('name'))->setFilters(['upper']));

        $this->assertNull($form->getFilteredValue('name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueFromPost(): void
    {
        $_POST = ['name' => 'test', 'other' => 'test', 'unknown' => 'test'];

        $form = new Form();
        $form->add((new Text('name'))->setFilters(['upper']));
        $form->add(new Text('other'));

        $this->assertSame('TEST', $form->getFilteredValue('name'));
        $this->assertSame('test', $form->getFilteredValue('other'));
        $this->assertSame('test', $form->getFilteredValue('unknown'));
        $this->assertSame('test', $form->getValue('name'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueFromPostNotInWhitelist(): void
    {
        $_POST = ['name' => 'test', 'other' => 'test'];

        $form = new Form();
        $form->add((new Text('name'))->setFilters(['upper']));
        $form->add(new Text('other'));
        $form->bind($_POST, null, ['other']);

        $this->assertSame('TEST', $form->getFilteredValue('name'));
    }

    /**
     * The submitted value of a group is not the value of each of its elements
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testGetFilteredValueSameName(): void
    {
        $form = new Form();
        $form->add((new Radio('small', ['name' => 'size']))->setDefault('s')->setFilters(['upper']));
        $form->add((new Radio('large', ['name' => 'size']))->setDefault('l')->setFilters(['upper']));

        $_POST = ['size' => 'l', 'small' => 'other'];
        $this->assertSame('s', $form->getFilteredValue('small'));

        $form->bind($_POST);
        $this->assertSame('s', $form->getFilteredValue('small'));
        $this->assertSame('l', $form->getFilteredValue('large'));
    }

    public function testGetFilteredValueWithEntity(): void
    {
        $entity = new stdClass();
        $data   = ['firstName' => ' test '];

        $form = $this->getForm($data, $entity);

        $expected = $data['firstName'];
        $actual   = $form->getValue("firstName");
        $this->assertSame($expected, $actual);

        $expected = "TEST";
        $actual   = $form->getFilteredValue("firstName");
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-11-03
     */
    public function testGetFilteredValueWithoutEntity(): void
    {
        $data = ['firstName' => ' test '];
        $form = $this->getForm($data);

        $expected = $data['firstName'];
        $actual   = $form->getValue("firstName");
        $this->assertSame($expected, $actual);

        $expected = "TEST";
        $actual   = $form->getFilteredValue("firstName");
        $this->assertSame($expected, $actual);
    }

    private function getForm(array $data, $entity = null): Form
    {
        $form         = new Form();
        $firstNameTag = new Text('firstName');
        $form->add(
            $firstNameTag->setFilters([
                'upper',
                'regex' => ["/^\s+|\s+$|\s+(?=\s)/", ''],
            ])->setLabel('Firstname')
        );

        $form->isValid($data, $entity);

        return $form;
    }
}
