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

namespace Phalcon\Tests\Unit\Config\Config;

use Phalcon\Config\Config;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class ColumnTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{string, array<string, mixed>}>
     */
    public static function getExamples(): array
    {
        return [
            'key'                       => ['name', ['one' => 'x', 'two' => 'y']],
            'key with different case'   => ['NAME', ['one' => 'x', 'two' => 'y']],
            'key with name of a method' => ['path', ['one' => '/a', 'two' => '/b']],
            'missing key'               => ['unknown', ['one' => null, 'two' => null]],
        ];
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('getExamples')]
    public function testConfigColumn(string $key, array $expected): void
    {
        $config = new Config(
            [
                'one' => ['name' => 'x', 'path' => '/a'],
                'two' => ['name' => 'y', 'path' => '/b'],
            ]
        );

        $this->assertSame($expected, $config->column($key));
    }
}
