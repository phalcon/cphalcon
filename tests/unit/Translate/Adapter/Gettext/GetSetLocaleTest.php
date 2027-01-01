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
use function putenv;
use function setlocale;
use function sprintf;

use const LC_ALL;
use const LC_MESSAGES;
use const LC_NUMERIC;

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

        $this->assertSame('en_US.utf8', getenv('LANGUAGE'));

        $translator->setLocale(LC_MESSAGES, ['ru_RU.utf8']);

        $expected = 'ru_RU.utf8';
        $actual   = $translator->getLocale();
        $this->assertSame($expected, $actual);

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
     * @link   https://github.com/phalcon/cphalcon/issues/17917
     */
    public function testTranslateAdapterGettextSetLocaleCategoryAll(): void
    {
        $params             = $this->getGettextConfig();
        $params['locale']   = 'es_ES.utf8';
        $params['category'] = LC_ALL;
        $translator         = new Gettext(new InterpolatorFactory(), $params);

        $this->assertSame('Hola', $translator->query('hi'));
        $this->assertSame('1,50', sprintf('%.2f', 1.5));
        $this->assertSame('es_ES.utf8', getenv('LANGUAGE'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17917
     */
    public function testTranslateAdapterGettextSetLocaleCategoryMessages(): void
    {
        putenv('LANG=C');
        putenv('LC_ALL=C');

        $params           = $this->getGettextConfig();
        $params['locale'] = 'es_ES.utf8';
        $translator       = new Gettext(new InterpolatorFactory(), $params);

        $this->assertSame('Hola', $translator->query('hi'));
        $this->assertSame('es_ES.utf8', setlocale(LC_MESSAGES, '0'));
        $this->assertSame('es_ES.utf8', getenv('LANGUAGE'));

        /**
         * All that is not about messages stays the same.
         */
        $this->assertSame('1.50', sprintf('%.2f', 1.5));
        $this->assertSame('en_US.utf8', setlocale(LC_NUMERIC, '0'));
        $this->assertSame('C', getenv('LANG'));
        $this->assertSame('C', getenv('LC_ALL'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17917
     */
    public function testTranslateAdapterGettextSetLocaleCategoryNumeric(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $translator->setLocale(LC_NUMERIC, 'es_ES.utf8');

        $this->assertSame('1,50', sprintf('%.2f', 1.5));
        $this->assertSame('en_US.utf8', getenv('LANGUAGE'));
        $this->assertSame('en_US.utf8', setlocale(LC_MESSAGES, '0'));
        $this->assertSame('Hello', $translator->query('hi'));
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
        $this->assertSame('en_US.utf8', getenv('LANGUAGE'));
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
