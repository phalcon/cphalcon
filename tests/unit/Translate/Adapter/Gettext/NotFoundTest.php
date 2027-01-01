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

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Translate\Fake\TranslateGettextTrait;
use Phalcon\Translate\Adapter\Gettext;
use Phalcon\Translate\Exceptions\KeyNotFound;
use Phalcon\Translate\InterpolatorFactory;

final class NotFoundTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextNotFound(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $expected = 'unknown';
        $actual   = $translator->query('unknown');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextNotFoundEmptyKey(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $expected = '';
        $actual   = $translator->query('');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextNotFoundEmptyKeyTriggerError(): void
    {
        $this->expectException(KeyNotFound::class);
        $this->expectExceptionMessage('Cannot find translation key: ');

        $params                 = $this->getGettextConfig();
        $params['triggerError'] = true;
        $translator             = new Gettext(new InterpolatorFactory(), $params);

        $translator->query('');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    public function testTranslateAdapterGettextNotFoundPlaceholders(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $expected = 'Bye Ann';
        $actual   = $translator->query('Bye %name%', ['name' => 'Ann']);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextNotFoundTriggerError(): void
    {
        $this->expectException(KeyNotFound::class);
        $this->expectExceptionMessage('Cannot find translation key: unknown');

        $params                 = $this->getGettextConfig();
        $params['triggerError'] = true;
        $translator             = new Gettext(new InterpolatorFactory(), $params);

        $translator->query('unknown');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextNotFoundTriggerErrorTranslationSameAsKey(): void
    {
        $params                 = $this->getGettextConfig();
        $params['triggerError'] = true;
        $translator             = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'OK';
        $actual   = $translator->query('OK');
        $this->assertSame($expected, $actual);
    }
}
