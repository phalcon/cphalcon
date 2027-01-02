# Changelog

All notable changes are documented here. The format is based on [Keep a Changelog][keep_a_changelog] and this project adheres to [Semantic Versioning][semantic_versioning].

## [7.0.0alpha1](https://github.com/phalcon/cphalcon/releases/tag/vx.x.x) (xxxx-xx-xx)

### Tools

- Zephir 2.0.0

### Changed

- The minimum PHP version is now 8.3. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- The extension is now generated with Zephir 2.0, which checks the `callable` parameters of all methods. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Mvc\Micro\Collection` and `Phalcon\Mvc\Micro\CollectionInterface` no longer declare the `$handler` parameter as `callable`, because a handler can also be the name of a method. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- `Phalcon\Annotations\AnnotationsFactory::load()` now has the return type `Phalcon\Annotations\Adapter\AdapterInterface`. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- `Phalcon\Assets\Manager`, `Phalcon\Forms\Element\AbstractElement` and `Phalcon\Forms\Form` now accept `Phalcon\Contracts\Html\TagLocator`. [#17893](https://github.com/phalcon/cphalcon/issues/17893)
- `Phalcon\Auth\Adapter\AbstractAdapter::validateCredentials()` now refuses a password that is not text.
- `Phalcon\Auth\Guard\Session`, `Phalcon\Encryption\Security\JWT\Validator` and `Phalcon\Logger\AbstractLogger` now accept `Phalcon\Contracts\Time\Clock`. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- `Phalcon\Container\Provider\Cli`, `Phalcon\Container\Provider\Web` and `Phalcon\ADR\Container\AdrProvider` now register the tag locator with `Phalcon\Contracts\Html\TagLocator`. [#17906](https://github.com/phalcon/cphalcon/issues/17906)
- `Phalcon\Factory\AbstractFactory::getExceptionClass()` is now abstract. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- `Phalcon\Forms\Form` now accepts only the `name` attribute of an element as the key of its value in the data.
- `Phalcon\Forms\Form` now uses the value of an element with a name such as `roles[]`.
- `Phalcon\Forms\Form::isValid()` now always writes only the fields of the form to the entity.
- `Phalcon\Mvc\View::reset()` and `getRender()` now also remove the disabled levels.
- `Phalcon\Support\AbstractLocator`, `Phalcon\Auth\Adapter\AdapterLocator` and `Phalcon\Auth\Guard\GuardLocator` no longer accept a container. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- `Phalcon\Translate\Adapter\Gettext` now changes only the locale of its `category`. The default is now `LC_MESSAGES`. [#17917](https://github.com/phalcon/cphalcon/issues/17917)
- `Phalcon\Translate\Adapter\Gettext` now gives all translations in UTF-8. [#17917](https://github.com/phalcon/cphalcon/issues/17917)
- `Phalcon\Translate\Adapter\Gettext` now throws an exception for a locale that is not installed, and for an empty `directory`. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- `Phalcon\Translate\Adapter\Gettext::getLocale()` and `setLocale()` now always return a string. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- `Phalcon\Translate\Adapter\Gettext::nquery()` now calls `notFound()` for a missing key, and throws in strict mode. [#17915](https://github.com/phalcon/cphalcon/issues/17915)
- `Phalcon\Translate\Adapter\Gettext::setLocale()` now also accepts the locale as a string. [#17912](https://github.com/phalcon/cphalcon/issues/17912)
- `Phalcon\Translate\Adapter\Gettext::setLocale()` now requires the locale. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- `Phalcon\Translate\Adapter\NativeArray` now replaces the placeholders in a missing key. [#17915](https://github.com/phalcon/cphalcon/issues/17915)
- `Phalcon\Translate\Adapter\NativeArray` now throws `Phalcon\Translate\Exceptions\MissingRequiredParameter` for a missing `content`. [#17914](https://github.com/phalcon/cphalcon/issues/17914)
- `Phalcon\Translate\TranslateFactory` and `Phalcon\Translate\InterpolatorFactory` now return the contracts. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- The `load()` method of the factories now throws the exception of the factory when `options` is not an array. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- The crumbs of `Phalcon\Html\Helper\Breadcrumbs` are now a list. The first index is 0. [#17939](https://github.com/phalcon/cphalcon/issues/17939)
- Changed the message of `Phalcon\Mvc\Router\Exceptions\InvalidRouterFactoryConfig`. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- Moved `Phalcon\Traits\Factory\ConfigTrait` to `Phalcon\Factory\Traits\ConfigTrait`. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- Renamed `$accessFactory` of `Phalcon\Auth\Manager` to `$accessLocator`. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- Renamed `Phalcon\Html\TagFactory` to `Phalcon\Html\TagLocator` and its `newInstance()` method to `getInstance()`. [#17893](https://github.com/phalcon/cphalcon/issues/17893)
- Renamed `Phalcon\Support\HelperFactory` to `Phalcon\Support\HelperLocator` and its `newInstance()` method to `getInstance()`. [#17892](https://github.com/phalcon/cphalcon/issues/17892)

### Added

- Added `Phalcon\Contracts\Html\TagLocator`. [#17893](https://github.com/phalcon/cphalcon/issues/17893)
- Added `Phalcon\Contracts\Time\Clock`, the contract for clocks. `Phalcon\Time\Clock\FrozenClock` and `Phalcon\Time\Clock\SystemClock` implement it. [#17879](https://github.com/phalcon/cphalcon/issues/17879) [#17919](https://github.com/phalcon/cphalcon/issues/17919)
- Added `Phalcon\Contracts\Translate\Interpolator`, `Phalcon\Contracts\Translate\TranslateThrowable` and `Phalcon\Contracts\Translate\Translator`. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- Added `Phalcon\Translate\Exceptions\LocaleNotInstalled`. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- `Phalcon\Auth\Guard\Session::fromOptions()` now finds a clock: the service that `services.clock` names in the options, then `Phalcon\Contracts\Time\Clock` from the container, then the system clock in UTC. [#17882](https://github.com/phalcon/cphalcon/issues/17882)
- `Phalcon\Container\Provider\Cli`, `Phalcon\Container\Provider\Web` and `Phalcon\ADR\Container\AdrProvider` now register `Phalcon\Contracts\Time\Clock`, a system clock in UTC. [#17906](https://github.com/phalcon/cphalcon/issues/17906)
- Added `getDataKeys()`, `setDataKeys()` and `setEntity()` to `Phalcon\Filter\Validation\ValidationInterface`.
- `Phalcon\Logger\LoggerFactory` now accepts a clock: the optional `$clock` parameter of `newInstance()` and the optional `clock` key of `load()`. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- Added `reset()` to `Phalcon\Session\ManagerInterface`.

### Fixed

- `Phalcon\Encryption\Crypt\PadFactory::padNumberToService()` now returns `pkcs7` and not `pjcs7`. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- Fixed the example and the array type of `Phalcon\Paginator\PaginatorFactory::load()`. [#17896](https://github.com/phalcon/cphalcon/issues/17896)

### Removed

- The protected `$timezone` property of `Phalcon\Logger\AbstractLogger`. No code used it. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- `Phalcon\Auth\Adapter\AbstractAdapter::DUMMY_HASH`.
- `Phalcon\Factory\AbstractConfigFactory`. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- `exception` from the validators of `Phalcon\Filter\Validation\ValidatorFactory`. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- `checkConfig()`, `checkConfigElement()`, `getException()` and `$services` from `Phalcon\Factory\AbstractFactory`. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- `newInstance()` and `$container` from `Phalcon\Support\AbstractLocator`. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- `Phalcon\Traits\Factory\FactoryTrait`. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- `pjcs7` from the services of `Phalcon\Encryption\Crypt\PadFactory`. Use `pkcs7`. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- `Phalcon\Time\Clock\ClockInterface`. Use `Phalcon\Contracts\Time\Clock`. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- `exists()` from the adapters of `Phalcon\Translate\Adapter`. Use `has()`. [#17914](https://github.com/phalcon/cphalcon/issues/17914)
- `Phalcon\Translate\Exceptions\MissingContent`. Use `Phalcon\Translate\Exceptions\MissingRequiredParameter`. [#17914](https://github.com/phalcon/cphalcon/issues/17914)
- `Phalcon\Translate\Adapter\AdapterInterface`. Use `Phalcon\Contracts\Translate\Translator`. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- `Phalcon\Translate\Interpolator\InterpolatorInterface`. Use `Phalcon\Contracts\Translate\Interpolator`. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- `Phalcon\Html\Breadcrumbs`. Use `Phalcon\Html\Helper\Breadcrumbs`. [#17938](https://github.com/phalcon/cphalcon/issues/17938)
- Support for PHP 8.1 and PHP 8.2. [#17861](https://github.com/phalcon/cphalcon/issues/17861)

### Upgrade Notes

- If your code uses `Phalcon\Html\TagFactory`, change it to `Phalcon\Html\TagLocator`, and change calls to its `newInstance()` method to `getInstance()`. Calls such as `$tag->inputText("name")`, the service name `tag`, the Volt templates, and `getTagFactory()` and `setTagFactory()` in `Phalcon\Forms` do not change. If your class extends it and replaces `getInstance()`, add the return type `object`. `phalcon/rector` changes the class name, and the method name where it knows the type of the object. Class names in text and calls on an object without a type are manual. [#17893](https://github.com/phalcon/cphalcon/issues/17893)
- If your class extends `Phalcon\Assets\Manager`, `Phalcon\Forms\Element\AbstractElement` or `Phalcon\Forms\Form` and replaces a method that has the tag locator in its signature, use the type `Phalcon\Contracts\Html\TagLocator`. The contract has only `getInstance()` and `has()`, so change a call such as `$this->tagFactory->label($name)` to `$this->tagFactory->getInstance("label")($name)`. Rector does not make these changes: they are manual. [#17893](https://github.com/phalcon/cphalcon/issues/17893)
- If your code uses `Phalcon\Support\HelperFactory`, change it to `Phalcon\Support\HelperLocator`, and change calls to its `newInstance()` method to `getInstance()`. Calls such as `$helper->upper($text)` and the service name `helper` do not change. `phalcon/rector` changes the class name, and the method name where it knows the type of the object. Class names in text and calls on an object without a type are manual. [#17892](https://github.com/phalcon/cphalcon/issues/17892)
- If your code uses `Phalcon\Time\Clock\ClockInterface`, change it to `Phalcon\Contracts\Time\Clock`. The `now()` method is the same. [#17879](https://github.com/phalcon/cphalcon/issues/17879)
- If your class extends `Phalcon\Factory\AbstractConfigFactory`, remove the parent class, add `use Phalcon\Factory\Traits\ConfigTrait;` to the class, and add the method `getExceptionClass()`. If your class extends `Phalcon\Factory\AbstractFactory`, add the method `getExceptionClass()`, and add the trait if your class calls `checkConfig()` or `checkConfigElement()`. Change `throw $this->getException($message)` to `throw new` with your exception class. These changes are manual. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- If the `options` element of the configuration is not an array, `load()` of `Phalcon\Annotations\AnnotationsFactory`, `Phalcon\Cache\CacheFactory`, `Phalcon\Db\Adapter\PdoFactory`, `Phalcon\Logger\LoggerFactory`, `Phalcon\Paginator\PaginatorFactory`, `Phalcon\Queue\QueueFactory` and `Phalcon\Translate\TranslateFactory` now throws the exception of the factory. Before, some of them ignored the value, and some stopped with a `TypeError`. [#17894](https://github.com/phalcon/cphalcon/issues/17894)
- If your code creates `Phalcon\Auth\Adapter\AdapterLocator` or `Phalcon\Auth\Guard\GuardLocator`, remove the container: `new AdapterLocator($services)`. If it calls `newInstance()` on one of them, use `getClass()`, which gives the class name, and create the object with `fromOptions()`. `Phalcon\Auth\Access\AccessLocator` does not change. These changes are manual. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- If your class extends `Phalcon\Support\AbstractLocator`, call `parent::__construct($services)` without the container. If your locator creates objects, keep the container in your own property and add your own `newInstance()`, as `Phalcon\Auth\Access\AccessLocator` does. These changes are manual. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- If your class uses `Phalcon\Traits\Factory\ConfigTrait`, change the name to `Phalcon\Factory\Traits\ConfigTrait`. `phalcon/rector` makes this change. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- If your code uses the named argument `accessFactory` of `Phalcon\Auth\Manager`, or if your class extends it and uses `$this->accessFactory`, change the name to `accessLocator`. This change is manual. [#17895](https://github.com/phalcon/cphalcon/issues/17895)
- If your class extends `Phalcon\Logger\AbstractLogger` or `Phalcon\Logger\Logger` and reads `$this->timezone`, keep the time zone in your own property. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- If your class extends `Phalcon\Logger\LoggerFactory` and replaces `newInstance()`, add the new last parameter: `Phalcon\Contracts\Time\Clock | null $clock = null`. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- The time zone that you give to `Phalcon\Logger\Logger` or `Phalcon\Logger\LoggerFactory` is for the default clock. When you give a clock, the clock sets the time zone. [#17881](https://github.com/phalcon/cphalcon/issues/17881)
- If your code uses the padding name `pjcs7` with `Phalcon\Encryption\Crypt\PadFactory`, change it to `pkcs7`. If you give your own class for this padding to the constructor of the factory, use the key `pkcs7`: with the key `pjcs7`, `Phalcon\Encryption\Crypt` ignores your class. This change is manual. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- If your class extends `Phalcon\Annotations\AnnotationsFactory` and replaces `load()`, add the return type `Phalcon\Annotations\Adapter\AdapterInterface`. Without it, PHP stops with a fatal error. `phalcon/rector` makes this change. [#17896](https://github.com/phalcon/cphalcon/issues/17896)
- If `Phalcon\Container\Container` creates your logger from its class name, for example `$container->set("log", Logger::class)`, and you use `Phalcon\Container\Provider\Cli`, `Phalcon\Container\Provider\Web` or `Phalcon\ADR\Container\AdrProvider`, the logger now gets the clock of the provider: the time of the messages is in UTC, and the logger ignores its `timezone` argument. To keep the time zone, add `->setArgument("clock", null)` to the definition of the logger. A logger that your code creates with `new` or with `Phalcon\Logger\LoggerFactory` does not change. This change is manual. [#17906](https://github.com/phalcon/cphalcon/issues/17906)
- `getServiceNames()` of a container with one of these providers now gives `Phalcon\Contracts\Html\TagLocator` and not `Phalcon\Html\TagLocator`. The name of the class and the name `tag` still give the same object. [#17906](https://github.com/phalcon/cphalcon/issues/17906)
- Phalcon now requires PHP 8.3 or later. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- A `callable` parameter now throws `TypeError` immediately for a value that cannot be called. Before, the error came only when Phalcon called the value. For example, `Phalcon\Support\Collection::each('nope')` now also throws when the collection is empty. [#17861](https://github.com/phalcon/cphalcon/issues/17861)
- If your class extends `Phalcon\Translate\Adapter\Gettext` and replaces `setLocale()`, change the type of `$localeArray` to `array | string`. Without it, PHP stops with a fatal error. [#17912](https://github.com/phalcon/cphalcon/issues/17912)
- If your code calls `exists()` on a translation adapter, call `has()`. The result is the same. [#17914](https://github.com/phalcon/cphalcon/issues/17914)
- If your code catches `Phalcon\Translate\Exceptions\MissingContent`, change the name to `Phalcon\Translate\Exceptions\MissingRequiredParameter`. The message is now `Parameter 'content' is required`. The parent class `Phalcon\Translate\Exception` does not change. [#17914](https://github.com/phalcon/cphalcon/issues/17914)
- If you use `Phalcon\Translate\Adapter\NativeArray` and a key with placeholders has no translation, the text now has the values. Before, `t('Bye %name%', ['name' => 'Ann'])` gave `Bye %name%`, now it gives `Bye Ann`, as `Csv` and `Gettext` do. [#17915](https://github.com/phalcon/cphalcon/issues/17915)
- If you use `Phalcon\Translate\Adapter\Gettext` with the option `triggerError`, `nquery()` now throws `Phalcon\Translate\Exceptions\KeyNotFound` for a missing key. Before, it gave the singular or the plural text of the call. Without `triggerError` the result does not change. [#17915](https://github.com/phalcon/cphalcon/issues/17915)
- If you use `Phalcon\Translate\Adapter\Gettext`, install each locale of your application on the server. A locale that is not installed now throws `Phalcon\Translate\Exceptions\LocaleNotInstalled`. Before, `getLocale()` gave `false`, and the users saw the keys. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- If your class extends `Phalcon\Translate\Adapter\Gettext` and replaces `getLocale()` or `setLocale()`, change the return type to `string`. Without it, PHP stops with a fatal error. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- If your code calls `setLocale()` of `Phalcon\Translate\Adapter\Gettext` without the locale, or checks the result for `false`, give the locale and catch the exception. [#17916](https://github.com/phalcon/cphalcon/issues/17916)
- If your application uses `Phalcon\Translate\Adapter\Gettext` to set the locale for numbers or dates, add the option `'category' => LC_ALL`, or call `setlocale()`. The adapter now changes only the locale of its `category`, and the default is `LC_MESSAGES`. It no longer sets the environment variables `LC_ALL` and `LANG`. [#17917](https://github.com/phalcon/cphalcon/issues/17917)
- If the option `category` of `Phalcon\Translate\Adapter\Gettext` is not `LC_MESSAGES` or `LC_ALL`, change it. With a different category, the language of the translations does not change. [#17917](https://github.com/phalcon/cphalcon/issues/17917)
- If your code uses `Phalcon\Translate\Adapter\AdapterInterface`, change it to `Phalcon\Contracts\Translate\Translator`. If it uses `Phalcon\Translate\Interpolator\InterpolatorInterface`, change it to `Phalcon\Contracts\Translate\Interpolator`. `phalcon/rector` makes these changes. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- If your adapter implements the interface and does not extend `Phalcon\Translate\Adapter\AbstractAdapter`, add the method `_()`. It gives the same result as `t()`. This change is manual. [#17918](https://github.com/phalcon/cphalcon/issues/17918)
- If your code uses `Phalcon\Html\Breadcrumbs`, use the helper: `$tagLocator->breadcrumbs()`. The helper has different markup. To keep the old markup, call `$tagLocator->breadcrumbs('', '')->setTemplate('<dl>%items%</dl>', '<dt><a href="%link%">%text%</a></dt>', '<dt>%text%</dt>')->setSeparator('<dt> / </dt>')`. `remove()` of the helper uses the index of the crumb, not its link. The helper keeps crumbs that have the same link, and it shows one single crumb without a link. This change is manual. [#17938](https://github.com/phalcon/cphalcon/issues/17938)
- If your code calls `remove()` of `Phalcon\Html\Helper\Breadcrumbs`, subtract 1 from the index: the first crumb now has the index 0. After `remove()`, the crumbs that follow get a new index, so an index is correct only until the next call. To remove more than one crumb, start with the highest index: `remove(1)` and then `remove(3)` is now `remove(2)` and then `remove(0)`. The keys in the result of `toArray()` also change. The result of `render()` does not change. This change is manual. [#17939](https://github.com/phalcon/cphalcon/issues/17939)
- `Phalcon\Forms\Form::isValid()` with an entity no longer writes a key of the data that has no element in the form. This is the behavior of 5.26 with the setting `phalcon.form.bind_only_elements`, which is not in this version. If your application needs such a key, add an element for it, or write the value to the entity. This change is manual.
- If an element of a form has a `name` attribute that is different from its name, the data must have the `name` attribute. The form now ignores the name of the element. If a test or a client sends the name of the element, change it. This change is manual.
- If a form has an element with a name such as `roles[]`, for example `Phalcon\Forms\Element\Group\CheckGroup`, the form now gives the list to the validators and writes it to the property `roles` of the entity. Before, the form did not find this value. Check the validators of the element and the type of the property. This change is manual.
- If your class implements `Phalcon\Filter\Validation\ValidationInterface` and does not extend `Phalcon\Filter\Validation`, add the methods `getDataKeys()`, `setDataKeys()` and `setEntity()`. If your class implements `Phalcon\Session\ManagerInterface` and does not extend `Phalcon\Session\Manager`, add the method `reset()`. Without them, PHP stops with a fatal error. These changes are manual.
- If your adapter uses `DUMMY_HASH` of `Phalcon\Auth\Adapter\AbstractAdapter`, call `burnHash()`. This change is manual.
- `Phalcon\Mvc\View::getRender()` no longer uses the levels that you disabled before the call. Call `disableLevel()` in the callback of `getRender()`. After `reset()`, call `disableLevel()` again. This change is manual.
- If your application gives a password that is a number to `Phalcon\Auth`, change it to text. This change is manual.
