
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
#include "kernel/fcall.h"
#include "kernel/concat.h"
#include "kernel/memory.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
ZEPHIR_INIT_CLASS(Phalcon_Db_Exceptions_UnrecognizedDataType)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Db\\Exceptions, UnrecognizedDataType, phalcon, db_exceptions_unrecognizeddatatype, phalcon_db_exception_ce, phalcon_db_exceptions_unrecognizeddatatype_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Phalcon_Db_Exceptions_UnrecognizedDataType, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval dialect_zv, column_zv;
	zend_string *dialect = NULL, *column = NULL;

	ZVAL_UNDEF(&dialect_zv);
	ZVAL_UNDEF(&column_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(dialect)
		Z_PARAM_STR(column)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&dialect_zv);
	ZVAL_STR_COPY(&dialect_zv, dialect);
	zephir_memory_observe(&column_zv);
	ZVAL_STR_COPY(&column_zv, column);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SVSV(&_0, "Unrecognized ", &dialect_zv, " data type at column ", &column_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_db_exceptions_unrecognizeddatatype_ce, getThis(), "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

