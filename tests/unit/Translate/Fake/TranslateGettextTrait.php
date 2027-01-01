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

namespace Phalcon\Tests\Unit\Translate\Fake;

use Phalcon\Talon\Talon;

use function getenv;
use function putenv;
use function setlocale;

use const LC_ALL;
use const LC_COLLATE;
use const LC_CTYPE;
use const LC_MESSAGES;
use const LC_MONETARY;
use const LC_NUMERIC;
use const LC_TIME;

trait TranslateGettextTrait
{
    /**
     * @var array<string, false | string>
     */
    private array $environment = [];

    /**
     * @var array<int, string>
     */
    private array $processLocales = [];

    /**
     * Executed before each test
     */
    public function setUp(): void
    {
        $this->checkExtensionIsLoaded('gettext');

        foreach ([LC_COLLATE, LC_CTYPE, LC_MESSAGES, LC_MONETARY, LC_NUMERIC, LC_TIME] as $category) {
            $this->processLocales[$category] = (string) setlocale($category, '0');
        }

        foreach (['LANG', 'LANGUAGE', 'LC_ALL'] as $name) {
            $this->environment[$name] = getenv($name);
        }

        if (!setlocale(LC_ALL, 'en_US.utf8')) {
            $this->markTestSkipped('Locale en_US.utf8 not enabled');
        }
    }

    /**
     * The adapter changes the locale of the process. The next tests must not
     * get it.
     */
    public function tearDown(): void
    {
        foreach ($this->environment as $name => $value) {
            putenv($value === false ? $name : $name . '=' . $value);
        }

        foreach ($this->processLocales as $category => $locale) {
            setlocale($category, $locale);
        }
    }

    protected function getGettextConfig(): array
    {

        return ['locale'    => ['en_US.utf8'],
            'defaultDomain' => 'messages',
            'directory'     => Talon::settings()->supportPath('assets/translation/gettext'),
            'category'      => LC_MESSAGES,];
    }
}
