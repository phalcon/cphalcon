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

namespace Phalcon\Tests\Unit\Image\Adapter\Imagick;

use Imagick as ImagickNative;
use Phalcon\Image\Adapter\AbstractAdapter;
use Phalcon\Image\Adapter\Imagick;
use Phalcon\Image\Exceptions\ImageTooLarge;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Unit\Image\Fake\ImagickTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use ReflectionProperty;

use function count;
use function uniqid;
use function unlink;

final class MaxPixelsTest extends AbstractUnitTestCase
{
    use ImagickTrait;

    /**
     * The sizes of the frames, the size of the page of each frame, the format,
     * and the number of the pixels
     *
     * @return array<string, array{list<array{int, int}>, array{int, int}, string, int}>
     */
    public static function getFrames(): array
    {
        return [
            'small frames on a large screen' => [[[1, 1], [1, 1], [1, 1]], [50, 40], 'gif', 6000],
            'one small frame'                => [[[1, 1]], [50, 40], 'gif', 2000],
            'small last page'                => [[[30, 20], [1, 1]], [0, 0], 'tiff', 601],
            'large last page'                => [[[1, 1], [30, 20]], [0, 0], 'tiff', 601],
            'not a GIF, so no large screen'  => [[[10, 10]], [50, 40], 'png', 100],
        ];
    }

    /**
     * A generous default still loads normal images.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-24
     */
    public function testImageAdapterImagickMaxPixelsAllowsNormalImage(): void
    {
        $source = Talon::settings()->supportPath('assets/images/example-jpg.jpg');
        $source = str_replace('/', DIRECTORY_SEPARATOR, $source);

        $image = new Imagick($source);

        $this->assertInstanceOf(Imagick::class, $image);
    }

    /**
     * Without an explicit limit the adapter falls back to the default cap
     * instead of leaving the check disabled (CWE-409).
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-25
     */
    public function testImageAdapterImagickMaxPixelsFallsBackToDefault(): void
    {
        $source = Talon::settings()->supportPath('assets/images/example-jpg.jpg');
        $source = str_replace('/', DIRECTORY_SEPARATOR, $source);

        $image = new Imagick($source);

        $this->assertSame(
            AbstractAdapter::DEFAULT_MAX_PIXELS,
            $this->getMaxPixels($image)
        );
    }

    /**
     * A zero limit also falls back to the default cap (CWE-409).
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-25
     */
    public function testImageAdapterImagickMaxPixelsFallsBackToDefaultOnZero(): void
    {
        $source = Talon::settings()->supportPath('assets/images/example-jpg.jpg');
        $source = str_replace('/', DIRECTORY_SEPARATOR, $source);

        $image = new Imagick($source, null, null, 0);

        $this->assertSame(
            AbstractAdapter::DEFAULT_MAX_PIXELS,
            $this->getMaxPixels($image)
        );
    }

    /**
     * The limit is for the pixels of all frames
     *
     * @param list<array{int, int}> $frames
     * @param array{int, int}       $page
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('getFrames')]
    public function testImageAdapterImagickMaxPixelsOfAllFrames(
        array $frames,
        array $page,
        string $format,
        int $pixels
    ): void {
        $source = $this->createFrames($frames, $page, $format);

        try {
            $image = new Imagick($source, null, null, $pixels);
            $this->assertSame(count($frames), $image->getImage()->getNumberImages());

            $this->expectException(ImageTooLarge::class);
            $this->expectExceptionMessage(
                'Image size ' . $pixels . ' pixels exceeds the maximum allowed ' . ($pixels - 1) . ' pixels'
            );
            new Imagick($source, null, null, $pixels - 1);
        } finally {
            unlink($source);
        }
    }

    /**
     * An image whose header dimensions exceed the configured pixel limit is
     * rejected before readImage() decodes the pixel buffer (CWE-409).
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-24
     */
    public function testImageAdapterImagickMaxPixelsRejectsOversizedImage(): void
    {
        $source = Talon::settings()->supportPath('assets/images/example-jpg.jpg');
        $source = str_replace('/', DIRECTORY_SEPARATOR, $source);

        $this->expectException(ImageTooLarge::class);
        // The example image is 1820x694 = 1263080 pixels; cap at 100.
        $this->expectExceptionMessage(
            'Image size 1263080 pixels exceeds the maximum allowed 100 pixels'
        );
        new Imagick($source, null, null, 100);
    }

    /**
     * @param list<array{int, int}> $frames
     * @param array{int, int}       $page
     */
    private function createFrames(array $frames, array $page, string $format): string
    {
        $file  = Talon::settings()->outputPath(uniqid('frames-') . '.' . $format);
        $image = new ImagickNative();

        foreach ($frames as $frame) {
            $image->newImage($frame[0], $frame[1], 'red', $format);
            $image->setImagePage($page[0], $page[1], 0, 0);
        }

        $image->writeImages($file, true);

        return $file;
    }

    private function getMaxPixels(Imagick $adapter): int
    {
        $property = new ReflectionProperty(Imagick::class, 'maxPixels');

        return (int) $property->getValue($adapter);
    }
}
