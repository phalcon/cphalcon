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

namespace Phalcon\Tests\Unit\Auth\Guard;

use Phalcon\Auth\Adapter\AbstractAdapter;
use Phalcon\Auth\Adapter\Config\MemoryAdapterConfig;
use Phalcon\Auth\Adapter\Config\ModelAdapterConfig;
use Phalcon\Auth\Adapter\Memory;
use Phalcon\Auth\Adapter\Model;
use Phalcon\Auth\Guard\Config\TokenGuardConfig;
use Phalcon\Auth\Guard\Session;
use Phalcon\Auth\Guard\Token;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Auth\Fake\FakeAuthUserModel;
use Phalcon\Tests\Unit\Auth\Fake\FakeCookies;
use Phalcon\Tests\Unit\Auth\Fake\FakeRequest;
use Phalcon\Tests\Unit\Auth\Fake\FakeSecurity;
use Phalcon\Tests\Unit\Auth\Fake\FakeSessionManager;
use PHPUnit\Framework\Attributes\DataProvider;

final class CredentialTimingTest extends AbstractUnitTestCase
{
    private FakeSecurity $hasher;

    protected function setUp(): void
    {
        $this->hasher = new FakeSecurity();
        $this->hasher->setWorkFactor(5);

        FakeAuthUserModel::$rows = [
            [
                'id'        => 1,
                'email'     => 'alice@example.com',
                'password'  => $this->hasher->hash('secret'),
                'api_token' => 'abcdef123',
            ],
        ];

        $this->hasher->costs = [];
    }

    protected function tearDown(): void
    {
        FakeAuthUserModel::$rows = [];
    }

    /**
     * @return array<string, array{string, array<string, mixed>, list<int>}>
     */
    public static function providerCredentials(): array
    {
        $examples = [];
        foreach ([Memory::class, Model::class] as $adapter) {
            $name = $adapter . ', ';

            $examples[$name . 'wrong password'] = [$adapter, ['password' => 'wrong'], [5]];
            $examples[$name . 'empty password'] = [$adapter, ['password' => ''], [5]];
            $examples[$name . 'array']          = [$adapter, ['password' => ['x']], [5]];
            $examples[$name . 'null']           = [$adapter, ['password' => null], [5]];
            $examples[$name . 'no password']    = [$adapter, [], []];
        }

        return $examples;
    }

    /**
     * A login attempt for a real account and one for an unknown account must do
     * the same hash work, with the work factor of the application. So the time
     * of the response does not show whether the account exists.
     *
     * @param array<string, mixed> $credentials
     * @param list<int>            $expected
     */
    #[DataProvider('providerCredentials')]
    public function testFoundAndNotFoundPerformEqualHashWork(
        string $adapter,
        array $credentials,
        array $expected
    ): void {
        $guard = new Session(
            $this->getAdapter($adapter),
            new FakeRequest(),
            new FakeCookies(),
            new FakeSessionManager()
        );

        // Existing account
        $this->assertFalse($guard->attempt(['email' => 'alice@example.com'] + $credentials));
        $this->assertSame($expected, $this->hasher->costs);

        // Unknown account
        $this->hasher->costs = [];
        $this->assertFalse($guard->attempt(['email' => 'nobody@example.com'] + $credentials));
        $this->assertSame($expected, $this->hasher->costs);
    }

    /**
     * A token has no password, so an unknown one must not cost the time of a hash
     */
    public function testUnknownTokenPerformsNoHashWork(): void
    {
        foreach ([Memory::class, Model::class] as $adapter) {
            $guard = new Token(
                $this->getAdapter($adapter),
                new FakeRequest(),
                new TokenGuardConfig('api_token', 'api_token')
            );

            $this->assertTrue($guard->validate(['api_token' => 'abcdef123']));
            $this->assertFalse($guard->validate(['api_token' => 'unknown']));
            $this->assertSame([], $this->hasher->costs);
        }
    }

    private function getAdapter(string $adapter): AbstractAdapter
    {
        if (Model::class === $adapter) {
            return new Model($this->hasher, new ModelAdapterConfig(FakeAuthUserModel::class));
        }

        return new Memory($this->hasher, new MemoryAdapterConfig(FakeAuthUserModel::$rows));
    }
}
