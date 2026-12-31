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

namespace Phalcon\Tests\Unit\Filter\Validation\Validator\File;

use Phalcon\Filter\Validation\Validator\File\Size\Max;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class GetFileSizeInBytesTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{0: string, 1: float}>
     */
    public static function getExamples(): array
    {
        return [
            'no unit' => ['512', 512.0],
            'B'       => ['512B', 512.0],
            'b'       => ['512b', 512.0],
            'K'       => ['2K', 2048.0],
            'k'       => ['2k', 2048.0],
            'MB'      => ['2MB', 2097152.0],
            'mb'      => ['2mb', 2097152.0],
            'Mb'      => ['2.5Mb', 2621440.0],
            'g'       => ['1g', 1073741824.0],
            'tb'      => ['1tb', 1099511627776.0],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17899
     */
    #[DataProvider('getExamples')]
    public function testFilterValidationValidatorFileGetFileSizeInBytes(
        string $size,
        float $expected
    ): void {
        $validator = new Max(['size' => $size]);

        $actual = $validator->getFileSizeInBytes($size);
        $this->assertSame($expected, $actual);
    }
}
