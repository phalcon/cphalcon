/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code. If you did not receive
 * a copy of the license it is available through the world-wide-web at the
 * following url: https://docs.zephir-lang.com/en/latest/license
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ext.h"
#include "php_main.h"
#include "ext/standard/php_string.h"

#include "kernel/main.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"

#include "Zend/zend_exceptions.h"

/**
 * Makes the file and the line those of the Zephir code. Both are protected
 * properties of Exception and of Error, two classes without a common parent:
 * PHP refuses to write them from the scope of the other one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2933
 */
static void zephir_exception_set_position(zend_object *exception, const char *file, uint32_t line)
{
	zend_class_entry *base;

	if (instanceof_function(exception->ce, zend_ce_exception)) {
		base = zend_ce_exception;
	} else if (instanceof_function(exception->ce, zend_ce_error)) {
		base = zend_ce_error;
	} else {
		return;
	}

	zend_update_property_string(base, exception, SL("file"), file);
	zend_update_property_long(base, exception, SL("line"), line);
}

/**
 * Throws a zval object as exception
 */
void zephir_throw_exception_debug(zval *object, const char *file, uint32_t line)
{
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals ZEPHIR_METHOD_GLOBALS, *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	int ZEPHIR_LAST_CALL_STATUS = 0;
	ZEND_TLS zephir_method_cache construct_site, get_line_site;
	zval curline;
	zval object_copy;

	ZVAL_UNDEF(&curline);

	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	if (Z_TYPE_P(object) != IS_OBJECT) {
		ZVAL_COPY_VALUE(&object_copy, object);
		object_init_ex(object, zend_ce_exception);
		ZEPHIR_CALL_METHOD_CACHED(NULL, object, "__construct", &construct_site, &object_copy);
		zval_ptr_dtor(&object_copy);
	}

	/* Handed over to zend_throw_exception_object() below. */
	Z_ADDREF_P(object);

	if (line > 0) {
		ZEPHIR_CALL_METHOD_CACHED(&curline, object, "getline", &get_line_site);
		if (ZEPHIR_LAST_CALL_STATUS != FAILURE && ZEPHIR_IS_LONG(&curline, 0)) {
			zephir_exception_set_position(Z_OBJ_P(object), file, line);
		}
	}

	if (ZEPHIR_LAST_CALL_STATUS != FAILURE) {
		zend_throw_exception_object(object);
	} else {
		/* Nothing consumed the reference taken above, so give it back. */
		Z_DELREF_P(object);
	}

	ZEPHIR_MM_RESTORE();
}

/**
 * Throws an exception with a single string parameter + debug info
 */
void zephir_throw_exception_string_debug(zend_class_entry *ce, const char *message, uint32_t message_len, const char *file, uint32_t line)
{
	zval object, msg;
	int ZEPHIR_LAST_CALL_STATUS = 0;
	ZEND_TLS zephir_method_cache construct_site;

	object_init_ex(&object, ce);

	ZVAL_STRINGL(&msg, message, message_len);

	ZEPHIR_CALL_METHOD_CACHED_WITHOUT_OBSERVE(NULL, &object, "__construct", &construct_site, &msg);

	if (line > 0) {
		zephir_exception_set_position(Z_OBJ(object), file, line);
	}

	if (ZEPHIR_LAST_CALL_STATUS != FAILURE) {
		zend_throw_exception_object(&object);
	} else {
		/* The constructor call failed, so nothing took ownership of the
		 * instance object_init_ex() created. */
		zval_ptr_dtor(&object);
	}

	zval_ptr_dtor(&msg);
}

/**
 * Throws an exception with a single string parameter
 */
void zephir_throw_exception_string(zend_class_entry *ce, const char *message, uint32_t message_len)
{
	zval object, msg;
	int ZEPHIR_LAST_CALL_STATUS = 0;
	ZEND_TLS zephir_method_cache construct_site;

	object_init_ex(&object, ce);

	ZVAL_STRINGL(&msg, message, message_len);

	ZEPHIR_CALL_METHOD_CACHED_WITHOUT_OBSERVE(NULL, &object, "__construct", &construct_site, &msg);

	if (ZEPHIR_LAST_CALL_STATUS != FAILURE) {
		zend_throw_exception_object(&object);
	} else {
		/* The constructor call failed, so nothing took ownership of the
		 * instance object_init_ex() created. */
		zval_ptr_dtor(&object);
	}

	zval_ptr_dtor(&msg);
}

/**
 * Throws an exception with a string format as parameter
 */
void zephir_throw_exception_format(zend_class_entry *ce, const char *format, ...)
{
	zval object, msg;
	int ZEPHIR_LAST_CALL_STATUS = 0, len;
	char *buffer;
	ZEND_TLS zephir_method_cache construct_site;
	va_list args;

	object_init_ex(&object, ce);

	va_start(args, format);
	len = vspprintf(&buffer, 0, format, args);
	va_end(args);

	ZVAL_STRINGL(&msg, buffer, len);
	efree(buffer);

	ZEPHIR_CALL_METHOD_CACHED_WITHOUT_OBSERVE(NULL, &object, "__construct", &construct_site, &msg);

	if (ZEPHIR_LAST_CALL_STATUS != FAILURE) {
		zend_throw_exception_object(&object);
	} else {
		/* The constructor call failed, so nothing took ownership of the
		 * instance object_init_ex() created. */
		zval_ptr_dtor(&object);
	}

	zval_ptr_dtor(&msg);
}
