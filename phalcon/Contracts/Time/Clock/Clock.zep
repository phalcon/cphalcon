
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by lcobucci/clock
 *
 * @link    https://github.com/lcobucci/clock
 * @license https://github.com/lcobucci/clock/blob/3.7.x/LICENSE
 */

namespace Phalcon\Contracts\Time\Clock;

use DateTimeImmutable;

/**
 * Canonical contract for the clocks of Phalcon\Time\Clock.
 */
interface Clock
{
    /**
     * Returns the current time
     */
    public function now() -> <DateTimeImmutable>;
}
