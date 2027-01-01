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

namespace Phalcon\Tests\Unit\Translate\Interpolator\IndexedArray;

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Translate\Interpolator\IndexedArray;
use PHPUnit\Framework\Attributes\DataProvider;

final class ReplacePlaceholdersTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{mixed, string}>
     */
    public static function getValues(): array
    {
        $stringable = new class {
            public function __toString(): string
            {
                return 'Ann';
            }
        };

        return [
            'string'     => ['Ann', '[Ann]'],
            'int'        => [8, '[8]'],
            'float'      => [1.5, '[1.5]'],
            'bool'       => [true, '[1]'],
            'null'       => [null, '[]'],
            'stringable' => [$stringable, '[Ann]'],
        ];
    }

    /**
     * @return array<string, array{string}>
     */
    public static function largeWidths(): array
    {
        return [
            'width'                         => ['%1000s'],
            'argument number'               => ['%1$1000s'],
            'alignment'                     => ['%-1000s'],
            'sign'                          => ['%+1000d'],
            'space'                         => ['% 1000d'],
            'zero'                          => ['%01000d'],
            'own character'                 => ["%'x1000s"],
            'percent sign as own character' => ["%'%1000s"],
            'line break as own character'   => ["%'\n1000s"],
            'second specifier'              => ['%s %1000s'],
            'after a percent sign'          => ['%%%1000s'],
            'after a short specifier'       => ['%5%%1000s'],
            'after a precision'             => ['%.5%%1000s'],
            'from a value'                  => ['%*d'],
            'from a value with a number'    => ['%1$*2$d'],
        ];
    }

    /**
     * @return array<string, array{string, string}>
     */
    public static function usualFormats(): array
    {
        return [
            'text'                      => ['Hello, %s %s!', 'Hello, 12 34!'],
            'argument number'           => ['%2$s %1$s', '34 12'],
            'width'                     => ['%5d|%-5d|%05d', '   12|34   |00005'],
            'own character'             => ["%'*5d", '***12'],
            'precision'                 => ['%.2f', '12.00'],
            'precision from a value'    => ['%1$.*3$f', '12.00000'],
            'percent sign and a number' => ['%d%%2026', '12%2026'],
            'number after a specifier'  => ['%d2026 %ld2026', '122026 342026'],
            'largest width'             => ['%999d', str_repeat(' ', 997) . '12'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholders(): void
    {

        $interpolator = new IndexedArray();

        $actual = $interpolator->replacePlaceholders('Hello, %s %s %s!', ['John',
                                                                          'D.',
                                                                          'Doe',]);

        $this->assertSame('Hello, John D. Doe!', $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17932
     */
    #[DataProvider('largeWidths')]
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholdersWithLargeWidth(
        string $translation
    ): void {
        $interpolator = new IndexedArray();

        $expected = $translation;
        $actual   = $interpolator->replacePlaceholders($translation, [12, 1000, 56]);
        $this->assertSame($expected, $actual);
    }

    /**
     * A translation whose format specifiers do not match the given arguments
     * must not raise a ValueError (CWE-134); it is returned unchanged.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-25
     */
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholdersWithMismatchedFormat(): void
    {
        $interpolator = new IndexedArray();

        $expected = '%9$s';
        $actual   = $interpolator->replacePlaceholders('%9$s', ['only-one']);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholdersWithNoPlaceholders(): void
    {

        $interpolator = new IndexedArray();

        $source   = 'Hello, %s %s %s!';
        $expected = $source;
        $actual   = $interpolator->replacePlaceholders('Hello, %s %s %s!', []);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17932
     */
    #[DataProvider('usualFormats')]
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholdersWithUsualFormats(
        string $translation,
        string $expected
    ): void {
        $interpolator = new IndexedArray();

        $actual = $interpolator->replacePlaceholders($translation, [12, 34, 5]);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17918
     */
    #[DataProvider('getValues')]
    public function testTranslateInterpolatorIndexedarrayReplacePlaceholdersValues(
        mixed $value,
        string $expected
    ): void {
        $actual = (new IndexedArray())->replacePlaceholders('[%s]', [$value]);
        $this->assertSame($expected, $actual);
    }
}
