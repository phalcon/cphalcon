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

namespace Phalcon\Tests\Unit\Encryption\Crypt;

use Phalcon\Encryption\Crypt;
use Phalcon\Encryption\Crypt\Exception\DecryptionFailed;
use Phalcon\Encryption\Crypt\Exception\Exception;
use Phalcon\Encryption\Crypt\Exception\InvalidDecryptLength;
use Phalcon\Encryption\Crypt\Exception\Mismatch;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Encryption\Fake\Crypt\FakeCrypt;
use PHPUnit\Framework\Attributes\DataProvider;

use function hash_hmac;
use function openssl_encrypt;
use function str_repeat;
use function substr;

use const OPENSSL_RAW_DATA;

final class DecryptTest extends AbstractUnitTestCase
{
    private const KEY = '12345678901234567890123456789012';

    public static function authTagLengthProvider(): array
    {
        $examples = [];
        foreach (['aes-256-ccm', 'aes-256-gcm'] as $cipher) {
            for ($length = 0; $length < 16; $length++) {
                $examples[$cipher . ', ' . $length] = [$cipher, $length];
            }
        }

        return $examples;
    }

    public static function authTagProvider(): array
    {
        return [
            'aes-256-ccm' => ['aes-256-ccm'],
            'aes-256-gcm' => ['aes-256-gcm'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('authTagProvider')]
    public function testEncryptionCryptDecryptAuthTag(string $cipher): void
    {
        [$iv, $tag] = $this->getAuthTag($cipher, 16);

        $crypt = $this->getCryptWithAuthData($cipher, false);

        $this->assertSame('', $crypt->decrypt($iv . $tag));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('authTagLengthProvider')]
    public function testEncryptionCryptDecryptAuthTagTooShort(string $cipher, int $length): void
    {
        [$iv, $tag] = $this->getAuthTag($cipher, $length);

        $crypt = $this->getCryptWithAuthData($cipher, false);

        $this->expectException(DecryptionFailed::class);

        $crypt->decrypt($iv . $tag);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('authTagLengthProvider')]
    public function testEncryptionCryptDecryptAuthTagTooShortWithSigning(string $cipher, int $length): void
    {
        [$iv, $tag] = $this->getAuthTag($cipher, $length);

        $crypt = $this->getCryptWithAuthData($cipher, true);

        $this->expectException(Mismatch::class);

        $crypt->decrypt($iv . hash_hmac('sha256', '', self::KEY, true) . $tag);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-10-18
     */
    public function testEncryptionCryptDecryptCryptUnpadZeroPaddingReturnsInput(): void
    {
        $crypt       = new FakeCrypt();
        $input       = str_repeat("A", 32);
        $mode        = "ccb";
        $blockSize   = 16;
        $paddingType = Crypt::PADDING_PKCS7;

        $expected = $input;
        $actual   = $crypt->cryptUnpadText($input, $mode, $blockSize, $paddingType);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-10-18
     */
    public function testEncryptionCryptDecryptExceptionEmptyKey(): void
    {
        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Decryption key cannot be empty');

        $crypt = new Crypt();
        $crypt->decrypt('sample text', '');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-06-17
     */
    public function testEncryptionCryptDecryptExceptionInputTooShort(): void
    {
        $this->expectException(InvalidDecryptLength::class);
        $this->expectExceptionMessage(
            'The provided input is too short for the selected cipher.'
        );

        $crypt = new Crypt();
        $crypt->decrypt('x', 'secret');
    }

    /**
     * @issue https://github.com/phalcon/cphalcon/issues/13379
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-10-18
     */
    public function testEncryptionCryptDecryptSignedKeyMismatchThrowsException(): void
    {
        $this->expectException(Mismatch::class);
        $this->expectExceptionMessage('Hash does not match.');

        $crypt = new Crypt();
        $crypt->decrypt(
            $crypt->encrypt('le text', 'encrypt key'),
            'wrong key'
        );
    }

    /**
     * @issue https://github.com/phalcon/cphalcon/issues/13379
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-10-18
     */
    public function testEncryptionCryptDecryptSignedString(): void
    {
        $crypt = new Crypt();

        $crypt->useSigning(true);
        $crypt->setKey('secret');

        $expected  = 'le text';
        $encrypted = $crypt->encrypt($expected);
        $actual    = $crypt->decrypt($encrypted);

        $this->assertSame($expected, $actual);
    }

    /**
     * @issue https://github.com/phalcon/cphalcon/issues/13379
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-10-18
     */
    public function testEncryptionCryptDecryptUnsignedKeyMismatchNoException(): void
    {
        $crypt = new Crypt();
        $crypt->useSigning(false);
        $actual = $crypt->decrypt(
            $crypt->encrypt('le text', 'encrypt key'),
            'wrong key'
        );

        $this->assertNotEmpty($actual);
    }

    /**
     * The tag of an empty text. CCM has tags of 4, 6, 8, 10, 12, 14 and 16
     * bytes only. For the other lengths, the tag of 16 bytes is cut.
     */
    private function getAuthTag(string $cipher, int $length): array
    {
        $isValid = $length >= 4 && 0 === $length % 2;
        $iv      = str_repeat('i', 12);
        $tag     = '';

        openssl_encrypt(
            '',
            $cipher,
            self::KEY,
            OPENSSL_RAW_DATA,
            $iv,
            $tag,
            'abcd',
            $isValid ? $length : 16
        );

        return [$iv, substr($tag, 0, $length)];
    }

    private function getCryptWithAuthData(string $cipher, bool $useSigning): Crypt
    {
        $crypt = new Crypt($cipher, $useSigning);
        $crypt->setKey(self::KEY);
        $crypt->setAuthData('abcd');

        return $crypt;
    }
}
