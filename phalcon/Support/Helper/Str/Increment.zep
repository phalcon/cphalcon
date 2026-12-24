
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
 * Adds a number to the end of a string or increments that number if it
 * is already defined
 */
class Increment
{
    /**
     * @phpstan-param non-empty-string $separator
     */
    public function __invoke(
        string text,
        string separator = "_"
    ) -> string {
        var last, number, parts;

        let parts  = explode(separator, text),
            number = 1,
            last   = end(parts);

        // Only the last part can be the number
        if count(parts) > 1 && ("" === last || ctype_digit(last)) {
            array_pop(parts);

            let number = ((int) last) + 1;
        }

        return implode(separator, parts) . separator . number;
    }
}
