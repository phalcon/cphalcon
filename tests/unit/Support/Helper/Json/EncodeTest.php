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
use JsonSerializable;
use LogicException;
use Phalcon\Support\Helper\Json\Encode;
use Phalcon\Support\Helper\Json\Exceptions\JsonEncodeError;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

use function fopen;

use const JSON_HEX_TAG;
use const JSON_THROW_ON_ERROR;

final class EncodeTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperJsonEncode(): void
    {
        $object = new Encode();
        $data   = [
            'one' => 'two',
            'three',
        ];
        $expected = '{"one":"two","0":"three"}';
        $actual   = $object($data);
        $this->assertSame($expected, $actual);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperJsonEncodeExceptionDefaultOptions(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage(
            "Malformed UTF-8 characters, possibly incorrectly encoded",
        );
        $data = pack("H*", 'c32e');
        (new Encode())($data);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testSupportHelperJsonEncodeExceptionNoOptions(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage(
            "Malformed UTF-8 characters, possibly incorrectly encoded",
        );
        $data = pack("H*", 'c32e');
        (new Encode())($data, JSON_HEX_TAG);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-05-14
     */
    public function testSupportHelperJsonEncodeExceptionWithThrowOnError(): void
    {
        $this->expectException(InvalidArgumentException::class);
        $this->expectExceptionMessage(
            "json_encode error: Malformed UTF-8 characters, possibly incorrectly encoded",
        );
        $data = pack("H*", 'c32e');
        (new Encode())($data, JSON_THROW_ON_ERROR);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17866
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testSupportHelperJsonEncodeJsonSerializeException(): void
    {
        $data = new class implements JsonSerializable {
            public function jsonSerialize(): mixed
            {
                throw new LogicException('from jsonSerialize');
            }
        };

        $this->expectException(LogicException::class);
        $this->expectExceptionMessage('from jsonSerialize');

        (new Encode())($data);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17866
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testSupportHelperJsonEncodeResource(): void
    {
        $this->expectException(JsonEncodeError::class);
        $this->expectExceptionMessage('json_encode error: Type is not supported');

        (new Encode())(fopen('php://memory', 'r'));
    }
}
