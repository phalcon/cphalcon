
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Support\Helper\Str;

/**
 * Removes a number from the end of a string or decrements that number if it
 * is already defined
 */
class Decrement
{
    /**
     * @phpstan-param non-empty-string $separator
     */
    public function __invoke(
        string text,
        string separator = "_"
    ) -> string {
        var last, number, parts, result;

        let parts = explode(separator, text),
            last  = end(parts);

        // Only the last part can be the number
        if count(parts) < 2 || ("" !== last && !ctype_digit(last)) {
            return text;
        }

        array_pop(parts);

        let number = ((int) last) - 1,
            result = implode(separator, parts);

        if number <= 0 {
            return result;
        }

        return result . separator . number;
    }
}
