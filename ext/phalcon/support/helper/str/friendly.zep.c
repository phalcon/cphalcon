
#ifdef HAVE_CONFIG_H
#include "../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../php_ext.h"
#include "../../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/operators.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/string.h"
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/exception.h"
#include "kernel/iterator.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Changes a text to a URL friendly one. Replaces commonly known accented
 * characters with their Latin equivalents. If a `replace` string or array
 * is passed, it will also be used to replace those characters with a space.
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Helper_Str_Friendly)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Support\\Helper\\Str, Friendly, phalcon, support_helper_str_friendly, phalcon_support_helper_str_abstractstr_ce, phalcon_support_helper_str_friendly_method_entry, 0);

	return SUCCESS;
}

/**
 * @param array<array-key, string>|string|null $replace
 *
 * @throws InvalidReplaceFormat
 */
PHP_METHOD(Phalcon_Support_Helper_Str_Friendly, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_6 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool lowercase = 1;
	zend_string *separator = NULL;
	zval *text_param = NULL, separator_zv, *lowercase_param = NULL, *replace = NULL, replace_sub, __$null, friendly, matrix, _1, _2, _3, _4, _5, _8, _0$$3, _7$$5;
	zval text;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&text);
	ZVAL_UNDEF(&separator_zv);
	ZVAL_UNDEF(&replace_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&friendly);
	ZVAL_UNDEF(&matrix);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		ZEPHIR_Z_PARAM_STR(text_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(separator)
		Z_PARAM_BOOL(lowercase)
		Z_PARAM_ZVAL_OR_NULL(replace)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	text_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		lowercase_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		replace = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_get_strval(&text, text_param);
	if (!separator) {
		separator = ZEPHIR_INTERNED(_zephir_interned[0], "-");
		ZVAL_STR(&separator_zv, separator);
	} else {
		zephir_memory_observe(&separator_zv);
	ZVAL_STR_COPY(&separator_zv, separator);
	}
	if (!replace) {
		replace = &replace_sub;
		ZEPHIR_CPY_WRT(replace, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(replace);
	}
	if (zephir_is_true(replace)) {
		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "checkReplace", &_zephir_call_cache[0], replace);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(replace, &_0$$3);
	} else {
		ZEPHIR_INIT_NVAR(replace);
		array_init(replace);
	}
	ZEPHIR_CALL_METHOD_CACHED(&matrix, this_ptr, "getMatrix", &_zephir_call_cache[1], replace);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_array_keys(&_2, &matrix);
	ZEPHIR_CALL_FUNCTION(&_3, "array_values", NULL, 18, &matrix);
	zephir_check_call_status();
	zephir_fast_str_replace(&_1, &_2, &_3, &text);
	zephir_get_strval(&text, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "/[^a-zA-Z0-9\\/_|+ -]/");
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "");
	ZEPHIR_CALL_FUNCTION(&friendly, "preg_replace", &_6, 2, &_4, &_5, &text);
	zephir_check_call_status();
	if (lowercase) {
		ZEPHIR_CALL_METHOD_CACHED(&_7$$5, this_ptr, "toLower", &_zephir_call_cache[2], &friendly);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&friendly, &_7$$5);
	}
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "/[\\/_|+ -]+/");
	ZEPHIR_CALL_FUNCTION(&_8, "preg_replace", &_6, 2, &_4, &separator_zv, &friendly);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&friendly, &_8);
	zephir_fast_trim(return_value, &friendly, &separator_zv, ZEPHIR_TRIM_BOTH);
	RETURN_MM();
}

/**
 * @param array<array-key, string>|string $replace
 *
 * @return array<array-key, string>
 * @throws InvalidReplaceFormat
 */
PHP_METHOD(Phalcon_Support_Helper_Str_Friendly, checkReplace)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *replace = NULL, replace_sub, _1$$4;

	ZVAL_UNDEF(&replace_sub);
	ZVAL_UNDEF(&_1$$4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(replace)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &replace);
	ZEPHIR_SEPARATE_PARAM(replace);
	_0 = Z_TYPE_P(replace) != IS_ARRAY;
	if (_0) {
		_0 = Z_TYPE_P(replace) != IS_STRING;
	}
	if (_0) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_support_helper_str_exceptions_invalidreplaceformat_ce, "Parameter replace must be an array or a string", "phalcon/Support/Helper/Str/Friendly.zep", 70);
		return;
	}
	if (Z_TYPE_P(replace) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_1$$4);
		zephir_create_array(&_1$$4, 1, 0);
		zephir_array_fast_append(&_1$$4, replace);
		ZEPHIR_CPY_WRT(replace, &_1$$4);
	}
	RETVAL_ZVAL(replace, 1, 0);
	RETURN_MM();
}

/**
 * @param array<array-key, string> $replace
 *
 * @return array<string, string>
 */
PHP_METHOD(Phalcon_Support_Helper_Str_Friendly, getMatrix)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *replace_param = NULL, item, _0, *_2, _4$$3;
	zval replace, matrix;

	ZVAL_UNDEF(&replace);
	ZVAL_UNDEF(&matrix);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZEND_TLS zend_string *_zephir_interned[78];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(replace, replace_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &replace_param);
	zephir_get_arrval(&replace, replace_param);
	ZEPHIR_INIT_VAR(&matrix);
	zephir_create_array(&matrix, 79, 0);
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[0], "Š"), SL("S"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[1], "š"), SL("s"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[2], "Đ"), SL("Dj"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[3], "Ð"), SL("Dj"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[4], "đ"), SL("dj"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[5], "Ž"), SL("Z"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[6], "ž"), SL("z"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[7], "Č"), SL("C"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[8], "č"), SL("c"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[9], "Ć"), SL("C"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[10], "ć"), SL("c"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[11], "À"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[12], "Á"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[13], "Â"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[14], "Ã"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[15], "Ä"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[16], "Å"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[17], "Æ"), SL("A"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[18], "Ç"), SL("C"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[19], "È"), SL("E"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[20], "É"), SL("E"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[21], "Ê"), SL("E"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[22], "Ë"), SL("E"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[23], "Ì"), SL("I"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[24], "Í"), SL("I"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[25], "Î"), SL("I"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[26], "Ï"), SL("I"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[27], "Ñ"), SL("N"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[28], "Ò"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[29], "Ó"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[30], "Ô"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[31], "Õ"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[32], "Ö"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[33], "Ø"), SL("O"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[34], "Ù"), SL("U"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[35], "Ú"), SL("U"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[36], "Û"), SL("U"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[37], "Ü"), SL("U"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[38], "Ý"), SL("Y"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[39], "Þ"), SL("B"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[40], "ß"), SL("Ss"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[41], "à"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[42], "á"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[43], "â"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[44], "ã"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[45], "ä"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[46], "å"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[47], "æ"), SL("a"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[48], "ç"), SL("c"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[49], "è"), SL("e"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[50], "é"), SL("e"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[51], "ê"), SL("e"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[52], "ë"), SL("e"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[53], "ì"), SL("i"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[54], "í"), SL("i"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[55], "î"), SL("i"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[56], "ï"), SL("i"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[57], "ð"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[58], "ñ"), SL("n"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[59], "ò"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[60], "ó"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[61], "ô"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[62], "õ"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[63], "ö"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[64], "ø"), SL("o"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[65], "ù"), SL("u"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[66], "ú"), SL("u"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[67], "û"), SL("u"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[68], "ý"), SL("y"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[69], "þ"), SL("b"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[70], "ÿ"), SL("y"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[71], "Ŕ"), SL("R"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[72], "ŕ"), SL("r"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[73], "ē"), SL("e"));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[74], "'"), SL(""));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[75], "&"), SL(" and "));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[76], "\r\n"), SL(" "));
	zephir_array_add_key_stringl(&matrix, ZEPHIR_INTERNED(_zephir_interned[77], "\n"), SL(" "));
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &replace, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&item);
		ZVAL_COPY_DEREF(&item, _2);
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, " ");
			zephir_array_update_zval(&matrix, &item, &_4$$3, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&matrix);
}

