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

namespace Phalcon\Tests\Unit\Annotations\Adapter\Stream;

use Phalcon\Annotations\Adapter\Stream;
use Phalcon\Annotations\Exceptions\CannotReadAnnotationData;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;

use function file_put_contents;
use function is_dir;
use function mkdir;

final class ReadCorruptFileTest extends AbstractUnitTestCase
{
    /**
     * A cache file that does not hold serialized data raises an error, and
     * the adapter reports it.
     *
     * The adapter traps E_WARNING, as the C implementation does.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-09-19
     */
    public function testAnnotationsAdapterStreamReadCorruptFile(): void
    {
        $dir = Talon::settings()->outputPath('tests/annotations/');
        if (!is_dir($dir)) {
            mkdir($dir, 0777, true);
        }

        $path = $dir . 'corruptfile.php';
        file_put_contents($path, 'this is not serialized data');

        $adapter = new Stream(['annotationsDir' => $dir]);

        try {
            $adapter->read('corruptfile');
            $this->fail('CannotReadAnnotationData was not thrown');
        } catch (CannotReadAnnotationData $ex) {
            $this->assertSame('Cannot read annotation data', $ex->getMessage());
        } finally {
            $this->safeDeleteFile($path);
        }
    }
}
