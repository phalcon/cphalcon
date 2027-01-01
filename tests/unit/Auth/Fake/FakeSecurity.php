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

namespace Phalcon\Tests\Unit\Auth\Fake;

use Phalcon\Encryption\Security;

use function password_get_info;

/**
 * Keeps the work factor of each password hash that it makes or checks
 */
class FakeSecurity extends Security
{
    /**
     * @var list<int>
     */
    public array $costs = [];

    public function checkHash(
        string $password,
        string $passwordHash,
        int $maxPassLength = 0
    ): bool {
        $this->costs[] = password_get_info($passwordHash)['options']['cost'];

        return parent::checkHash($password, $passwordHash, $maxPassLength);
    }

    /**
     * @param array<string, mixed> $options
     */
    public function hash(string $password, array $options = []): string
    {
        $hash          = parent::hash($password, $options);
        $this->costs[] = password_get_info($hash)['options']['cost'];

        return $hash;
    }
}
