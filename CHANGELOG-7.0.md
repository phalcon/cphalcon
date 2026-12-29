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

- `Phalcon\Forms\Form::bind()` failing with a PHP error for an entity that is not an object. [#17868](https://github.com/phalcon/cphalcon/issues/17868)
- `Phalcon\Http\Request::getBestAccept()`, `getBestCharset()` and `getBestLanguage()` returning `null` for a header with no name. [#17864](https://github.com/phalcon/cphalcon/issues/17864)
- `Phalcon\Messages\Messages::appendMessages()` failing for an `IteratorAggregate` object. [#17863](https://github.com/phalcon/cphalcon/issues/17863)
- `Phalcon\Mvc\View\Engine\Volt::slice()` failing for an `IteratorAggregate` object. [#17863](https://github.com/phalcon/cphalcon/issues/17863)
- `Phalcon\Storage\Serializer\Igbinary::unserialize()` and `Phalcon\Storage\Serializer\Php::unserialize()` not restoring the error handler when the data throws an exception. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Removed

- Support for PHP 8.1 and PHP 8.2. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Upgrade Notes

- Phalcon now requires PHP 8.3 or later. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- A `callable` parameter now throws `TypeError` immediately for a value that cannot be called. Before, the error came only when Phalcon called the value. For example, `Phalcon\Support\Collection::each('nope')` now also throws when the collection is empty. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Container\Resolver\Lazy\ArrayValues::merge()` now gives a PHP warning for a value that is not iterable. Before, it threw an exception. [#17861](https://github.com/phalcon/cphalcon/issues/17861)


