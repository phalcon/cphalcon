
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Translate\Adapter;

/**
 * Phalcon\Translate\Adapter\AdapterInterface
 *
 * Interface for Phalcon\Translate adapters
 */
interface AdapterInterface
{
    /**
     * Check whether is defined a translation key in the internal array
     */
    public function has(string index) -> bool;

    /**
     * Returns the translation related to the given key
     *
     * A missing key gives the key, with the placeholders replaced. With strict
     * mode enabled (the `triggerError` option) a missing key throws
     * `KeyNotFound`.
     *
     * @phpstan-param array<string, string> $placeholders
     */
    public function query(string translateKey, array placeholders = []) -> string;

    /**
     * Returns the translation string of the given key
     *
     * @phpstan-param array<string, string> $placeholders
     */
    public function t(string translateKey, array placeholders = []) -> string;
}
