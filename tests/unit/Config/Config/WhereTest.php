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

final class WhereTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{string, string, array<string, mixed>}>
     */
    public static function getExamples(): array
    {
        $one = ['name' => 'x', 'path' => '/a'];
        $two = ['name' => 'y', 'path' => '/b'];

        return [
            'key'                       => ['name', 'x', ['one' => $one]],
            'key with name of a method' => ['path', '/b', ['two' => $two]],
            'missing key'               => ['unknown', 'x', []],
        ];
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('getExamples')]
    public function testConfigWhere(string $key, string $value, array $expected): void
    {
        $data   = [
            'one' => ['name' => 'x', 'path' => '/a'],
            'two' => ['name' => 'y', 'path' => '/b'],
        ];
        $config = new Config($data);

        $actual = $config->where($key, $value);

        $this->assertInstanceOf(Config::class, $actual);
        $this->assertSame($expected, $actual->toArray());
        $this->assertSame($data, $config->toArray());
    }
}
