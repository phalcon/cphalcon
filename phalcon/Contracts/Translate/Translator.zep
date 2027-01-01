
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Contracts\Translate;

/**
 * Canonical contract for the adapters of Phalcon\Translate\Adapter.
 *
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
interface Translator
{
    /**
     * Returns the translation string of the given key (alias of method 't')
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function _(string translateKey, array placeholders = []) -> string;

    /**
     * Checks if the translator has a translation for the key
     */
    public function has(string index) -> bool;

    /**
     * Returns the translation related to the given key
     *
     * A missing key gives the key, with the placeholders replaced. With strict
     * mode enabled (the `triggerError` option) a missing key throws
     * `KeyNotFound`.
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function query(string translateKey, array placeholders = []) -> string;

    /**
     * Returns the translation string of the given key
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function t(string translateKey, array placeholders = []) -> string;
}
