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
use Phalcon\Talon\Talon;
use Phalcon\Tests\Unit\Translate\Fake\TranslateGettextTrait;
use Phalcon\Translate\Adapter\Gettext;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;

use function bind_textdomain_codeset;
use function bindtextdomain;

final class GetSetDirectoryTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextGetSetDirectory(): void
    {

        $params = $this->getGettextConfig();

        $translator = new Gettext(new InterpolatorFactory(), $params);

        $expected = Talon::settings()->supportPath('assets/translation/gettext');
        $actual   = $translator->getDirectory();
        $this->assertSame($expected, $actual);

        $translator->setDirectory(Talon::settings()->dataPath() . '/');

        $expected = Talon::settings()->dataPath() . '/';
        $actual   = $translator->getDirectory();
        $this->assertSame($expected, $actual);

        $translator->setDirectory(['en_US.utf8' => Talon::settings()->dataPath() . '/']);

        $expected = ['en_US.utf8' => Talon::settings()->dataPath() . '/'];
        $actual   = $translator->getDirectory();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/883
     */
    public function testTranslateAdapterGettextGetSetDirectoryInt(): void
    {
        $params              = $this->getGettextConfig();
        $params['directory'] = 123;

        $translator = new Gettext(new InterpolatorFactory(), $params);

        $this->assertInstanceOf(Gettext::class, $translator);

        $translator->setDirectory(['messages' => 123]);

        $this->assertInstanceOf(Gettext::class, $translator);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextSetDirectoryBindsDomains(): void
    {
        $directory               = Talon::settings()->supportPath('assets/translation/gettext');
        $params                  = $this->getGettextConfig();
        $params['defaultDomain'] = 'bind-default';
        $translator              = new Gettext(new InterpolatorFactory(), $params);

        $this->assertSame($directory, bindtextdomain('bind-default', null));
        $this->assertSame('UTF-8', bind_textdomain_codeset('bind-default', null));

        $translator->setDirectory(
            [
                'bind-one' => $directory,
                'bind-two' => $directory,
            ]
        );

        $this->assertSame($directory, bindtextdomain('bind-one', null));
        $this->assertSame('UTF-8', bind_textdomain_codeset('bind-one', null));
        $this->assertSame($directory, bindtextdomain('bind-two', null));
        $this->assertSame('UTF-8', bind_textdomain_codeset('bind-two', null));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17916
     */
    public function testTranslateAdapterGettextSetDirectoryEmpty(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'directory' is required");

        $translator->setDirectory('');
    }
}
