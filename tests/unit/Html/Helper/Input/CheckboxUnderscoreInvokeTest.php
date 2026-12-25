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

namespace Phalcon\Tests\Unit\Html\Helper\Input;

use Phalcon\Html\Escaper;
use Phalcon\Html\Helper\Doctype;
use Phalcon\Html\Helper\Input\Checkbox;
use Phalcon\Html\Helper\Input\Radio;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class CheckboxUnderscoreInvokeTest extends AbstractUnitTestCase
{
    public static function getExamples(string $type): array
    {
        return [
            [
                'x_name',
                null,
                [],
                null,
                '<input type="'
                . $type
                . '" id="x_name" name="x_name">',
                '<input type="'
                . $type
                . '" id="x_name" name="x_name" />',
            ],
            [
                'x_name',
                null,
                [],
                [],
                '<label for="x_name"><input type="'
                . $type
                . '" id="x_name" name="x_name"></label>',
                '<label for="x_name"><input type="'
                . $type
                . '" id="x_name" name="x_name" /></label>',
            ],
            [
                'x_name',
                null,
                [
                    'id' => 'x_id',
                ],
                [],
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name"></label>',
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name" /></label>',
            ],
            [
                'x_name',
                null,
                [
                    'id' => 'x_id',
                ],
                [
                    "text" => "some text",
                ],
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name">some text</label>',
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name" />some text</label>',
            ],
            [
                'x_name',
                null,
                [
                    'id'        => 'x_id',
                    'unchecked' => 'no',
                ],
                [
                    "text" => "some text",
                ],
                '<input type="hidden" name="x_name" value="no">' .
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name">some text</label>',
                '<input type="hidden" name="x_name" value="no" />' .
                '<label for="x_id"><input type="'
                . $type
                . '" id="x_id" name="x_name" />some text</label>',
            ],
            [
                'x_name',
                "yes",
                [
                    'id'        => 'x_id',
                    'unchecked' => 'no',
                    'checked'   => 'yes',
                ],
                [
                    "text" => "some text",
                ],
                '<input type="hidden" name="x_name" value="no">' .
                '<label for="x_id">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="yes" checked="checked">some text</label>',
                '<input type="hidden" name="x_name" value="no" />' .
                '<label for="x_id">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="yes" checked="checked" />some text</label>',
            ],
            [
                'x_name',
                "yes",
                [
                    'id' => 'x_id',
                ],
                [
                    "text" => "some text",
                ],
                '<label for="x_id">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="yes">some text</label>',
                '<label for="x_id">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="yes" />some text</label>',
            ],
            [
                'x_name',
                '',
                [
                    'id'      => 'x_id',
                    'checked' => '',
                ],
                null,
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="" checked="checked">',
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="" checked="checked" />',
            ],
            [
                'x_name',
                '1',
                [
                    'id'        => 'x_id',
                    'unchecked' => '0',
                ],
                null,
                '<input type="hidden" name="x_name" value="0">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1">',
                '<input type="hidden" name="x_name" value="0" />' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1" />',
            ],
            [
                'x_name',
                '1',
                [
                    'id'        => 'x_id',
                    'unchecked' => 0,
                ],
                null,
                '<input type="hidden" name="x_name" value="0">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1">',
                '<input type="hidden" name="x_name" value="0" />' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1" />',
            ],
            [
                'x_name',
                '1',
                [
                    'id'        => 'x_id',
                    'unchecked' => '',
                ],
                null,
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1">',
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1" />',
            ],
            [
                'x_name',
                '1',
                [
                    'id'        => 'x_id',
                    'unchecked' => '0',
                    'disabled'  => 'disabled',
                    'form'      => 'x_form',
                ],
                null,
                '<input type="hidden" name="x_name" value="0" disabled="disabled" form="x_form">' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1" disabled="disabled" form="x_form">',
                '<input type="hidden" name="x_name" value="0" disabled="disabled" form="x_form" />' .
                '<input type="'
                . $type
                . '" id="x_id" name="x_name" value="1" disabled="disabled" form="x_form" />',
            ],
        ];
    }

    public static function getExamplesCheckbox(): array
    {
        return self::getExamples('checkbox');
    }

    public static function getExamplesRadio(): array
    {
        return self::getExamples('radio');
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     * @issue        https://github.com/phalcon/cphalcon/issues/17857
     */
    #[DataProvider('getExamplesCheckbox')]
    public function testHtmlHelperInputCheckboxUnderscoreInvoke(
        string $name,
        mixed $value,
        array $attributes,
        ?array $label,
        string $render,
        string $renderXhtml
    ): void {
        $escaper = new Escaper();
        $doctype = new Doctype();
        $helper  = new Checkbox($escaper, $doctype);

        $result = $helper($name, $value, $attributes);

        if (null !== $label) {
            $result->label($label);
        }

        $expected = $render;
        $actual   = (string) $result;
        $this->assertSame($expected, $actual);

        $doctype(Doctype::XHTML5);
        $result = $helper($name, $value, $attributes);

        if (null !== $label) {
            $result->label($label);
        }

        $expected = $renderXhtml;
        $actual   = (string) $result;
        $this->assertSame($expected, $actual);
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     * @issue        https://github.com/phalcon/cphalcon/issues/17857
     */
    #[DataProvider('getExamplesRadio')]
    public function testHtmlHelperInputRadioUnderscoreInvoke(
        string $name,
        mixed $value,
        array $attributes,
        ?array $label,
        string $render,
        string $renderXhtml
    ): void {
        $escaper = new Escaper();
        $doctype = new Doctype();
        $helper  = new Radio($escaper, $doctype);

        $result = $helper($name, $value, $attributes);

        if (null !== $label) {
            $result->label($label);
        }

        $expected = $render;
        $actual   = (string) $result;
        $this->assertSame($expected, $actual);

        $doctype(Doctype::XHTML5);
        $result = $helper($name, $value, $attributes);

        if (null !== $label) {
            $result->label($label);
        }

        $expected = $renderXhtml;
        $actual   = (string) $result;
        $this->assertSame($expected, $actual);
    }

    public function testLabelTextIsEscaped(): void
    {
        $checkbox = new Checkbox(new Escaper());

        $html = (string) $checkbox('agree', '1', [])
            ->label(['text' => '<script>alert(1)</script>']);

        $this->assertStringNotContainsString('<script>', $html);
    }

    public function testRadioLabelTextIsEscaped(): void
    {
        $radio = new Radio(new Escaper());

        $html = (string) $radio('agree', '1', [])
            ->label(['text' => '<script>alert(1)</script>']);

        $this->assertStringNotContainsString('<script>', $html);
        $this->assertStringContainsString(
            '&lt;script&gt;alert(1)&lt;/script&gt;',
            $html
        );
    }
}
