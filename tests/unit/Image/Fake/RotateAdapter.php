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

/**
 * Keeps the angle that the library gets
 */
final class RotateAdapter extends Gd
{
    public int | null $degrees = null;

    protected function processRotate(int $degrees): void
    {
        $this->degrees = $degrees;
    }
}
