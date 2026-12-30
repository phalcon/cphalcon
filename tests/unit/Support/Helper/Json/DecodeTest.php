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

namespace Phalcon\Tests\Unit\Support\Helper\Json;

use InvalidArgumentException;
use Phalcon\Support\Helper\Json\Decode;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

use const JSON_BIGINT_AS_STRING;
use const JSON_THROW_ON_ERROR;

final class DecodeTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperJsonDecode(): void
    {
        $object   = new Decode();
        $data     = '{"one":"two","0":"three"}';
        $expected = [
            'one' => 'two',
            'three',
        ];
        $actual = $object($data, true);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperJsonDecodeException(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage('json_decode error: Syntax error');
        $this->expectExceptionCode(4);

        $data = '{"one"';
        (new Decode())($data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-14
     */
    public function testSupportHelperJsonDecodeExceptionWithThrowOnError(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage('json_decode error: Syntax error');
        $this->expectExceptionCode(4);

        $data = '{"one"';
        (new Decode())($data, false, 512, JSON_THROW_ON_ERROR);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17866
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testSupportHelperJsonDecodeLargeInteger(): void
    {
        $object = new Decode();
        $data   = '{"id":12345678901234567890}';

        $expected = ['id' => 1.2345678901234567e19];
        $actual   = $object($data, true);
        $this->assertSame($expected, $actual);

        $expected = ['id' => '12345678901234567890'];
        $actual   = $object($data, true, 512, JSON_BIGINT_AS_STRING);
        $this->assertSame($expected, $actual);
    }
}
