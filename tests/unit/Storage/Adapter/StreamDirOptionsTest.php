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

use Phalcon\Cache\Adapter\Stream as CacheStream;
use Phalcon\Storage\Adapter\Stream;
use Phalcon\Storage\Exceptions\InvalidConfiguration;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use PHPUnit\Framework\Attributes\DataProvider;

use function array_merge;
use function file_exists;

final class StreamDirOptionsTest extends AbstractUnitTestCase
{
    /**
     * @return array<array-key, array{0: array<string, int|string>, 1: string, 2: string}>
     */
    public static function getExamples(): array
    {
        return [
            [
                [],
                'user-profile-12345',
                'us/er/-p/ro/fi/le/-1/23/',
            ],
            [
                ['dirChunkLength' => 4],
                'user-profile-12345',
                'user/-pro/file/-123/',
            ],
            [
                ['dirChunkLength' => '4'],
                'user-profile-12345',
                'user/-pro/file/-123/',
            ],
            [
                ['dirDepth' => 2],
                'user-profile-12345',
                'us/er/',
            ],
            [
                ['dirDepth' => 20],
                'user-profile-12345',
                'us/er/-p/ro/fi/le/-1/23/',
            ],
            [
                ['dirChunkLength' => 4, 'dirDepth' => 1],
                'user-profile-12345',
                'user/',
            ],
            [
                ['dirChunkLength' => 4],
                'abc',
                'a/',
            ],
        ];
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testCacheAdapterStreamDirOptions(): void
    {
        $storageDir = Talon::settings()->outputPath() . '/';
        $adapter    = new CacheStream(
            new SerializerFactory(),
            [
                'storageDir'     => $storageDir,
                'dirChunkLength' => 4,
            ]
        );

        $adapter->set('user-profile-12345', 'value');

        $exists = file_exists($storageDir . 'ph-strm/user/-pro/file/-123/user-profile-12345');
        $actual = $adapter->get('user-profile-12345');

        $this->safeDeleteDirectory(Talon::settings()->outputPath('ph-strm'));

        $this->assertTrue($exists);
        $this->assertSame('value', $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testStorageAdapterStreamDirChunkLengthInvalid(): void
    {
        $this->expectException(InvalidConfiguration::class);
        $this->expectExceptionMessage(
            "The 'dirChunkLength' option must be greater than 0"
        );

        (new Stream(
            new SerializerFactory(),
            [
                'storageDir'     => Talon::settings()->outputPath() . '/',
                'dirChunkLength' => 0,
            ]
        ));
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testStorageAdapterStreamDirDepthInvalid(): void
    {
        $this->expectException(InvalidConfiguration::class);
        $this->expectExceptionMessage(
            "The 'dirDepth' option must be 0 or greater"
        );

        (new Stream(
            new SerializerFactory(),
            [
                'storageDir' => Talon::settings()->outputPath() . '/',
                'dirDepth'   => -1,
            ]
        ));
    }

    /**
     * @param array<string, int|string> $options
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    #[DataProvider('getExamples')]
    public function testStorageAdapterStreamDirOptions(
        array $options,
        string $key,
        string $expectedDir
    ): void {
        $storageDir = Talon::settings()->outputPath() . '/';
        $adapter    = new Stream(
            new SerializerFactory(),
            array_merge(['storageDir' => $storageDir], $options)
        );

        $adapter->set($key, 'value');

        $exists = file_exists($storageDir . 'ph-strm/' . $expectedDir . $key);
        $actual = $adapter->get($key);

        $this->safeDeleteDirectory(Talon::settings()->outputPath('ph-strm'));

        $this->assertTrue($exists);
        $this->assertSame('value', $actual);
    }

    /**
     * When the options change, the old entries are misses. getKeys() still
     * lists them and clear() removes them.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17842
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-22
     */
    public function testStorageAdapterStreamDirOptionsChanged(): void
    {
        $storageDir = Talon::settings()->outputPath() . '/';
        $adapter    = new Stream(
            new SerializerFactory(),
            ['storageDir' => $storageDir]
        );

        $adapter->set('user-profile-12345', 'value');

        $adapter = new Stream(
            new SerializerFactory(),
            [
                'storageDir'     => $storageDir,
                'dirChunkLength' => 4,
            ]
        );

        $has     = $adapter->has('user-profile-12345');
        $before  = $adapter->getKeys();
        $cleared = $adapter->clear();
        $after   = $adapter->getKeys();

        $this->safeDeleteDirectory(Talon::settings()->outputPath('ph-strm'));

        $this->assertFalse($has);
        $this->assertCount(1, $before);
        $this->assertTrue($cleared);
        $this->assertSame([], $after);
    }
}
