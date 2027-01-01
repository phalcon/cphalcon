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

namespace Phalcon\Tests\Unit\Mvc\View;

use Phalcon\Di\Di;
use Phalcon\Mvc\View;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;

class ResetTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcViewReset(): void
    {
        $view = new View();
        $view->disable();
        $result = $view->reset();
        $this->assertInstanceOf(View::class, $result);
        $this->assertFalse($view->isDisabled());
        $this->assertSame(View::LEVEL_MAIN_LAYOUT, $view->getRenderLevel());
    }

    /**
     * The disabled levels belong to the request, the same as the picked view
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcViewResetDisabledLevels(): void
    {
        $view = new View();
        $view->setDI(new Di());
        $view->setViewsDir(
            $this->getDirSeparator(Talon::settings()->supportPath('assets/views'))
        );
        $view->disableLevel(View::LEVEL_LAYOUT);

        $this->assertSame('here', $view->toString('currentrender', 'other'));

        $view->reset();

        $this->assertSame('lolhere', $view->toString('currentrender', 'other'));
    }
}
