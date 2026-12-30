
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
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by sinbadxiii/cphalcon-auth
 * @link    https://github.com/sinbadxiii/cphalcon-auth
 */
/**
 * Listener that enforces the active Phalcon\Auth access gate on each MVC
 * dispatch. Attach to the events manager:
 *
 *   $eventsManager->attach('dispatch', new AuthDispatcherListener($manager));
 *
 * No-op when no active access has been set on the manager.
 */
ZEPHIR_INIT_CLASS(Phalcon_Auth_Mvc_AuthDispatcherListener)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Auth\\Mvc, AuthDispatcherListener, phalcon, auth_mvc_authdispatcherlistener, phalcon_auth_abstractauthdispatcherlistener_ce, phalcon_auth_mvc_authdispatcherlistener_method_entry, 0);

	return SUCCESS;
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Mvc_AuthDispatcherListener, beforeExecuteRoute)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zval _2;
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *event, event_sub, *dispatcher, dispatcher_sub, _0, _3, _4, _5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&event_sub);
	ZVAL_UNDEF(&dispatcher_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(event, phalcon_events_event_ce)
		Z_PARAM_OBJECT_OF_CLASS(dispatcher, phalcon_mvc_dispatcher_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 2, 0, &event, &dispatcher);
	ZEPHIR_CALL_METHOD_CACHED(&_0, dispatcher, "getActionName", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_cast_to_string(&_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 3, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_3, dispatcher, "getControllerName", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "handler"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_3, dispatcher, "getModuleName", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "module"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_3, dispatcher, "getParams", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[2], "params"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_4);
	object_init_ex(&_4, phalcon_6__closure_ce);
	zephir_update_property_zval_cached(&_4, ZEPHIR_INTERNED(_zephir_interned[3], "dispatcher"), 0, dispatcher);
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_INIT_NVAR(&_5);
	zephir_create_closure_bound(&_5, &_4, NULL, phalcon_6__closure_ce, SL("__invoke"));
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "enforce", &_zephir_call_cache[4], &_1, &_2, &_5);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Auth_Mvc_AuthDispatcherListener, getActionType)
{

	RETURN_STRING("action");
}

