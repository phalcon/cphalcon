
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Locator for the helpers. It gives the same object for the same name.
 *
 * @phpstan-import-type factory_services from FactoryTypes
 * @phpstan-import-type support_collection from SupportTypes
 * @phpstan-import-type support_helper_services from SupportTypes
 * @phpstan-import-type support_group_return from SupportTypes
 *
 * @method string               basename(string $uri, string $suffix = null)
 * @method support_collection   blacklist(support_collection $collection, support_collection $blackList)
 * @method string               camelize(string $text, string $delimiters = null, bool $lowerFirst = false)
 * @method support_collection   chunk(support_collection $collection, int $size, bool $preserveKeys = false)
 * @method string               concat(string $delimiter, string $first, string $second, string ...$arguments)
 * @method int                  countVowels(string $text)
 * @method string               decapitalize(string $text, bool $upperRest = false, string $encoding = 'UTF-8')
 * @method string               decode(string $data, bool $associative = false, int $depth = 512, int $options = 0)
 * @method string               decrement(string $text, string $separator = '_')
 * @method string               dirFromFile(string $file)
 * @method string               dirSeparator(string $directory)
 * @method string               dynamic(string $text, string $leftDel = "{", string $rightDel = "}", string $sep = "|")
 * @method string               encode($data, int $options = 0, int $depth = 512)
 * @method bool                 endsWith(string $haystack, string $needle, bool $ignoreCase = true)
 * @method mixed                filter(support_collection $collection, callable|null $method)
 * @method mixed                first(support_collection $collection, callable $method = null)
 * @method string               firstBetween(string $text, string $start, string $end)
 * @method mixed                firstKey(support_collection $collection, callable $method = null)
 * @method string               friendly(string $text, string $separator = '-', bool $lowercase = true, $replace = null)
 * @method mixed                get(support_collection $collection, $index, $defaultValue = null, string $cast = null)
 * @method support_collection   flatten(support_collection $collection, bool $deep = false)
 * @method support_group_return group(support_collection $collection, $method)
 * @method bool                 has(support_collection $collection, $index)
 * @method string               humanize(string $text)
 * @method bool                 includes(string $haystack, string $needle)
 * @method string               increment(string $text, string $separator = '_')
 * @method string               interpolate(string $msg, string[] $context=[], string $leftTk="%", string $rightTk="%")
 * @method bool                 isAnagram(string $first, string $second)
 * @method bool                 isBetween(int $value, int $start, int $end)
 * @method bool                 isLower(string $text, string $encoding = 'UTF-8')
 * @method bool                 isPalindrome(string $text)
 * @method bool                 isUnique(support_collection $collection)
 * @method bool                 isUpper(string $text, string $encoding = 'UTF-8')
 * @method string               kebabCase(string $text, string $delimiters = null)
 * @method mixed                last(support_collection $collection, callable $method = null)
 * @method mixed                lastKey(support_collection $collection, callable $method = null)
 * @method int                  len(string $text, string $encoding = 'UTF-8')
 * @method string               lower(string $text, string $encoding = 'UTF-8')
 * @method support_collection   order(support_collection $collection, $attribute, string $order = 'asc')
 * @method string               pascalCase(string $text, string $delimiters = null)
 * @method support_collection   pluck(support_collection $collection, string $element)
 * @method string               prefix(string $text, string $prefix)
 * @method string               random(int $type = 0, int $length = 8)
 * @method string               reduceSlashes(string $text)
 * @method support_collection   set(support_collection $collection, $value, $index = null)
 * @method support_collection   sliceLeft(support_collection $collection, int $elements = 1)
 * @method support_collection   sliceRight(support_collection $collection, int $elements = 1)
 * @method string               snakeCase(string $text, string $delimiters = null)
 * @method support_collection   split(support_collection $collection)
 * @method bool                 startsWith(string $haystack, string $needle, bool $ignoreCase = true)
 * @method string               suffix(string $text, string $suffix)
 * @method object               toObject(support_collection $collection)
 * @method bool                 validateAll(support_collection $collection, callable $method)
 * @method bool                 validateAny(support_collection $collection, callable $method)
 * @method string               ucwords(string $text, string $encoding = 'UTF-8')
 * @method string               uncamelize(string $text, string $delimiters = '_')
 * @method string               underscore(string $text)
 * @method string               upper(string $text, string $encoding = 'UTF-8')
 * @method support_collection   whitelist(support_collection $collection, support_collection $whiteList)
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_HelperLocator)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Support, HelperLocator, phalcon, support_helperlocator, phalcon_factory_abstractfactory_ce, phalcon_support_helperlocator_method_entry, 0);

	/**
	 * @var array<string, object>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_helperlocator_ce, SL("instances"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Constructor.
 *
 * @phpstan-param support_helper_services $services
 */
PHP_METHOD(Phalcon_Support_HelperLocator, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *services_param = NULL;
	zval services;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&services);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(services, services_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &services_param);
	if (!services_param) {
		ZEPHIR_INIT_VAR(&services);
		array_init(&services);
	} else {
		zephir_get_arrval(&services, services_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "init", &_zephir_call_cache[0], &services);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * @phpstan-param array<array-key, mixed> $arguments
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Support_HelperLocator, __call)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments, _0;
	zval name_zv, *arguments_param = NULL, helper, _1;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&helper);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	arguments_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_CALL_METHOD_CACHED(&helper, this_ptr, "getInstance", &_zephir_call_cache[0], &name_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, &helper);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "__invoke");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &_0, &arguments);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the helper with this name. The first call makes the object, the
 * next calls return the same object.
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Support_HelperLocator, getInstance)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, _0, _4, _5, _2$$3, _3$$3;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "instances"), 1400, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&_0, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 != _1) {
		ZEPHIR_INIT_VAR(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(&_3$$3, this_ptr, "getService", &_zephir_call_cache[0], &name_zv);
		zephir_check_call_status();
		ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&_2$$3, &_3$$3);
		zephir_check_call_status();
		zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "instances"), 1400, &name_zv, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "instances"), 1400, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_array_fetch(&_5, &_4, &name_zv, PH_NOISY, "phalcon/Support/HelperLocator.zep", 187);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_5);
}

/**
 * @return class-string<\Exception>
 */
PHP_METHOD(Phalcon_Support_HelperLocator, getExceptionClass)
{

	RETURN_STRING("Phalcon\\Support\\Exception");
}

/**
 * Returns the available adapters
 *
 * @phpstan-return support_helper_services
 *
 * @return string[]
 */
PHP_METHOD(Phalcon_Support_HelperLocator, getServices)
{

	ZEND_TLS zend_string *_zephir_interned[59];
	zephir_create_array(return_value, 59, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "blacklist"), SL("Phalcon\\Support\\Helper\\Arr\\Blacklist"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "chunk"), SL("Phalcon\\Support\\Helper\\Arr\\Chunk"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "filter"), SL("Phalcon\\Support\\Helper\\Arr\\Filter"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "first"), SL("Phalcon\\Support\\Helper\\Arr\\First"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "firstKey"), SL("Phalcon\\Support\\Helper\\Arr\\FirstKey"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "flatten"), SL("Phalcon\\Support\\Helper\\Arr\\Flatten"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "get"), SL("Phalcon\\Support\\Helper\\Arr\\Get"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "group"), SL("Phalcon\\Support\\Helper\\Arr\\Group"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "has"), SL("Phalcon\\Support\\Helper\\Arr\\Has"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[9], "isUnique"), SL("Phalcon\\Support\\Helper\\Arr\\IsUnique"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[10], "last"), SL("Phalcon\\Support\\Helper\\Arr\\Last"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[11], "lastKey"), SL("Phalcon\\Support\\Helper\\Arr\\LastKey"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[12], "order"), SL("Phalcon\\Support\\Helper\\Arr\\Order"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[13], "pluck"), SL("Phalcon\\Support\\Helper\\Arr\\Pluck"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[14], "set"), SL("Phalcon\\Support\\Helper\\Arr\\Set"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[15], "sliceLeft"), SL("Phalcon\\Support\\Helper\\Arr\\SliceLeft"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[16], "sliceRight"), SL("Phalcon\\Support\\Helper\\Arr\\SliceRight"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[17], "split"), SL("Phalcon\\Support\\Helper\\Arr\\Split"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[18], "toObject"), SL("Phalcon\\Support\\Helper\\Arr\\ToObject"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[19], "validateAll"), SL("Phalcon\\Support\\Helper\\Arr\\ValidateAll"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[20], "validateAny"), SL("Phalcon\\Support\\Helper\\Arr\\ValidateAny"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[21], "whitelist"), SL("Phalcon\\Support\\Helper\\Arr\\Whitelist"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[22], "basename"), SL("Phalcon\\Support\\Helper\\File\\Basename"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[23], "decode"), SL("Phalcon\\Support\\Helper\\Json\\Decode"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[24], "encode"), SL("Phalcon\\Support\\Helper\\Json\\Encode"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[25], "isBetween"), SL("Phalcon\\Support\\Helper\\Number\\IsBetween"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[26], "camelize"), SL("Phalcon\\Support\\Helper\\Str\\Camelize"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[27], "concat"), SL("Phalcon\\Support\\Helper\\Str\\Concat"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[28], "countVowels"), SL("Phalcon\\Support\\Helper\\Str\\CountVowels"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[29], "decapitalize"), SL("Phalcon\\Support\\Helper\\Str\\Decapitalize"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[30], "decrement"), SL("Phalcon\\Support\\Helper\\Str\\Decrement"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[31], "dirFromFile"), SL("Phalcon\\Support\\Helper\\Str\\DirFromFile"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[32], "dirSeparator"), SL("Phalcon\\Support\\Helper\\Str\\DirSeparator"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[33], "dynamic"), SL("Phalcon\\Support\\Helper\\Str\\Dynamic"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[34], "endsWith"), SL("Phalcon\\Support\\Helper\\Str\\EndsWith"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[35], "firstBetween"), SL("Phalcon\\Support\\Helper\\Str\\FirstBetween"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[36], "friendly"), SL("Phalcon\\Support\\Helper\\Str\\Friendly"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[37], "humanize"), SL("Phalcon\\Support\\Helper\\Str\\Humanize"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[38], "includes"), SL("Phalcon\\Support\\Helper\\Str\\Includes"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[39], "increment"), SL("Phalcon\\Support\\Helper\\Str\\Increment"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[40], "interpolate"), SL("Phalcon\\Support\\Helper\\Str\\Interpolate"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[41], "isAnagram"), SL("Phalcon\\Support\\Helper\\Str\\IsAnagram"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[42], "isLower"), SL("Phalcon\\Support\\Helper\\Str\\IsLower"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[43], "isPalindrome"), SL("Phalcon\\Support\\Helper\\Str\\IsPalindrome"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[44], "isUpper"), SL("Phalcon\\Support\\Helper\\Str\\IsUpper"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[45], "kebabCase"), SL("Phalcon\\Support\\Helper\\Str\\KebabCase"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[46], "len"), SL("Phalcon\\Support\\Helper\\Str\\Len"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[47], "lower"), SL("Phalcon\\Support\\Helper\\Str\\Lower"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[48], "pascalCase"), SL("Phalcon\\Support\\Helper\\Str\\PascalCase"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[49], "prefix"), SL("Phalcon\\Support\\Helper\\Str\\Prefix"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[50], "random"), SL("Phalcon\\Support\\Helper\\Str\\Random"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[51], "reduceSlashes"), SL("Phalcon\\Support\\Helper\\Str\\ReduceSlashes"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[52], "snakeCase"), SL("Phalcon\\Support\\Helper\\Str\\SnakeCase"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[53], "startsWith"), SL("Phalcon\\Support\\Helper\\Str\\StartsWith"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[54], "suffix"), SL("Phalcon\\Support\\Helper\\Str\\Suffix"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[55], "ucwords"), SL("Phalcon\\Support\\Helper\\Str\\Ucwords"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[56], "uncamelize"), SL("Phalcon\\Support\\Helper\\Str\\Uncamelize"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[57], "underscore"), SL("Phalcon\\Support\\Helper\\Str\\Underscore"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[58], "upper"), SL("Phalcon\\Support\\Helper\\Str\\Upper"));
	return;
}

/**
 * Sets the helpers. The stored objects are removed, because a new
 * definition must give a new object.
 *
 * @phpstan-param factory_services $services
 */
PHP_METHOD(Phalcon_Support_HelperLocator, init)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *services_param = NULL, _0;
	zval services;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&services);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(services, services_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &services_param);
	if (!services_param) {
		ZEPHIR_INIT_VAR(&services);
		array_init(&services);
	} else {
		zephir_get_arrval(&services, services_param);
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_support_helperlocator_ce, getThis(), "init", &_zephir_call_cache[0], &services);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "instances"), 1400, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

