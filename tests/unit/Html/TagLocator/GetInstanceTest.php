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

namespace Phalcon\Tests\Unit\Html\TagLocator;

use Phalcon\Contracts\Html\TagLocator as TagLocatorContract;
use Phalcon\Html\Escaper;
use Phalcon\Html\Exception;
use Phalcon\Html\Helper\Anchor;
use Phalcon\Html\Helper\Base;
use Phalcon\Html\Helper\Body;
use Phalcon\Html\Helper\Breadcrumbs;
use Phalcon\Html\Helper\Button;
use Phalcon\Html\Helper\Close;
use Phalcon\Html\Helper\Element;
use Phalcon\Html\Helper\Form;
use Phalcon\Html\Helper\Img;
use Phalcon\Html\Helper\Input\Generic;
use Phalcon\Html\Helper\Input\Select;
use Phalcon\Html\Helper\Input\Textarea;
use Phalcon\Html\Helper\Label;
use Phalcon\Html\Helper\Link;
use Phalcon\Html\Helper\Meta;
use Phalcon\Html\Helper\Ol;
use Phalcon\Html\Helper\Script;
use Phalcon\Html\Helper\Style;
use Phalcon\Html\Helper\Title;
use Phalcon\Html\Helper\Ul;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DebugBuildTrait;
use PHPUnit\Framework\Attributes\DataProvider;
use TypeError;

use function uniqid;

/**
 * Class GetInstanceTest extends AbstractUnitTestCase
 *
 * @package Phalcon\Tests\Unit\Html\TagLocator
 */
final class GetInstanceTest extends AbstractUnitTestCase
{
    use DebugBuildTrait;

    /**
     * Returns the example data
     */
    public static function getData(): array
    {
        return [
            ["a", Anchor::class],
            ["base", Base::class],
            ["body", Body::class],
            ["breadcrumbs", Breadcrumbs::class],
            ["button", Button::class],
            ["close", Close::class],
            ["element", Element::class],
            ["form", Form::class],
            ["img", Img::class],
            ["inputColor", Generic::class],
            ["inputDate", Generic::class],
            ["inputDateTime", Generic::class],
            ["inputDateTimeLocal", Generic::class],
            ["inputEmail", Generic::class],
            ["inputFile", Generic::class],
            ["inputHidden", Generic::class],
            ["inputImage", Generic::class],
            ["inputInput", Generic::class],
            ["inputMonth", Generic::class],
            ["inputNumeric", Generic::class],
            ["inputPassword", Generic::class],
            ["inputRange", Generic::class],
            ["inputSelect", Select::class],
            ["inputSearch", Generic::class],
            ["inputSubmit", Generic::class],
            ["inputTel", Generic::class],
            ["inputText", Generic::class],
            ["inputTextarea", Textarea::class],
            ["inputTime", Generic::class],
            ["inputUrl", Generic::class],
            ["inputWeek", Generic::class],
            ["label", Label::class],
            ["link", Link::class],
            ["meta", Meta::class],
            ["ol", Ol::class],
            ["script", Script::class],
            ["style", Style::class],
            ["title", Title::class],
            ["ul", Ul::class],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testFilterTagLocatorGetInstanceException(): void
    {
        $name = uniqid();
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service ' . $name . ' is not registered');

        $escaper = new Escaper();
        $factory = new TagLocator($escaper);
        $factory->getInstance($name);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testFilterTagLocatorGetInstanceExceptionProxy(): void
    {
        $name = uniqid();
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service ' . $name . ' is not registered');

        $escaper = new Escaper();
        $factory = new TagLocator($escaper);
        $factory->$name();
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testHtmlTagLocatorGetInstanceContract(): void
    {
        $this->assertInstanceOf(
            TagLocatorContract::class,
            new TagLocator(new Escaper())
        );
    }

    /**
     * A child class can change the default helpers
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testHtmlTagLocatorGetInstanceChildDefaults(): void
    {
        $locator = new class (new Escaper()) extends TagLocator {
            protected function getDefaultServices(): array
            {
                return ['custom' => static fn () => new Base(new Escaper())];
            }
        };

        $this->assertInstanceOf(Base::class, $locator->getInstance('custom'));
        $this->assertFalse($locator->has('a'));
    }

    /**
     * A closure that does not return an object: the helper call throws
     * TypeError.
     *
     * @issue  https://github.com/phalcon/phalcon/issues/818
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-16
     */
    public function testFilterTagLocatorGetInstanceNotObject(): void
    {
        $this->skipOnDebugBuild();

        $factory = new TagLocator(new Escaper(), ['five' => static fn () => 5]);

        $this->expectException(TypeError::class);

        $factory->five();
    }

    /**
     * newInstance() has the name getInstance() now. The old name must not
     * give an object.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testHtmlTagLocatorGetInstanceOldName(): void
    {
        $locator = new TagLocator(new Escaper());

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service newInstance is not registered');

        $locator->newInstance('a');
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testHtmlTagLocatorGetInstanceSameObject(): void
    {
        $locator = new TagLocator(new Escaper());

        $script = $locator->getInstance('script');
        $style  = $locator->getInstance('style');

        $this->assertSame($script, $locator->getInstance('script'));
        $this->assertSame($style, $locator->getInstance('style'));
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     */
    #[DataProvider('getData')]
    public function testFilterTagLocatorGetInstanceServices(
        string $name,
        string $class
    ): void {
        $escaper = new Escaper();
        $factory = new TagLocator($escaper);

        $service = $factory->getInstance($name);

        $this->assertInstanceOf($class, $service);
    }
}
