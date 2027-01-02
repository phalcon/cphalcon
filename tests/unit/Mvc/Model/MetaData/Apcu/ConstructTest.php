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

namespace Phalcon\Tests\Unit\Mvc\Model\MetaData\Apcu;

use Phalcon\Cache\AdapterFactory;
use Phalcon\Mvc\Model\MetaData\Apcu;
use Phalcon\Storage\SerializerFactory;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

final class ConstructTest extends AbstractUnitTestCase
{
    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17865
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testMvcModelMetaDataApcuConstructDefaultOptions(): void
    {
        $metaData = new Apcu(new AdapterFactory(new SerializerFactory()));
        $adapter  = $metaData->getAdapter();

        $this->assertSame('ph-mm-apcu-', $adapter->getPrefix());
        $this->assertSame(172800, $adapter->getLifetime());
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17865
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-29
     */
    public function testMvcModelMetaDataApcuConstructLifetime(): void
    {
        $metaData = new Apcu(
            new AdapterFactory(new SerializerFactory()),
            ['lifetime' => 60]
        );
        $adapter  = $metaData->getAdapter();

        $this->assertSame('ph-mm-apcu-', $adapter->getPrefix());
        $this->assertSame(60, $adapter->getLifetime());
    }
}
