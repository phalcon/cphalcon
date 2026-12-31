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

namespace Phalcon\Tests\Unit\Html\TagLocator;

use Phalcon\Html\Escaper;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

final class HasTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testFilterTagLocatorHas(): void
    {
        $escaper = new Escaper();
        $factory = new TagLocator($escaper);

        $actual = $factory->has('a');
        $this->assertTrue($actual);
    }
}
