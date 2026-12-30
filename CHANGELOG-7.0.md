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
- `Phalcon\Auth\Guard\Session::fromOptions()` now finds a clock: the service that `services.clock` names in the options, then `Phalcon\Contracts\Time\Clock\Clock` from the container, then the system clock in UTC. [#17882](https://github.com/phalcon/cphalcon/issues/17882)
- `Phalcon\Logger\LoggerFactory` now accepts a clock: the optional `$clock` parameter of `newInstance()` and the optional `clock` key of `load()`. [#17881](https://github.com/phalcon/cphalcon/issues/17881)

### Fixed

### Removed

- The protected `$timezone` property of `Phalcon\Logger\AbstractLogger`. No code used it. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- `Phalcon\Time\Clock\ClockInterface`. Use `Phalcon\Contracts\Time\Clock\Clock`. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- Support for PHP 8.1 and PHP 8.2. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Upgrade Notes

- If your code uses `Phalcon\Time\Clock\ClockInterface`, change it to `Phalcon\Contracts\Time\Clock\Clock`. The `now()` method is the same. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- If your class extends `Phalcon\Logger\AbstractLogger` or `Phalcon\Logger\Logger` and reads `$this->timezone`, keep the time zone in your own property. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- If your class extends `Phalcon\Logger\LoggerFactory` and replaces `newInstance()`, add the new last parameter: `Phalcon\Contracts\Time\Clock\Clock | null $clock = null`. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- The time zone that you give to `Phalcon\Logger\Logger` or `Phalcon\Logger\LoggerFactory` is for the default clock. When you give a clock, the clock sets the time zone. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- Phalcon now requires PHP 8.3 or later. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- A `callable` parameter now throws `TypeError` immediately for a value that cannot be called. Before, the error came only when Phalcon called the value. For example, `Phalcon\Support\Collection::each('nope')` now also throws when the collection is empty. [#17861](https://github.com/phalcon/cphalcon/issues/17861)


