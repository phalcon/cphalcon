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

namespace Phalcon\Tests\Unit\Forms\Element;

use Phalcon\Di\Di;
use Phalcon\Forms\Element\CheckGroup;
use Phalcon\Forms\Element\RadioGroup;
use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Exception;
use Phalcon\Forms\Form;
use Phalcon\Html\Escaper;
use Phalcon\Html\Helper\Input\CheckboxGroup;
use Phalcon\Html\Helper\Input\Generic;
use Phalcon\Html\Helper\Input\RadioGroup as RadioGroupHelper;
use Phalcon\Html\Helper\Label;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;
use Phalcon\Tests\Unit\Html\Fake\FakeTagLocator;

use function sprintf;
use function uniqid;

final class GetSetTagFactoryTest extends AbstractUnitTestCase
{
    use DiTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2024-01-01
     */
    public function testFormsElementGetLocalTagFactoryThrowsWhenNotResolvable(): void
    {
        Di::reset();

        $name    = uniqid();
        $element = new Text($name);

        $this->expectException(Exception::class);

        $element->render();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-12-30
     */
    public function testFormsElementGetSetTagFactory(): void
    {
        $escaper       = new Escaper();
        $tagFactoryOne = new TagLocator($escaper);

        $name    = uniqid();
        $element = new Text($name);

        /**
         * Initial
         */
        $actual = $element->getTagFactory();
        $this->assertNull($actual);

        $element->setTagFactory($tagFactoryOne);

        $expected = $tagFactoryOne;
        $actual   = $element->getTagFactory();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-12-30
     */
    public function testFormsElementGetSetTagFactoryFromDi(): void
    {
        $this->setNewFactoryDefault();

        $tagFactoryOne = $this->container->get("tag");

        $name    = uniqid();
        $element = new Text($name);

        /**
         * Initial
         */
        $actual = $element->getTagFactory();
        $this->assertNull($actual);

        /**
         * From DI
         */
        $expected = sprintf('<input type="text" id="%s" name="%s">', $name, $name);
        $actual   = $element->render();
        $this->assertSame($expected, $actual);

        $expected = $tagFactoryOne;
        $actual   = $element->getTagFactory();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-12-30
     */
    public function testFormsElementGetSetTagFactoryFromElement(): void
    {
        $escaper       = new Escaper();
        $tagFactoryOne = new TagLocator($escaper);

        $form = new Form();
        $form->setTagFactory($tagFactoryOne);

        $name    = uniqid();
        $element = new Text($name);

        /**
         * Initial
         */
        $actual = $element->getTagFactory();
        $this->assertNull($actual);

        $element->setForm($form);

        $expected = sprintf('<input type="text" id="%s" name="%s">', $name, $name);
        $actual   = $element->render();
        $this->assertSame($expected, $actual);

        /**
         * From form
         */
        $expected = $tagFactoryOne;
        $actual   = $element->getTagFactory();
        $this->assertSame($expected, $actual);
    }

    /**
     * The elements use only the methods of the contract
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFormsElementGetSetTagFactoryLocatorContract(): void
    {
        $escaper = new Escaper();
        $locator = new FakeTagLocator(
            [
                'inputCheckboxGroup' => new CheckboxGroup($escaper),
                'inputRadioGroup'    => new RadioGroupHelper($escaper),
                'inputText'          => new Generic($escaper),
                'label'              => new Label($escaper),
            ]
        );

        $text = new Text('name');
        $text->setTagFactory($locator);

        $this->assertSame($locator, $text->getTagFactory());
        $this->assertSame(
            '<input type="text" id="name" name="name" value="one">',
            $text->render(['value' => 'one'])
        );
        $this->assertSame('<label for="name">name</label>', $text->label());

        $checks = new CheckGroup('colors', ['r' => 'Red']);
        $checks->setTagFactory($locator);

        $this->assertStringContainsString('type="checkbox"', $checks->render());

        $radios = new RadioGroup('colors', ['r' => 'Red']);
        $radios->setTagFactory($locator);

        $this->assertStringContainsString('type="radio"', $radios->render());
    }

    /**
     * The elements call the helpers with the PHP weak type rules, the same
     * as cphalcon.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFormsElementGetSetTagFactoryWeakModeHelpers(): void
    {
        $locator = new FakeTagLocator(
            [
                'inputText' => new class {
                    public function __invoke(string $name, int $value): string
                    {
                        return $name . ':' . ($value * 2);
                    }
                },
                'label'     => new class {
                    public function __invoke(string $label): string
                    {
                        return $label;
                    }
                },
            ]
        );

        $text = new Text('name', ['id' => 5]);
        $text->setTagFactory($locator);

        $this->assertSame('name:10', $text->render(['value' => '5']));
        $this->assertSame('5', $text->label());
    }
}
