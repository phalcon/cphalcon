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

namespace Phalcon\Tests\Unit\Image\Adapter\Gd;

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Image\Fake\GdTrait;
use Phalcon\Tests\Unit\Image\Fake\RotateAdapter;
use PHPUnit\Framework\Attributes\DataProvider;

use const PHP_INT_MAX;
use const PHP_INT_MIN;

final class RotateDegreesTest extends AbstractUnitTestCase
{
    use GdTrait;

    /**
     * @return array<array{int, int}>
     */
    public static function getDegrees(): array
    {
        return [
            [0, 0],
            [45, 45],
            [180, 180],
            [181, -179],
            [359, -1],
            [360, 0],
            [540, 180],
            [541, -179],
            [-45, -45],
            [-180, -180],
            [-181, 179],
            [-359, 1],
            [-360, 0],
            [-540, -180],
            [-541, 179],
            [PHP_INT_MAX, 7],
            [PHP_INT_MIN, -8],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('getDegrees')]
    public function testImageAdapterGdRotateDegrees(int $degrees, int $expected): void
    {
        $image = new RotateAdapter('', 1, 1);
        $image->rotate($degrees);

        $this->assertSame($expected, $image->degrees);
    }
}
