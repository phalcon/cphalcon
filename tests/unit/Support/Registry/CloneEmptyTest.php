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

namespace Phalcon\Tests\Unit\Support\Registry;

use Phalcon\Support\Collection;
use Phalcon\Support\Registry;
use PHPUnit\Framework\Attributes\DataProvider;

final class CloneEmptyTest extends AbstractRegistryTestCase
{
    /**
     * @return array<string, array{string, array<int, mixed>, array<string, mixed>}>
     */
    public static function getExamples(): array
    {
        $one = ['name' => 'one', 'value' => 2];
        $two = ['name' => 'two', 'value' => 1];

        return [
            'filter' => [
                'filter',
                [static fn (array $item): bool => $item['value'] > 1],
                ['one' => $one],
            ],
            'map'    => [
                'map',
                [static fn (array $item): int => $item['value'] * 10],
                ['one' => 20, 'two' => 10],
            ],
            'sort'   => [
                'sort',
                [static fn (array $left, array $right): int => $left['value'] <=> $right['value']],
                ['two' => $two, 'one' => $one],
            ],
            'where'  => [
                'where',
                ['name', 'two'],
                ['two' => $two],
            ],
        ];
    }

    /**
     * A registry can get case-sensitive keys only from serialized data
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17867
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testSupportRegistryCloneEmptyKeepsSettings(): void
    {
        $data     = ['One' => 1, 'one' => 2];
        $registry = new Registry();

        $registry->unserialize((new Collection($data, false))->serialize());

        $actual = $registry->filter(static fn (): bool => true);

        $this->assertSame($data, $actual->toArray());
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17867
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('getExamples')]
    public function testSupportRegistryCloneEmptyReturnsNewRegistry(
        string $method,
        array $arguments,
        array $expected
    ): void {
        $data     = [
            'one' => ['name' => 'one', 'value' => 2],
            'two' => ['name' => 'two', 'value' => 1],
        ];
        $registry = new Registry($data);

        $actual = $registry->$method(...$arguments);

        $this->assertInstanceOf(Registry::class, $actual);
        $this->assertNotSame($registry, $actual);
        $this->assertSame($expected, $actual->toArray());
        $this->assertSame($data, $registry->toArray());
    }
}
