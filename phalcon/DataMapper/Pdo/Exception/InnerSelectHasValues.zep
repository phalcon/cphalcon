
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by AtlasPHP
 *
 * @link    https://github.com/atlasphp/Atlas.Pdo
 * @license https://github.com/atlasphp/Atlas.Pdo/blob/1.x/LICENSE.md
 */


namespace Phalcon\DataMapper\Pdo\Exception;

/**
 * A `Select` with its own values is in a condition of a different query. The
 * placeholders of the two queries can have the same names.
 */
class InnerSelectHasValues extends Exception
{
    public function __construct()
    {
        parent::__construct(
            "The inner select has its own values. Make it with subSelect() of the outer query"
        );
    }
}
