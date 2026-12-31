/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Contracts\Html;

/**
 * Canonical contract for the locator of the tag helpers.
 */
interface TagLocator
{
    /**
     * Returns the helper for a name. The same name gives the same object.
     */
    public function getInstance(string name) -> object;

    /**
     * Checks if the locator has a helper for a name
     */
    public function has(string name) -> bool;
}
