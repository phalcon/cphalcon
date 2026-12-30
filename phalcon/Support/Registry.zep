
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Support;

use Traversable;

/**
 * A registry is a container for storing objects and values in the application
 * space. By storing the value in a registry, the same object is always
 * available throughout your application.
 *
 *```php
 * $registry = new \Phalcon\Support\Registry();
 *
 * // Set value
 * $registry->something = "something";
 * // or
 * $registry["something"] = "something";
 *
 * // Get value
 * $value = $registry->something;
 * // or
 * $value = $registry["something"];
 *
 * // Check if the key exists
 * $exists = isset($registry->something);
 * // or
 * $exists = isset($registry["something"]);
 *
 * // Unset
 * unset($registry->something);
 * // or
 * unset($registry["something"]);
 *```
 *
 * Phalcon\Support\Registry extends Phalcon\Support\Collection. It implements
 * ArrayAccess, Countable, IteratorAggregate and JsonSerializable. Use
 * count($registry) to get the number of elements, and use foreach to iterate
 * over the registry.
 *
 * The keys are not case-sensitive. Phalcon\Support\Registry is a final class.
 * You cannot extend it.
 *
 * @extends Collection<mixed>
 */
final class Registry extends Collection
{
    /**
     * Constructor
     */
    final public function __construct(array data = [])
    {
        parent::__construct(data);
    }

    /**
     * Magic getter to get an element from the collection
     */
    final public function __get(string element) -> mixed
    {
        return parent::get(element);
    }

    /**
     * Magic isset to check whether an element exists or not
     */
    final public function __isset(string element) -> bool
    {
        return parent::has(element);
    }

    /**
     * Magic setter to assign values to an element
     */
    final public function __set(string element, var value) -> void
    {
        parent::set(element, value);
    }

    /**
     * Magic unset to remove an element from the collection
     */
    final public function __unset(string element) -> void
    {
        parent::remove(element);
    }

    /**
     * Clears the internal collection
     */
    final public function clear() -> void
    {
        parent::clear();
    }

    /**
     * Count elements of an object
     */
    final public function count() -> int
    {
        return parent::count();
    }

    /**
     * Get the element from the collection
     */
    final public function get(
        string element,
        var defaultValue = null,
        string cast = null
    ) -> mixed {
        return parent::get(element, defaultValue, cast);
    }

    /**
     * Returns the iterator of the class
     *
     * @return Traversable<int|string, mixed>
     */
    final public function getIterator() -> <Traversable>
    {
        return parent::getIterator();
    }

    /**
     * Determines whether an element is present in the collection.
     */
    final public function has(string element) -> bool
    {
        return parent::has(element);
    }

    /**
     * Initialize internal array
     */
    final public function init(array data = []) -> void
    {
        parent::init(data);
    }

    /**
     * Specify data which should be serialized to JSON
     */
    final public function jsonSerialize() -> array
    {
        return parent::jsonSerialize();
    }

    /**
     * Whether a offset exists
     */
    final public function offsetExists(var element) -> bool
    {
        return parent::has(element);
    }

    /**
     * Offset to retrieve
     */
    final public function offsetGet(mixed element) -> mixed
    {
        return parent::get(element);
    }

    /**
     * Offset to set
     */
    final public function offsetSet(var element, var value) -> void
    {
        parent::set(element, value);
    }

    /**
     * Offset to unset
     */
    final public function offsetUnset(var element) -> void
    {
        parent::remove(element);
    }

    /**
     * Delete the element from the collection
     */
    final public function remove(string element) -> void
    {
        parent::remove(element);
    }

    /**
     * String representation of object
     */
    final public function serialize() -> string | null
    {
        return parent::serialize();
    }

    /**
     * Set an element in the collection
     */
    final public function set(string element, var value) -> void
    {
        parent::set(element, value);
    }

    /**
     * Returns the object in an array format
     */
    final public function toArray() -> array
    {
        return parent::toArray();
    }

    /**
     * Returns the object in a JSON format
     *
     * The default string uses the following options for json_encode
     *
     * JSON_HEX_TAG, JSON_HEX_APOS, JSON_HEX_AMP, JSON_HEX_QUOT,
     * JSON_UNESCAPED_SLASHES, JSON_THROW_ON_ERROR
     */
    final public function toJson(int options = 4194383) -> string
    {
        return parent::toJson(options);
    }

    /**
     * Unserializes the object
     */
    final public function unserialize(string data) -> void
    {
        parent::unserialize(data);
    }

    /**
     * Builds a new registry with the given data. It clones the object, because
     * the constructor accepts only the data and not the other arguments of the
     * parent constructor.
     *
     * @param array<int|string, mixed> $data
     */
    final protected function cloneEmpty(array data = []) -> <static>
    {
        var copy;

        let copy = clone this;

        copy->replace(data);

        return copy;
    }
}
