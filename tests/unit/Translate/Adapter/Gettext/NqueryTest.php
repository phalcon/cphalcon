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
use PHPUnit\Framework\Attributes\DataProvider;

final class NqueryTest extends AbstractUnitTestCase
{
    use TranslateGettextTrait;

    /**
     * @return array<string, array{string, string, int, string | null, string}>
     */
    public static function missingKeys(): array
    {
        return [
            'singular'     => ['mouse', 'mice', 1, null, 'mouse'],
            'plural'       => ['mouse', 'mice', 2, null, 'mice'],
            'other domain' => ['file', 'files', 2, 'other', 'files'],
            'empty key'    => ['', 'mice', 2, null, ''],
            'same texts'   => ['sheep', 'sheep', 2, null, 'sheep'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterGettextNquery(): void
    {

        $params     = $this->getGettextConfig();
        $translator = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'two files';
        $actual   = $translator->nquery('file', 'files', 2);
        $this->assertSame($expected, $actual);

        $expected = 'two files';
        $actual   = $translator->nquery('file', 'files', 2, [], 'messages');
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    #[DataProvider('missingKeys')]
    public function testTranslateAdapterGettextNqueryNotFound(
        string $singular,
        string $plural,
        int $count,
        string | null $domain,
        string $expected
    ): void {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $actual = $translator->nquery($singular, $plural, $count, [], $domain);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    public function testTranslateAdapterGettextNqueryNotFoundPlaceholders(): void
    {
        $translator = new Gettext(new InterpolatorFactory(), $this->getGettextConfig());

        $expected = '2 mice';
        $actual   = $translator->nquery('%count% mouse', '%count% mice', 2, ['count' => '2']);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    #[DataProvider('missingKeys')]
    public function testTranslateAdapterGettextNqueryNotFoundTriggerError(
        string $singular,
        string $plural,
        int $count,
        string | null $domain,
        string $expected
    ): void {
        $this->expectException(KeyNotFound::class);
        $this->expectExceptionMessage('Cannot find translation key: ' . $expected);

        $params                 = $this->getGettextConfig();
        $params['triggerError'] = true;
        $translator             = new Gettext(new InterpolatorFactory(), $params);

        $translator->nquery($singular, $plural, $count, [], $domain);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17915
     */
    public function testTranslateAdapterGettextNqueryTriggerErrorTranslationSameAsKey(): void
    {
        $params                 = $this->getGettextConfig();
        $params['triggerError'] = true;
        $translator             = new Gettext(new InterpolatorFactory(), $params);

        $expected = 'item';
        $actual   = $translator->nquery('item', 'items', 1);
        $this->assertSame($expected, $actual);

        $expected = 'items';
        $actual   = $translator->nquery('item', 'items', 2, [], 'messages');
        $this->assertSame($expected, $actual);
    }
}
