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

namespace Phalcon\Tests\Unit\Translate\Interpolator\AssociativeArray;

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Translate\Interpolator\AssociativeArray;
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
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateInterpolatorAssociativearrayReplacePlaceholders(): void
    {

        $interpolator = new AssociativeArray();

        $stringFrom = 'Hello, %fname% %mname% %lname%!';

        $actual = $interpolator->replacePlaceholders($stringFrom, ['fname' => 'John',
                                                                   'lname' => 'Doe',
                                                                   'mname' => 'D.',]);

        $this->assertSame('Hello, John D. Doe!', $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateInterpolatorAssociativearrayReplacePlaceholdersWithNoPlaceholders(): void
    {
        $interpolator = new AssociativeArray();

        $source   = 'Hello, %fname% %mname% %lname%!';
        $expected = $source;
        $actual   = $interpolator->replacePlaceholders($source, []);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17918
     */
    #[DataProvider('getValues')]
    public function testTranslateInterpolatorAssociativearrayReplacePlaceholdersValues(
        mixed $value,
        string $expected
    ): void {
        $actual = (new AssociativeArray())->replacePlaceholders('[%value%]', ['value' => $value]);
        $this->assertSame($expected, $actual);
    }
}
