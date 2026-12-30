# Changelog

All notable changes are documented here. The format is based on [Keep a Changelog][keep_a_changelog] and this project adheres to [Semantic Versioning][semantic_versioning].

## [7.0.0alpha1](https://github.com/phalcon/cphalcon/releases/tag/vx.x.x) (xxxx-xx-xx)

### Tools

- Zephir 2.0.0

### Changed

- The minimum PHP version is now 8.3. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- The extension is now generated with Zephir 2.0, which checks the `callable` parameters of all methods. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Mvc\Micro\Collection` and `Phalcon\Mvc\Micro\CollectionInterface` no longer declare the `$handler` parameter as `callable`, because a handler can also be the name of a method. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Added

### Fixed

- `Phalcon\Cli\Console::setArgument()` throwing an exception when it is called without the arguments. [#17872](https://github.com/phalcon/cphalcon/issues/17872)
- `Phalcon\Forms\Form::bind()` failing with a PHP error for an entity that is not an object. [#17868](https://github.com/phalcon/cphalcon/issues/17868)
- `Phalcon\Html\Helper\Input\Checkbox` rendering the `unchecked` value in a `<hidden>` tag, which browsers do not send, and printing an `unchecked` value of `0` as text. [#17857](https://github.com/phalcon/cphalcon/issues/17857)
- `Phalcon\Http\Request::getBestAccept()`, `getBestCharset()` and `getBestLanguage()` returning `null` for a header with no name. [#17864](https://github.com/phalcon/cphalcon/issues/17864)
- `Phalcon\Messages\Messages::appendMessages()` failing for an `IteratorAggregate` object. [#17863](https://github.com/phalcon/cphalcon/issues/17863)
- `Phalcon\Mvc\Model\MetaData\Apcu` throwing a `TypeError` when it is created without the options. [#17865](https://github.com/phalcon/cphalcon/issues/17865)
- `Phalcon\Mvc\View\Engine\Volt::slice()` failing for an `IteratorAggregate` object. [#17863](https://github.com/phalcon/cphalcon/issues/17863)
- `Phalcon\Storage\Serializer\Igbinary::unserialize()` and `Phalcon\Storage\Serializer\Php::unserialize()` not restoring the error handler when the data throws an exception. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Support\Helper\Json\Decode` ignoring the `depth` and `options` arguments. [#17866](https://github.com/phalcon/cphalcon/issues/17866)
- `Phalcon\Support\Helper\Json\Encode` stopping PHP with a segmentation fault for a resource. [#17866](https://github.com/phalcon/cphalcon/issues/17866)

### Removed

- Support for PHP 8.1 and PHP 8.2. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Upgrade Notes

- Phalcon now requires PHP 8.3 or later. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- A `callable` parameter now throws `TypeError` immediately for a value that cannot be called. Before, the error came only when Phalcon called the value. For example, `Phalcon\Support\Collection::each('nope')` now also throws when the collection is empty. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Container\Resolver\Lazy\ArrayValues::merge()` now gives a PHP warning for a value that is not iterable. Before, it threw an exception. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Forms\Form::bind()` now throws `Phalcon\Forms\Exceptions\InvalidEntity` for an entity that is not an object. Before, it gave a PHP `Error`. [#17868](https://github.com/phalcon/cphalcon/issues/17868)
- `Phalcon\Html\Helper\Input\Checkbox` with the `unchecked` attribute now renders `<input type="hidden">`, so browsers send this value. Code that checks only if the field is present (`isset()`, `hasPost()`, `PresenceOf`) must now check its value. If a `Phalcon\Forms\Element\Check` has `unchecked` and also `setUncheckedValue()`, `Phalcon\Forms\Form::bind()` now uses the value of `unchecked`. An array name (`emails[]`) renders no hidden input, because it would add an item to the array. `Phalcon\Html\Helper\Input\Radio` ignores `unchecked`, because the hidden input would replace the selected value of the group. [#17857](https://github.com/phalcon/cphalcon/issues/17857)
- `Phalcon\Support\Helper\Json\Decode` now obeys the `depth` and `options` arguments. Before, it ignored them. A call with `JSON_BIGINT_AS_STRING` in `options` (also `79`, the old default value) now returns a large integer as text, and data that is deeper than `depth` now throws `JsonDecodeError`. The default `options` value is now `77`, so the result of a call without `options` does not change: a large integer is a float. [#17866](https://github.com/phalcon/cphalcon/issues/17866)


