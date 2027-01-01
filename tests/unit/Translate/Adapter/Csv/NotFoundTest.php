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

namespace Phalcon\Tests\Unit\Translate\Adapter\Csv;

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Translate\Adapter\Csv;
use Phalcon\Translate\InterpolatorFactory;

final class NotFoundTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17918
     */
    public function testTranslateAdapterCsvNotFound(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            ['content' => Talon::settings()->supportPath('assets/translation/csv/en.csv')]
        );

        $expected = 'unknown';
        $actual   = $translator->notFound('unknown');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    public function testTranslateAdapterCsvNotFoundPlaceholders(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            ['content' => Talon::settings()->supportPath('assets/translation/csv/en.csv')]
        );

        $expected = 'Bye Ann';
        $actual   = $translator->query('Bye %name%', ['name' => 'Ann']);
        $this->assertSame($expected, $actual);
    }
}
