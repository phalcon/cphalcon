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

namespace Phalcon\Tests\Unit\Session\Bag;

use Phalcon\Session\Bag;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\DataProvider;

use function uniqid;

final class CloneEmptyTest extends AbstractUnitTestCase
{
    use DiTrait;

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
     * @issue  https://github.com/phalcon/cphalcon/issues/17885
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    #[DataProvider('getExamples')]
    public function testSessionBagCloneEmptyReturnsNewBag(
        string $method,
        array $arguments,
        array $expected
    ): void {
        $this->setNewFactoryDefault();
        $this->setDiService('sessionStream');

        $name    = uniqid('bag-');
        $session = $this->container->get('session');
        $data    = [
            'one' => ['name' => 'one', 'value' => 2],
            'two' => ['name' => 'two', 'value' => 1],
        ];

        $session->start();
        $session->set($name, $data);

        $bag    = new Bag($session, $name);
        $actual = $bag->$method(...$arguments);
        $stored = $session->get($name);

        $session->destroy();

        $this->assertInstanceOf(Bag::class, $actual);
        $this->assertNotSame($bag, $actual);
        $this->assertSame($expected, $actual->toArray());
        $this->assertSame($data, $bag->toArray());
        $this->assertSame($data, $stored);
    }
}
