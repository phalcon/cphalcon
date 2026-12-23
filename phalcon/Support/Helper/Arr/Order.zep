
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Support\Helper\Arr;

/**
 * Sorts a collection of arrays or objects by an attribute of the object. It
 * supports ascending/descending sorts but also flags that are identical to
 * the ones used by `asort` and `arsort`. Items with an equal attribute stay in
 * the order of the collection. A null attribute is sorted as an empty string
 */
class Order
{
    /**
     * @var int
     */
    const ORDER_ASC  = 1;
    /**
     * @var int
     */
    const ORDER_DESC = 2;

    /**
     * @param array<array-key, mixed> $collection
     *
     * @return array<array-key, mixed>
     */
    public function __invoke(
        array collection,
        var attribute,
        int order = self::ORDER_ASC,
        int flags = 0
    ) -> array {
        var index, item;
        array sorted, values;

        let values = [];
        for index, item in collection {
            let values = this->checkObject(values, attribute, item, index),
                values = this->checkNonObject(values, attribute, item, index);
        }

        if self::ORDER_ASC === order {
            asort(values, flags);
        } else {
            arsort(values, flags);
        }

        let sorted = [];
        for index in array_keys(values) {
            let sorted[] = collection[index];
        }

        return sorted;
    }

    /**
     * @param array<array-key, mixed> $values
     * @param string                  $attribute
     * @param mixed                   $item
     * @param int|string              $index
     *
     * @return array<array-key, mixed>
     */
    private function checkNonObject(
        array values,
        string attribute,
        var item,
        var index
    ) -> array {
        var value;

        if typeof item !== "object" {
            let value         = item[attribute],
                values[index] = null === value ? "" : value;
        }

        return values;
    }

    /**
     * @param array<array-key, mixed> $values
     * @param string                  $attribute
     * @param mixed                   $item
     * @param int|string              $index
     *
     * @return array<array-key, mixed>
     */
    private function checkObject(
        array values,
        string attribute,
        var item,
        var index
    ) -> array {
        var value;

        if typeof item === "object" {
            let value         = item->{attribute},
                values[index] = null === value ? "" : value;
        }

        return values;
    }
}
