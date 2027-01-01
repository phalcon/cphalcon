
#ifdef HAVE_CONFIG_H
#include "../../../ext_config.h"
#endif

#include <php.h>
#include "../../../php_ext.h"
#include "../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/object.h"
#include "kernel/iterator.h"
#include "kernel/string.h"
#include "kernel/concat.h"
#include "kernel/array.h"
#include "kernel/main.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Phalcon\Translate\Adapter\Gettext
 *
 * ```php
 * use Phalcon\Translate\Adapter\Gettext;
 * use Phalcon\Translate\InterpolatorFactory;
 *
 * $adapter = new Gettext(
 *     new InterpolatorFactory(),
 *     [
 *         "locale"        => "de_DE.UTF-8",
 *         "defaultDomain" => "translations",
 *         "directory"     => "/path/to/application/locales",
 *         "category"      => LC_MESSAGES,
 *     ]
 * );
 * ```
 *
 * Allows translations using gettext
 *
 * @phpstan-import-type translate_data from TranslateTypes
 * @phpstan-import-type translate_gettext_defaults from TranslateTypes
 * @phpstan-import-type translate_gettext_options from TranslateTypes
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Translate_Adapter_Gettext)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Translate\\Adapter, Gettext, phalcon, translate_adapter_gettext, phalcon_translate_adapter_abstractadapter_ce, phalcon_translate_adapter_gettext_method_entry, 0);

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 6);
		zephir_declare_typed_property(phalcon_translate_adapter_gettext_ce, SL("category"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "messages", sizeof("messages") - 1);
		zephir_declare_typed_property(phalcon_translate_adapter_gettext_ce, SL("defaultDomain"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * @phpstan-var translate_data|string
	 */
	zend_declare_property_null(phalcon_translate_adapter_gettext_ce, SL("directory"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_translate_adapter_gettext_ce, SL("locale"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Gettext constructor.
 *
 * @phpstan-param translate_gettext_options $options
 *
 * @throws Exception
 * @throws LocaleNotInstalled
 * @throws MissingGettextExtension
 * @throws MissingRequiredParameter
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zval *interpolator, interpolator_sub, *options_param = NULL, _0, _1, _2$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&interpolator_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(interpolator, phalcon_translate_interpolatorfactory_ce)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 0, &interpolator, &options_param);
	zephir_get_arrval(&options, options_param);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "gettext");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "phpFunctionExists", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_0))) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_translate_exceptions_missinggettextextension_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Translate/Adapter/Gettext.zep", 75);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_translate_adapter_gettext_ce, getThis(), "__construct", &_zephir_call_cache[2], interpolator, &options);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "prepareOptions", &_zephir_call_cache[3], &options);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getCategory)
{

	RETURN_MEMBER_TYPED(getThis(), "category", IS_LONG);
}

PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getDefaultDomain)
{

	RETURN_MEMBER_TYPED(getThis(), "defaultDomain", IS_STRING);
}

/**
 * @phpstan-return translate_data|string
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getDirectory)
{

	RETURN_MEMBER(getThis(), "directory");
}

PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getLocale)
{

	RETURN_MEMBER_TYPED(getThis(), "locale", IS_STRING);
}

/**
 * Check whether is defined a translation key in the internal array
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, has)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval index_zv, __$null, _0;
	zend_string *index = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&index_zv);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(index)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&index_zv);
	ZVAL_STR_COPY(&index_zv, index);
	ZEPHIR_CALL_FUNCTION(&_0, "textdomain", NULL, 286, &__$null);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "hasInDomain", &_zephir_call_cache[0], &_0, &index_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * The plural version of gettext().
 * Some languages have more than one form for plural messages dependent on
 * the count.
 *
 * A missing key gives the singular or the plural text of the call. With
 * strict mode enabled (the `triggerError` option) it throws `KeyNotFound`.
 *
 * @phpstan-param translate_placeholders $placeholders
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, nquery)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval placeholders;
	zend_long count, ZEPHIR_LAST_CALL_STATUS;
	zval msgid1_zv, msgid2_zv, *count_param = NULL, *placeholders_param = NULL, domain_zv, __$null, textDomain, translation, _3, _0$$4, _4$$5;
	zend_string *msgid1 = NULL, *msgid2 = NULL, *domain = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&msgid1_zv);
	ZVAL_UNDEF(&msgid2_zv);
	ZVAL_UNDEF(&domain_zv);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&textDomain);
	ZVAL_UNDEF(&translation);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&placeholders);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(3, 5)
		Z_PARAM_STR(msgid1)
		Z_PARAM_STR(msgid2)
		Z_PARAM_LONG(count)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(placeholders, placeholders_param)
		Z_PARAM_STR_OR_NULL(domain)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	count_param = ZEND_CALL_ARG(execute_data, 3);
	if (ZEND_NUM_ARGS() > 3) {
		placeholders_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&msgid1_zv);
	ZVAL_STR_COPY(&msgid1_zv, msgid1);
	zephir_memory_observe(&msgid2_zv);
	ZVAL_STR_COPY(&msgid2_zv, msgid2);
	if (!placeholders_param) {
		ZEPHIR_INIT_VAR(&placeholders);
		array_init(&placeholders);
	} else {
		zephir_get_arrval(&placeholders, placeholders_param);
	}
	if (!domain) {
		ZVAL_NULL(&domain_zv);
	} else {
		zephir_memory_observe(&domain_zv);
	ZVAL_STR_COPY(&domain_zv, domain);
	}
	ZEPHIR_CPY_WRT(&textDomain, &domain_zv);
	if (!(!(ZEPHIR_IS_EMPTY(&domain_zv)))) {
		ZEPHIR_CALL_FUNCTION(&textDomain, "textdomain", NULL, 286, &__$null);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&translation);
	ZVAL_STRING(&translation, "");
	if (!ZEPHIR_IS_STRING_IDENTICAL(&msgid1_zv, "")) {
		ZVAL_LONG(&_0$$4, count);
		ZEPHIR_CALL_FUNCTION(&translation, "dngettext", NULL, 287, &textDomain, &msgid1_zv, &msgid2_zv, &_0$$4);
		zephir_check_call_status();
	}
	_1 = ZEPHIR_IS_IDENTICAL(&translation, &msgid1_zv);
	if (!(_1)) {
		_1 = ZEPHIR_IS_IDENTICAL(&translation, &msgid2_zv);
	}
	_2 = _1;
	if (_2) {
		ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "hasInDomain", &_zephir_call_cache[0], &textDomain, &msgid1_zv);
		zephir_check_call_status();
		_2 = !zephir_is_true(&_3);
	}
	if (_2) {
		ZEPHIR_CALL_METHOD_CACHED(&_4$$5, this_ptr, "notFound", &_zephir_call_cache[1], &translation);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&translation, &_4$$5);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "replacePlaceholders", &_zephir_call_cache[2], &translation, &placeholders);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the translation related to the given key.
 *
 * ```php
 * $translator->query("你好 %name%！", ["name" => "Phalcon"]);
 * ```
 *
 * @phpstan-param translate_placeholders $placeholders
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, query)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval placeholders;
	zval translateKey_zv, *placeholders_param = NULL, translation, _1;
	zend_string *translateKey = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&translateKey_zv);
	ZVAL_UNDEF(&translation);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&placeholders);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(translateKey)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(placeholders, placeholders_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		placeholders_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&translateKey_zv);
	ZVAL_STR_COPY(&translateKey_zv, translateKey);
	if (!placeholders_param) {
		ZEPHIR_INIT_VAR(&placeholders);
		array_init(&placeholders);
	} else {
		zephir_get_arrval(&placeholders, placeholders_param);
	}
	if (ZEPHIR_IS_STRING_IDENTICAL(&translateKey_zv, "")) {
		ZEPHIR_INIT_VAR(&translation);
		ZVAL_STRING(&translation, "");
	} else {
		ZEPHIR_CALL_FUNCTION(&translation, "gettext", NULL, 288, &translateKey_zv);
		zephir_check_call_status();
	}
	_0 = ZEPHIR_IS_IDENTICAL(&translation, &translateKey_zv);
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "has", &_zephir_call_cache[0], &translateKey_zv);
		zephir_check_call_status();
		_0 = !zephir_is_true(&_1);
	}
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&translation, this_ptr, "notFound", &_zephir_call_cache[1], &translateKey_zv);
		zephir_check_call_status();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "replacePlaceholders", &_zephir_call_cache[2], &translation, &placeholders);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets the default domain
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, resetDomain)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getDefaultDomain", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_FUNCTION("textdomain", NULL, 286, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets the domain default to search within when calls are made to gettext()
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, setDefaultDomain)
{
	zval domain_zv;
	zend_string *domain = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&domain_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(domain)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&domain_zv, domain);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultDomain"), 1413, &domain_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Sets the path for a domain
 *
 * ```php
 * // Set the directory path
 * $gettext->setDirectory("/path/to/the/messages");
 *
 * // Set the domains and directories path
 * $gettext->setDirectory(
 *     [
 *         "messages" => "/path/to/the/messages",
 *         "another"  => "/path/to/the/another",
 *     ]
 * );
 * ```
 *
 * @phpstan-param translate_data|string $directory
 *
 * @throws MissingRequiredParameter
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, setDirectory)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4$$4;
	HashPosition _1$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_5 = NULL, *_7 = NULL;
	zval *directory, directory_sub, key, value, _0$$4, *_2$$4, _3$$4, _6$$5, _8$$6, _9$$6, _10$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&directory_sub);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_10$$6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(directory)
	ZEND_PARSE_PARAMETERS_END();
	if (directory && UNEXPECTED(!zephir_verify_union_arg(directory, 1))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 0, &directory);
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(directory))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_translate_exceptions_missingrequiredparameter_ce, "directory", "phalcon/Translate/Adapter/Gettext.zep", 219);
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "directory"), 1414, directory);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(directory) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&_0$$4);
		_1$$4 = zephir_foreach_init(&_0$$4, directory, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$4 = zephir_foreach_cursor_at(&_0$$4, _1$$4, 0);
		while (1) {
			_2$$4 = zephir_foreach_next(&_0$$4, &_4$$4, 0, &_3$$4);
			if (!_2$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _2$$4);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_3$$4);
				ZEPHIR_CALL_FUNCTION(NULL, "bindtextdomain", &_5, 289, &key, &value);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_6$$5);
				ZVAL_STRING(&_6$$5, "UTF-8");
				ZEPHIR_CALL_FUNCTION(NULL, "bind_textdomain_codeset", &_7, 290, &key, &_6$$5);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_0$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&_8$$6, this_ptr, "getDefaultDomain", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_CALL_FUNCTION(NULL, "bindtextdomain", &_5, 289, &_8$$6, directory);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_9$$6, this_ptr, "getDefaultDomain", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_10$$6);
		ZVAL_STRING(&_10$$6, "UTF-8");
		ZEPHIR_CALL_FUNCTION(NULL, "bind_textdomain_codeset", &_7, 290, &_9$$6, &_10$$6);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Changes the current domain (i.e. the translation file)
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, setDomain)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval domain_zv;
	zend_string *domain = NULL;

	ZVAL_UNDEF(&domain_zv);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(domain)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	if (!domain) {
		ZVAL_NULL(&domain_zv);
	} else {
		zephir_memory_observe(&domain_zv);
	ZVAL_STR_COPY(&domain_zv, domain);
	}
	ZEPHIR_RETURN_CALL_FUNCTION("textdomain", NULL, 286, &domain_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets the locale for one category
 *
 * The locale belongs to the process and not to the object: if an
 * application has two adapters, the last one wins. The method changes only
 * the given category. The translations need `LC_MESSAGES` or `LC_ALL`. For
 * these two, the method also sets the environment variable `LANGUAGE`,
 * because gettext uses it before the locale.
 *
 * `LC_ALL` also changes numbers and dates. With a German locale,
 * `sprintf("%.2f", 1.5)` gives `1,50`.
 *
 * ```php
 * // Set the language of the messages to Dutch
 * $gettext->setLocale(LC_MESSAGES, "nl_NL");
 *
 * // Try different possible locale names for German
 * $gettext->setLocale(LC_MESSAGES, ["de_DE@euro", "de_DE", "de", "ge"]);
 * ```
 *
 * @phpstan-param array<array-key, string>|string $localeArray
 *
 * @throws LocaleNotInstalled
 * @throws MissingRequiredParameter
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, setLocale)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *category_param = NULL, *localeArray, localeArray_sub, locale, names, _1, _3, _4, _6, _0$$3, _2$$5, _7$$6;
	zend_long category, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&localeArray_sub);
	ZVAL_UNDEF(&locale);
	ZVAL_UNDEF(&names);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_7$$6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(category)
		Z_PARAM_ZVAL(localeArray)
	ZEND_PARSE_PARAMETERS_END();
	if (localeArray && UNEXPECTED(!zephir_verify_union_arg(localeArray, 2))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 2, 0, &category_param, &localeArray);
	ZEPHIR_CPY_WRT(&names, localeArray);
	if (Z_TYPE_P(&names) == IS_ARRAY) {
		if (UNEXPECTED(ZEPHIR_IS_EMPTY(&names))) {
			ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_translate_exceptions_missingrequiredparameter_ce, "locale", "phalcon/Translate/Adapter/Gettext.zep", 279);
			return;
		}
		ZEPHIR_INIT_VAR(&_0$$3);
		zephir_fast_join_str(&_0$$3, SL(", "), &names);
		ZEPHIR_CPY_WRT(&names, &_0$$3);
	}
	ZVAL_LONG(&_1, category);
	ZEPHIR_CALL_FUNCTION(&locale, "setlocale", NULL, 291, &_1, localeArray);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&locale))) {
		ZEPHIR_INIT_VAR(&_2$$5);
		object_init_ex(&_2$$5, phalcon_translate_exceptions_localenotinstalled_ce);
		zephir_constructor_start(&_2$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[0], &names);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$5);
		zephir_throw_exception_debug(&_2$$5, "phalcon/Translate/Adapter/Gettext.zep", 288);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "locale"), 1415, &locale);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_1);
	ZVAL_LONG(&_1, category);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "category"), 1416, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "LC_ALL");
	ZEPHIR_CALL_FUNCTION(&_4, "constant", NULL, 40, &_3);
	zephir_check_call_status();
	_5 = ZEPHIR_IS_LONG_IDENTICAL(&_4, category);
	if (!(_5)) {
		ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "getMessagesCategory", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_5 = ZEPHIR_IS_LONG_IDENTICAL(&_6, category);
	}
	if (_5) {
		ZEPHIR_INIT_VAR(&_7$$6);
		ZEPHIR_CONCAT_SV(&_7$$6, "LANGUAGE=", &locale);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(NULL, "putenv", NULL, 292, &_7$$6);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&locale);
}

/**
 * Gets default options
 *
 * @phpstan-return translate_gettext_defaults
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getOptionsDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_create_array(return_value, 2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getMessagesCategory", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "category"), &_0, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "defaultDomain"), SL("messages"));
	RETURN_MM();
}

/**
 * Validator for constructor
 *
 * @phpstan-param translate_gettext_options $options
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, prepareOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *options_param = NULL, _2, _3, _4, _5, _6, _7, _8;
	zval options;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	_0 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "locale"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_translate_exceptions_missingrequiredparameter_ce, "locale", "phalcon/Translate/Adapter/Gettext.zep", 322);
		return;
	}
	_1 = zephir_isempty_dim_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "directory"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_1)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_translate_exceptions_missingrequiredparameter_ce, "directory", "phalcon/Translate/Adapter/Gettext.zep", 326);
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "getOptionsDefault", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_fast_array_merge(&_2, &_3, &options);
	if (UNEXPECTED(Z_TYPE_P(&_2) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_2, "options", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&options, &_2);
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &options, ZEPHIR_INTERNED(_zephir_interned[2], "category"), PH_NOISY, "phalcon/Translate/Adapter/Gettext.zep", 334);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_5);
	zephir_array_fetch_key(&_5, &options, ZEPHIR_INTERNED(_zephir_interned[0], "locale"), PH_NOISY, "phalcon/Translate/Adapter/Gettext.zep", 334);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setLocale", &_zephir_call_cache[1], &_4, &_5);
	zephir_check_call_status();
	zephir_memory_observe(&_6);
	zephir_array_fetch_key(&_6, &options, ZEPHIR_INTERNED(_zephir_interned[3], "defaultDomain"), PH_NOISY, "phalcon/Translate/Adapter/Gettext.zep", 335);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDefaultDomain", &_zephir_call_cache[2], &_6);
	zephir_check_call_status();
	zephir_memory_observe(&_7);
	zephir_array_fetch_key(&_7, &options, ZEPHIR_INTERNED(_zephir_interned[1], "directory"), PH_NOISY, "phalcon/Translate/Adapter/Gettext.zep", 336);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDirectory", &_zephir_call_cache[3], &_7);
	zephir_check_call_status();
	zephir_memory_observe(&_8);
	zephir_array_fetch_key(&_8, &options, ZEPHIR_INTERNED(_zephir_interned[3], "defaultDomain"), PH_NOISY, "phalcon/Translate/Adapter/Gettext.zep", 337);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDomain", &_zephir_call_cache[4], &_8);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * PHP for Windows does not have LC_MESSAGES. The value of LC_ALL is not the
 * same on each system, so the compiler must not write it into the C code.
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, getMessagesCategory)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_3 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "LC_MESSAGES");
	ZEPHIR_CALL_FUNCTION(&_2, "defined", NULL, 39, &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_2)) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "LC_MESSAGES");
		ZEPHIR_CALL_FUNCTION(&_0, "constant", &_3, 40, &_1);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_STRING(&_1, "LC_ALL");
		ZEPHIR_CALL_FUNCTION(&_0, "constant", &_3, 40, &_1);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&_0);
}

/**
 * The translation can be the same as the key. dngettext() gives the second
 * text only when the key is not in the file. The empty key has the header
 * of the file.
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, hasInDomain)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval domain_zv, index_zv, _1, _2, _3;
	zend_string *domain = NULL, *index = NULL;

	ZVAL_UNDEF(&domain_zv);
	ZVAL_UNDEF(&index_zv);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(domain)
		Z_PARAM_STR(index)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&domain_zv);
	ZVAL_STR_COPY(&domain_zv, domain);
	zephir_memory_observe(&index_zv);
	ZVAL_STR_COPY(&index_zv, index);
	_0 = !ZEPHIR_IS_STRING_IDENTICAL(&index_zv, "");
	if (_0) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_STRING(&_1, "");
		ZVAL_LONG(&_2, 2);
		ZEPHIR_CALL_FUNCTION(&_3, "dngettext", NULL, 287, &domain_zv, &index_zv, &_1, &_2);
		zephir_check_call_status();
		_0 = !ZEPHIR_IS_STRING_IDENTICAL(&_3, "");
	}
	RETURN_MM_BOOL(_0);
}

/**
 * Find out whether an extension is loaded
 *
 * @param string $name
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.extension-loaded.php
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, phpExtensionLoaded)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_RETURN_CALL_FUNCTION("extension_loaded", NULL, 61, &name_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Return true if the given function has been defined
 *
 * @param string $functionName
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.function-exists.php
 */
PHP_METHOD(Phalcon_Translate_Adapter_Gettext, phpFunctionExists)
{
	zval functionName_zv;
	zend_string *functionName = NULL;

	ZVAL_UNDEF(&functionName_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(functionName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&functionName_zv, functionName);
	RETURN_BOOL((zephir_function_exists(&functionName_zv) == SUCCESS));
}

