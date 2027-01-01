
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
use Phalcon\Traits\Support\Helper\Str\InterpolateTrait;

/**
 * Class AssociativeArray
 *
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
class AssociativeArray implements Interpolator
{
    use InterpolateTrait;

    /**
     * Replaces placeholders by the values passed
     *
     * @phpstan-param translate_placeholders $placeholders
     */
    public function replacePlaceholders(
         string translation,
        array placeholders = []
    ) -> string {
        return this->toInterpolate(translation, placeholders);
    }
}
