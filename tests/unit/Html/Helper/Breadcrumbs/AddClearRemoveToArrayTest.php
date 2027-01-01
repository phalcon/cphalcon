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

namespace Phalcon\Tests\Unit\Html\Helper\Breadcrumbs;

use Phalcon\Html\Escaper;
use Phalcon\Html\Helper\Breadcrumbs;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class AddClearRemoveToArrayTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{0: int, 1: list<string>}>
     */
    public static function getRemoveExamples(): array
    {
        return [
            'first'          => [0, ['Invoices', 'Customers']],
            'middle'         => [1, ['Home', 'Customers']],
            'last'           => [2, ['Home', 'Invoices']],
            'does not exist' => [3, ['Home', 'Invoices', 'Customers']],
            'negative'       => [-1, ['Home', 'Invoices', 'Customers']],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-25
     * @issue  https://github.com/phalcon/cphalcon/issues/17876
     */
    public function testHtmlHelperBreadcrumbsAddAfterRemove(): void
    {
        $breadcrumbs = new Breadcrumbs(new Escaper());

        $breadcrumbs
            ->add('Home', '/')
            ->add('Invoices', '/invoices')
            ->add('Customers', '/customers')
        ;
        $breadcrumbs->remove(0);
        $breadcrumbs->add('Edit');

        $expected = ['Invoices', 'Customers', 'Edit'];
        $actual   = array_column($breadcrumbs->toArray(), 'text');
        $this->assertSame($expected, $actual);
        $this->assertSame([0, 1, 2], array_keys($breadcrumbs->toArray()));

        /**
         * Starts again from 0 when everything is removed
         */
        $breadcrumbs->remove(0);
        $breadcrumbs->remove(0);
        $breadcrumbs->remove(0);
        $breadcrumbs->add('Home', '/');

        $this->assertSame([0], array_keys($breadcrumbs->toArray()));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testHtmlHelperBreadcrumbsAddClearRemoveToArray(): void
    {
        $escaper     = new Escaper();
        $breadcrumbs = new Breadcrumbs($escaper);

        /**
         * add()/toArray()
         */
        $breadcrumbs->add('Home', '/');

        $expected = [
            [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
        ];
        $actual   = $breadcrumbs->toArray();
        $this->assertSame($expected, $actual);

        $breadcrumbs->add(
            'Invoices',
            '/invoices',
            '<i class="fa-solid fa-file-invoice"></i>'
        );

        $expected = [
            [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            [
                'attributes' => [],
                'icon'       => '<i class="fa-solid fa-file-invoice"></i>',
                'link'       => '/invoices',
                'text'       => 'Invoices',
            ],
        ];
        $actual   = $breadcrumbs->toArray();
        $this->assertSame($expected, $actual);

        $breadcrumbs->add(
            'Customers',
            '/customers',
            '<i class="fa-solid fa-user"></i>',
            [
                'class'      => 'breadcrumb-item',
                'aria-label' => 'breadcrumb',
            ]
        );

        $expected = [
            [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            [
                'attributes' => [],
                'icon'       => '<i class="fa-solid fa-file-invoice"></i>',
                'link'       => '/invoices',
                'text'       => 'Invoices',
            ],
            [
                'attributes' => [
                    'class'      => 'breadcrumb-item',
                    'aria-label' => 'breadcrumb',
                ],
                'icon'       => '<i class="fa-solid fa-user"></i>',
                'link'       => '/customers',
                'text'       => 'Customers',
            ],
        ];
        $actual   = $breadcrumbs->toArray();
        $this->assertSame($expected, $actual);

        /**
         * remove()
         */
        $breadcrumbs->remove(1);
        $expected = [
            [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            [
                'attributes' => [
                    'class'      => 'breadcrumb-item',
                    'aria-label' => 'breadcrumb',
                ],
                'icon'       => '<i class="fa-solid fa-user"></i>',
                'link'       => '/customers',
                'text'       => 'Customers',
            ],
        ];
        $actual   = $breadcrumbs->toArray();
        $this->assertSame($expected, $actual);

        /**
         * clear()
         */
        $breadcrumbs->clear();

        $expected = [];
        $actual   = $breadcrumbs->toArray();
        $this->assertSame($expected, $actual);
    }
    /**
     * @param list<string> $expected
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     * @issue  https://github.com/phalcon/cphalcon/issues/17939
     */
    #[DataProvider('getRemoveExamples')]
    public function testHtmlHelperBreadcrumbsRemoveKeepsList(int $index, array $expected): void
    {
        $breadcrumbs = new Breadcrumbs(new Escaper());

        $breadcrumbs
            ->add('Home', '/')
            ->add('Invoices', '/invoices')
            ->add('Customers', '/customers')
        ;
        $breadcrumbs->remove($index);

        $actual = array_column($breadcrumbs->toArray(), 'text');
        $this->assertSame($expected, $actual);
        $this->assertSame(array_keys($expected), array_keys($breadcrumbs->toArray()));
    }
}
