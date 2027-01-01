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

namespace Phalcon\Tests\Unit\Translate\Exceptions;

use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;

final class MissingRequiredParameterTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17914
     */
    public function testTranslateExceptionsMissingRequiredParameterGetParameter(): void
    {
        $exception = new MissingRequiredParameter('content');

        $expected = 'content';
        $actual   = $exception->getParameter();
        $this->assertSame($expected, $actual);

        $expected = "Parameter 'content' is required";
        $actual   = $exception->getMessage();
        $this->assertSame($expected, $actual);
    }
}
