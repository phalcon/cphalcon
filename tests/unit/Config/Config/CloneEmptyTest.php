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
use Phalcon\Support\Collection\Exceptions\InvalidValueType;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

use function array_keys;

final class CloneEmptyTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{string, array<int, mixed>, array<string, mixed>}>
     */
    public static function getExamples(): array
    {
        $one = ['name' => 'x', 'path' => '/b'];
        $two = ['name' => 'y', 'path' => '/a'];

        return [
            'filter' => [
                'filter',
                [static fn (Config $item): bool => 'x' === $item->get('name')],
                ['one' => $one],
            ],
            'map'    => [
                'map',
                [static fn (Config $item): Config => $item],
                ['one' => $one, 'two' => $two],
            ],
            'sort'   => [
                'sort',
                [static fn (Config $left, Config $right): int => $left->get('path') <=> $right->get('path')],
                ['two' => $two, 'one' => $one],
            ],
            'where'  => [
                'where',
                ['name', 'y'],
                ['two' => $two],
            ],
        ];
    }

    /**
     * The type check stays active for the values that a callback returns.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testConfigCloneEmptyChecksTypeOfNewValues(): void
    {
        $config = new Config(['one' => ['name' => 'x'], 'two' => 'y'], true, false, 'string');

        $this->expectException(InvalidValueType::class);

        $config->map(static fn (mixed $item): mixed => 'y' === $item ? 1 : $item);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('getExamples')]
    public function testConfigCloneEmptyWithTypeAndNestedItems(
        string $method,
        array $arguments,
        array $expected
    ): void {
        $data   = [
            'one' => ['name' => 'x', 'path' => '/b'],
            'two' => ['name' => 'y', 'path' => '/a'],
        ];
        $config = new Config($data, true, false, 'string');

        $actual = $config->$method(...$arguments);

        $this->assertInstanceOf(Config::class, $actual);
        $this->assertNotSame($config, $actual);
        $this->assertSame('string', $actual->getType());
        $this->assertSame(array_keys($expected), $actual->keys());
        $this->assertSame($expected, $actual->toArray());
        $this->assertSame($data, $config->toArray());
    }
}
