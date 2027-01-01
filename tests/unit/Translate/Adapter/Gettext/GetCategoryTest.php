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
use Phalcon\Translate\InterpolatorFactory;
use TypeError;

use const LC_MESSAGES;

final class GetCategoryTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextGetCategory(): void
    {

        $params     = $this->getGettextConfig();
        $translator = new Gettext(new InterpolatorFactory(), $params);

        $actual = $translator->getCategory();
        $this->assertSame(LC_MESSAGES, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17917
     */
    public function testTranslateAdapterGettextGetCategoryDefault(): void
    {
        $params = $this->getGettextConfig();
        unset($params['category'], $params['defaultDomain']);

        $translator = new Gettext(new InterpolatorFactory(), $params);

        $this->assertSame(LC_MESSAGES, $translator->getCategory());
        $this->assertSame('messages', $translator->getDefaultDomain());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/867
     */
    public function testTranslateAdapterGettextGetCategoryNotNumeric(): void
    {
        $params             = $this->getGettextConfig();
        $params['category'] = 'abc';

        $this->expectException(TypeError::class);

        new Gettext(new InterpolatorFactory(), $params);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/867
     */
    public function testTranslateAdapterGettextGetCategoryNumericString(): void
    {
        $params             = $this->getGettextConfig();
        $params['category'] = (string) LC_MESSAGES;

        $translator = new Gettext(new InterpolatorFactory(), $params);

        $actual = $translator->getCategory();
        $this->assertSame(LC_MESSAGES, $actual);
    }
}
