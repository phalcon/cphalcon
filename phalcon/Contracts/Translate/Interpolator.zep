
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
 * Canonical contract for the interpolators of Phalcon\Translate\Interpolator.
 *
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
interface Interpolator
{
    /**
     * Replaces placeholders by the values passed
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function replacePlaceholders(
        string translation,
        array placeholders = []
    ) -> string;
}
