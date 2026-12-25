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

namespace Phalcon\Tests\Unit\Support\Helper\Str;

use Phalcon\Support\Helper\Str\Increment;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class IncrementTest extends AbstractUnitTestCase
{
    /**
     * @return array
     */
    public static function strProvider()
    {
        return [
            ["file", "file_1", "_"],
            ["file_1", "file_2", "_"],
            ["file_2", "file_3", "_"],
            ["file_", "file_1", "_"],
            ["file ", "file _1", "_"],
            ["file", "file-1", "-"],
            ["my_file", "my_file_1", "_"],
            ["my_file_1", "my_file_2", "_"],
            ["my_file_", "my_file_1", "_"],
            ["file_1_9", "file_1_10", "_"],
            ["file_1_copy", "file_1_copy_1", "_"],
            ["my--file--1", "my--file--2", "--"],
        ];
    }

    /**
     * @issue        https://github.com/phalcon/cphalcon/issues/17855
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     */
    #[DataProvider('strProvider')]
    #[DataProvider('strProvider')]
    public function testSupportHelperStrIncrementSimpleString(
        string $source,
        string $expected,
        string $separator,
    ): void {
        $object = new Increment();
        $actual = $object($source, $separator);
        $this->assertSame($expected, $actual);
    }
}
