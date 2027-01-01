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

namespace Phalcon\Tests\Unit\Mvc\View\Simple;

use Phalcon\Events\Manager as EventsManager;
use Phalcon\Mvc\View\Engine\Volt;
use Phalcon\Mvc\View\Exception;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Support\Objects\ChildObject;
use Phalcon\Tests\Support\Objects\ParentObject;
use Phalcon\Tests\Support\Traits\DiTrait;
use Phalcon\Tests\Unit\Mvc\Fake\ViewTrait;

use function ob_end_clean;
use function ob_get_level;
use function ob_start;
use function sprintf;

class RenderTest extends AbstractUnitTestCase
{
    use DiTrait;
    use ViewTrait;

    public function setUp(): void
    {
        $this->newDi();
        $this->setDiService('viewSimple');

        ob_start();
    }

    public function tearDown(): void
    {
        if (ob_get_level()) {
            ob_end_clean();
        }
    }

    public function testMvcViewRenderChildobject(): void
    {
        $this->safeDeleteFile(
            Talon::settings()->supportPath('assets/views/currentrender/subobject.volt.php')
        );

        $view = $this->container->get('viewSimple');

        $view->registerEngines(
            [
                '.volt' => Volt::class,
            ]
        );

        $child  = new ChildObject();
        $parent = new ParentObject($child);

        $view->setVar('parentObject', $parent);

        $expected = 'Value';
        $actual   = $view->render('currentrender/subobject');
        $this->assertEquals($expected, $actual);

        $this->safeDeleteFile(
            Talon::settings()->supportPath('assets/views/currentrender/subobject.volt.php')
        );
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testMvcViewSimpleRender(): void
    {
        $view = $this->container->get('viewSimple');

        $expected = 'here';
        $actual   = $view->render('currentrender/other');
        $this->assertEquals($expected, $actual);
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testRenderFilenameWithoutEngine(): void
    {
        $startLevel = ob_get_level();

        try {
            $view = $this->container->get('viewSimple');
            $view->setParamToView('name', 'FooBar');
            $view->render('unknown/view');
        } catch (Exception $ex) {
            // Drain any buffers opened by render() before it threw.
            while (ob_get_level() > $startLevel) {
                ob_end_clean();
            }

            $actual   = $ex->getMessage();
            $expected = sprintf(
                "View '%sunknown/view' was not found in the views directory",
                Talon::settings()->supportPath('assets/views/')
            );
            $this->assertSame($expected, $actual);
        }
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testRenderMissingView(): void
    {
        $startLevel = ob_get_level();
        $view       = $this->container->get('viewSimple');

        try {
            $view->render('unknown/view');
            $this->fail('Expected View Exception was not thrown.');
        } catch (Exception $ex) {
            // Drain any buffers opened by render() before it threw.
            while (ob_get_level() > $startLevel) {
                ob_end_clean();
            }

            $expected = sprintf(
                "View '%sunknown/view' was not found in the views directory",
                Talon::settings()->supportPath('assets/views/')
            );
            $this->assertSame($expected, $ex->getMessage());
        }
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testRenderRenderWithMustache(): void
    {
        $view = $this->container->get('viewSimple');

        $view->setParamToView('name', 'FooBar');

        $view->registerEngines(
            [
                '.mhtml' => Volt::class,
            ]
        );

        $this->assertEquals(
            'Hello FooBar',
            $view->render('mustache/index')
        );

        $this->assertFileExists(
            Talon::settings()->supportPath('assets/views/mustache') . '/index.mhtml.php'
        );

        $this->safeDeleteFile(
            Talon::settings()->supportPath('assets/views/mustache') . '/index.mhtml.php'
        );
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testRenderStandard(): void
    {
        $view = $this->container->get('viewSimple');

        $expected = 'We are here';
        $actual   = $view->render('simple/index');
        $this->assertEquals($expected, $actual);

        $expected = 'We are here';
        $actual   = $view->getContent();
        $this->assertEquals($expected, $actual);
    }

    /**
     * @author Kamil Skowron <git@hedonsoftware.com>
     * @since  2014-05-28
     */
    public function testRenderWithPartials(): void
    {
        $view = $this->container->get('viewSimple');

        $expectedParams = [
            'cool_var' => 'FooBar',
        ];

        $view->partial('partials/partial', $expectedParams);

        $this->assertEquals(
            'Hey, this is a partial, also FooBar',
            $view->getContent()
        );

        $view->setVars($expectedParams);
    }

    /**
     * The next template can print the content of the last one
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcViewSimpleRenderKeepsContentForLayout(): void
    {
        $view = $this->container->get('viewSimple');

        $view->render('simple/index');

        $this->assertStringContainsString(
            'We are here',
            $view->render('layouts/currentrender')
        );
    }

    /**
     * A listener that refuses the render does not give the last page
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testMvcViewSimpleRenderRefused(): void
    {
        $view = $this->container->get('viewSimple');

        $this->assertSame('We are here', $view->render('simple/index'));

        $eventsManager = new EventsManager();
        $eventsManager->attach('view:beforeRender', fn (): bool => false);
        $view->setEventsManager($eventsManager);

        $this->assertSame('', $view->render('simple/index'));
        $this->assertSame('', $view->getContent());
    }
}
