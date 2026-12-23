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

namespace Phalcon\Tests\Unit\Storage\Adapter;

use Phalcon\Storage\Adapter\Stream;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;

use function file_exists;

final class StreamFilesystemSafeTest extends AbstractUnitTestCase
{
    /**
     * The dots in the folder part of a key become dashes.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testStorageAdapterStreamKeyWithDots(): void
    {
        $storageDir = Talon::settings()->outputPath() . '/';
        $adapter    = new Stream(
            new SerializerFactory(),
            ['storageDir' => $storageDir]
        );

        $adapter->set('ab.cd.ef', 'value');

        $exists = file_exists($storageDir . 'ph-strm/ab/-/ab.cd.ef');
        $actual = $adapter->get('ab.cd.ef');

        $adapter->delete('ab.cd.ef');
        $this->safeDeleteDirectory(Talon::settings()->outputPath('ph-strm'));

        $this->assertTrue($exists);
        $this->assertSame('value', $actual);
    }

    /**
     * A key with dots must not make a ".." folder, which writes the file
     * outside of the prefix folder.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testStorageAdapterStreamKeyWithDotsStaysInPrefix(): void
    {
        $storageDir = Talon::settings()->outputPath() . '/';
        $adapter    = new Stream(
            new SerializerFactory(),
            ['storageDir' => $storageDir]
        );

        $adapter->set('.....x', 'value');

        $exists  = file_exists($storageDir . 'ph-strm/--/.....x');
        $outside = file_exists($storageDir . '.....x');
        $actual  = $adapter->get('.....x');

        $adapter->delete('.....x');
        $this->safeDeleteFile($storageDir . '.....x');
        $this->safeDeleteDirectory(Talon::settings()->outputPath('ph-strm'));

        $this->assertTrue($exists);
        $this->assertFalse($outside);
        $this->assertSame('value', $actual);
    }
}
