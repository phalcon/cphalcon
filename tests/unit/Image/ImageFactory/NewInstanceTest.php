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

namespace Phalcon\Tests\Unit\Image\ImageFactory;

use Phalcon\Image\Adapter\Imagick;
use Phalcon\Image\Exception;
use Phalcon\Image\ImageFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Unit\Image\Fake\FactoryAdapter;
use PHPUnit\Framework\Attributes\RequiresPhpExtension;

use function uniqid;

final class NewInstanceTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-18
     */
    #[RequiresPhpExtension('imagick')]
    public function testImageImageFactoryNewInstance(): void
    {
        $factory = new ImageFactory();
        $file    = Talon::settings()->supportPath('assets/images/example-jpg.jpg');
        $file    = str_replace("/", DIRECTORY_SEPARATOR, $file);
        $name    = 'imagick';

        $image = $factory->newInstance($name, $file);

        $class = Imagick::class;
        $this->assertInstanceOf($class, $image);

        $expected = $file;
        $actual   = $image->getRealPath();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2022-08-02
     */
    #[RequiresPhpExtension('imagick')]
    public function testImageImageFactoryNewInstanceException(): void
    {
        $name = uniqid('service-');
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service ' . $name . ' is not registered');

        $factory = new ImageFactory();
        $factory->newInstance($name, uniqid('file-'));
    }

    /**
     * An adapter of an application can have three parameters only, or a
     * different fourth one
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testImageImageFactoryNewInstanceMaxPixels(): void
    {
        $factory = new ImageFactory(['fake' => FactoryAdapter::class]);

        /** @var FactoryAdapter $image */
        $image = $factory->newInstance('fake', 'image.jpg', 10, 20);
        $this->assertSame(['image.jpg', 10, 20], $image->arguments);

        $image = $factory->newInstance('fake', 'image.jpg', 10, 20, 0);
        $this->assertSame(['image.jpg', 10, 20], $image->arguments);

        $image = $factory->newInstance('fake', 'image.jpg', 10, 20, 1);
        $this->assertSame(['image.jpg', 10, 20, 1], $image->arguments);
    }
}
