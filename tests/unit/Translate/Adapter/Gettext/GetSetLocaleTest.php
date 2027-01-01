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

namespace Phalcon\Tests\Unit\Translate\Adapter\Gettext;

use ArgumentCountError;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Translate\Fake\TranslateGettextTrait;
use Phalcon\Translate\Adapter\Gettext;
use Phalcon\Translate\Exceptions\LocaleNotInstalled;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;

use function getenv;

final class GetSetLocaleTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextGetSetLocale(): void
    {

        $params     = $this->getGettextConfig();
        $translator = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'en_US.utf8';
        $actual   = $translator->getLocale();
        $this->assertSame($expected, $actual);

        /**
         * The constructor's locale is propagated to the environment.
         */
        $this->assertSame('en_US.utf8', getenv('LC_ALL'));

        $translator->setLocale(1, ['ru_RU.utf8']);

        $expected = 'ru_RU.utf8';
        $actual   = $translator->getLocale();
        $this->assertSame($expected, $actual);

        /**
         * A valid locale is propagated to LC_ALL/LANG/LANGUAGE.
         */
        $this->assertSame('ru_RU.utf8', getenv('LC_ALL'));
        $this->assertSame('ru_RU.utf8', getenv('LANG'));
        $this->assertSame('ru_RU.utf8', getenv('LANGUAGE'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17912
     */
    public function testTranslateAdapterGettextSetLocaleAsString(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $expected = 'ru_RU.utf8';
        $actual   = $translator->setLocale(LC_ALL, 'ru_RU.utf8');
        $this->assertSame($expected, $actual);

        $actual = $translator->getLocale();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextSetLocaleEmptyList(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'locale' is required");

        $translator->setLocale(LC_ALL, []);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextSetLocaleNotInstalled(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        try {
            $translator->setLocale(LC_ALL, ['xx_XX.utf8', 'xx_XX']);

            $this->fail('The exception is missing');
        } catch (LocaleNotInstalled $ex) {
            $this->assertSame('The locale is not installed: xx_XX.utf8, xx_XX', $ex->getMessage());
        }

        /**
         * A locale that is not installed changes nothing.
         */
        $this->assertSame('en_US.utf8', $translator->getLocale());
        $this->assertSame(LC_MESSAGES, $translator->getCategory());
        $this->assertSame('en_US.utf8', getenv('LC_ALL'));
        $this->assertSame('Hello', $translator->query('hi'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextSetLocaleWithoutLocale(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $this->expectException(ArgumentCountError::class);

        $translator->setLocale(LC_ALL);
    }
}
