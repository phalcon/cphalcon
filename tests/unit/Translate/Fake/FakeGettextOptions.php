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

namespace Phalcon\Tests\Unit\Translate\Fake;

use Phalcon\Translate\Adapter\Gettext;

final class FakeGettextOptions extends Gettext
{
    /**
     * @return array<string, mixed>
     */
    protected function getOptionsDefault(): array
    {
        return ['defaultDomain' => 'other'] + parent::getOptionsDefault();
    }

    /**
     * @param array<string, mixed> $options
     */
    protected function prepareOptions(array $options): void
    {
        parent::prepareOptions(['locale' => 'en_US.utf8'] + $options);
    }
}
