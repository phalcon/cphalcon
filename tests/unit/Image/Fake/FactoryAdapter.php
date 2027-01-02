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

namespace Phalcon\Tests\Unit\Image\Fake;

use Phalcon\Image\Adapter\Gd;

use function func_get_args;

/**
 * Keeps the arguments that the factory gives
 */
final class FactoryAdapter extends Gd
{
    /**
     * @var array<mixed>
     */
    public array $arguments;

    public function __construct()
    {
        $this->arguments = func_get_args();
    }
}
