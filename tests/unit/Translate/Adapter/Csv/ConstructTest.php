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

use ArrayAccess;
use Phalcon\Contracts\Translate\Translator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use Phalcon\Tests\Unit\Translate\Fake\FakeCsvFopen;
use Phalcon\Tests\Unit\Translate\Fake\TranslateCsvTrait;
use Phalcon\Translate\Adapter\Csv;
use Phalcon\Translate\Exceptions\FileOpenError;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;

use function base64_encode;

final class ConstructTest extends AbstractUnitTestCase
{
    use TranslateCsvTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterCsvConstruct(): void
    {

        $language   = $this->getCsvConfig()['en'];
        $translator = new Csv(new InterpolatorFactory(), $language);

        $this->assertInstanceOf(ArrayAccess::class, $translator);
        $this->assertInstanceOf(Translator::class, $translator);
    }

    /**
     * A blank line in the file is ignored.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-20
     *
     * @issue  https://github.com/phalcon/phalcon/issues/882
     */
    public function testTranslateAdapterCsvConstructBlankLine(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            [
                'content' => 'data://text/plain;base64,' . base64_encode("a;b\n\nc;d\n"),
            ]
        );

        $this->assertSame(['a' => 'b', 'c' => 'd'], $translator->toArray());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17914
     */
    public function testTranslateAdapterCsvConstructCommentLine(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            [
                'content' => 'data://text/plain;base64,' . base64_encode("#a;b\nc;#d\n"),
            ]
        );

        $expected = ['c' => '#d'];
        $actual   = $translator->toArray();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/883
     */
    public function testTranslateAdapterCsvConstructContentInt(): void
    {
        $this->expectException(FileOpenError::class);
        $this->expectExceptionMessage("Error opening translation file '123'");

        new FakeCsvFopen(new InterpolatorFactory(), ['content' => 123]);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/883
     */
    public function testTranslateAdapterCsvConstructDelimiterInt(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            [
                'content'   => 'data://text/plain;base64,' . base64_encode("hi1Hello\n"),
                'delimiter' => 1,
            ]
        );

        $this->assertSame('Hello', $translator->query('hi'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17914
     */
    public function testTranslateAdapterCsvConstructEscape(): void
    {
        $translator = new Csv(
            new InterpolatorFactory(),
            [
                'content' => 'data://text/plain;base64,' . base64_encode('"a!";b";"c"'),
                'escape'  => '!',
            ]
        );

        $expected = ['a!";b' => 'c'];
        $actual   = $translator->toArray();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterCsvContentParamExist(): void
    {

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'content' is required");

        (new Csv(new InterpolatorFactory(), []));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterCsvErrorLoadingFile(): void
    {

        $message = "Error opening translation file '"
            . Talon::settings()->supportPath('assets/translation/csv/en.csv')
            . "'";
        $this->expectException(FileOpenError::class);
        $this->expectExceptionMessage($message);

        $language = $this->getCsvConfig()['en'];
        (new FakeCsvFopen(new InterpolatorFactory(), $language));
    }
}
