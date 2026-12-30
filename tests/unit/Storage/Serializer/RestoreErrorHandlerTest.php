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

namespace Phalcon\Tests\Unit\Storage\Serializer;

use Phalcon\Storage\Serializer\Igbinary;
use Phalcon\Storage\Serializer\Php;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;
use stdClass;
use Throwable;

use function igbinary_serialize;
use function restore_error_handler;
use function serialize;
use function set_error_handler;
use function str_replace;

final class RestoreErrorHandlerTest extends AbstractUnitTestCase
{
    /**
     * The data of a DateTime object with no properties: PHP throws an
     * exception when it reads it
     *
     * @return array<string, array{class-string, string}>
     */
    public static function getExamples(): array
    {
        $object = new stdClass();

        return [
            'igbinary' => [
                Igbinary::class,
                str_replace('stdClass', 'DateTime', igbinary_serialize($object)),
            ],
            'php'      => [
                Php::class,
                str_replace('stdClass', 'DateTime', serialize($object)),
            ],
        ];
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17883
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    #[DataProvider('getExamples')]
    public function testStorageSerializerUnserializeExceptionRestoresErrorHandler(
        string $class,
        string $data
    ): void {
        $handler    = static fn (): bool => true;
        $message    = '';
        $serializer = new $class();

        set_error_handler($handler);

        try {
            $serializer->unserialize($data);
        } catch (Throwable $ex) {
            $message = $ex->getMessage();
        }

        /**
         * This call returns the active handler. The two calls after it
         * remove the two handlers that this test sets.
         */
        $actual = set_error_handler(null);
        restore_error_handler();
        restore_error_handler();

        $this->assertSame('Invalid serialization data for DateTime object', $message);
        $this->assertSame($handler, $actual);
    }
}
