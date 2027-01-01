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

use ArrayAccess;
use Phalcon\Contracts\Translate\Translator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Translate\Fake\FakeGettextFunctionExists;
use Phalcon\Tests\Unit\Translate\Fake\FakeGettextOptions;
use Phalcon\Tests\Unit\Translate\Fake\TranslateGettextTrait;
use Phalcon\Translate\Adapter\Gettext;
use Phalcon\Translate\Exceptions\LocaleNotInstalled;
use Phalcon\Translate\Exceptions\MissingGettextExtension;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;
use PHPUnit\Framework\Attributes\DataProvider;

use function setlocale;

final class ConstructTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @return array<string, array{array<array-key, string> | string}>
     */
    public static function emptyDirectories(): array
    {
        return [
            'text' => [''],
            'list' => [[]],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextConstruct(): void
    {

        $params     = $this->getGettextConfig();
        $translator = new Gettext(new InterpolatorFactory(), $params);

        $this->assertInstanceOf(ArrayAccess::class, $translator);
        $this->assertInstanceOf(Translator::class, $translator);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17917
     */
    public function testTranslateAdapterGettextConstructDefaultDomain(): void
    {
        new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $params                  = $this->getGettextConfig();
        $params['defaultDomain'] = 'other';
        $translator              = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'Heya';
        $actual   = $translator->query('hi');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17918
     */
    public function testTranslateAdapterGettextConstructChildOptions(): void
    {
        $directory  = $this->getGettextConfig()['directory'];
        $translator = new FakeGettextOptions(new InterpolatorFactory(), ['directory' => $directory]);

        $this->assertSame('en_US.utf8', $translator->getLocale());
        $this->assertSame('other', $translator->getDefaultDomain());
        $this->assertSame('Heya', $translator->query('hi'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    #[DataProvider('emptyDirectories')]
    public function testTranslateAdapterGettextConstructEmptyDirectory(array | string $directory): void
    {
        $params              = $this->getGettextConfig();
        $params['locale']    = 'ru_RU.utf8';
        $params['directory'] = $directory;

        try {
            new Gettext(new InterpolatorFactory(), $params);

            $this->fail('The exception is missing');
        } catch (MissingRequiredParameter $ex) {
            $this->assertSame("Parameter 'directory' is required", $ex->getMessage());
        }

        /**
         * The adapter checks the options before it changes the locale.
         */
        $this->assertSame('en_US.utf8', setlocale(LC_ALL, '0'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17912
     */
    public function testTranslateAdapterGettextConstructLocaleAsString(): void
    {
        $params           = $this->getGettextConfig();
        $params['locale'] = 'en_US.utf8';
        $translator       = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'en_US.utf8';
        $actual   = $translator->getLocale();
        $this->assertSame($expected, $actual);

        $expected = 'Hello';
        $actual   = $translator->query('hi');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextConstructLocaleNotInstalled(): void
    {
        $this->expectException(LocaleNotInstalled::class);
        $this->expectExceptionMessage('The locale is not installed: xx_XX.utf8');

        $params           = $this->getGettextConfig();
        $params['locale'] = 'xx_XX.utf8';

        new Gettext(new InterpolatorFactory(), $params);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextConstructNoGettextException(): void
    {

        $this->expectException(MissingGettextExtension::class);
        $this->expectExceptionMessage('This class requires the gettext extension for PHP');

        (new FakeGettextFunctionExists(
            new InterpolatorFactory(),
            ['locale' => 'en_US.utf8',]
        ));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextContentParamDirectoryExist(): void
    {

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'directory' is required");

        (new Gettext(new InterpolatorFactory(), ['locale' => 'en_US.utf8',]));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextContentParamLocaleExist(): void
    {

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'locale' is required");

        (new Gettext(new InterpolatorFactory(), []));
    }
}
