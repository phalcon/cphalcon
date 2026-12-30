# Changelog

All notable changes are documented here. The format is based on [Keep a Changelog][keep_a_changelog] and this project adheres to [Semantic Versioning][semantic_versioning].

## [7.0.0alpha1](https://github.com/phalcon/cphalcon/releases/tag/vx.x.x) (xxxx-xx-xx)

### Tools

- Zephir 2.0.0

### Changed

- The minimum PHP version is now 8.3. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- The extension is now generated with Zephir 2.0, which checks the `callable` parameters of all methods. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Mvc\Micro\Collection` and `Phalcon\Mvc\Micro\CollectionInterface` no longer declare the `$handler` parameter as `callable`, because a handler can also be the name of a method. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Auth\Guard\Session`, `Phalcon\Encryption\Security\JWT\Validator` and `Phalcon\Logger\AbstractLogger` now accept `Phalcon\Contracts\Time\Clock\Clock`. [#17879](https://github.com/phalcon/cphalcon/issues/17879)

### Added

- Added `Phalcon\Contracts\Time\Clock\Clock`, the contract for clocks. `Phalcon\Time\Clock\FrozenClock` and `Phalcon\Time\Clock\SystemClock` implement it. [#17879](https://github.com/phalcon/cphalcon/issues/17879)

### Fixed

### Removed

- `Phalcon\Time\Clock\ClockInterface`. Use `Phalcon\Contracts\Time\Clock\Clock`. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- Support for PHP 8.1 and PHP 8.2. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Upgrade Notes

- If your code uses `Phalcon\Time\Clock\ClockInterface`, change it to `Phalcon\Contracts\Time\Clock\Clock`. The `now()` method is the same. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- Phalcon now requires PHP 8.3 or later. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- A `callable` parameter now throws `TypeError` immediately for a value that cannot be called. Before, the error came only when Phalcon called the value. For example, `Phalcon\Support\Collection::each('nope')` now also throws when the collection is empty. [#17861](https://github.com/phalcon/cphalcon/issues/17861)


