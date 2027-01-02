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

namespace Phalcon\Tests\Unit\ADR\Responder\RedirectResponder;

use Phalcon\ADR\Payload\Payload;
use Phalcon\ADR\Responder\Redirect;
use Phalcon\ADR\Responder\RedirectResponder;
use Phalcon\Http\Request;
use Phalcon\Http\Response;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class InvokeTest extends AbstractUnitTestCase
{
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
     * An explicit external redirect opts out of the gate.
     */
    public function testAdrResponderRedirectResponderAllowsExplicitExternal(): void
    {
        $responder = new RedirectResponder();
        $payload   = (new Payload())->withResult(
            new Redirect('https://payments.example.com', 303, true)
        );

        $result = $responder(new Request(), new Response(), $payload);

        $this->assertSame(
            'https://payments.example.com',
            $result->getHeaders()->get('Location')
        );
    }

    /**
     * An internal redirect must refuse a protocol-relative or absolute target
     * so a request-derived value cannot become an open redirect (CWE-601).
     */
    public function testAdrResponderRedirectResponderBlocksOpenRedirect(): void
    {
        $responder = new RedirectResponder();

        foreach (['//evil.tld', 'http://evil.tld/x', 'javascript:alert(1)'] as $target) {
            $payload = (new Payload())->withResult(new Redirect($target));
            $result  = $responder(new Request(), new Response(), $payload);

            $this->assertSame('/', $result->getHeaders()->get('Location'));
        }
    }

    /**
     * Unit Tests Phalcon\ADR\Responder\RedirectResponder :: __invoke()
     */
    public function testAdrResponderRedirectResponderInvoke(): void
    {
        $responder = new RedirectResponder();
        $payload   = (new Payload())->withResult(new Redirect('/login', 303));

        $result = $responder(new Request(), new Response(), $payload);

        $this->assertSame(303, $result->getStatusCode());
        $this->assertSame('/login', $result->getHeaders()->get('Location'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerOtherHost')]
    public function testAdrResponderRedirectResponderOtherHost(string $location): void
    {
        $responder = new RedirectResponder();
        $payload   = (new Payload())->withResult(new Redirect($location));
        $result    = $responder(new Request(), new Response(), $payload);

        $this->assertSame('/', $result->getHeaders()->get('Location'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerSameHost')]
    public function testAdrResponderRedirectResponderSameHost(string $location): void
    {
        $responder = new RedirectResponder();
        $payload   = (new Payload())->withResult(new Redirect($location));
        $result    = $responder(new Request(), new Response(), $payload);

        $this->assertSame($location, $result->getHeaders()->get('Location'));
    }
}
