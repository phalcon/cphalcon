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

use Phalcon\Di\FactoryDefault;
use Phalcon\Http\Request;
use Phalcon\Tests\Support\Page\Http;
use Phalcon\Tests\Unit\Http\Fake\FakeRequest;
use Phalcon\Tests\Unit\Http\Helper\AbstractHttpBase;
use PHPUnit\Framework\Attributes\DataProvider;

final class GetClientAddressTest extends AbstractHttpBase
{
    /**
     * @return array<string, array{string}>
     */
    public static function providerIncorrectProxyHeader(): array
    {
        return [
            'address with a port'   => ['25.25.25.7:51234'],
            'empty'                 => [''],
            'more than one address' => ['25.25.25.7, 8.8.4.4'],
            'text'                  => ['any text'],
        ];
    }

    /**
     * @return array<string, array{string, list<string>, string, string}>
     */
    public static function providerProxyHeader(): array
    {
        return [
            'sender in the list'      => ['10.0.0.1', ['10.0.0.0/24'], '8.8.8.8', '8.8.8.8'],
            'sender not in the list'  => ['25.25.25.1', ['10.0.0.0/24'], '8.8.8.8', '25.25.25.1'],
            'private address'         => ['10.0.0.1', ['10.0.0.1'], '192.168.1.5', '192.168.1.5'],
            'IPv6'                    => ['10.0.0.1', ['10.0.0.1'], '2001:db8::1', '2001:db8::1'],
            'text'                    => ['10.0.0.1', ['10.0.0.1'], 'any text', '10.0.0.1'],
            'text, no list'           => ['10.0.0.1', [], "1' OR 1=1", '10.0.0.1'],
            'more than one address'   => ['10.0.0.1', ['10.0.0.1'], '8.8.8.8, 8.8.4.4', '10.0.0.1'],
            'empty'                   => ['10.0.0.1', ['10.0.0.1'], '', '10.0.0.1'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-17
     */
    public function testHttpRequestGetClientAddress(): void
    {
        $_SERVER['REMOTE_ADDR'] = Http::TEST_IP_THREE;

        $request = new Request();

        $expected = Http::TEST_IP_THREE;
        $actual   = $request->getClientAddress();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-17
     */
    public function testHttpRequestGetClientAddressIncorrect(): void
    {
        $_SERVER['REMOTE_ADDR'] = [Http::TEST_IP_THREE];

        $request = new Request();

        $actual = $request->getClientAddress();
        $this->assertFalse($actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-17
     */
    public function testHttpRequestGetClientAddressIpv6(): void
    {
        $_SERVER['REMOTE_ADDR'] = Http::TEST_IP_IPV6;

        $request = new Request();

        $expected = Http::TEST_IP_IPV6;
        $actual   = $request->getClientAddress();
        $this->assertSame($expected, $actual);
    }

    /**
     * The header is used only from a trusted proxy, and only if it is an address
     *
     * @param list<string> $proxies
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerProxyHeader')]
    public function testHttpRequestGetClientAddressProxyHeader(
        string $remote,
        array $proxies,
        string $header,
        string $expected
    ): void {
        $_SERVER['REMOTE_ADDR']    = $remote;
        $_SERVER['HTTP_X_REAL_IP'] = $header;

        $request = new Request();
        $request->setDI(new FactoryDefault());
        $request->setTrustedProxies($proxies);
        $request->setTrustedProxyHeader('HTTP_X_REAL_IP');

        $this->assertSame($expected, $request->getClientAddress(true));
        $this->assertSame($remote, $request->getClientAddress());
    }

    /**
     * The client can write the other header
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerIncorrectProxyHeader')]
    public function testHttpRequestGetClientAddressProxyHeaderIncorrect(string $header): void
    {
        $_SERVER['REMOTE_ADDR']          = '10.0.0.1';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '8.8.8.8, 10.0.0.1';
        $_SERVER['HTTP_X_REAL_IP']       = $header;

        $request = new Request();
        $request->setDI(new FactoryDefault());
        $request->setTrustedProxies(['10.0.0.1']);
        $request->setTrustedProxyHeader('HTTP_X_REAL_IP');

        $this->assertSame('10.0.0.1', $request->getClientAddress(true));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2025-07-11
     */
    public function testHttpRequestGetClientAddressTrustForwardedHeader(): void
    {
        $container = new FactoryDefault();

        // skip private IP and return the first non-private and non-reserved IP
        $_SERVER['REMOTE_ADDR']          = '25.25.25.25';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '10.4.6.1,25.25.25.25';

        $request = new Request();
        $request->setDI($container);

        $expected = '25.25.25.25';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-17
     */
    public function testHttpRequestGetClientAddressTrustForwardedHeaderClientIp(): void
    {
        $container                 = new FactoryDefault();
        $_SERVER['REMOTE_ADDR']    = Http::TEST_IP_THREE;
        $_SERVER['HTTP_CLIENT_IP'] = Http::TEST_IP_TWO;

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxyHeader('HTTP_CLIENT_IP');

        $expected = Http::TEST_IP_TWO;
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2025-07-11
     */
    public function testHttpRequestGetClientAddressTrustForwardedHeaderWithInvalidTrustedProxy(): void
    {
        $container = new FactoryDefault();

        $_SERVER['REMOTE_ADDR']          = '1.1.1.1';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '8.8.8.8,1.1.1.1';

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxies([
            '25.25.25.0/24'
        ]);

        $expected = '1.1.1.1';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2025-07-11
     */
    public function testHttpRequestGetClientAddressTrustForwardedHeaderWithNonPublicProxyIps(): void
    {
        $container = new FactoryDefault();

        $_SERVER['REMOTE_ADDR']          = '192.168.0.10';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '10.4.5.3,192.168.0.10';

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxies([
            '192.168.0.10'
        ]);

        $expected = '192.168.0.10';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2025-07-11
     */
    public function testHttpRequestGetClientAddressTrustForwardedHeaderWithValidTrustedProxy(): void
    {
        $container = new FactoryDefault();

        $_SERVER['REMOTE_ADDR']          = '25.25.25.1';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '8.8.8.8,25.25.25.1';

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxies([
            '25.25.25.0/24'
        ]);

        $expected = '8.8.8.8';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * The plain-IP branch must also check every configured trusted proxy,
     * not only the first one (CWE-290).
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-08-25
     */
    public function testHttpRequestGetClientAddressTrustsSecondExactProxy(): void
    {
        $container = new FactoryDefault();

        // REMOTE_ADDR matches the SECOND trusted proxy, given as a plain IP.
        $_SERVER['REMOTE_ADDR']          = '25.25.25.1';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '8.8.8.8,25.25.25.1';

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxies([
            '10.0.0.1',
            '25.25.25.1',
        ]);

        $expected = '8.8.8.8';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * Every configured trusted proxy must be checked, not only the first one
     * (the peer can match any entry) (CWE-290).
     *
     * @author Phalcon Team <team@phalcon.io>
     */
    public function testHttpRequestGetClientAddressTrustsSecondProxy(): void
    {
        $container = new FactoryDefault();

        // REMOTE_ADDR matches the SECOND trusted proxy, not the first.
        $_SERVER['REMOTE_ADDR']          = '25.25.25.1';
        $_SERVER['HTTP_X_FORWARDED_FOR'] = '8.8.8.8,25.25.25.1';

        $request = new Request();
        $request->setDI($container);
        $request->setTrustedProxies([
            '198.51.100.0/24',
            '25.25.25.0/24',
        ]);

        $expected = '8.8.8.8';
        $actual   = $request->getClientAddress(true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2025-07-11
     */
    public function testHttpRequestSetTrustedProxies(): void
    {
        $container = new FactoryDefault();

        $request = new FakeRequest();
        $request->setDI($container);
        $request->setTrustedProxies([
            '25.25.25.0/24'
        ]);

        $expected = ['25.25.25.0/24'];
        $actual   = $request->getTrustedProxies();
        $this->assertSame($expected, $actual);
    }
}
