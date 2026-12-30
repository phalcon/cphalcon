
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
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Dispatcher_Exceptions_ResponseServiceUnavailable)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc\\Dispatcher\\Exceptions, ResponseServiceUnavailable, phalcon, mvc_dispatcher_exceptions_responseserviceunavailable, phalcon_mvc_dispatcher_exception_ce, phalcon_mvc_dispatcher_exceptions_responseserviceunavailable_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Phalcon_Mvc_Dispatcher_Exceptions_ResponseServiceUnavailable, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "A dependency injection container is required to access the 'response' service");
	ZVAL_LONG(&_1, 0);
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_mvc_dispatcher_exceptions_responseserviceunavailable_ce, getThis(), "__construct", &_zephir_call_cache[0], &_0, &_1);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

