
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Traits\Support\Helper\Str;

/**
 * Accepts a file name (without extension) and returns a calculated
 * directory structure with the filename in the end
 */
trait DirFromFileTrait
{
    /**
     * @param string $file
     * @param bool   $filesystemSafe
     * @param int    $length         Number of characters in each folder name
     * @param int    $depth          Maximum number of folder levels (0 = no limit)
     *
     * @return string
     */
    protected static function toDirFromFile(
        string file,
        bool filesystemSafe = false,
        int length = 2,
        int depth = 0
    ) -> string {
        var name, parts, start;

        let name  = pathinfo(file, PATHINFO_FILENAME);
        let start = mb_substr(name, 0, -2);

        if (filesystemSafe === true && !empty start) {
            let start = str_replace(".", "-", start);
        }

        if (!start) {
            let start = mb_substr(name, 0, 1);
        }

        let parts = mb_str_split(start, length);

        if (depth > 0) {
            let parts = array_slice(parts, 0, depth);
        }

        return implode("/", parts) . "/";
    }
}
