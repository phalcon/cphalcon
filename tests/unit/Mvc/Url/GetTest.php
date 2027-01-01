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

namespace Phalcon\Tests\Unit\Mvc\Url;

use Phalcon\Mvc\Router;
use Phalcon\Mvc\Url;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class GetTest extends AbstractUnitTestCase
{
    public static function getExamples(): array
    {
        return [
            [
                'https://phalcon.io',
                null,
            ],
            [
                'https://phalcon.io',
                '',
            ],
            [
                'https://phalcon.io/',
                '/',
            ],
            [
                'https://phalcon.io/en/team',
                '/en/team',
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetAppendsArgsWhenUriHasNoQueryString(): void
    {
        $url = new Url();
        $url->setBaseUri('/');

        $expected = '/show/products?id=1&name=Carrots';
        $actual   = $url->get(
            'show/products',
            ['id' => 1, 'name' => 'Carrots']
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetAppendsArgsWithAmpersandWhenUriHasQueryString(): void
    {
        $url = new Url();

        $expected = 'http://example.com?page=1&page=5';
        $actual   = $url->get(
            'http://example.com?page=1',
            ['page' => 5]
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-13
     * @issue  https://github.com/phalcon/cphalcon/issues/17007
     */
    public function testGetIgnoresHostnameWhenRouteHasNone(): void
    {
        $router = new Router(false);
        $router->add('/about', [
            'controller' => 'pages',
            'action'     => 'about',
        ])->setName('about');

        $url = new Url($router);
        $url->setBaseUri('/');

        $expected = '/about';
        $actual   = $url->get(['for' => 'about']);

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     * @issue  https://github.com/phalcon/cphalcon/issues/17924
     */
    public function testGetKeepsLeadingSlashesOfBaseUriWithNoScheme(): void
    {
        $url = new Url();

        $url->setBaseUri('//www.example.com/');

        $expected = '//www.example.com/products/edit/1?page=2';
        $actual   = $url->get('/products//edit/1', ['page' => 2]);

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetReplaceArgsMergesNewKeysWithExistingQuery(): void
    {
        $url = new Url();

        $actual = $url->get(
            'http://example.com?page=1&sort=asc',
            ['page' => 5, 'limit' => 20],
            null,
            null,
            true
        );

        parse_str(parse_url($actual, PHP_URL_QUERY), $query);

        $this->assertSame('5', $query['page']);
        $this->assertSame('asc', $query['sort']);
        $this->assertSame('20', $query['limit']);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetReplaceArgsOverridesExistingQueryKeys(): void
    {
        $url = new Url();

        $expected = 'http://example.com?page=5';
        $actual   = $url->get(
            'http://example.com?page=1',
            ['page' => 5],
            null,
            null,
            true
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetReplaceArgsWithNoExistingQueryStillAppends(): void
    {
        $url = new Url();

        $expected = 'http://example.com?page=5';
        $actual   = $url->get(
            'http://example.com',
            ['page' => 5],
            null,
            null,
            true
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-13
     * @issue  https://github.com/phalcon/cphalcon/issues/17007
     */
    public function testGetUsesProtocolRelativeUrlWhenRouteHasHostname(): void
    {
        $router = new Router(false);
        $router->add('/login', [
            'module'     => 'account',
            'controller' => 'auth',
            'action'     => 'login',
        ])->setHostname('account.company.com')
          ->setName('account_login');

        $url = new Url($router);
        $url->setBaseUri('/');

        $expected = '//account.company.com/login';
        $actual   = $url->get(['for' => 'account_login']);

        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-04
     */
    public function testGetUsesProvidedBaseUriOverInstanceBaseUri(): void
    {
        $url = new Url();

        $url->setBaseUri('https://phalcon.io/');

        $expected = 'https://example.com/products/edit/1';
        $actual   = $url->get(
            'products/edit/1',
            null,
            null,
            'https://example.com/'
        );

        $this->assertSame($expected, $actual);
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2018-11-13
     */
    #[DataProvider('getExamples')]
    public function testMvcUrlGet(
        string $expected,
        ?string $name
    ): void {
        $url = new Url();

        $url->setBaseUri('https://phalcon.io');

        $actual = $url->get($name);
        $this->assertEquals($expected, $actual);
    }
}
