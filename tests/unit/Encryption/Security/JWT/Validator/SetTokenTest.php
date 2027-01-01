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

namespace Phalcon\Tests\Unit\Encryption\Security\JWT\Validator;

use DateTimeImmutable;
use Phalcon\Encryption\Security\JWT\Signer\Hmac;
use Phalcon\Encryption\Security\JWT\Token\Enum;
use Phalcon\Encryption\Security\JWT\Token\Item;
use Phalcon\Encryption\Security\JWT\Token\Signature;
use Phalcon\Encryption\Security\JWT\Token\Token;
use Phalcon\Encryption\Security\JWT\Validator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Encryption\Fake\JWTTrait;
use Phalcon\Time\Clock\FrozenClock;

final class SetTokenTest extends AbstractUnitTestCase
{
    use JWTTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testEncryptionSecurityJWTValidatorSetToken(): void
    {
        $token1    = $this->newToken();
        $token2    = $this->newToken(Hmac::class, 5);
        $now       = strtotime("+1 second");
        $validator = new Validator($token1);
        $this->assertInstanceOf(Validator::class, $validator);
        $this->assertInstanceOf(
            Validator::class,
            $validator->validateIssuedAt($now)
        );

        $validator->setToken($token2);
        $validator->validateIssuedAt($now);

        $expected = ["Validation: the token cannot be used yet (future)"];
        $actual   = $validator->getErrors();
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testEncryptionSecurityJWTValidatorSetTokenKeepsTheTimeOfTheApplication(): void
    {
        $token     = $this->newToken();
        $validator = new Validator($token, 0, new FrozenClock(new DateTimeImmutable('@1700000000')));

        $validator->set(Enum::EXPIRATION_TIME, 1600000000);
        $validator->set(Enum::ISSUED_AT, null);
        $validator->setToken($token);

        $this->assertSame(1600000000, $validator->get(Enum::EXPIRATION_TIME));
        $this->assertNull($validator->get(Enum::ISSUED_AT));
        $this->assertSame(1700000000, $validator->get(Enum::NOT_BEFORE));
        $this->assertNull($validator->get(Enum::ISSUER));
    }

    /**
     * The errors of the last token do not belong to the new one
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testEncryptionSecurityJWTValidatorSetTokenRemovesTheErrors(): void
    {
        $token     = $this->newToken();
        $validator = new Validator($token);

        $validator->validateIssuer('incorrect');
        $this->assertSame(['Validation: incorrect issuer'], $validator->getErrors());

        $validator->setToken($this->newToken());
        $this->assertSame([], $validator->getErrors());
    }

    /**
     * A validator can stay for more than one request
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testEncryptionSecurityJWTValidatorSetTokenUsesTheNewTime(): void
    {
        $clock     = new FrozenClock(new DateTimeImmutable('@1700000000'));
        $headers   = new Item(['typ' => 'JWT'], 'headers');
        $signature = new Signature('hash', 'signature');
        $token1    = new Token($headers, new Item([Enum::EXPIRATION_TIME => 1700000010], 'claims'), $signature);
        $token2    = new Token($headers, new Item([Enum::EXPIRATION_TIME => 1700000020], 'claims'), $signature);
        $validator = new Validator($token1, 0, $clock);

        $this->assertSame([], $token1->validate($validator));

        $clock->adjust('+30 seconds');
        $validator->setToken($token2);

        $this->assertSame(1700000030, $validator->get(Enum::EXPIRATION_TIME));
        $this->assertSame(1700000030, $validator->get(Enum::ISSUED_AT));
        $this->assertSame(1700000030, $validator->get(Enum::NOT_BEFORE));
        $this->assertSame(['Validation: the token has expired'], $token2->validate($validator));
    }
}
