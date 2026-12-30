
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
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/main.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/string.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Dumps information about a variable(s)
 *
 * ```php
 * $foo = 123;
 *
 * echo (new \Phalcon\Debug\Dump())->variable($foo, "foo");
 * ```
 *
 * ```php
 * $foo = "string";
 * $bar = ["key" => "value"];
 * $baz = new stdClass();
 *
 * echo (new \Phalcon\Debug\Dump())->variables($foo, $bar, $baz);
 * ```
 *
 * @phpstan-import-type support_debug_styles from SupportTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Debug_Dump)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support\\Debug, Dump, phalcon, support_debug_dump, phalcon_support_debug_dump_method_entry, 0);

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_support_debug_dump_ce, SL("detailed"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @var array<array-key, class-string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_debug_dump_ce, SL("methods"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var support_debug_styles
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_debug_dump_ce, SL("styles"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_support_debug_dump_ce, SL("encode"), &_zc0, ZEND_ACC_PRIVATE, 0, SL("Phalcon\\Support\\Helper\\Json\\Encode"));
	}

	/**
	 * @phpstan-var support_debug_templates
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_debug_dump_ce, SL("templates"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_support_debug_dump_ce, 1, phalcon_contracts_support_debug_templateaware_ce);
	return SUCCESS;
}

/**
 * Dump constructor.
 *
 * @phpstan-param support_debug_styles $styles
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool detailed = 0;
	zval *styles_param = NULL, *detailed_param = NULL, __$true, __$false, _0;
	zval styles;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&styles);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(styles, styles_param)
		Z_PARAM_BOOL(detailed)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 2, &styles_param, &detailed_param);
	if (!styles_param) {
		ZEPHIR_INIT_VAR(&styles);
		array_init(&styles);
	} else {
		zephir_get_arrval(&styles, styles_param);
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_support_helper_json_encode_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "encode"), 1369, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setStyles", &_zephir_call_cache[1], &styles);
	zephir_check_call_status();
	if (detailed) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "detailed"), 1370, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "detailed"), 1370, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Alias of variables() method
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, all)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_array_fast_append(&_0, this_ptr);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "variables");
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_get_args(&_1);
	ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &_0, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Dump, getDetailed)
{

	RETURN_MEMBER(getThis(), "detailed");
}

/**
 * Alias of variable() method
 *
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, one)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *variable, variable_sub, name_zv;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&name_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(variable)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	variable = ZEND_CALL_ARG(execute_data, 1);
	if (!name) {
		ZVAL_NULL(&name_zv);
	} else {
		zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "variable", &_zephir_call_cache[0], variable, &name_zv);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Dump, setDetailed)
{
	zval *flag_param = NULL, __$true, __$false;
	zend_bool flag;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(flag)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &flag_param);
	if (flag) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "detailed"), 1370, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "detailed"), 1370, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
}

/**
 * Set styles for vars type
 *
 * @phpstan-param  support_debug_styles $styles
 * @phpstan-return support_debug_styles
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, setStyles)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *styles_param = NULL, defaultStyles, _1;
	zval styles;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&styles);
	ZVAL_UNDEF(&defaultStyles);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(styles, styles_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &styles_param);
	if (!styles_param) {
		ZEPHIR_INIT_VAR(&styles);
		array_init(&styles);
	} else {
		zephir_get_arrval(&styles, styles_param);
	}
	ZEPHIR_INIT_VAR(&defaultStyles);
	zephir_create_array(&defaultStyles, 11, 0);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SSS(&_0, "background-color:#f3f3f3; font-size:11px; ", "padding:10px; border:1px solid #ccc; ", "text-align:left; color:#333");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[0], "pre"), &_0, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[1], "arr"), SL("color:red"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[2], "bool"), SL("color:green"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[3], "float"), SL("color:fuchsia"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[4], "int"), SL("color:blue"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[5], "null"), SL("color:black"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[6], "num"), SL("color:navy"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[7], "obj"), SL("color:purple"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[8], "other"), SL("color:maroon"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[9], "res"), SL("color:lime"));
	zephir_array_add_key_stringl(&defaultStyles, ZEPHIR_INTERNED(_zephir_interned[10], "str"), SL("color:teal"));
	ZEPHIR_INIT_VAR(&_1);
	zephir_fast_array_merge(&_1, &defaultStyles, &styles);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "styles"), 1371, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "styles", IS_ARRAY);
}

/**
 * Returns an JSON string of information about a single variable.
 *
 * ```php
 * $foo = [
 *     "key" => "value",
 * ];
 *
 * echo (new \Phalcon\Debug\Dump())->toJson($foo);
 *
 * $foo = new stdClass();
 * $foo->bar = "buz";
 *
 * echo (new \Phalcon\Debug\Dump())->toJson($foo);
 * ```
 *
 * @throws InvalidArgumentException
 * @throws JsonException
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, toJson)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *variable, variable_sub, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(variable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &variable);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "encode"), 1369, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "__invoke", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZVAL_LONG(&_1, (((128 | 64) | 256) | 4194304));
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "__invoke", &_zephir_call_cache[0], variable, &_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns an HTML string of information about a single variable.
 *
 * ```php
 * echo (new \Phalcon\Debug\Dump())->variable($foo, "foo");
 * ```
 *
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, variable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval context;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *variable, variable_sub, name_zv, message, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&context);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(variable)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	variable = ZEND_CALL_ARG(execute_data, 1);
	if (!name) {
		ZVAL_NULL(&name_zv);
	} else {
		zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "pre");
	ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&context);
	zephir_create_array(&context, 2, 0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "pre");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getStyle", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	zephir_array_update_key(&context, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "output", &_zephir_call_cache[2], variable, &name_zv);
	zephir_check_call_status();
	zephir_array_update_key(&context, ZEPHIR_INTERNED(_zephir_interned[1], "output"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[3], &message, &context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns an HTML string of debugging information about any number of
 * variables, each wrapped in a "pre" tag.
 *
 * ```php
 * $foo = "string";
 * $bar = ["key" => "value"];
 * $baz = new stdClass();
 *
 * echo (new \Phalcon\Debug\Dump())->variables($foo, $bar, $baz);
 * ```
 *
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, variables)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zval output;
	zval key, value, _0, _1, *_3, _4, _6$$3, _7$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&output);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&output);
	ZVAL_STRING(&output, "");
	ZEPHIR_INIT_VAR(&_0);
	zephir_get_args(&_0);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_5, 0, &_4);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _3);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_4);
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZEPHIR_CONCAT_SV(&_7$$3, "var ", &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_6$$3, this_ptr, "one", &_zephir_call_cache[0], &value, &_7$$3);
			zephir_check_call_status();
			zephir_concat_self(&output, &_6$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&output);
}

/**
 * Returns the embedded default template for the given name.
 *
 * @param string $name
 *
 * @return string
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, defaultTemplate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, defaults, template;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&defaults);
	ZVAL_UNDEF(&template);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&defaults);
	zephir_create_array(&defaults, 12, 0);
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[0], "pre"), SL("<pre style=\"%style%\">%output%</pre>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[1], "bold"), SL("<b style=\"%style%\">%text%</b>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[2], "varParens"), SL("(<span style=\"%style%\">%var%</span>)"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[3], "lengthValue"), SL("(<span style=\"%style%\">%length%</span>) \"<span style=\"%style%\">%var%</span>\""));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[4], "arrayHeader"), SL("<b style=\"%style%\">Array</b> (<span style=\"%style%\">%count%</span>) (\n"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[5], "arrayKey"), SL("[<span style=\"%style%\">%key%</span>] => "));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[6], "objectHeader"), SL("<b style=\"%style%\">Object</b> %class%"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[7], "objectExtends"), SL(" <b style=\"%style%\">extends</b> %parent%"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[8], "objectProperty"), SL("-><span style=\"%style%\">%key%</span> (<span style=\"%style%\">%type%</span>) = "));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[9], "objectMethods"), SL("%class% <b style=\"%style%\">methods</b>: (<span style=\"%style%\">%count%</span>) (\n"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[10], "objectMethod"), SL("-><span style=\"%style%\">%method%</span>();\n"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[11], "objectMethodConstructor"), SL("-><span style=\"%style%\">%method%</span>(); [<b style=\"%style%\">constructor</b>]\n"));
	zephir_memory_observe(&template);
	_0 = zephir_array_isset_fetch(&template, &defaults, &name_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		RETURN_CCTOR(&template);
	}
	RETURN_MM_STRING("");
}

/**
 * Get style for type
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, getStyle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval type_zv, style, _0;
	zend_string *type = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&type_zv);
	ZVAL_UNDEF(&style);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(type)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&type_zv);
	ZVAL_STR_COPY(&type_zv, type);
	zephir_memory_observe(&style);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "styles"), 1371, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&style, &_0, &type_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		RETURN_MM_STRING("color:gray");
	}
	RETURN_CCTOR(&style);
}

/**
 * Prepare an HTML string of information about a single variable.
 *
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, output)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[123];
	zend_class_entry *_59$$13;
	zend_bool _16$$5, _17$$5, _18$$5, _31$$7, _32$$7, _34$$7, _76$$7;
	zephir_foreach_cursor _7$$4, _42$$10, _57$$12, _83$$16;
	HashPosition _4$$4, _39$$10, _55$$12, _81$$16;
	zval space, _0$$3, _14$$5, _46$$11, _112$$21;
	zval context;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_10 = NULL, *_15 = NULL, *_27 = NULL, *_113 = NULL;
	zend_long tab = 1, ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *variable, variable_sub, name_zv, *tab_param = NULL, attr, key, message, output, property, props, reflect, type, value, vars, _130, _131, _132, _1$$4, _2$$4, _3$$4, *_5$$4, _6$$4, _21$$4, _22$$4, _8$$5, _9$$5, _11$$5, _12$$5, _13$$5, _19$$5, _20$$5, _23$$7, _24$$7, _25$$7, _26$$7, _33$$7, _71$$7, _72$$7, _73$$7, _74$$7, _75$$7, _95$$7, _96$$7, _28$$8, _29$$8, _30$$8, _35$$9, _36$$9, _37$$9, _38$$10, *_40$$10, _41$$10, _43$$11, _44$$11, _45$$11, _47$$11, _48$$11, _49$$11, _50$$11, _51$$12, _52$$12, _53$$12, _54$$12, *_56$$12, _58$$13, _60$$13, _61$$13, _62$$13, _63$$13, _67$$13, _68$$13, _69$$13, _70$$13, _64$$14, _65$$14, _66$$14, _77$$15, _78$$15, _79$$15, _80$$16, *_82$$16, _92$$16, _93$$16, _94$$16, _84$$17, _85$$17, _87$$17, _88$$17, _89$$17, _90$$17, _91$$17, _86$$18, _97$$19, _98$$19, _99$$19, _100$$19, _101$$19, _102$$20, _103$$20, _104$$20, _105$$20, _106$$20, _107$$21, _108$$21, _109$$21, _110$$21, _111$$21, _114$$22, _115$$22, _116$$22, _117$$22, _118$$22, _119$$22, _120$$22, _121$$23, _122$$23, _123$$23, _124$$23, _125$$23, _126$$23, _127$$24, _128$$24, _129$$24;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&attr);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&output);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&props);
	ZVAL_UNDEF(&reflect);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&vars);
	ZVAL_UNDEF(&_130);
	ZVAL_UNDEF(&_131);
	ZVAL_UNDEF(&_132);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_21$$4);
	ZVAL_UNDEF(&_22$$4);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_19$$5);
	ZVAL_UNDEF(&_20$$5);
	ZVAL_UNDEF(&_23$$7);
	ZVAL_UNDEF(&_24$$7);
	ZVAL_UNDEF(&_25$$7);
	ZVAL_UNDEF(&_26$$7);
	ZVAL_UNDEF(&_33$$7);
	ZVAL_UNDEF(&_71$$7);
	ZVAL_UNDEF(&_72$$7);
	ZVAL_UNDEF(&_73$$7);
	ZVAL_UNDEF(&_74$$7);
	ZVAL_UNDEF(&_75$$7);
	ZVAL_UNDEF(&_95$$7);
	ZVAL_UNDEF(&_96$$7);
	ZVAL_UNDEF(&_28$$8);
	ZVAL_UNDEF(&_29$$8);
	ZVAL_UNDEF(&_30$$8);
	ZVAL_UNDEF(&_35$$9);
	ZVAL_UNDEF(&_36$$9);
	ZVAL_UNDEF(&_37$$9);
	ZVAL_UNDEF(&_38$$10);
	ZVAL_UNDEF(&_41$$10);
	ZVAL_UNDEF(&_43$$11);
	ZVAL_UNDEF(&_44$$11);
	ZVAL_UNDEF(&_45$$11);
	ZVAL_UNDEF(&_47$$11);
	ZVAL_UNDEF(&_48$$11);
	ZVAL_UNDEF(&_49$$11);
	ZVAL_UNDEF(&_50$$11);
	ZVAL_UNDEF(&_51$$12);
	ZVAL_UNDEF(&_52$$12);
	ZVAL_UNDEF(&_53$$12);
	ZVAL_UNDEF(&_54$$12);
	ZVAL_UNDEF(&_58$$13);
	ZVAL_UNDEF(&_60$$13);
	ZVAL_UNDEF(&_61$$13);
	ZVAL_UNDEF(&_62$$13);
	ZVAL_UNDEF(&_63$$13);
	ZVAL_UNDEF(&_67$$13);
	ZVAL_UNDEF(&_68$$13);
	ZVAL_UNDEF(&_69$$13);
	ZVAL_UNDEF(&_70$$13);
	ZVAL_UNDEF(&_64$$14);
	ZVAL_UNDEF(&_65$$14);
	ZVAL_UNDEF(&_66$$14);
	ZVAL_UNDEF(&_77$$15);
	ZVAL_UNDEF(&_78$$15);
	ZVAL_UNDEF(&_79$$15);
	ZVAL_UNDEF(&_80$$16);
	ZVAL_UNDEF(&_92$$16);
	ZVAL_UNDEF(&_93$$16);
	ZVAL_UNDEF(&_94$$16);
	ZVAL_UNDEF(&_84$$17);
	ZVAL_UNDEF(&_85$$17);
	ZVAL_UNDEF(&_87$$17);
	ZVAL_UNDEF(&_88$$17);
	ZVAL_UNDEF(&_89$$17);
	ZVAL_UNDEF(&_90$$17);
	ZVAL_UNDEF(&_91$$17);
	ZVAL_UNDEF(&_86$$18);
	ZVAL_UNDEF(&_97$$19);
	ZVAL_UNDEF(&_98$$19);
	ZVAL_UNDEF(&_99$$19);
	ZVAL_UNDEF(&_100$$19);
	ZVAL_UNDEF(&_101$$19);
	ZVAL_UNDEF(&_102$$20);
	ZVAL_UNDEF(&_103$$20);
	ZVAL_UNDEF(&_104$$20);
	ZVAL_UNDEF(&_105$$20);
	ZVAL_UNDEF(&_106$$20);
	ZVAL_UNDEF(&_107$$21);
	ZVAL_UNDEF(&_108$$21);
	ZVAL_UNDEF(&_109$$21);
	ZVAL_UNDEF(&_110$$21);
	ZVAL_UNDEF(&_111$$21);
	ZVAL_UNDEF(&_114$$22);
	ZVAL_UNDEF(&_115$$22);
	ZVAL_UNDEF(&_116$$22);
	ZVAL_UNDEF(&_117$$22);
	ZVAL_UNDEF(&_118$$22);
	ZVAL_UNDEF(&_119$$22);
	ZVAL_UNDEF(&_120$$22);
	ZVAL_UNDEF(&_121$$23);
	ZVAL_UNDEF(&_122$$23);
	ZVAL_UNDEF(&_123$$23);
	ZVAL_UNDEF(&_124$$23);
	ZVAL_UNDEF(&_125$$23);
	ZVAL_UNDEF(&_126$$23);
	ZVAL_UNDEF(&_127$$24);
	ZVAL_UNDEF(&_128$$24);
	ZVAL_UNDEF(&_129$$24);
	ZVAL_UNDEF(&context);
	ZVAL_UNDEF(&space);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_14$$5);
	ZVAL_UNDEF(&_46$$11);
	ZVAL_UNDEF(&_112$$21);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[61];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(variable)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(name)
		Z_PARAM_LONG(tab)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 123, __func__);
	variable = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		tab_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!name) {
		ZVAL_NULL(&name_zv);
	} else {
		zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	}
	ZEPHIR_INIT_VAR(&output);
	ZVAL_STRING(&output, "");
	ZEPHIR_INIT_VAR(&context);
	array_init(&context);
	ZEPHIR_INIT_VAR(&space);
	ZVAL_STRING(&space, "  ");
	if (!(ZEPHIR_IS_EMPTY(&name_zv))) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CONCAT_VS(&_0$$3, &name_zv, " ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&output, &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(variable) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_1$$4);
		ZVAL_STRING(&_1$$4, "arrayHeader");
		ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[0], &_1$$4);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_2$$4);
		zephir_create_array(&_2$$4, 2, 0);
		ZEPHIR_INIT_NVAR(&_1$$4);
		ZVAL_STRING(&_1$$4, "arr");
		ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "getStyle", &_zephir_call_cache[1], &_1$$4);
		zephir_check_call_status();
		zephir_array_update_key(&_2$$4, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_3$$4, PH_COPY | PH_SEPARATE);
		zephir_array_add_key_long(&_2$$4, ZEPHIR_INTERNED(_zephir_interned[1], "count"), zephir_fast_count_int(variable));
		ZEPHIR_CPY_WRT(&context, &_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "toInterpolate", &_zephir_call_cache[2], &message, &context);
		zephir_check_call_status();
		zephir_concat_self(&output, &_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_1$$4);
		_4$$4 = zephir_foreach_init(&_1$$4, variable, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7$$4 = zephir_foreach_cursor_at(&_1$$4, _4$$4, 0);
		while (1) {
			_5$$4 = zephir_foreach_next(&_1$$4, &_7$$4, 0, &_6$$4);
			if (!_5$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _5$$4);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_6$$4);
				ZVAL_LONG(&_8$$5, tab);
				ZEPHIR_CALL_FUNCTION(&_9$$5, "str_repeat", &_10, 3, &space, &_8$$5);
				zephir_check_call_status();
				zephir_concat_self(&output, &_9$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_11$$5);
				ZVAL_STRING(&_11$$5, "arrayKey");
				ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[3], &_11$$5);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_12$$5);
				zephir_create_array(&_12$$5, 2, 0);
				ZEPHIR_INIT_NVAR(&_11$$5);
				ZVAL_STRING(&_11$$5, "arr");
				ZEPHIR_CALL_METHOD_CACHED(&_13$$5, this_ptr, "getStyle", &_zephir_call_cache[4], &_11$$5);
				zephir_check_call_status();
				zephir_array_update_key(&_12$$5, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_13$$5, PH_COPY | PH_SEPARATE);
				zephir_cast_to_string(&_14$$5, &key);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZVAL_LONG(&_8$$5, 3);
				ZEPHIR_INIT_NVAR(&_11$$5);
				ZVAL_STRING(&_11$$5, "utf-8");
				ZEPHIR_CALL_FUNCTION(&_13$$5, "htmlspecialchars", &_15, 62, &_14$$5, &_8$$5, &_11$$5);
				zephir_check_call_status();
				zephir_array_update_key(&_12$$5, ZEPHIR_INTERNED(_zephir_interned[2], "key"), &_13$$5, PH_COPY | PH_SEPARATE);
				ZEPHIR_CPY_WRT(&context, &_12$$5);
				ZEPHIR_CALL_METHOD_CACHED(&_13$$5, this_ptr, "toInterpolate", &_zephir_call_cache[5], &message, &context);
				zephir_check_call_status();
				zephir_concat_self(&output, &_13$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_16$$5 = 1 == tab;
				if (_16$$5) {
					_16$$5 = !(ZEPHIR_IS_EMPTY(&name_zv));
				}
				_17$$5 = _16$$5;
				if (_17$$5) {
					_17$$5 = Z_TYPE_P(&key) != IS_LONG;
				}
				_18$$5 = _17$$5;
				if (_18$$5) {
					_18$$5 = ZEPHIR_IS_IDENTICAL(&name_zv, &key);
				}
				if (_18$$5) {
					zephir_concat_self_str(&output, SL("\n"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
				ZEPHIR_INIT_NVAR(&_11$$5);
				ZVAL_STRING(&_11$$5, "");
				ZVAL_LONG(&_8$$5, (tab + 1));
				ZEPHIR_CALL_METHOD_CACHED(&_19$$5, this_ptr, "output", &_zephir_call_cache[6], &value, &_11$$5, &_8$$5);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_20$$5);
				ZEPHIR_CONCAT_VS(&_20$$5, &_19$$5, "\n");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&output, &_20$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_1$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_21$$4, (tab - 1));
		ZEPHIR_CALL_FUNCTION(&_22$$4, "str_repeat", &_10, 3, &space, &_21$$4);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VVS(return_value, &output, &_22$$4, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if ((Z_TYPE_P(variable) == IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_23$$7);
		ZVAL_STRING(&_23$$7, "objectHeader");
		ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[7], &_23$$7);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_24$$7);
		zephir_create_array(&_24$$7, 2, 0);
		ZEPHIR_INIT_NVAR(&_23$$7);
		ZVAL_STRING(&_23$$7, "obj");
		ZEPHIR_CALL_METHOD_CACHED(&_25$$7, this_ptr, "getStyle", &_zephir_call_cache[8], &_23$$7);
		zephir_check_call_status();
		zephir_array_update_key(&_24$$7, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_25$$7, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_23$$7);
		zephir_get_class(&_23$$7, variable, 0);
		zephir_array_update_key(&_24$$7, ZEPHIR_INTERNED(_zephir_interned[3], "class"), &_23$$7, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_24$$7);
		ZEPHIR_CALL_METHOD_CACHED(&_25$$7, this_ptr, "toInterpolate", &_zephir_call_cache[9], &message, &context);
		zephir_check_call_status();
		zephir_concat_self(&output, &_25$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(&_26$$7, "get_parent_class", &_27, 268, variable);
		zephir_check_call_status();
		if (!ZEPHIR_IS_FALSE_IDENTICAL(&_26$$7)) {
			ZEPHIR_INIT_VAR(&_28$$8);
			ZVAL_STRING(&_28$$8, "objectExtends");
			ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[10], &_28$$8);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_29$$8);
			zephir_create_array(&_29$$8, 2, 0);
			ZEPHIR_INIT_NVAR(&_28$$8);
			ZVAL_STRING(&_28$$8, "obj");
			ZEPHIR_CALL_METHOD_CACHED(&_30$$8, this_ptr, "getStyle", &_zephir_call_cache[11], &_28$$8);
			zephir_check_call_status();
			zephir_array_update_key(&_29$$8, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_30$$8, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_FUNCTION(&_30$$8, "get_parent_class", &_27, 268, variable);
			zephir_check_call_status();
			zephir_array_update_key(&_29$$8, ZEPHIR_INTERNED(_zephir_interned[4], "parent"), &_30$$8, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&context, &_29$$8);
			ZEPHIR_CALL_METHOD_CACHED(&_30$$8, this_ptr, "toInterpolate", &_zephir_call_cache[12], &message, &context);
			zephir_check_call_status();
			zephir_concat_self(&output, &_30$$8);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_concat_self_str(&output, SL(" (\n"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_31$$7 = Z_TYPE_P(variable) == IS_OBJECT;
		if (_31$$7) {
			_32$$7 = zephir_instance_of_ev(variable, phalcon_di_diinterface_ce);
			if (!(_32$$7)) {
				_32$$7 = zephir_instance_of_ev(variable, phalcon_container_container_ce);
			}
			_31$$7 = _32$$7;
		}
		if (_31$$7) {
			ZVAL_LONG(&_35$$9, tab);
			ZEPHIR_CALL_FUNCTION(&_36$$9, "str_repeat", &_10, 3, &space, &_35$$9);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_37$$9);
			ZEPHIR_CONCAT_VS(&_37$$9, &_36$$9, "[skipped]\n");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&output, &_37$$9);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_33$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "detailed"), 1370, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_34$$7 = !ZEPHIR_IS_TRUE_IDENTICAL(&_33$$7);
			if (!(_34$$7)) {
				_34$$7 = zephir_is_instance_of(variable, SL("stdClass"));
			}
			if (_34$$7) {
				ZEPHIR_CALL_FUNCTION(&vars, "get_object_vars", NULL, 110, variable);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_38$$10);
				_39$$10 = zephir_foreach_init(&_38$$10, &vars, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_42$$10 = zephir_foreach_cursor_at(&_38$$10, _39$$10, 0);
				while (1) {
					_40$$10 = zephir_foreach_next(&_38$$10, &_42$$10, 0, &_41$$10);
					if (!_40$$10) {
						break;
					}
					ZEPHIR_INIT_NVAR(&value);
					ZVAL_COPY_DEREF(&value, _40$$10);
					ZEPHIR_INIT_NVAR(&key);
					ZVAL_COPY_VALUE(&key, &_41$$10);
						ZEPHIR_INIT_NVAR(&_43$$11);
						ZVAL_STRING(&_43$$11, "objectProperty");
						ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[13], &_43$$11);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_44$$11);
						zephir_create_array(&_44$$11, 3, 0);
						ZEPHIR_INIT_NVAR(&_43$$11);
						ZVAL_STRING(&_43$$11, "obj");
						ZEPHIR_CALL_METHOD_CACHED(&_45$$11, this_ptr, "getStyle", &_zephir_call_cache[14], &_43$$11);
						zephir_check_call_status();
						zephir_array_update_key(&_44$$11, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_45$$11, PH_COPY | PH_SEPARATE);
						zephir_cast_to_string(&_46$$11, &key);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZVAL_LONG(&_47$$11, 3);
						ZEPHIR_INIT_NVAR(&_43$$11);
						ZVAL_STRING(&_43$$11, "utf-8");
						ZEPHIR_CALL_FUNCTION(&_45$$11, "htmlspecialchars", &_15, 62, &_46$$11, &_47$$11, &_43$$11);
						zephir_check_call_status();
						zephir_array_update_key(&_44$$11, ZEPHIR_INTERNED(_zephir_interned[2], "key"), &_45$$11, PH_COPY | PH_SEPARATE);
						zephir_array_add_key_stringl(&_44$$11, ZEPHIR_INTERNED(_zephir_interned[6], "type"), SL("public"));
						ZEPHIR_CPY_WRT(&context, &_44$$11);
						ZVAL_LONG(&_47$$11, tab);
						ZEPHIR_CALL_FUNCTION(&_45$$11, "str_repeat", &_10, 3, &space, &_47$$11);
						zephir_check_call_status();
						ZEPHIR_CALL_METHOD_CACHED(&_48$$11, this_ptr, "toInterpolate", &_zephir_call_cache[15], &message, &context);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_43$$11);
						ZVAL_STRING(&_43$$11, "");
						ZVAL_LONG(&_47$$11, (tab + 1));
						ZEPHIR_CALL_METHOD_CACHED(&_49$$11, this_ptr, "output", &_zephir_call_cache[16], &value, &_43$$11, &_47$$11);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_50$$11);
						ZEPHIR_CONCAT_VVVS(&_50$$11, &_45$$11, &_48$$11, &_49$$11, "\n");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_concat_self(&output, &_50$$11);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_38$$10);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_VAR(&_51$$12);
				object_init_ex(&_51$$12, zephir_get_internal_ce(SL("reflectionclass")));
				zephir_constructor_start(&_51$$12);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_51$$12, "__construct", &_zephir_call_cache[17], variable);
				zephir_check_call_status();
				zephir_constructor_finish(&_51$$12);
				ZEPHIR_CPY_WRT(&reflect, &_51$$12);
				ZEPHIR_INIT_NVAR(&_51$$12);
				ZEPHIR_RESOLVE_METHOD_CACHED(&reflect, "getProperties", &_zephir_call_cache[18]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_51$$12);
				zephir_get_class_constant(&_51$$12, zephir_fetch_class_str_ex(SL("ReflectionProperty"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("IS_PUBLIC"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_52$$12);
				zephir_get_class_constant(&_52$$12, zephir_fetch_class_str_ex(SL("ReflectionProperty"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("IS_PROTECTED"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_53$$12);
				zephir_bitwise_or_function(&_53$$12, &_51$$12, &_52$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_51$$12);
				zephir_get_class_constant(&_51$$12, zephir_fetch_class_str_ex(SL("ReflectionProperty"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("IS_PRIVATE"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_54$$12);
				zephir_bitwise_or_function(&_54$$12, &_53$$12, &_51$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&props, &reflect, "getProperties", &_zephir_call_cache[18], &_54$$12);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_51$$12);
				_55$$12 = zephir_foreach_init(&_51$$12, &props, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_57$$12 = zephir_foreach_cursor_at(&_51$$12, _55$$12, 0);
				while (1) {
					_56$$12 = zephir_foreach_next(&_51$$12, &_57$$12, 0, NULL);
					if (!_56$$12) {
						break;
					}
					ZEPHIR_INIT_NVAR(&property);
					ZVAL_COPY_DEREF(&property, _56$$12);
						ZEPHIR_CALL_METHOD_CACHED(&key, &property, "getName", &_zephir_call_cache[19]);
						zephir_check_call_status();
						_59$$13 = zephir_fetch_class_str_ex(SL("Reflection"), ZEND_FETCH_CLASS_AUTO);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_METHOD_CACHED(&_60$$13, &property, "getModifiers", &_zephir_call_cache[20]);
						zephir_check_call_status();
						ZEPHIR_CALL_CE_STATIC_CACHED(&_58$$13, _59$$13, "getModifierNames", &_zephir_call_cache[21], &_60$$13);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&type);
						zephir_fast_join_str(&type, SL(" "), &_58$$13);
						ZEPHIR_INIT_NVAR(&_61$$13);
						ZVAL_STRING(&_61$$13, "objectProperty");
						ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[22], &_61$$13);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_62$$13);
						zephir_create_array(&_62$$13, 3, 0);
						ZEPHIR_INIT_NVAR(&_61$$13);
						ZVAL_STRING(&_61$$13, "obj");
						ZEPHIR_CALL_METHOD_CACHED(&_63$$13, this_ptr, "getStyle", &_zephir_call_cache[23], &_61$$13);
						zephir_check_call_status();
						zephir_array_update_key(&_62$$13, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_63$$13, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_62$$13, ZEPHIR_INTERNED(_zephir_interned[2], "key"), &key, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_62$$13, ZEPHIR_INTERNED(_zephir_interned[6], "type"), &type, PH_COPY | PH_SEPARATE);
						ZEPHIR_CPY_WRT(&context, &_62$$13);
						ZEPHIR_INIT_NVAR(&value);
						ZVAL_STRING(&value, "[uninitialized]");
						ZEPHIR_CALL_METHOD_CACHED(&_63$$13, &property, "isInitialized", &_zephir_call_cache[24], variable);
						zephir_check_call_status();
						if (ZEPHIR_IS_TRUE_IDENTICAL(&_63$$13)) {
							ZEPHIR_CALL_METHOD_CACHED(&_64$$14, &property, "getValue", &_zephir_call_cache[25], variable);
							zephir_check_call_status();
							ZEPHIR_INIT_NVAR(&_65$$14);
							ZVAL_STRING(&_65$$14, "");
							ZVAL_LONG(&_66$$14, (tab + 1));
							ZEPHIR_CALL_METHOD_CACHED(&value, this_ptr, "output", &_zephir_call_cache[26], &_64$$14, &_65$$14, &_66$$14);
							zephir_check_call_status();
						}
						ZVAL_LONG(&_67$$13, tab);
						ZEPHIR_CALL_FUNCTION(&_68$$13, "str_repeat", &_10, 3, &space, &_67$$13);
						zephir_check_call_status();
						ZEPHIR_CALL_METHOD_CACHED(&_69$$13, this_ptr, "toInterpolate", &_zephir_call_cache[27], &message, &context);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_70$$13);
						ZEPHIR_CONCAT_VVVS(&_70$$13, &_68$$13, &_69$$13, &value, "\n");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_concat_self(&output, &_70$$13);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_51$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
		ZEPHIR_CALL_FUNCTION(&attr, "get_class_methods", NULL, 269, variable);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_23$$7);
		ZVAL_STRING(&_23$$7, "objectMethods");
		ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[28], &_23$$7);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_71$$7);
		zephir_create_array(&_71$$7, 3, 0);
		ZEPHIR_INIT_NVAR(&_23$$7);
		ZVAL_STRING(&_23$$7, "obj");
		ZEPHIR_CALL_METHOD_CACHED(&_72$$7, this_ptr, "getStyle", &_zephir_call_cache[29], &_23$$7);
		zephir_check_call_status();
		zephir_array_update_key(&_71$$7, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_72$$7, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_23$$7);
		zephir_get_class(&_23$$7, variable, 0);
		zephir_array_update_key(&_71$$7, ZEPHIR_INTERNED(_zephir_interned[3], "class"), &_23$$7, PH_COPY | PH_SEPARATE);
		zephir_array_add_key_long(&_71$$7, ZEPHIR_INTERNED(_zephir_interned[1], "count"), zephir_fast_count_int(&attr));
		ZEPHIR_CPY_WRT(&context, &_71$$7);
		ZVAL_LONG(&_73$$7, tab);
		ZEPHIR_CALL_FUNCTION(&_72$$7, "str_repeat", &_10, 3, &space, &_73$$7);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_74$$7, this_ptr, "toInterpolate", &_zephir_call_cache[30], &message, &context);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_75$$7);
		ZEPHIR_CONCAT_VV(&_75$$7, &_72$$7, &_74$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&output, &_75$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_23$$7);
		zephir_get_class(&_23$$7, variable, 0);
		zephir_read_property_cached(&_73$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "methods"), 1372, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_76$$7 = zephir_fast_in_array(&_23$$7, &_73$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (1 == _76$$7) {
			ZVAL_LONG(&_77$$15, tab);
			ZEPHIR_CALL_FUNCTION(&_78$$15, "str_repeat", &_10, 3, &space, &_77$$15);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_79$$15);
			ZEPHIR_CONCAT_VS(&_79$$15, &_78$$15, "[already listed]\n");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&output, &_79$$15);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_NVAR(&_80$$16);
			_81$$16 = zephir_foreach_init(&_80$$16, &attr, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_83$$16 = zephir_foreach_cursor_at(&_80$$16, _81$$16, 0);
			while (1) {
				_82$$16 = zephir_foreach_next(&_80$$16, &_83$$16, 0, NULL);
				if (!_82$$16) {
					break;
				}
				ZEPHIR_INIT_NVAR(&value);
				ZVAL_COPY_DEREF(&value, _82$$16);
					ZEPHIR_INIT_NVAR(&_84$$17);
					zephir_get_class(&_84$$17, variable, 0);
					zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "methods"), 1372, &_84$$17);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_84$$17);
					ZVAL_STRING(&_84$$17, "objectMethod");
					ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[31], &_84$$17);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_85$$17);
					ZVAL_STRING(&_85$$17, "__construct");
					if (ZEPHIR_IS_IDENTICAL(&_85$$17, &value)) {
						ZEPHIR_INIT_NVAR(&_86$$18);
						ZVAL_STRING(&_86$$18, "objectMethodConstructor");
						ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[32], &_86$$18);
						zephir_check_call_status();
					}
					ZEPHIR_INIT_NVAR(&_87$$17);
					zephir_create_array(&_87$$17, 2, 0);
					ZEPHIR_INIT_NVAR(&_84$$17);
					ZVAL_STRING(&_84$$17, "obj");
					ZEPHIR_CALL_METHOD_CACHED(&_88$$17, this_ptr, "getStyle", &_zephir_call_cache[33], &_84$$17);
					zephir_check_call_status();
					zephir_array_update_key(&_87$$17, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_88$$17, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_87$$17, ZEPHIR_INTERNED(_zephir_interned[8], "method"), &value, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&context, &_87$$17);
					ZVAL_LONG(&_89$$17, (tab + 1));
					ZEPHIR_CALL_FUNCTION(&_88$$17, "str_repeat", &_10, 3, &space, &_89$$17);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&_90$$17, this_ptr, "toInterpolate", &_zephir_call_cache[34], &message, &context);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_91$$17);
					ZEPHIR_CONCAT_VV(&_91$$17, &_88$$17, &_90$$17);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&output, &_91$$17);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_80$$16);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_92$$16, tab);
			ZEPHIR_CALL_FUNCTION(&_93$$16, "str_repeat", &_10, 3, &space, &_92$$16);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_94$$16);
			ZEPHIR_CONCAT_VS(&_94$$16, &_93$$16, ")\n");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&output, &_94$$16);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZVAL_LONG(&_95$$7, (tab - 1));
		ZEPHIR_CALL_FUNCTION(&_96$$7, "str_repeat", &_10, 3, &space, &_95$$7);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VVS(return_value, &output, &_96$$7, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_LONG) {
		ZEPHIR_INIT_VAR(&_98$$19);
		ZVAL_STRING(&_98$$19, "Integer");
		ZEPHIR_CALL_METHOD_CACHED(&_97$$19, this_ptr, "getOutputBold", &_zephir_call_cache[35], &_98$$19);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_98$$19);
		ZVAL_STRING(&_98$$19, "varParens");
		ZEPHIR_CALL_METHOD_CACHED(&_99$$19, this_ptr, "getTemplate", &_zephir_call_cache[36], &_98$$19);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&message);
		ZEPHIR_CONCAT_VSV(&message, &_97$$19, " ", &_99$$19);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_100$$19);
		zephir_create_array(&_100$$19, 2, 0);
		ZEPHIR_INIT_NVAR(&_98$$19);
		ZVAL_STRING(&_98$$19, "int");
		ZEPHIR_CALL_METHOD_CACHED(&_101$$19, this_ptr, "getStyle", &_zephir_call_cache[37], &_98$$19);
		zephir_check_call_status();
		zephir_array_update_key(&_100$$19, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_101$$19, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_100$$19, ZEPHIR_INTERNED(_zephir_interned[9], "var"), variable, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_100$$19);
		ZEPHIR_CALL_METHOD_CACHED(&_101$$19, this_ptr, "toInterpolate", &_zephir_call_cache[38], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_101$$19);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_DOUBLE) {
		ZEPHIR_INIT_VAR(&_103$$20);
		ZVAL_STRING(&_103$$20, "Float");
		ZEPHIR_CALL_METHOD_CACHED(&_102$$20, this_ptr, "getOutputBold", &_zephir_call_cache[39], &_103$$20);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_103$$20);
		ZVAL_STRING(&_103$$20, "varParens");
		ZEPHIR_CALL_METHOD_CACHED(&_104$$20, this_ptr, "getTemplate", &_zephir_call_cache[40], &_103$$20);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&message);
		ZEPHIR_CONCAT_VSV(&message, &_102$$20, " ", &_104$$20);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_105$$20);
		zephir_create_array(&_105$$20, 2, 0);
		ZEPHIR_INIT_NVAR(&_103$$20);
		ZVAL_STRING(&_103$$20, "float");
		ZEPHIR_CALL_METHOD_CACHED(&_106$$20, this_ptr, "getStyle", &_zephir_call_cache[41], &_103$$20);
		zephir_check_call_status();
		zephir_array_update_key(&_105$$20, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_106$$20, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_105$$20, ZEPHIR_INTERNED(_zephir_interned[9], "var"), variable, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_105$$20);
		ZEPHIR_CALL_METHOD_CACHED(&_106$$20, this_ptr, "toInterpolate", &_zephir_call_cache[42], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_106$$20);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (zephir_is_numeric(variable)) {
		ZEPHIR_INIT_VAR(&_108$$21);
		ZVAL_STRING(&_108$$21, "Numeric String");
		ZEPHIR_CALL_METHOD_CACHED(&_107$$21, this_ptr, "getOutputBold", &_zephir_call_cache[43], &_108$$21);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_108$$21);
		ZVAL_STRING(&_108$$21, "lengthValue");
		ZEPHIR_CALL_METHOD_CACHED(&_109$$21, this_ptr, "getTemplate", &_zephir_call_cache[44], &_108$$21);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&message);
		ZEPHIR_CONCAT_VSV(&message, &_107$$21, " ", &_109$$21);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_110$$21);
		zephir_create_array(&_110$$21, 3, 0);
		ZEPHIR_INIT_NVAR(&_108$$21);
		ZVAL_STRING(&_108$$21, "num");
		ZEPHIR_CALL_METHOD_CACHED(&_111$$21, this_ptr, "getStyle", &_zephir_call_cache[45], &_108$$21);
		zephir_check_call_status();
		zephir_array_update_key(&_110$$21, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_111$$21, PH_COPY | PH_SEPARATE);
		zephir_cast_to_string(&_112$$21, variable);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(&_111$$21, "mb_strlen", &_113, 60, &_112$$21);
		zephir_check_call_status();
		zephir_array_update_key(&_110$$21, ZEPHIR_INTERNED(_zephir_interned[10], "length"), &_111$$21, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_110$$21, ZEPHIR_INTERNED(_zephir_interned[9], "var"), variable, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_110$$21);
		ZEPHIR_CALL_METHOD_CACHED(&_111$$21, this_ptr, "toInterpolate", &_zephir_call_cache[46], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_111$$21);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_115$$22);
		ZVAL_STRING(&_115$$22, "String");
		ZEPHIR_CALL_METHOD_CACHED(&_114$$22, this_ptr, "getOutputBold", &_zephir_call_cache[47], &_115$$22);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_115$$22);
		ZVAL_STRING(&_115$$22, "lengthValue");
		ZEPHIR_CALL_METHOD_CACHED(&_116$$22, this_ptr, "getTemplate", &_zephir_call_cache[48], &_115$$22);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&message);
		ZEPHIR_CONCAT_VSV(&message, &_114$$22, " ", &_116$$22);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_117$$22);
		zephir_create_array(&_117$$22, 3, 0);
		ZEPHIR_INIT_NVAR(&_115$$22);
		ZVAL_STRING(&_115$$22, "str");
		ZEPHIR_CALL_METHOD_CACHED(&_118$$22, this_ptr, "getStyle", &_zephir_call_cache[49], &_115$$22);
		zephir_check_call_status();
		zephir_array_update_key(&_117$$22, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_118$$22, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_FUNCTION(&_118$$22, "mb_strlen", &_113, 60, variable);
		zephir_check_call_status();
		zephir_array_update_key(&_117$$22, ZEPHIR_INTERNED(_zephir_interned[10], "length"), &_118$$22, PH_COPY | PH_SEPARATE);
		ZVAL_LONG(&_119$$22, 4);
		ZEPHIR_INIT_NVAR(&_115$$22);
		ZVAL_STRING(&_115$$22, "utf-8");
		ZEPHIR_CALL_FUNCTION(&_118$$22, "htmlentities", NULL, 270, variable, &_119$$22, &_115$$22);
		zephir_check_call_status();
		ZEPHIR_CALL_FUNCTION(&_120$$22, "nl2br", NULL, 271, &_118$$22);
		zephir_check_call_status();
		zephir_array_update_key(&_117$$22, ZEPHIR_INTERNED(_zephir_interned[9], "var"), &_120$$22, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_117$$22);
		ZEPHIR_CALL_METHOD_CACHED(&_120$$22, this_ptr, "toInterpolate", &_zephir_call_cache[50], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_120$$22);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (((Z_TYPE_P(variable) == IS_TRUE || Z_TYPE_P(variable) == IS_FALSE) == 1)) {
		ZEPHIR_INIT_VAR(&_122$$23);
		ZVAL_STRING(&_122$$23, "Boolean");
		ZEPHIR_CALL_METHOD_CACHED(&_121$$23, this_ptr, "getOutputBold", &_zephir_call_cache[51], &_122$$23);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_122$$23);
		ZVAL_STRING(&_122$$23, "varParens");
		ZEPHIR_CALL_METHOD_CACHED(&_123$$23, this_ptr, "getTemplate", &_zephir_call_cache[52], &_122$$23);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&message);
		ZEPHIR_CONCAT_VSV(&message, &_121$$23, " ", &_123$$23);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_124$$23);
		zephir_create_array(&_124$$23, 2, 0);
		ZEPHIR_INIT_NVAR(&_122$$23);
		ZVAL_STRING(&_122$$23, "bool");
		ZEPHIR_CALL_METHOD_CACHED(&_125$$23, this_ptr, "getStyle", &_zephir_call_cache[53], &_122$$23);
		zephir_check_call_status();
		zephir_array_update_key(&_124$$23, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_125$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_126$$23);
		if (zephir_is_true(variable)) {
			ZEPHIR_INIT_NVAR(&_126$$23);
			ZVAL_STRING(&_126$$23, "TRUE");
		} else {
			ZEPHIR_INIT_NVAR(&_126$$23);
			ZVAL_STRING(&_126$$23, "FALSE");
		}
		zephir_array_update_key(&_124$$23, ZEPHIR_INTERNED(_zephir_interned[9], "var"), &_126$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_124$$23);
		ZEPHIR_CALL_METHOD_CACHED(&_125$$23, this_ptr, "toInterpolate", &_zephir_call_cache[54], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_125$$23);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_127$$24);
		ZVAL_STRING(&_127$$24, "NULL");
		ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getOutputBold", &_zephir_call_cache[55], &_127$$24);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_128$$24);
		zephir_create_array(&_128$$24, 1, 0);
		ZEPHIR_INIT_NVAR(&_127$$24);
		ZVAL_STRING(&_127$$24, "null");
		ZEPHIR_CALL_METHOD_CACHED(&_129$$24, this_ptr, "getStyle", &_zephir_call_cache[56], &_127$$24);
		zephir_check_call_status();
		zephir_array_update_key(&_128$$24, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_129$$24, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&context, &_128$$24);
		ZEPHIR_CALL_METHOD_CACHED(&_129$$24, this_ptr, "toInterpolate", &_zephir_call_cache[57], &message, &context);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VV(return_value, &output, &_129$$24);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_130);
	ZVAL_STRING(&_130, "varParens");
	ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getTemplate", &_zephir_call_cache[58], &_130);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_131);
	zephir_create_array(&_131, 2, 0);
	ZEPHIR_INIT_NVAR(&_130);
	ZVAL_STRING(&_130, "other");
	ZEPHIR_CALL_METHOD_CACHED(&_132, this_ptr, "getStyle", &_zephir_call_cache[59], &_130);
	zephir_check_call_status();
	zephir_array_update_key(&_131, ZEPHIR_INTERNED(_zephir_interned[0], "style"), &_132, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_131, ZEPHIR_INTERNED(_zephir_interned[9], "var"), variable, PH_COPY | PH_SEPARATE);
	ZEPHIR_CPY_WRT(&context, &_131);
	ZEPHIR_CALL_METHOD_CACHED(&_132, this_ptr, "toInterpolate", &_zephir_call_cache[60], &message, &context);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &output, &_132);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @param string $text
 *
 * @return string
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, getOutputBold)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval text_zv, _0, _1;
	zend_string *text = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&text_zv);
	ZVAL_STR_COPY(&text_zv, text);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "bold");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getTemplate", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "text"), &text_zv, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[1], &_0, &_2);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string   $input
 * @param string[] $context
 * @param string   $left
 * @param string   $right
 *
 * @return string
 */
PHP_METHOD(Phalcon_Support_Debug_Dump, toInterpolate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval context, replace;
	zval input_zv, *context_param = NULL, left_zv, right_zv, key, value, _0, _1, *_3, _4, _6$$5;
	zend_string *input = NULL, *left = NULL, *right = NULL;

	ZVAL_UNDEF(&input_zv);
	ZVAL_UNDEF(&left_zv);
	ZVAL_UNDEF(&right_zv);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&context);
	ZVAL_UNDEF(&replace);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(input)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(context, context_param)
		Z_PARAM_STR(left)
		Z_PARAM_STR(right)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		context_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&input_zv);
	ZVAL_STR_COPY(&input_zv, input);
	if (!context_param) {
		ZEPHIR_INIT_VAR(&context);
		array_init(&context);
	} else {
		zephir_get_arrval(&context, context_param);
	}
	if (!left) {
		left = ZEPHIR_INTERNED(_zephir_interned[0], "%");
		ZVAL_STR(&left_zv, left);
	} else {
		zephir_memory_observe(&left_zv);
	ZVAL_STR_COPY(&left_zv, left);
	}
	if (!right) {
		right = ZEPHIR_INTERNED(_zephir_interned[0], "%");
		ZVAL_STR(&right_zv, right);
	} else {
		zephir_memory_observe(&right_zv);
	ZVAL_STR_COPY(&right_zv, right);
	}
	ZEPHIR_INIT_VAR(&replace);
	array_init(&replace);
	if (ZEPHIR_IS_EMPTY(&context)) {
		RETURN_MM_STR(zend_string_copy(input));
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_fast_strpos(&_0, &input_zv, &left_zv, 0 );
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_0)) {
		RETURN_MM_STR(zend_string_copy(input));
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &context, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_5, 0, &_4);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _3);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_4);
			ZEPHIR_INIT_NVAR(&_6$$5);
			ZEPHIR_CONCAT_VVV(&_6$$5, &left_zv, &key, &right_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&replace, &_6$$5, &value, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_FUNCTION("strtr", NULL, 1, &input_zv, &replace);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Dump, getTemplate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, _0, _1, _3;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1373, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_isset_value(&_1, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1373, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch(&_0, &_3, &name_zv, PH_NOISY, "phalcon/Support/Debug/Traits/TemplateAwareTrait.zep", 33);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "defaultTemplate", &_zephir_call_cache[0], &name_zv);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Phalcon_Support_Debug_Dump, setTemplate)
{
	zval name_zv, template_zv;
	zend_string *name = NULL, *template = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&template_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_STR(template)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	ZVAL_STR(&template_zv, template);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1373, &name_zv, &template_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

