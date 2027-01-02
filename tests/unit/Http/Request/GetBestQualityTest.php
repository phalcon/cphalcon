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

namespace Phalcon\Tests\Unit\Http\Request;

use Phalcon\Tests\Unit\Http\Helper\AbstractHttpBase;
use PHPUnit\Framework\Attributes\DataProvider;

final class GetBestQualityTest extends AbstractHttpBase
{
    /**
     * @return array[]
     */
    public static function getExamples(): array
    {
        return [
            ['', ''],
            [';', ''],
            ['q=0.9', ''],
            ['x=y', ''],
            ['q=0,x=y', ''],
            ['de,q=0.9', 'de'],
            ['de;q=0.5,x=y', 'de'],
            ['q=0.9,de', 'de'],
            ['q=1.0,de', 'de'],
            ['q=0.9,de;q=0.5', 'de'],
            ['q=0.9,de;q=0', 'de'],
            ['x=y,de', 'de'],
            [' ,de', 'de'],
            ['es,es-ar;q=0.8,en;q=0.5', 'es'],
            ['es;q=0.5,es-ar;q=0.8,en;q=0.5', 'es-ar'],
        ];
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2026-12-28
     *
     * @issue        https://github.com/phalcon/cphalcon/issues/17864
     */
    #[DataProvider('getExamples')]
    public function testHttpRequestGetBestQuality(
        string $header,
        string $expected
    ): void {
        $request = $this->getRequestObject();

        $_SERVER['HTTP_ACCEPT']          = $header;
        $_SERVER['HTTP_ACCEPT_CHARSET']  = $header;
        $_SERVER['HTTP_ACCEPT_LANGUAGE'] = $header;

        $actual = $request->getBestAccept();
        $this->assertSame($expected, $actual);

        $actual = $request->getBestCharset();
        $this->assertSame($expected, $actual);

        $actual = $request->getBestLanguage();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-28
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17864
     */
    public function testHttpRequestGetBestQualityNameWithNoQuality(): void
    {
        $request = $this->getRequestObject();

        $_SERVER['HTTP_ACCEPT_LANGUAGE'] = 'language=de';

        $expected = 'de';
        $actual   = $request->getBestLanguage();
        $this->assertSame($expected, $actual);

        $_SERVER['HTTP_ACCEPT_LANGUAGE'] = 'language=de,en;q=0.5';

        $expected = 'en';
        $actual   = $request->getBestLanguage();
        $this->assertSame($expected, $actual);
    }
}
