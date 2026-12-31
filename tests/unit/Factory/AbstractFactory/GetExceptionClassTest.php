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

namespace Phalcon\Tests\Unit\Factory\AbstractFactory;

use Phalcon\Factory\AbstractFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use ReflectionMethod;

final class GetExceptionClassTest extends AbstractUnitTestCase
{
    /**
     * Each factory must name its own exception.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFactoryAbstractFactoryGetExceptionClassIsAbstract(): void
    {
        $method = new ReflectionMethod(AbstractFactory::class, 'getExceptionClass');

        $this->assertTrue($method->isAbstract());
    }
}
