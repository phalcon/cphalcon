
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Forms\Element;

use Phalcon\Contracts\Forms\FormsTypes;
use Phalcon\Contracts\Html\HtmlTypes;
use Phalcon\Contracts\Html\TagLocator;
use Phalcon\Di\Di;
use Phalcon\Di\DiInterface;
use Phalcon\Filter\Validation\ValidatorInterface;
use Phalcon\Forms\Exception;
use Phalcon\Forms\Exceptions\FormElementNameRequired;
use Phalcon\Forms\Exceptions\InvalidFilterType;
use Phalcon\Forms\Form;
use Phalcon\Messages\MessageInterface;
use Phalcon\Messages\Messages;
use Stringable;

/**
 * This is a base class for form elements
 *
 * @phpstan-import-type forms_attributes from FormsTypes
 * @phpstan-import-type forms_filters from FormsTypes
 * @phpstan-import-type forms_options from FormsTypes
 * @phpstan-import-type forms_validators from FormsTypes
 * @phpstan-import-type html_attributes from HtmlTypes
 */
abstract class AbstractElement implements ElementInterface
{
    /**
     * @phpstan-var forms_attributes
     */
    protected array attributes = [];

    /**
     * @phpstan-var forms_filters
     */
    protected array filters = [];
    protected ?<Form> form = null;
    protected ?string label = null;
    protected <Messages> messages;
    protected string method = "inputText";
    protected string name;
    /**
     * @phpstan-var forms_options
     */
    protected array options = [];
    protected ?<TagLocator> tagFactory = null;
    /**
     * @phpstan-var forms_validators
     */
    protected array validators = [];

    /**
     * @var mixed|null
     */
    protected value = null;

    /**
     * Constructor
     *
     * @phpstan-param forms_attributes $attributes
     */
    public function __construct(string name, array attributes = [])
    {
        let name = trim(name);

        if unlikely empty name {
            throw new FormElementNameRequired();
        }

        let this->name       = name,
            this->attributes = attributes,
            this->messages   = new Messages();
    }

    /**
     * Magic method __toString renders the widget without attributes
     */
    public function __toString() -> string
    {
        return this->{"render"}();
    }

    /**
     * Adds a filter to current list of filters
     */
    public function addFilter(string filter) -> <ElementInterface>
    {
        let this->filters[] = filter;

        return this;
    }

    /**
     * Adds a validator to the element
     */
    public function addValidator(<ValidatorInterface> validator) -> <ElementInterface>
    {
        let this->validators[] = validator;

        return this;
    }

    /**
     * Adds a group of validators
     *
     * @phpstan-param array<array-key, mixed> $validators
     */
    public function addValidators(array validators, bool merge = true) -> <ElementInterface>
    {
        var validator;

        if unlikely !merge {
            let this->validators = [];
        }

        for validator in validators {
            if validator instanceof ValidatorInterface {
                this->addValidator(validator);
            }
        }

        return this;
    }

    /**
     * Appends a message to the internal message list
     */
    public function appendMessage(<MessageInterface> message) -> <ElementInterface>
    {
        this->messages->appendMessage(message);

        return this;
    }

    /**
     * Clears element to its default value
     */
    public function clear() -> <ElementInterface>
    {
        var form  = this->form,
            name  = this->name;

        if typeof form == "object" {
            form->clear(name);
        }

        return this;
    }

    /**
     * Returns the value of an attribute if present
     */
    public function getAttribute(string attribute, var defaultValue = null) -> var
    {
        var attributes, value;

        let attributes = this->attributes;

        if !fetch value, attributes[attribute] {
            return defaultValue;
        }

        return value;
    }

    /**
     * Returns the default attributes for the element
     *
     * @phpstan-return forms_attributes
     */
    public function getAttributes() -> array
    {
        var attributes;

        let attributes = this->attributes;

        return attributes;
    }

    /**
     * Returns the default value assigned to the element
     */
    public function getDefault() -> var
    {
        return this->value;
    }

    /**
     * Returns the element filters
     *
     * @phpstan-return forms_filters
     */
    public function getFilters()
    {
        return this->filters;
    }

    /**
     * Returns the parent form to the element
     */
    public function getForm() -> <Form>
    {
        return this->form;
    }

    /**
     * Returns the element label
     */
    public function getLabel() -> string | null
    {
        return this->label;
    }

    /**
     * Returns the messages that belongs to the element
     * The element needs to be attached to a form
     */
    public function getMessages() -> <Messages>
    {
        return this->messages;
    }

    /**
     * Returns the element name
     */
    public function getName() -> string
    {
        return this->name;
    }

    /**
     * Returns the tagFactory; throws exception if not present
     */
    public function getTagFactory() -> <TagLocator> | null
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
     * Returns the validators registered for the element
     *
     * @phpstan-return forms_validators
     */
    public function getValidators() -> <ValidatorInterface[]>
    {
        return this->validators;
    }

    /**
     * Returns the element's value
     */
    public function getValue() -> var
    {
        var name  = this->name,
            form  = this->form,
            value = null;

        /**
         * If element belongs to the form, get value from the form
         */
        if typeof form == "object" {
            return form->getValue(name);
        }

        /**
         * Assign the default value if there is no form available
         */
        if value === null {
            let value = this->value;
        }

        return value;
    }

    /**
     * Checks whether there are messages attached to the element
     */
    public function hasMessages() -> bool
    {
        return count(this->messages) > 0;
    }

    /**
     * Generate the HTML to label the element
     *
     * @phpstan-param html_attributes $attributes
     */
    public function label(array attributes = []) -> string
    {
        var code, helper, internalAttributes, labelName, name;

        /**
         * Check if there is an "id" attribute defined
         */
        let helper             = this->getLocalTagFactory()->getInstance("label"),
            internalAttributes = this->attributes;

        if !fetch name, internalAttributes["id"] {
            let name = this->name;
        }

        if !isset attributes["for"] {
            let attributes["for"] = name;
        }

        /**
         * Use the default label or leave the same name as label
         */
        let labelName = this->label;

        if !(labelName || is_numeric(labelName)) {
            let labelName = name;
        }

        let code = helper->__invoke(labelName, attributes);

        return code;
    }

    /**
     * Renders the element widget returning HTML
     *
     * @phpstan-param html_attributes $attributes
     */
    public function render(array attributes = []) -> string
    {
        var helper, merged, name, result, value;

        let name   = this->name,
            value  = this->getValue(),
            helper = this->getLocalTagFactory()->getInstance(this->method);

        // A name such as "roles[]" has a list, which is not the value of one element
        if typeof value == "array" {
            let value = this->value;
        }

        if isset attributes["value"] {
            let value = attributes["value"];
            unset attributes["value"];
        }

        if value !== null {
            let value = (string) value;
        }

        let merged = array_merge(this->attributes, attributes),
            result = helper->__invoke(name, value, merged);

        return (string) result;
    }

    /**
     * Sets a default attribute for the element
     */
    public function setAttribute(string attribute, var value) -> <ElementInterface>
    {
        let this->attributes[attribute] = value;

        return this;
    }

    /**
     * Sets default attributes for the element
     *
     * @phpstan-param forms_attributes $attributes
     */
    public function setAttributes(array attributes) -> <ElementInterface>
    {
        let this->attributes = attributes;

        return this;
    }

    /**
     * Sets a default value in case the form does not use an entity
     * or there is no value available for the element in _POST
     */
    public function setDefault(var value) -> <ElementInterface>
    {
        let this->value = value;

        return this;
    }

    /**
     * Sets the element filters
     *
     * @phpstan-param forms_filters|string $filters
     */
    public function setFilters(var filters) -> <ElementInterface>
    {
        if unlikely (typeof filters != "string" && typeof filters != "array") {
            throw new InvalidFilterType();
        }

        if typeof filters == "string" {
            let filters = [filters];
        }

        let this->filters = filters;

        return this;
    }

    /**
     * Sets the parent form to the element
     */
    public function setForm(<Form> form) -> <ElementInterface>
    {
        let this->form = form;

        return this;
    }

    /**
     * Sets the element label
     */
    public function setLabel(string label) -> <ElementInterface>
    {
        let this->label = label;

        return this;
    }

    /**
     * Sets the validation messages related to the element
     */
    public function setMessages(<Messages> messages) -> <ElementInterface>
    {
        let this->messages = messages;

        return this;
    }

    /**
     * Sets the element name
     */
    public function setName(string name) -> <ElementInterface>
    {
        let this->name = name;

        return this;
    }

    /**
     * Sets the TagLocator
     */
    public function setTagFactory(<TagLocator> tagFactory) -> <static>
    {
        let this->tagFactory = tagFactory;

        return this;
    }

    /**
     * Sets an option for the element
     */
    public function setUserOption(string option, var value) -> <ElementInterface>
    {
        let this->options[option] = value;

        return this;
    }

    /**
     * Sets options for the element
     *
     * @phpstan-param forms_options $options
     */
    public function setUserOptions(array options) -> <ElementInterface>
    {
        let this->options = options;

        return this;
    }

    /**
     * Returns the tagFactory; throws exception if not present
     */
    protected function getLocalTagFactory() -> <TagLocator>
    {
        var container, tagFactory;

        let tagFactory = null;

        if unlikely empty this->tagFactory {
            /**
             * Check the form for the TagLocator
             */
            if this->form !== null {
                let tagFactory = this->form->getTagFactory();
            }

            /**
             * Check the DI container
             */
            if tagFactory === null {
                let container = Di::getDefault();

                if container !== null && true === container->has("tag") {
                    let tagFactory = container->getShared("tag");
                }
            }

            if unlikely tagFactory === null {
                throw Exception::tagFactoryNotFound();
            }

            let this->tagFactory = tagFactory;
        }

        return this->tagFactory;
    }
}
