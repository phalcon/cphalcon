
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Forms;

use Countable;
use Iterator;
use Phalcon\Contracts\Forms\FormsTypes;
use Phalcon\Contracts\Forms\Schema;
use Phalcon\Contracts\Html\HtmlTypes;
use Phalcon\Di\DiInterface;
use Phalcon\Di\Injectable;
use Phalcon\Filter\FilterInterface;
use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\ValidationInterface;
use Phalcon\Forms\Element\Check;
use Phalcon\Forms\Element\ElementInterface;
use Phalcon\Forms\Exceptions\ElementNotInForm;
use Phalcon\Forms\Exceptions\InvalidEntity;
use Phalcon\Forms\Exceptions\NoFormElements;
use Phalcon\Html\Attributes;
use Phalcon\Html\Attributes\AttributesInterface;
use Phalcon\Html\TagFactory;
use Phalcon\Messages\Messages;
use Phalcon\Support\Settings;
use Phalcon\Tag;

/**
 * This component allows to build forms using an object-oriented interface
 *
 * @phpstan-import-type forms_data from FormsTypes
 * @phpstan-import-type forms_elements from FormsTypes
 * @phpstan-import-type forms_elements_indexed from FormsTypes
 * @phpstan-import-type forms_options from FormsTypes
 * @phpstan-import-type forms_schema_definition from FormsTypes
 * @phpstan-import-type forms_whitelist from FormsTypes
 * @phpstan-import-type html_attributes from HtmlTypes
 *
 * @implements Iterator<int, ElementInterface>
 */
class Form extends Injectable implements Countable, Iterator, AttributesInterface
{
    /**
     * @var AttributesInterface|null
     */
    protected attributes = null;
    /**
     * @phpstan-var forms_data
     */
    protected array data = [];
    /**
     * @phpstan-var forms_elements
     */
    protected array elements = [];
    /**
     * @phpstan-var forms_elements_indexed
     */
    protected array elementsIndexed = [];
    /**
     * @var object|null
     */
    protected entity = null;
    /**
     * @phpstan-var forms_data
     */
    protected array filteredData = [];
    protected <Messages> messages;
    /**
     * @phpstan-var forms_options
     */
    protected array options = [];
    protected int position = 0;
    protected ?<TagFactory> tagFactory = null;
    protected ?<ValidationInterface> validation = null;
    /**
     * @phpstan-var forms_whitelist
     */
    protected array whitelist = [];

    /**
     * Phalcon\Forms\Form constructor
     *
     * @phpstan-param forms_options $userOptions
     */
    public function __construct(var entity = null, array userOptions = [])
    {
        if unlikely (entity !== null && typeof entity != "object") {
            throw new InvalidEntity();
        }

        let this->entity = entity;

        /**
         * Update the user options
         */
        let this->options = userOptions;

        /**
         * Set form attributes/messages
         */
        let this->attributes = new Attributes(),
            this->messages   = new Messages();

        /**
         * Check for an 'initialize' method and call it
         */
        if method_exists(this, "initialize") {
            this->{"initialize"}(entity, userOptions);
        }
    }

    /**
     * Adds an element to the form
     */
    public function add(
        <ElementInterface> element,
        string position = null,
        bool type = null
    ) -> <static> {
        var name, key, value;
        array elements;

        /**
         * Gets the element's name
         */
        let name = element->getName();

        /**
         * Link the element to the form
         */
        element->setForm(this);
        if method_exists(element, "setTagFactory") && this->tagFactory !== null {
            element->{"setTagFactory"}(this->tagFactory);
        }

        if position === null || empty this->elements {
            /**
             * Append the element by its name
             */
            let this->elements[name] = element;
        } else {
            let elements = [];

            /**
             * Walk elements and add the element to a particular position
             */
            for key, value in this->elements {
                if key == position {
                    if type {
                        /**
                         * Add the element before position
                         */
                        let elements[name] = element,
                            elements[key] = value;
                    } else {
                        /**
                         * Add the element after position
                         */
                        let elements[key] = value,
                            elements[name] = element;
                    }
                } else {
                    /**
                     * Copy the element to new array
                     */
                    let elements[key] = value;
                }
            }

            let this->elements = elements;
        }

        return this;
    }

    /**
     * Binds data to the entity
     *
     * @phpstan-param forms_data      $data
     * @param object|null             $entity
     * @phpstan-param forms_whitelist $whitelist
     */
    public function bind(
        array data,
        var entity = null,
        array whitelist = []
    ) -> <static> {
        var filter, key, value, element, candidate, filters, container, filteredValue;
        var elementName, dataKey, dataKeys;
        array assignData, filteredData;
        string method;

        if unlikely empty this->elements {
            throw new NoFormElements();
        }

        /**
         * Check if there is a method 'beforeBind'
         */
        if method_exists(this, "beforeBind") &&
            this->{"beforeBind"}(data, entity) === false {
            return this;
        }

        if empty whitelist {
            let whitelist = this->whitelist;
        }

        /**
         * Unchecked checkboxes are absent from POST data. For any Check
         * element that opted in via setUncheckedValue(), inject the
         * registered value so the existing bind loop applies it to the
         * entity. See cphalcon issue #16982.
         */
        let dataKeys = this->getDataKeys();

        for elementName, element in this->elements {
            if element instanceof Check && element->hasUncheckedValue() {
                let dataKey = element->getAttribute("name");
                if dataKey === null {
                    let dataKey = elementName;
                }
                if !array_key_exists(dataKey, data) && (
                    !array_key_exists(elementName, data) ||
                    in_array((string) elementName, dataKeys, true)
                ) {
                    let data[dataKey] = element->getUncheckedValue();
                }
            }
        }

        let data = this->removeElementNames(data);
        let filter = null;
        let assignData = [];
        let filteredData = [];

        for key, value in data {
            /**
             * Get the element
             */
            if !fetch element, this->elements[key] {
                let element = null;

                for candidate in this->elements {
                    if candidate->getAttribute("name") === key {
                        let element = candidate;
                        break;
                    }
                }

                if element === null {
                    continue;
                }
            }

            /**
             * Check if the item is in the whitelist
             */
            if !empty whitelist && !in_array(key, whitelist) {
                continue;
            }

            /**
             * Check if the method has filters
             */
            let filters = element->getFilters();

            if filters {
                if typeof filter != "object" {
                    let container = this->getDI(),
                        filter = <FilterInterface> container->getShared("filter");
                }

                /**
                 * Sanitize the filters
                 */
                let filteredValue = filter->sanitize(value, filters);
            } else {
                let filteredValue = value;
            }

            let assignData[key] = value;
            let filteredData[key] = filteredValue;

            if entity !== null {
                if unlikely typeof entity != "object" {
                    throw new InvalidEntity();
                }

                /**
                 * Use the setter if any available
                 */
                let method = "set" . camelize(key);
                if method_exists(entity, method) && !this->isInternalField(entity, (string) key) {
                    entity->{method}(filteredValue);

                    continue;
                }

                /**
                 * Use the public property if it does not have a setter
                 */
                if (!Settings::get("form.strict_entity_property_check")) {
                    let entity->{key} = filteredValue;

                    continue;
                }

                if (property_exists(entity, key)) {
                    let entity->{key} = filteredValue;
                }
            }
        }

        let this->data = assignData;
        let this->filteredData = filteredData;

        /**
         * Check if there is a method 'afterBind'
         */
        if method_exists(this, "afterBind") {
            this->{"afterBind"}(entity);
        }

        return this;
    }

    /**
     * Clears every element in the form to its default value
     *
     * @phpstan-param array<array-key, string>|string|null $fields
     */
    public function clear(var fields = null) -> <static>
    {
        var elements, element, data, field;

        let data     = this->data,
            elements = this->elements;

        /**
         * If fields is string, clear just that field.
         * If it's array, clear only fields in array.
         * If null, clear all
         */
        if null === fields {
            let data = [];

            for element in elements {
                let data[element->getName()] = element->getDefault();
            }
        } else {
            if typeof fields != "array" {
                let fields = [fields];
            }

            for field in fields {
                /**
                 * array_key_exists() is used so a stored `null` value is
                 * still recognized as present and unset before the default
                 * is assigned (post-5.13.0 Zephir `isset` returns false on
                 * null) [#17042].
                 */
                if array_key_exists(field, data) {
                    unset data[field];
                }

                if fetch element, elements[field] {
                    let data[element->getName()] = element->getDefault();
                }
            }
        }

        let this->data = data;

        return this;
    }

    /**
     * Returns the number of elements in the form
     */
    public function count() -> int
    {
        return count(this->elements);
    }

    /**
     * Returns the current element in the iterator
     *
     * @psalm-suppress LessSpecificImplementedReturnType
     */
    public function current() -> mixed
    {
        var element;

        if !fetch element, this->elementsIndexed[this->position] {
            return false;
        }

        return element;
    }

    /**
     * Returns an element added to the form by its name
     */
    public function get(string name) -> <ElementInterface>
    {
        var element;

        if unlikely !fetch element, this->elements[name] {
            throw new ElementNotInForm(name);
        }

        return element;
    }

    /**
     * Returns the form's action
     */
    public function getAction() -> string
    {
        return (string) this->getAttributes()->get("action");
    }

    /**
    * Get Form attributes collection
    */
    public function getAttributes() -> <Attributes>
    {
        if unlikely null === this->attributes {
            let this->attributes = new Attributes();
        }

        return this->attributes;
    }

    /**
     * Returns the form elements added to the form
     */
    public function getElements() -> <ElementInterface[]>
    {
        return this->elements;
    }

    /**
     * Returns the entity related to the model
     *
     * @return object|null
     */
    public function getEntity()
    {
        return this->entity;
    }

    /**
     * Gets a value from the internal filtered data or calls getValue(name)
     */
    public function getFilteredValue(string name) -> var | null
    {
        var container, element, filter, filters, key, keys, rawValue, value;

        let keys = this->getValueKeys(name);

        for key in keys {
            if fetch value, this->filteredData[key] {
                return value;
            }
        }

        let value = this->getValue(name);

        if value === null || !fetch element, this->elements[name] {
            return value;
        }

        let filters = element->getFilters();

        if empty filters {
            return value;
        }

        /**
         * The value comes from the request and has no filters yet
         */
        for key in keys {
            if !fetch rawValue, this->data[key] {
                if !fetch rawValue, _POST[key] {
                    continue;
                }
            }

            if value === rawValue {
                let container = this->getDI(),
                    filter    = <FilterInterface> container->getShared("filter");

                return filter->sanitize(value, filters);
            }
        }

        return value;
    }

    /**
     * Returns a label for an element
     */
    public function getLabel(string name) -> string
    {
        var element, label;

        if unlikely !fetch element, this->elements[name] {
            throw new ElementNotInForm(name);
        }

        let label = element->getLabel();

        /**
         * Use the element's name as label if the label is not available
         */
        if !label {
            return name;
        }

        return label;
    }

    /**
     * Returns the messages generated in the validation.
     *
     * ```php
     * if ($form->isValid($_POST) == false) {
     *     $messages = $form->getMessages();
     *
     *     foreach ($messages as $message) {
     *         echo $message, "<br>";
     *     }
     * }
     * ```
     */
    public function getMessages() -> <Messages>
    {
        return this->messages;
    }

    /**
     * Returns the messages generated for a specific element
     */
    public function getMessagesFor(string name) -> <Messages>
    {
        if !this->has(name) {
            return new Messages();
        }

        return this->get(name)->getMessages();
    }

    /**
     * Returns the tagFactory object
     */
    public function getTagFactory() -> <TagFactory> | null
    {
        return this->tagFactory;
    }

    /**
     * Returns the value of an option if present
     */
    public function getUserOption(string option, var defaultValue = null) -> var
    {
        var value;

        if !fetch value, this->options[option] {
            return defaultValue;
        }

        return value;
    }

    /**
     * Returns the options for the element
     *
     * @phpstan-return forms_options
     */
    public function getUserOptions() -> array
    {
        return this->options;
    }

    /**
     * return ValidationInterface|null
     */
    public function getValidation() -> <ValidationInterface> | null
    {
        return this->validation;
    }

    /**
     * Gets a value from the internal related entity or from the default value
     */
    public function getValue(string name) -> var | null
    {
        var entity, value, data, internalEntity, element, key, keys, properties;
        array forbidden;
        string method;

        let entity = this->entity;
        let data   = this->data;

        /**
         * Check if form has a getter
         */
        if method_exists(this, "getCustomValue") {
            return this->{"getCustomValue"}(name, entity, data);
        }

        if typeof entity == "object" {
            /**
             * The getter of the entity itself is not for the data. `isset()`
             * of a model also calls this getter.
             */
            if this->isInternalField(entity, name) {
                let properties = get_object_vars(entity);

                if fetch value, properties[name] {
                    if value !== null {
                        return value;
                    }
                }
            } else {
                /**
                 * Check if the entity has a getter
                 */
                let method = "get" . camelize(name);
                if method_exists(entity, method) {
                    return entity->{method}();
                }

                /**
                 * Check if the entity has a public property
                 */
                if fetch value, entity->{name}  {
                    return value;
                }
            }
        }

        let keys = this->getValueKeys(name);

        if typeof data == "array" {
            /**
             * Check if the data is in the data array
             */
            for key in keys {
                if fetch value, data[key] {
                    return value;
                }
            }
        }

        /**
         * Check if the name is in the _POST superglobal
         */
        for key in keys {
            if fetch value, _POST[key] {
                return value;
            }
        }

        let forbidden = [
            "action":        true,
            "attributes":    true,
            "di":            true,
            "elements":      true,
            "entity":        true,
            "eventsmanager": true,
            "label":         true,
            "messages":      true,
            "messagesfor":   true,
            "tagfactory":    true,
            "useroption":    true,
            "useroptions":   true,
            "validation":    true,
            "value":         true
        ];

        /**
         * Check if the method is internal
         */
        let internalEntity = strtolower(name);
        if isset forbidden[internalEntity] {
            return null;
        }

        /**
         * Check if form has a getter
         */
        let method = "get" . camelize(name);
        if method_exists(this, method) {
            return this->{method}();
        }

        /**
         * Check if element has default value
         */
        if fetch element, this->elements[name] {
            return element->getDefault();
        }

        return null;
    }

    /**
     * @phpstan-return forms_whitelist
     */
    public function getWhitelist() -> array
    {
        return this->whitelist;
    }

    /**
     * Check if the form contains an element
     */
    public function has(string name) -> bool
    {
        /**
         * Checks if the element is in the form
         */
        return isset this->elements[name];
    }

    /**
     * Check if messages were generated for a specific element
     */
    public function hasMessagesFor(string name) -> bool
    {
        return this->getMessagesFor(name)->count() > 0;
    }

    /**
     * Validates the form
     *
     * @phpstan-param forms_data      $data
     * @phpstan-param object|null     $entity
     * @phpstan-param forms_whitelist $whitelist
     */
    public function isValid(var data = null, var entity = null, array whitelist = []) -> bool
    {
        var messages, element, validators, name, filters, validator, validation,
            dataKey, dataKeys, elementKeys, elementMessage;
        bool validationStatus;

        if empty this->elements {
            return true;
        }

        if empty whitelist {
            let whitelist = this->whitelist;
        }

        /**
         * If the data is not an array use the one passed previously
         */
        if typeof data != "array" {
            let data = this->data;
        }

        let data = this->removeElementNames(data);

        /**
         * If the user does not pass an entity we use the one in this_ptr->entity
         */
        if typeof entity != "object" && typeof this->entity == "object" {
            let entity = this->entity;
        }

        this->bind(data, entity, whitelist);

        /**
         * Check if there is a method 'beforeValidation'
         */
        if method_exists(this, "beforeValidation") {
            if this->{"beforeValidation"}(data, entity) === false {
                return false;
            }
        }

        let validationStatus = true;

        let validation = this->getValidation();

        if typeof validation != "object" || !(validation instanceof ValidationInterface) {
            // Create an implicit validation
            let validation = new Validation();
        }

        /**
         * The validators get the value of the "name" attribute. The
         * application can have keys for other fields.
         */
        let dataKeys = [];

        if validation instanceof Validation {
            let dataKeys = validation->getDataKeys();
        }

        let elementKeys = this->getDataKeys();

        for name, dataKey in elementKeys {
            let name = (string) name;

            if dataKey === name {
                continue;
            }

            unset dataKeys[name];

            if array_key_exists(dataKey, data) {
                let dataKeys[name] = dataKey;
            }
        }

        for element in this->elements {
            let validators = element->getValidators();

            /**
             * Get filters in the element
             */
            let filters = element->getFilters();

            if empty validators && empty filters {
                continue;
            }

            /**
             * Element's name
             */
            let name = element->getName();

            /**
             * Append (not overriding) element validators to validation class
             */
            for validator in validators {
                validation->add(name, validator);
            }

            /**
             * Assign the filters to the validation
             */
            if typeof filters == "array" {
                validation->setFilters(name, filters);
            }
        }

        if validation instanceof Validation {
            validation->setDataKeys(dataKeys);
        }

        /**
         * Perform the validation. Without the setting, the validation writes
         * all the data to the entity again, also the keys with no element.
         */
        if typeof entity == "object" &&
            validation instanceof Validation &&
            Settings::get("form.bind_only_elements") {
            validation->setEntity(entity);
            validation->validate(data);
        } else {
            validation->validate(data, entity, whitelist);
        }

        let messages = validation->getMessages();
        if messages->count() {
            // Add validation messages to relevant elements
            for elementMessage in iterator(messages) {
                this->get(elementMessage->getField())->appendMessage(elementMessage);
            }

            messages->rewind();

            let validationStatus = false;
        }

        /**
         * If the validation fails update the messages
         */
        if !validationStatus {
            let this->messages = messages;
        }

        /**
         * Check if there is a method 'afterValidation'
         */
        if method_exists(this, "afterValidation") {
            this->{"afterValidation"}(messages);
        }

        /**
         * Return the validation status
         */
        return validationStatus;
    }

    /**
     * Returns the current position/key in the iterator
     */
    public function key() -> int
    {
        return this->position;
    }

    /**
     * Generate the label of an element added to the form including HTML
     *
     * @phpstan-param html_attributes $attributes
     */
    public function label(string name, array attributes = []) -> string
    {
        var element;

        if unlikely !fetch element, this->elements[name] {
            throw new ElementNotInForm(name);
        }

        return element->label(attributes);
    }

    /**
     * Loads elements into the form from a Schema source.
     *
     * Each definition in the schema must have at least 'type' and 'name'.
     * The locator resolves the type string to an element factory; custom
     * types can be registered on the locator with setElement().
     *
     * @throws Exception
     */
    public function load(<Schema> schema, <FormsLocator> locator) -> <static>
    {
        var attributes, definition, element, factory, name, options, type;

        for definition in schema->load() {
            let type       = strtolower((string) definition["type"]),
                name       = (string) definition["name"],
                attributes = isset definition["attributes"] ? (array) definition["attributes"] : [],
                options    = isset definition["options"]    ? (array) definition["options"]    : [],
                factory    = locator->getElement(type),
                element    = {factory}(name, options, attributes);

            if isset definition["label"] && !empty definition["label"] {
                element->setLabel((string) definition["label"]);
            }

            if array_key_exists("default", definition) {
                element->setDefault(definition["default"]);
            }

            if isset definition["filters"] && !empty definition["filters"] {
                element->setFilters(definition["filters"]);
            }

            if isset definition["validators"] && !empty definition["validators"] {
                element->addValidators(definition["validators"]);
            }

            this->add(element);
        }

        return this;
    }

    /**
     * Moves the internal iteration pointer to the next position
     */
    public function next() -> void
    {
        let this->position++;
    }

    /**
     * Removes an element from the form
     */
    public function remove(string name) -> bool
    {
        /**
         * Checks if the element is in the form
         */
        if isset this->elements[name] {
            unset this->elements[name];

            return true;
        }

        /**
         * Clean the iterator index
         */
        let this->elementsIndexed = [];

        return false;
    }

    /**
     * Renders a specific item in the form
     *
     * @phpstan-param html_attributes $attributes
     */
    public function render(string name, array attributes = []) -> string
    {
        var element;

        if unlikely !fetch element, this->elements[name] {
            throw new ElementNotInForm(name);
        }

        return element->render(attributes);
    }

    /**
     * Rewinds the internal iterator
     */
    public function rewind() -> void
    {
        let this->position = 0;

        let this->elementsIndexed = array_values(this->elements);
    }

    /**
     * Sets the form's action
     *
     */
    public function setAction(string action) -> <static>
    {
        this->getAttributes()->set("action", action);

        return this;
    }

    /**
     * Set form attributes collection
     */
    public function setAttributes(<Attributes> attributes) -> <static>
    {
        let this->attributes = attributes;

        return this;
    }

    /**
     * Sets the entity related to the model
     *
     * @param object $entity
     */
    public function setEntity(var entity) -> <static>
    {
        let this->entity = entity;

        return this;
    }

    /**
     * Sets the tagFactory for the form
     */
    public function setTagFactory(<TagFactory> tagFactory) -> <static>
    {
        let this->tagFactory = tagFactory;

        return this;
    }

    /**
     * Sets an option for the form
     */
    public function setUserOption(string option, var value) -> <static>
    {
        let this->options[option] = value;

        return this;
    }

    /**
     * Sets options for the element
     *
     * @phpstan-param forms_options $options
     */
    public function setUserOptions(array options) -> <static>
    {
        let this->options = options;

        return this;
    }

    /**
     * Sets the default validation
     *
     * @param ValidationInterface validation
     */
    public function setValidation(<ValidationInterface> validation) -> <static>
    {
        let this->validation = validation;

        return this;
    }

    /**
     * Sets the default whitelist
     *
     * @phpstan-param forms_whitelist $whitelist
     */
    public function setWhitelist(array whitelist) -> <static>
    {
        let this->whitelist = whitelist;

        return this;
    }

    /**
     * Check if the current element in the iterator is valid
     */
    public function valid() -> bool
    {
        return isset this->elementsIndexed[this->position];
    }

    /**
     * Returns the key of an element in the request: its "name" attribute, or
     * the name of the element. An attribute such as "roles[]" is not a key.
     */
    private function getDataKey(string name) -> string
    {
        var element, key;

        if !fetch element, this->elements[name] {
            return name;
        }

        let key = element->getAttribute("name");

        if typeof key != "string" || key === "" || str_contains(key, "[") {
            return name;
        }

        return key;
    }

    /**
     * Returns the key in the request of each element
     *
     * @phpstan-return array<array-key, string>
     */
    private function getDataKeys() -> array
    {
        var element, name;
        array dataKeys;

        let dataKeys = [];

        for name, element in this->elements {
            let dataKeys[name] = this->getDataKey((string) name);
        }

        return dataKeys;
    }

    /**
     * Returns the keys in the request that can have the value of an element.
     * The validators use the "name" attribute first. Elements with the same
     * attribute, such as radio buttons, keep their own values: the submitted
     * value is not the value of each of them.
     *
     * @phpstan-return list<string>
     */
    private function getValueKeys(string name) -> array
    {
        var dataKey;

        let dataKey = this->getDataKey(name);

        if dataKey === name {
            return [name];
        }

        if count(array_keys(this->getDataKeys(), dataKey, true)) === 1 {
            return [dataKey, name];
        }

        if isset this->data[dataKey] || isset _POST[dataKey] {
            return [];
        }

        return [name];
    }

    /**
     * Checks if the name of the field belongs to the entity itself. A model
     * has getters and setters for its own state, such as `setSource()`. They
     * are not for the data of the record.
     */
    private function isInternalField(object entity, string field) -> bool
    {
        return method_exists(entity, "isInternalSetter") &&
            entity->isInternalSetter("set" . camelize(field));
    }

    /**
     * Removes the names of the elements from the data of a request that also
     * has their "name" attributes. Only one of the two values gets a
     * validation.
     *
     * @phpstan-param forms_data $data
     *
     * @phpstan-return forms_data
     */
    private function removeElementNames(array data) -> array
    {
        var dataKey, dataKeys, name;

        let dataKeys = this->getDataKeys();

        for name, dataKey in dataKeys {
            let name = (string) name;

            if dataKey !== name &&
                array_key_exists(dataKey, data) &&
                !in_array(name, dataKeys, true) {
                unset data[name];
            }
        }

        return data;
    }
}
