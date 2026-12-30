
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
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/concat.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Accepts a file name (without extension) and returns a calculated
 * directory structure with the filename in the end
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Helper_Str_DirFromFile)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support\\Helper\\Str, DirFromFile, phalcon, support_helper_str_dirfromfile, phalcon_support_helper_str_dirfromfile_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Phalcon_Support_Helper_Str_DirFromFile, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval file_zv;
	zend_string *file = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&file_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(file)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toDirFromFile", &_zephir_call_cache[0], &file_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string $file
 * @param bool   $filesystemSafe
 * @param int    $length         Number of characters in each folder name
 * @param int    $depth          Maximum number of folder levels (0 = no limit)
 *
 * @return string
 */
PHP_METHOD(Phalcon_Support_Helper_Str_DirFromFile, toDirFromFile)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_2 = NULL;
	zend_long length = 2, depth = 0, ZEPHIR_LAST_CALL_STATUS;
	zend_bool filesystemSafe = 0, _3;
	zval file_zv, *filesystemSafe_param = NULL, *length_param = NULL, *depth_param = NULL, name, parts, start, _0, _1, _12, _4$$3, _5$$3, _6$$3, _7$$4, _8$$4, _9$$5, _10$$5, _11$$5;
	zend_string *file = NULL;

	ZVAL_UNDEF(&file_zv);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&start);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(file)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(filesystemSafe)
		Z_PARAM_LONG(length)
		Z_PARAM_LONG(depth)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		filesystemSafe_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		length_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		depth_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	ZVAL_LONG(&_0, 8);
	ZEPHIR_CALL_FUNCTION(&name, "pathinfo", NULL, 66, &file_zv, &_0);
	zephir_check_call_status();
	ZVAL_LONG(&_0, 0);
	ZVAL_LONG(&_1, -2);
	ZEPHIR_CALL_FUNCTION(&start, "mb_substr", &_2, 96, &name, &_0, &_1);
	zephir_check_call_status();
	_3 = filesystemSafe == 1;
	if (_3) {
		_3 = !(ZEPHIR_IS_EMPTY(&start));
	}
	if (_3) {
		ZEPHIR_INIT_VAR(&_4$$3);
		ZEPHIR_INIT_VAR(&_5$$3);
		ZVAL_STRING(&_5$$3, ".");
		ZEPHIR_INIT_VAR(&_6$$3);
		ZVAL_STRING(&_6$$3, "-");
		zephir_fast_str_replace(&_4$$3, &_5$$3, &_6$$3, &start);
		ZEPHIR_CPY_WRT(&start, &_4$$3);
	}
	if (!zephir_is_true(&start)) {
		ZVAL_LONG(&_7$$4, 0);
		ZVAL_LONG(&_8$$4, 1);
		ZEPHIR_CALL_FUNCTION(&start, "mb_substr", &_2, 96, &name, &_7$$4, &_8$$4);
		zephir_check_call_status();
	}
	ZVAL_LONG(&_0, length);
	ZEPHIR_CALL_FUNCTION(&parts, "mb_str_split", NULL, 97, &start, &_0);
	zephir_check_call_status();
	if (depth > 0) {
		ZVAL_LONG(&_9$$5, 0);
		ZVAL_LONG(&_10$$5, depth);
		ZEPHIR_CALL_FUNCTION(&_11$$5, "array_slice", NULL, 83, &parts, &_9$$5, &_10$$5);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&parts, &_11$$5);
	}
	ZEPHIR_INIT_VAR(&_12);
	zephir_fast_join_str(&_12, SL("/"), &parts);
	ZEPHIR_CONCAT_VS(return_value, &_12, "/");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

