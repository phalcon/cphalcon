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

final class HasTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextHas(): void
    {

        $params     = $this->getGettextConfig();
        $translator = new Gettext(new InterpolatorFactory(), $params);

        $actual = $translator->has('hi');
        $this->assertTrue($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextHasMissingKey(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $actual = $translator->has('unknown');
        $this->assertFalse($actual);

        $actual = $translator->has('');
        $this->assertFalse($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17913
     */
    public function testTranslateAdapterGettextHasTranslationSameAsKey(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $actual = $translator->has('OK');
        $this->assertTrue($actual);

        $actual = $translator->has('item');
        $this->assertTrue($actual);
    }
}
