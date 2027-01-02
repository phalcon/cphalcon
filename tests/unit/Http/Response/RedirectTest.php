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

namespace Phalcon\Tests\Unit\Http\Response;

use Phalcon\Mvc\Router;
use Phalcon\Mvc\Url;
use Phalcon\Tests\Support\Page\Http;
use Phalcon\Tests\Unit\Http\Helper\AbstractHttpBase;
use PHPUnit\Framework\Attributes\DataProvider;

final class RedirectTest extends AbstractHttpBase
{
    /**
     * @return array<string, array{string, string|null, string}>
     */
    public static function providerNamedRoute(): array
    {
        return [
            'path'                       => ['en', null, '/en/index'],
            'slash'                      => ['/example.com', null, '/example.com/index'],
            'backslash'                  => ['\\example.com', null, '/'],
            'tab'                        => ["\t/example.com", null, '/'],
            'route with a hostname'      => ['en', 'www.phalcon.io', '//www.phalcon.io/en/index'],
            'hostname and a backslash'   => ['\\example.com', 'www.phalcon.io', '/'],
        ];
    }

    /**
     * Browsers read a backslash as a slash, and remove a tab, a line end and
     * white space at the start
     *
     * @return array<string, array{string}>
     */
    public static function providerOtherHost(): array
    {
        return [
            'absolute'                 => ['https://example.com'],
            'absolute, upper case'     => ['HTTPS://example.com'],
            'no scheme'                => ['//example.com'],
            'script'                   => ['javascript:alert(1)'],
            'slash and backslash'      => ['/\\example.com/'],
            'one backslash'            => ['\\example.com'],
            'two backslashes'          => ['\\\\example.com'],
            'backslash in the path'    => ['/page\\..'],
            'tab between the slashes'  => ["/\t/example.com"],
            'line between the slashes' => ["/\r\n/example.com"],
            'tab at the start'         => ["\t/example.com"],
            'space at the start'       => [' https://example.com'],
            'tab in the scheme'        => ["ht\ttps://example.com"],
            'control at the start'     => ["\x01//example.com"],
            'delete character'         => ["/\x7F"],
        ];
    }

    /**
     * @return array<string, array{string}>
     */
    public static function providerSameHost(): array
    {
        return [
            'path'                      => ['/page/one'],
            'space in the path'         => ['/a page'],
            'backslash in the query'    => ['/page?next=\\x'],
            'backslash in the fragment' => ['/page#\\x'],
            'address in the query'      => ['/page?next=https://example.com'],
            'colon in the path'         => ['/page:1'],
            'UTF-8'                     => ['/página'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2014-10-08
     */
    public function testHttpResponseRedirectLocalUrl(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect(Http::REDIRECT_URI);

        $headers = $response->getHeaders();

        $expected = Http::MESSAGE_302_FOUND;
        $actual   = $headers->get(Http::STATUS);
        $this->assertSame($expected, $actual);

        $expected = '/' . Http::REDIRECT_URI;
        $actual   = $headers->get(Http::LOCATION);
        $this->assertSame($expected, $actual);

        $actual = $headers->get(Http::HTTP_302_FOUND);
        $this->assertNull($actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/11324
     * @author Phalcon Team <team@phalcon.io>
     * @since  2016-01-19
     */
    public function testHttpResponseRedirectLocalUrlWithNonStandardCode(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect(Http::REDIRECT_URI, false, 309);

        $headers = $response->getHeaders();

        $expected = Http::MESSAGE_302_FOUND;
        $actual   = $headers->get(Http::STATUS);
        $this->assertSame($expected, $actual);

        $expected = '/' . Http::REDIRECT_URI;
        $actual   = $headers->get(Http::LOCATION);
        $this->assertSame($expected, $actual);

        $actual = $headers->get(Http::HTTP_302_FOUND);
        $this->assertNull($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerNamedRoute')]
    public function testHttpResponseRedirectNamedRoute(string $language, ?string $hostname, string $expected): void
    {
        $router = new Router(false);
        $route  = $router->add('/{lang}/index', 'index::index')->setName('index-lang');
        if (null !== $hostname) {
            $route->setHostname($hostname);
        }

        $url = new Url($router);
        $url->setBaseUri('/');
        $this->container->setShared('url', $url);

        $response = $this->getResponseObject();
        $response->redirect(['for' => 'index-lang', 'lang' => $language]);

        $this->assertSame($expected, $response->getHeaders()->get(Http::LOCATION));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerOtherHost')]
    public function testHttpResponseRedirectOtherHost(string $location): void
    {
        $response = $this->getResponseObject();
        $response->redirect($location);

        $this->assertSame('/', $response->getHeaders()->get(Http::LOCATION));
    }

    /**
     * An absolute URL must not be honored without the externalRedirect flag
     * (open redirect, CWE-601).
     *
     * @author Phalcon Team <team@phalcon.io>
     */
    public function testHttpResponseRedirectRefusesAbsoluteWithoutExternalFlag(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect('http://evil.example.com/phish');

        $location = (string) $response->getHeaders()->get(Http::LOCATION);

        $this->assertStringNotContainsString('evil.example.com', $location);
    }

    /**
     * A protocol-relative target must not be honored on a local redirect, or
     * it becomes an open redirect (CWE-601).
     *
     * @author Phalcon Team <team@phalcon.io>
     */
    public function testHttpResponseRedirectRefusesProtocolRelative(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect('//evil.example.com/phish');

        $location = (string) $response->getHeaders()->get(Http::LOCATION);

        $this->assertStringNotContainsString('evil.example.com', $location);
        $this->assertStringStartsNotWith('//', $location);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/1182
     * @author Phalcon Team <team@phalcon.io>
     * @since  2014-10-08
     */
    public function testHttpResponseRedirectRemoteUrl301(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect(
            Http::TEST_URI,
            true,
            Http::CODE_301
        );

        $headers = $response->getHeaders();

        $expected = Http::MESSAGE_301_MOVED_PERMANENTLY;
        $actual   = $headers->get(Http::STATUS);
        $this->assertSame($expected, $actual);

        $expected = Http::TEST_URI;
        $actual   = $headers->get(Http::LOCATION);
        $this->assertSame($expected, $actual);

        $actual = $headers->get(Http::HTTP_302_FOUND);
        $this->assertFalse($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2014-10-08
     */
    public function testHttpResponseRedirectRemoteUrl302(): void
    {
        $response = $this->getResponseObject();

        $response->resetHeaders();
        $response->redirect(Http::TEST_URI, true);

        $headers = $response->getHeaders();

        $expected = Http::MESSAGE_302_FOUND;
        $actual   = $headers->get(Http::STATUS);
        $this->assertSame($expected, $actual);

        $expected = Http::TEST_URI;
        $actual   = $headers->get(Http::LOCATION);
        $this->assertSame($expected, $actual);

        $actual = $headers->get(Http::HTTP_302_FOUND);
        $this->assertNull($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerSameHost')]
    public function testHttpResponseRedirectSameHost(string $location): void
    {
        $response = $this->getResponseObject();
        $response->redirect($location);

        $this->assertSame($location, $response->getHeaders()->get(Http::LOCATION));
    }
}
