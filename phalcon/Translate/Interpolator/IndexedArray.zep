
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Translate\Interpolator;

use Phalcon\Contracts\Translate\Interpolator;
use Phalcon\Contracts\Translate\TranslateTypes;

/**
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
class IndexedArray implements Interpolator
{
    /**
     * Replaces placeholders by the values passed
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function replacePlaceholders(
         string translation,
        array placeholders = []
    ) -> string {
        /**
         * vsprintf() fills the text with spaces to the width. A large width in
         * a short key would use all the memory (CWE-134).
         *
         * The pattern finds a format specifier with a width of more than three
         * digits, or with a width that comes from a value (`*`). It skips each
         * other specifier as a whole: argument number, flags, width, precision
         * and type.
         */
        if true !== empty(placeholders) && preg_match(
            "/%(?:\\d+\\$)?+(?:[-+ 0]|'.)*+(?:\\*|\\d{4}|\\d*+(?:\\.(?:\\*(?:\\d+\\$)?+|\\d*+))?+l?+.(*SKIP)(*FAIL))/s",
            translation
        ) === 0 {
            /**
             * vsprintf() treats the translation as a format string. When the
             * translation is a fallback (e.g. a missing, possibly
             * request-derived key) its format specifiers may not match the
             * given arguments, which would raise a ValueError. Return the
             * translation unchanged in that case so a crafted key cannot turn
             * into a format-string error / DoS (CWE-134).
             */
            try {
                return vsprintf(translation, placeholders);
            } catch \ValueError {
                return translation;
            }
        }

        return translation;
    }
}
