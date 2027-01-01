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

final class GetSetTemplateTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testHtmlHelperBreadcrumbsGetSetTemplate(): void
    {
        $escaper     = new Escaper();
        $breadcrumbs = new Breadcrumbs($escaper);

        $expected = [
            'main' => "
<nav%attributes%>
    <ol>
%items%
    </ol>
</nav>",
            'line' => '<li%attributes%><a href="%link%">%icon%%text%</a></li>',
            'last' => '<li><span%attributes%>%text%</span></li>',
        ];
        $actual   = $breadcrumbs->getTemplate();
        $this->assertSame($expected, $actual);

        $main = '<nav><ol>%items%</ol></nav>';
        $line = '<li><a href="%link%">%text%</a></li>';
        $last = '<li>%text%</li>';
        $breadcrumbs->setTemplate($main, $line, $last);

        $expected = [
            'main' => $main,
            'line' => $line,
            'last' => $last,
        ];
        $actual   = $breadcrumbs->getTemplate();
        $this->assertSame($expected, $actual);
    }

    /**
     * Tests that the main template can use the indent and the delimiter.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     * @issue  https://github.com/phalcon/cphalcon/issues/17939
     */
    public function testHtmlHelperBreadcrumbsTemplateIndentDelimiter(): void
    {
        $breadcrumbs = new Breadcrumbs(new Escaper());

        $breadcrumbs('--', '|')
            ->setTemplate('<ol>%delimiter%%items%%indent%</ol>', '', '<li>%text%</li>')
            ->add('Home')
        ;

        $expected = '<ol>|--<li>Home</li>|--</ol>';
        $actual   = $breadcrumbs->render();
        $this->assertSame($expected, $actual);
    }
}
