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

final class AddClearRemoveToArrayTest extends AbstractUnitTestCase
{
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
        $breadcrumbs->remove(1);
        $breadcrumbs->add('Edit');

        $expected = ['Invoices', 'Customers', 'Edit'];
        $actual   = array_column($breadcrumbs->toArray(), 'text');
        $this->assertSame($expected, $actual);
        $this->assertSame([2, 3, 4], array_keys($breadcrumbs->toArray()));

        /**
         * Starts again from 1 when everything is removed
         */
        $breadcrumbs->remove(2);
        $breadcrumbs->remove(3);
        $breadcrumbs->remove(4);
        $breadcrumbs->add('Home', '/');

        $this->assertSame([1], array_keys($breadcrumbs->toArray()));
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
            1 => [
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
            1 => [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            2 => [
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
            1 => [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            2 => [
                'attributes' => [],
                'icon'       => '<i class="fa-solid fa-file-invoice"></i>',
                'link'       => '/invoices',
                'text'       => 'Invoices',
            ],
            3 => [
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
        $breadcrumbs->remove(2);
        $expected = [
            1 => [
                'attributes' => [],
                'icon'       => '',
                'link'       => '/',
                'text'       => 'Home',
            ],
            3 => [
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
}
