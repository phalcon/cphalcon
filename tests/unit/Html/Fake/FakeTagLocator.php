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

namespace Phalcon\Tests\Unit\Html\Fake;

use Phalcon\Contracts\Html\TagLocator;

/**
 * A locator that has only the methods of the contract. It has no magic
 * methods.
 */
final class FakeTagLocator implements TagLocator
{
    /**
     * @param array<string, object> $helpers
     */
    public function __construct(
        private readonly array $helpers
    ) {
    }

    public function getInstance(string $name): object
    {
        return $this->helpers[$name];
    }

    public function has(string $name): bool
    {
        return isset($this->helpers[$name]);
    }
}
