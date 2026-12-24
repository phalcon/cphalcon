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

use Phalcon\Support\Helper\Str\Decrement;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class DecrementTest extends AbstractUnitTestCase
{
    /**
     * @return array
     */
    public static function getExamples()
    {
        return [
            ['file_2', 'file_1', '_'],
            ['file_1', 'file', '_'],
            ['file_3', 'file_2', '_'],
            ['file _1', 'file ', '_'],
            ['file-1', 'file', '-'],
            ['file', 'file', '_'],
            ['file_', 'file', '_'],
            ['my_file', 'my_file', '_'],
            ['my_file_1', 'my_file', '_'],
            ['my_file_2', 'my_file_1', '_'],
            ['file_1_10', 'file_1_9', '_'],
            ['file_2_copy', 'file_2_copy', '_'],
            ['my--file--2', 'my--file--1', '--'],
        ];
    }

    /**
     * @issue        https://github.com/phalcon/cphalcon/issues/17855
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     */
    #[DataProvider('getExamples')]
    #[DataProvider('getExamples')]
    public function testSupportHelperStrDecrement(
        string $source,
        string $expected,
        string $separator,
    ): void {
        $object = new Decrement();
        $actual = $object($source, $separator);
        $this->assertSame($expected, $actual);
    }
}
