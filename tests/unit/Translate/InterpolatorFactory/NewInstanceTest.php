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

namespace Phalcon\Tests\Unit\Translate\InterpolatorFactory;

use Phalcon\Contracts\Translate\Interpolator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Translate\Exceptions\InterpolatorNotRegistered;
use Phalcon\Translate\Interpolator\AssociativeArray;
use Phalcon\Translate\Interpolator\IndexedArray;
use Phalcon\Translate\InterpolatorFactory;
use PHPUnit\Framework\Attributes\DataProvider;

final class NewInstanceTest extends AbstractUnitTestCase
{
    /**
     * @return string[][]
     */
    public static function getExamples(): array
    {

        return [['associativeArray', AssociativeArray::class],
                ['indexedArray', IndexedArray::class],];
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     */
    #[DataProvider('getExamples')]
    #[DataProvider('getExamples')]
    public function testTranslateInterpolatorFactoryNewInstance(string $name, string $class): void
    {

        $adapter = new InterpolatorFactory();
        $service = $adapter->newInstance($name);

        $this->assertInstanceOf($class, $service);
        $this->assertInstanceOf(Interpolator::class, $service);
    }

    /**
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2020-09-09
     */
    public function testTranslateInterpolatorFactoryNewInstanceException(): void
    {

        $this->expectException(InterpolatorNotRegistered::class);
        $this->expectExceptionMessage('Service unknown is not registered');

        $adapter = new InterpolatorFactory();
        $adapter->newInstance('unknown');
    }
}
