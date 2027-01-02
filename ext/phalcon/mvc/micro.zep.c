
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
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/exception.h"
#include "kernel/iterator.h"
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
 * With Phalcon, you can create "Micro-Framework like" applications. By doing
 * this, you only need to write a minimal amount of code to create a PHP
 * application. Micro applications are suitable to small applications, APIs and
 * prototypes in a practical way.
 *
 *```php
 * $app = new \Phalcon\Mvc\Micro();
 *
 * $app->get(
 *     "/say/welcome/{name}",
 *     function ($name) {
 *         echo "<h1>Welcome $name!</h1>";
 *     }
 * );
 *
 * $app->handle("/say/welcome/Phalcon");
 *```
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Micro)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc, Micro, phalcon, mvc_micro, phalcon_di_injectable_ce, phalcon_mvc_micro_method_entry, 0);

	/**
	 * @var callable|null
	 *
	 * @phpstan-var array<array-key, mixed>|callable|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("activeHandler"), ZEND_ACC_PROTECTED);
	/**
	 * @phpstan-var list<mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("afterBindingHandlers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var list<mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("afterHandlers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var list<mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("beforeHandlers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @var DiInterface|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("container"), ZEND_ACC_PROTECTED);
	/**
	 * @var callable|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("errorHandler"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("eventsManager"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Events\\ManagerInterface"));
	}

	/**
	 * @phpstan-var list<mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("finishHandlers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, array<array-key, mixed>|callable>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("handlers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("modelBinder"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\Model\\BinderInterface"));
	}

	/**
	 * @var callable|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("notFoundHandler"), ZEND_ACC_PROTECTED);
	/**
	 * @var callable|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("responseHandler"), ZEND_ACC_PROTECTED);
	/**
	 * @var mixed|null
	 */
	zend_declare_property_null(phalcon_mvc_micro_ce, SL("returnedValue"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("router"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\RouterInterface"));
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_micro_ce, SL("stopped"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	zend_class_implements(phalcon_mvc_micro_ce, 1, zend_ce_arrayaccess);
	zend_class_implements(phalcon_mvc_micro_ce, 1, phalcon_events_eventsawareinterface_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\Micro constructor
 */
PHP_METHOD(Phalcon_Mvc_Micro, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *container = NULL, container_sub, __$null;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_NULL(&__$null);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &container);
	if (!container) {
		container = &container_sub;
		container = &__$null;
	}
	if (Z_TYPE_P(container) != IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDi", &_zephir_call_cache[0], container);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Appends an 'after' middleware to be called after execute the route
 *
 * @param callable|MiddlewareInterface handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, after)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "afterHandlers"), 1004, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Appends a afterBinding middleware to be called after model binding
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, afterBinding)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "afterBindingHandlers"), 1005, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Appends a before middleware to be called before execute the route
 *
 * @param callable|MiddlewareInterface handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, before)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "beforeHandlers"), 1006, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is DELETE
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, delete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addDelete");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets a handler that will be called when an exception is thrown handling
 * the route
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, error)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "errorHandler"), 1007, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Appends a 'finish' middleware to be called when the request is finished
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, finish)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "finishHandlers"), 1008, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is GET
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, get)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addGet");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Return the handler that will be called for the matched route
 *
 * @return callable
 *
 * @phpstan-return array<array-key, mixed>|callable|null
 */
PHP_METHOD(Phalcon_Mvc_Micro, getActiveHandler)
{

	RETURN_MEMBER(getThis(), "activeHandler");
}

/**
 * Returns bound models from binder instance
 *
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Micro, getBoundModels)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval modelBinder, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&modelBinder);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelBinder"), 1009, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&modelBinder, &_0);
	if (Z_TYPE_P(&modelBinder) == IS_NULL) {
		array_init(return_value);
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&modelBinder, "getBoundModels", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the internal event manager
 */
PHP_METHOD(Phalcon_Mvc_Micro, getEventsManager)
{

	RETURN_MEMBER(getThis(), "eventsManager");
}

/**
 * Returns the internal handlers attached to the application
 *
 * @phpstan-return array<string, array<array-key, mixed>|callable>
 */
PHP_METHOD(Phalcon_Mvc_Micro, getHandlers)
{

	RETURN_MEMBER_TYPED(getThis(), "handlers", IS_ARRAY);
}

/**
 * Gets model binder
 */
PHP_METHOD(Phalcon_Mvc_Micro, getModelBinder)
{

	RETURN_MEMBER(getThis(), "modelBinder");
}

/**
 * Returns the value returned by the executed handler
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_Micro, getReturnedValue)
{

	RETURN_MEMBER(getThis(), "returnedValue");
}

/**
 * Returns the internal router used by the application
 */
PHP_METHOD(Phalcon_Mvc_Micro, getRouter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zval _8$$4;
	zend_bool _4$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$false, container, _0, _1$$3, _2$$3, _3$$3, _5$$3, _6$$3, _16$$3, _7$$4, _9$$4, _10$$4, _11$$4, _12$$5, _13$$6, _14$$6, _15$$6;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$6);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&_8$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "container"), 1011, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&container, &_1$$3);
		ZEPHIR_INIT_VAR(&_3$$3);
		ZVAL_STRING(&_3$$3, "router");
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, &container, "has", &_zephir_call_cache[1], &_3$$3);
		zephir_check_call_status();
		_4$$3 = zephir_is_true(&_2$$3);
		if (_4$$3) {
			ZEPHIR_INIT_NVAR(&_3$$3);
			ZVAL_STRING(&_3$$3, "router");
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, &container, "getService", &_zephir_call_cache[2], &_3$$3);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_6$$3, &_5$$3, "getDefinition", &_zephir_call_cache[3]);
			zephir_check_call_status();
			_4$$3 = ZEPHIR_IS_STRING_IDENTICAL(&_6$$3, "Phalcon\\Mvc\\Router");
		}
		if (_4$$3) {
			ZEPHIR_RESOLVE_METHOD_CACHED(&container, "getShared", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_8$$4);
			zephir_create_array(&_8$$4, 1, 0);
			zephir_array_fast_append(&_8$$4, &__$false);
			ZEPHIR_INIT_VAR(&_9$$4);
			ZVAL_STRING(&_9$$4, "router");
			ZEPHIR_CALL_METHOD_CACHED(&_7$$4, &container, "getShared", &_zephir_call_cache[4], &_9$$4, &_8$$4);
			zephir_check_call_status();
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, &_7$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_read_property_cached(&_10$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_11$$4, &_10$$4, "getRoutes", &_zephir_call_cache[5]);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&_11$$4))) {
				zephir_read_property_cached(&_12$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$5, "clear", &_zephir_call_cache[6]);
				zephir_check_call_status();
			}
		} else {
			ZEPHIR_INIT_VAR(&_14$$6);
			ZVAL_STRING(&_14$$6, "router");
			ZEPHIR_CALL_METHOD_CACHED(&_13$$6, this_ptr, "getSharedService", &_zephir_call_cache[7], &_14$$6);
			zephir_check_call_status();
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, &_13$$6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_read_property_cached(&_15$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$6, "clear", &_zephir_call_cache[8]);
			zephir_check_call_status();
		}
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "router"), 1010, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_BOOL(&_16$$3, 1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "removeExtraSlashes", &_zephir_call_cache[9], &_16$$3);
		zephir_check_call_status();
	}
	RETURN_MM_MEMBER(getThis(), "router");
}

/**
 * Obtains a service from the DI
 *
 * @return object
 */
PHP_METHOD(Phalcon_Mvc_Micro, getService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval serviceName_zv, _0;
	zend_string *serviceName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&serviceName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(serviceName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&serviceName_zv);
	ZVAL_STR_COPY(&serviceName_zv, serviceName);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "get", &_zephir_call_cache[1], &serviceName_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Obtains a shared service from the DI
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_Micro, getSharedService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval serviceName_zv, _0;
	zend_string *serviceName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&serviceName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(serviceName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&serviceName_zv);
	ZVAL_STR_COPY(&serviceName_zv, serviceName);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getShared", &_zephir_call_cache[1], &serviceName_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Handle the whole request
 *
 * @param string uri
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_Micro, handle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[111];
	zval _90$$48, _100$$53;
	zend_class_entry *_41$$20;
	zend_bool _17$$9, _39$$9, _50$$9, _35$$15, _46$$24, _59$$30, _70$$36, _87$$46, _106$$64, _107$$64;
	zephir_foreach_cursor _86$$4, _34$$9, _58$$9, _69$$9;
	HashPosition _84$$4, _32$$9, _56$$9, _67$$9;
	zval bindCacheKey;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval uri_zv, __$null, __$true, __$false, after, afterBinding, afterBindingHandlers, afterHandlers, before, beforeHandlers, container, e, finish, finishHandlers, handler, lazyReturned, matchedRoute, methodName, modelBinder, notFoundHandler, params, response, routeName, router, realHandler, returnedValue, status, _0, _92, _1$$3, _2$$4, _13$$4, _14$$4, _80$$4, _83$$4, *_85$$4, _3$$5, _4$$5, _5$$5, _6$$5, _7$$6, _8$$6, _9$$6, _10$$6, _11$$6, _12$$6, _15$$9, _16$$9, _19$$9, _30$$9, _31$$9, *_33$$9, _54$$9, _55$$9, *_57$$9, _65$$9, _66$$9, *_68$$9, _18$$10, _20$$11, _21$$11, _22$$11, _23$$11, _24$$12, _25$$12, _26$$12, _27$$12, _28$$12, _29$$12, _38$$15, _36$$18, _37$$18, _40$$20, _42$$22, _43$$23, _44$$23, _45$$21, _47$$25, _48$$25, _49$$25, _51$$28, _52$$28, _53$$28, _62$$30, _60$$33, _61$$33, _63$$35, _64$$35, _73$$36, _71$$39, _72$$39, _74$$41, _78$$41, _75$$42, _76$$42, _77$$42, _79$$44, _81$$45, _82$$45, _91$$46, _88$$49, _89$$49, _93$$51, _96$$51, _94$$52, _95$$52, _97$$53, _99$$53, _98$$54, _101$$62, _103$$62, _102$$63, _104$$65, _105$$65, _108$$64;
	zend_string *uri = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_zv);
	ZVAL_NULL(&__$null);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&after);
	ZVAL_UNDEF(&afterBinding);
	ZVAL_UNDEF(&afterBindingHandlers);
	ZVAL_UNDEF(&afterHandlers);
	ZVAL_UNDEF(&before);
	ZVAL_UNDEF(&beforeHandlers);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&finish);
	ZVAL_UNDEF(&finishHandlers);
	ZVAL_UNDEF(&handler);
	ZVAL_UNDEF(&lazyReturned);
	ZVAL_UNDEF(&matchedRoute);
	ZVAL_UNDEF(&methodName);
	ZVAL_UNDEF(&modelBinder);
	ZVAL_UNDEF(&notFoundHandler);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&response);
	ZVAL_UNDEF(&routeName);
	ZVAL_UNDEF(&router);
	ZVAL_UNDEF(&realHandler);
	ZVAL_UNDEF(&returnedValue);
	ZVAL_UNDEF(&status);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_92);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_80$$4);
	ZVAL_UNDEF(&_83$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_19$$9);
	ZVAL_UNDEF(&_30$$9);
	ZVAL_UNDEF(&_31$$9);
	ZVAL_UNDEF(&_54$$9);
	ZVAL_UNDEF(&_55$$9);
	ZVAL_UNDEF(&_65$$9);
	ZVAL_UNDEF(&_66$$9);
	ZVAL_UNDEF(&_18$$10);
	ZVAL_UNDEF(&_20$$11);
	ZVAL_UNDEF(&_21$$11);
	ZVAL_UNDEF(&_22$$11);
	ZVAL_UNDEF(&_23$$11);
	ZVAL_UNDEF(&_24$$12);
	ZVAL_UNDEF(&_25$$12);
	ZVAL_UNDEF(&_26$$12);
	ZVAL_UNDEF(&_27$$12);
	ZVAL_UNDEF(&_28$$12);
	ZVAL_UNDEF(&_29$$12);
	ZVAL_UNDEF(&_38$$15);
	ZVAL_UNDEF(&_36$$18);
	ZVAL_UNDEF(&_37$$18);
	ZVAL_UNDEF(&_40$$20);
	ZVAL_UNDEF(&_42$$22);
	ZVAL_UNDEF(&_43$$23);
	ZVAL_UNDEF(&_44$$23);
	ZVAL_UNDEF(&_45$$21);
	ZVAL_UNDEF(&_47$$25);
	ZVAL_UNDEF(&_48$$25);
	ZVAL_UNDEF(&_49$$25);
	ZVAL_UNDEF(&_51$$28);
	ZVAL_UNDEF(&_52$$28);
	ZVAL_UNDEF(&_53$$28);
	ZVAL_UNDEF(&_62$$30);
	ZVAL_UNDEF(&_60$$33);
	ZVAL_UNDEF(&_61$$33);
	ZVAL_UNDEF(&_63$$35);
	ZVAL_UNDEF(&_64$$35);
	ZVAL_UNDEF(&_73$$36);
	ZVAL_UNDEF(&_71$$39);
	ZVAL_UNDEF(&_72$$39);
	ZVAL_UNDEF(&_74$$41);
	ZVAL_UNDEF(&_78$$41);
	ZVAL_UNDEF(&_75$$42);
	ZVAL_UNDEF(&_76$$42);
	ZVAL_UNDEF(&_77$$42);
	ZVAL_UNDEF(&_79$$44);
	ZVAL_UNDEF(&_81$$45);
	ZVAL_UNDEF(&_82$$45);
	ZVAL_UNDEF(&_91$$46);
	ZVAL_UNDEF(&_88$$49);
	ZVAL_UNDEF(&_89$$49);
	ZVAL_UNDEF(&_93$$51);
	ZVAL_UNDEF(&_96$$51);
	ZVAL_UNDEF(&_94$$52);
	ZVAL_UNDEF(&_95$$52);
	ZVAL_UNDEF(&_97$$53);
	ZVAL_UNDEF(&_99$$53);
	ZVAL_UNDEF(&_98$$54);
	ZVAL_UNDEF(&_101$$62);
	ZVAL_UNDEF(&_103$$62);
	ZVAL_UNDEF(&_102$$63);
	ZVAL_UNDEF(&_104$$65);
	ZVAL_UNDEF(&_105$$65);
	ZVAL_UNDEF(&_108$$64);
	ZVAL_UNDEF(&bindCacheKey);
	ZVAL_UNDEF(&_90$$48);
	ZVAL_UNDEF(&_100$$53);
	ZEND_TLS zend_string *_zephir_interned[14];
	ZEND_TLS zephir_method_cache _zephir_call_cache[39];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 111, __func__);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	ZEPHIR_INIT_VAR(&realHandler);
	ZVAL_NULL(&realHandler);
	ZEPHIR_INIT_VAR(&returnedValue);
	ZVAL_NULL(&returnedValue);
	ZEPHIR_INIT_VAR(&status);
	ZVAL_NULL(&status);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&container, &_0);
	if (Z_TYPE_P(&container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_micro_exceptions_containerrequired_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Micro.zep", 375);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeHandler"), 1012, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "returnedValue"), 1013, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_INIT_NVAR(&returnedValue);
		ZVAL_NULL(&returnedValue);
		zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		if (Z_TYPE_P(&_2$$4) != IS_NULL) {
			zephir_memory_observe(&_3$$5);
			zephir_read_property_cached(&_3$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (zephir_instance_of_ev(&_3$$5, phalcon_events_manager_ce)) {
				zephir_read_property_cached(&_7$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_VAR(&_9$$6);
				ZVAL_STRING(&_9$$6, "micro:beforeHandleRoute");
				ZVAL_NULL(&_10$$6);
				ZVAL_BOOL(&_11$$6, 1);
				ZVAL_BOOL(&_12$$6, 1);
				ZEPHIR_CALL_METHOD_CACHED(&_8$$6, &_7$$6, "fire", &_zephir_call_cache[2], &_9$$6, this_ptr, &_10$$6, &_11$$6, &_12$$6);
				zephir_check_call_status_or_jump(try_end_1);
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_8$$6)) {
					RETURN_MM_BOOL(0);
				}
			} else {
				zephir_read_property_cached(&_4$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_VAR(&_6$$5);
				ZVAL_STRING(&_6$$5, "micro:beforeHandleRoute");
				ZEPHIR_CALL_METHOD_CACHED(&_5$$5, &_4$$5, "fire", &_zephir_call_cache[1], &_6$$5, this_ptr);
				zephir_check_call_status_or_jump(try_end_1);
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_5$$5)) {
					RETURN_MM_BOOL(0);
				}
			}
		}
		ZEPHIR_INIT_VAR(&_14$$4);
		ZVAL_STRING(&_14$$4, "router");
		ZEPHIR_CALL_METHOD_CACHED(&_13$$4, &container, "getShared", &_zephir_call_cache[3], &_14$$4);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CPY_WRT(&router, &_13$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &router, "handle", &_zephir_call_cache[4], &uri_zv);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&matchedRoute, &router, "getMatchedRoute", &_zephir_call_cache[5]);
		zephir_check_call_status_or_jump(try_end_1);
		if (Z_TYPE_P(&matchedRoute) != IS_NULL) {
			zephir_memory_observe(&handler);
			zephir_read_property_cached(&_15$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "handlers"), 1015, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_16$$9, &matchedRoute, "getRouteId", &_zephir_call_cache[6]);
			zephir_check_call_status_or_jump(try_end_1);
			_17$$9 = zephir_array_isset_fetch(&handler, &_15$$9, &_16$$9, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (UNEXPECTED(!(_17$$9))) {
				ZEPHIR_INIT_VAR(&_18$$10);
				object_init_ex(&_18$$10, phalcon_mvc_micro_exceptions_nomatchedroutehandler_ce);
				zephir_constructor_start(&_18$$10);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_18$$10, "__construct", &_zephir_call_cache[7]);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_18$$10);
				zephir_throw_exception_debug(&_18$$10, "phalcon/Mvc/Micro.zep", 421);
				goto try_end_1;

			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeHandler"), 1012, &handler);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_read_property_cached(&_19$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (Z_TYPE_P(&_19$$9) != IS_NULL) {
				zephir_memory_observe(&_20$$11);
				zephir_read_property_cached(&_20$$11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				if (zephir_instance_of_ev(&_20$$11, phalcon_events_manager_ce)) {
					zephir_read_property_cached(&_24$$12, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_INIT_VAR(&_26$$12);
					ZVAL_STRING(&_26$$12, "micro:beforeExecuteRoute");
					ZVAL_NULL(&_27$$12);
					ZVAL_BOOL(&_28$$12, 1);
					ZVAL_BOOL(&_29$$12, 1);
					ZEPHIR_CALL_METHOD_CACHED(&_25$$12, &_24$$12, "fire", &_zephir_call_cache[9], &_26$$12, this_ptr, &_27$$12, &_28$$12, &_29$$12);
					zephir_check_call_status_or_jump(try_end_1);
					if (ZEPHIR_IS_FALSE_IDENTICAL(&_25$$12)) {
						RETURN_MM_BOOL(0);
					}
				} else {
					zephir_read_property_cached(&_21$$11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_INIT_VAR(&_23$$11);
					ZVAL_STRING(&_23$$11, "micro:beforeExecuteRoute");
					ZEPHIR_CALL_METHOD_CACHED(&_22$$11, &_21$$11, "fire", &_zephir_call_cache[8], &_23$$11, this_ptr);
					zephir_check_call_status_or_jump(try_end_1);
					if (ZEPHIR_IS_FALSE_IDENTICAL(&_22$$11)) {
						RETURN_MM_BOOL(0);
					}
				}
				ZEPHIR_OBS_NVAR(&handler);
				zephir_read_property_cached(&handler, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeHandler"), 1012, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			}
			zephir_read_property_cached(&_30$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "beforeHandlers"), 1006, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CPY_WRT(&beforeHandlers, &_30$$9);
			if (0) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$true);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			} else {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$false);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			}
			ZEPHIR_INIT_NVAR(&_31$$9);
			_32$$9 = zephir_foreach_init(&_31$$9, &beforeHandlers, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			_34$$9 = zephir_foreach_cursor_at(&_31$$9, _32$$9, 0);
			while (1) {
				_33$$9 = zephir_foreach_next(&_31$$9, &_34$$9, 0, NULL);
				if (!_33$$9) {
					break;
				}
				ZEPHIR_INIT_NVAR(&before);
				ZVAL_COPY_DEREF(&before, _33$$9);
					_35$$15 = Z_TYPE_P(&before) == IS_OBJECT;
					if (_35$$15) {
						_35$$15 = zephir_instance_of_ev(&before, phalcon_mvc_micro_middlewareinterface_ce);
					}
					if (_35$$15) {
						ZEPHIR_CALL_METHOD_CACHED(&status, &before, "call", &_zephir_call_cache[10], this_ptr);
						zephir_check_call_status_or_jump(try_end_1);
					} else {
						if (UNEXPECTED(!(zephir_is_callable(&before)))) {
							ZEPHIR_INIT_NVAR(&_36$$18);
							object_init_ex(&_36$$18, phalcon_mvc_micro_exceptions_handlernotcallable_ce);
							zephir_constructor_start(&_36$$18);
							ZEPHIR_INIT_NVAR(&_37$$18);
							ZVAL_STRING(&_37$$18, "before");
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_36$$18, "__construct", &_zephir_call_cache[11], &_37$$18);
							zephir_check_call_status_or_jump(try_end_1);
							zephir_constructor_finish(&_36$$18);
							zephir_throw_exception_debug(&_36$$18, "phalcon/Mvc/Micro.zep", 458);
							goto try_end_1;

						}
						ZEPHIR_INIT_NVAR(&status);
						ZEPHIR_CALL_USER_FUNC(&status, &before);
						zephir_check_call_status_or_jump(try_end_1);
					}
					zephir_read_property_cached(&_38$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					if (zephir_is_true(&_38$$15)) {
						RETURN_CCTOR(&status);
					}
			}
			ZEPHIR_INIT_NVAR(&_31$$9);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CALL_METHOD_CACHED(&params, &router, "getParams", &_zephir_call_cache[12]);
			zephir_check_call_status_or_jump(try_end_1);
			zephir_read_property_cached(&_30$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "modelBinder"), 1009, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CPY_WRT(&modelBinder, &_30$$9);
			_39$$9 = Z_TYPE_P(&handler) == IS_OBJECT;
			if (_39$$9) {
				_39$$9 = zephir_is_instance_of(&handler, SL("Closure"));
			}
			if (_39$$9) {
				_41$$20 = zephir_fetch_class_str_ex(SL("Closure"), ZEND_FETCH_CLASS_AUTO);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_CALL_CE_STATIC_CACHED(&_40$$20, _41$$20, "bind", &_zephir_call_cache[13], &handler, this_ptr);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_CPY_WRT(&handler, &_40$$20);
				if (Z_TYPE_P(&modelBinder) != IS_NULL) {
					ZEPHIR_CALL_METHOD_CACHED(&routeName, &matchedRoute, "getName", &_zephir_call_cache[14]);
					zephir_check_call_status_or_jump(try_end_1);
					if (Z_TYPE_P(&routeName) != IS_NULL) {
						ZEPHIR_INIT_VAR(&_42$$22);
						ZEPHIR_CONCAT_SV(&_42$$22, "_PHMB_", &routeName);
						if (UNEXPECTED(EG(exception))) {
							goto try_end_1;
						}
						zephir_get_strval(&bindCacheKey, &_42$$22);
						if (UNEXPECTED(EG(exception))) {
							goto try_end_1;
						}
					} else {
						ZEPHIR_CALL_METHOD_CACHED(&_43$$23, &matchedRoute, "getPattern", &_zephir_call_cache[15]);
						zephir_check_call_status_or_jump(try_end_1);
						ZEPHIR_INIT_VAR(&_44$$23);
						ZEPHIR_CONCAT_SV(&_44$$23, "_PHMB_", &_43$$23);
						if (UNEXPECTED(EG(exception))) {
							goto try_end_1;
						}
						zephir_get_strval(&bindCacheKey, &_44$$23);
						if (UNEXPECTED(EG(exception))) {
							goto try_end_1;
						}
					}
					ZEPHIR_CALL_METHOD_CACHED(&_45$$21, &modelBinder, "bindToHandler", &_zephir_call_cache[16], &handler, &params, &bindCacheKey);
					zephir_check_call_status_or_jump(try_end_1);
					ZEPHIR_CPY_WRT(&params, &_45$$21);
				}
			}
			if (Z_TYPE_P(&handler) == IS_ARRAY) {
				ZEPHIR_OBS_NVAR(&realHandler);
				zephir_array_fetch_long(&realHandler, &handler, 0, PH_NOISY, "phalcon/Mvc/Micro.zep", 506);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				_46$$24 = zephir_instance_of_ev(&realHandler, phalcon_mvc_controller_ce);
				if (_46$$24) {
					_46$$24 = Z_TYPE_P(&modelBinder) != IS_NULL;
				}
				if (_46$$24) {
					zephir_memory_observe(&methodName);
					zephir_array_fetch_long(&methodName, &handler, 1, PH_NOISY, "phalcon/Mvc/Micro.zep", 509);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_INIT_VAR(&_47$$25);
					zephir_get_class(&_47$$25, &realHandler, 0);
					ZEPHIR_INIT_VAR(&_48$$25);
					ZEPHIR_CONCAT_SVSV(&_48$$25, "_PHMB_", &_47$$25, "_", &methodName);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					zephir_get_strval(&bindCacheKey, &_48$$25);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_49$$25, &modelBinder, "bindToHandler", &_zephir_call_cache[17], &realHandler, &params, &bindCacheKey, &methodName);
					zephir_check_call_status_or_jump(try_end_1);
					ZEPHIR_CPY_WRT(&params, &_49$$25);
				}
			}
			_50$$9 = Z_TYPE_P(&realHandler) != IS_NULL;
			if (_50$$9) {
				_50$$9 = zephir_instance_of_ev(&realHandler, phalcon_mvc_micro_lazyloader_ce);
			}
			if (_50$$9) {
				ZEPHIR_OBS_NVAR(&methodName);
				zephir_array_fetch_long(&methodName, &handler, 1, PH_NOISY, "phalcon/Mvc/Micro.zep", 526);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_CALL_METHOD_CACHED(&lazyReturned, &realHandler, "callMethod", &_zephir_call_cache[18], &methodName, &params, &modelBinder);
				zephir_check_call_status_or_jump(try_end_1);
			} else {
				ZEPHIR_INIT_NVAR(&lazyReturned);
				ZEPHIR_CALL_USER_FUNC_ARRAY(&lazyReturned, &handler, &params);
				zephir_check_call_status_or_jump(try_end_1);
			}
			ZEPHIR_CPY_WRT(&returnedValue, &lazyReturned);
			zephir_read_property_cached(&_30$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (Z_TYPE_P(&_30$$9) != IS_NULL) {
				zephir_read_property_cached(&_51$$28, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_VAR(&_53$$28);
				ZVAL_STRING(&_53$$28, "micro:afterBinding");
				ZEPHIR_CALL_METHOD_CACHED(&_52$$28, &_51$$28, "fire", &_zephir_call_cache[19], &_53$$28, this_ptr);
				zephir_check_call_status_or_jump(try_end_1);
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_52$$28)) {
					RETURN_MM_BOOL(0);
				}
			}
			zephir_read_property_cached(&_54$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "afterBindingHandlers"), 1005, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CPY_WRT(&afterBindingHandlers, &_54$$9);
			if (0) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$true);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			} else {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$false);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			}
			ZEPHIR_INIT_NVAR(&_55$$9);
			_56$$9 = zephir_foreach_init(&_55$$9, &afterBindingHandlers, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			_58$$9 = zephir_foreach_cursor_at(&_55$$9, _56$$9, 0);
			while (1) {
				_57$$9 = zephir_foreach_next(&_55$$9, &_58$$9, 0, NULL);
				if (!_57$$9) {
					break;
				}
				ZEPHIR_INIT_NVAR(&afterBinding);
				ZVAL_COPY_DEREF(&afterBinding, _57$$9);
					_59$$30 = Z_TYPE_P(&afterBinding) == IS_OBJECT;
					if (_59$$30) {
						_59$$30 = zephir_instance_of_ev(&afterBinding, phalcon_mvc_micro_middlewareinterface_ce);
					}
					if (_59$$30) {
						ZEPHIR_CALL_METHOD_CACHED(&status, &afterBinding, "call", &_zephir_call_cache[20], this_ptr);
						zephir_check_call_status_or_jump(try_end_1);
					} else {
						if (UNEXPECTED(!(zephir_is_callable(&afterBinding)))) {
							ZEPHIR_INIT_NVAR(&_60$$33);
							object_init_ex(&_60$$33, phalcon_mvc_micro_exceptions_handlernotcallable_ce);
							zephir_constructor_start(&_60$$33);
							ZEPHIR_INIT_NVAR(&_61$$33);
							ZVAL_STRING(&_61$$33, "afterBinding");
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_60$$33, "__construct", &_zephir_call_cache[21], &_61$$33);
							zephir_check_call_status_or_jump(try_end_1);
							zephir_constructor_finish(&_60$$33);
							zephir_throw_exception_debug(&_60$$33, "phalcon/Mvc/Micro.zep", 567);
							goto try_end_1;

						}
						ZEPHIR_INIT_NVAR(&status);
						ZEPHIR_CALL_USER_FUNC(&status, &afterBinding);
						zephir_check_call_status_or_jump(try_end_1);
					}
					zephir_read_property_cached(&_62$$30, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					if (zephir_is_true(&_62$$30)) {
						RETURN_CCTOR(&status);
					}
			}
			ZEPHIR_INIT_NVAR(&_55$$9);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "returnedValue"), 1013, &returnedValue);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_read_property_cached(&_54$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (Z_TYPE_P(&_54$$9) != IS_NULL) {
				zephir_read_property_cached(&_63$$35, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_VAR(&_64$$35);
				ZVAL_STRING(&_64$$35, "micro:afterExecuteRoute");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_63$$35, "fire", &_zephir_call_cache[22], &_64$$35, this_ptr);
				zephir_check_call_status_or_jump(try_end_1);
			}
			zephir_read_property_cached(&_65$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "afterHandlers"), 1004, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CPY_WRT(&afterHandlers, &_65$$9);
			if (0) {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$true);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			} else {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$false);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
			}
			ZEPHIR_INIT_NVAR(&_66$$9);
			_67$$9 = zephir_foreach_init(&_66$$9, &afterHandlers, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			_69$$9 = zephir_foreach_cursor_at(&_66$$9, _67$$9, 0);
			while (1) {
				_68$$9 = zephir_foreach_next(&_66$$9, &_69$$9, 0, NULL);
				if (!_68$$9) {
					break;
				}
				ZEPHIR_INIT_NVAR(&after);
				ZVAL_COPY_DEREF(&after, _68$$9);
					_70$$36 = Z_TYPE_P(&after) == IS_OBJECT;
					if (_70$$36) {
						_70$$36 = zephir_instance_of_ev(&after, phalcon_mvc_micro_middlewareinterface_ce);
					}
					if (_70$$36) {
						ZEPHIR_CALL_METHOD_CACHED(&status, &after, "call", &_zephir_call_cache[23], this_ptr);
						zephir_check_call_status_or_jump(try_end_1);
					} else {
						if (UNEXPECTED(!(zephir_is_callable(&after)))) {
							ZEPHIR_INIT_NVAR(&_71$$39);
							object_init_ex(&_71$$39, phalcon_mvc_micro_exceptions_handlernotcallable_ce);
							zephir_constructor_start(&_71$$39);
							ZEPHIR_INIT_NVAR(&_72$$39);
							ZVAL_STRING(&_72$$39, "after");
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_71$$39, "__construct", &_zephir_call_cache[24], &_72$$39);
							zephir_check_call_status_or_jump(try_end_1);
							zephir_constructor_finish(&_71$$39);
							zephir_throw_exception_debug(&_71$$39, "phalcon/Mvc/Micro.zep", 611);
							goto try_end_1;

						}
						ZEPHIR_INIT_NVAR(&status);
						ZEPHIR_CALL_USER_FUNC(&status, &after);
						zephir_check_call_status_or_jump(try_end_1);
					}
					zephir_read_property_cached(&_73$$36, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					if (zephir_is_true(&_73$$36)) {
						break;
					}
			}
			ZEPHIR_INIT_NVAR(&_66$$9);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		} else {
			zephir_read_property_cached(&_74$$41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			if (Z_TYPE_P(&_74$$41) != IS_NULL) {
				zephir_read_property_cached(&_75$$42, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_INIT_VAR(&_77$$42);
				ZVAL_STRING(&_77$$42, "micro:beforeNotFound");
				ZEPHIR_CALL_METHOD_CACHED(&_76$$42, &_75$$42, "fire", &_zephir_call_cache[25], &_77$$42, this_ptr);
				zephir_check_call_status_or_jump(try_end_1);
				if (ZEPHIR_IS_FALSE_IDENTICAL(&_76$$42)) {
					RETURN_MM_BOOL(0);
				}
			}
			zephir_read_property_cached(&_78$$41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "notFoundHandler"), 1017, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CPY_WRT(&notFoundHandler, &_78$$41);
			if (UNEXPECTED(!(zephir_is_callable(&notFoundHandler)))) {
				ZEPHIR_INIT_VAR(&_79$$44);
				object_init_ex(&_79$$44, phalcon_mvc_micro_exceptions_notfoundhandlernotcallable_ce);
				zephir_constructor_start(&_79$$44);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_79$$44, "__construct", &_zephir_call_cache[26]);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_79$$44);
				zephir_throw_exception_debug(&_79$$44, "phalcon/Mvc/Micro.zep", 640);
				goto try_end_1;

			}
			ZEPHIR_INIT_NVAR(&returnedValue);
			ZEPHIR_CALL_USER_FUNC(&returnedValue, &notFoundHandler);
			zephir_check_call_status_or_jump(try_end_1);
		}
		zephir_read_property_cached(&_80$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		if (Z_TYPE_P(&_80$$4) != IS_NULL) {
			zephir_read_property_cached(&_81$$45, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_INIT_VAR(&_82$$45);
			ZVAL_STRING(&_82$$45, "micro:afterHandleRoute");
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_81$$45, "fire", &_zephir_call_cache[27], &_82$$45, this_ptr, &returnedValue);
			zephir_check_call_status_or_jump(try_end_1);
		}
		zephir_read_property_cached(&_83$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "finishHandlers"), 1008, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_CPY_WRT(&finishHandlers, &_83$$4);
		if (0) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$true);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, &__$false);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		}
		ZEPHIR_INIT_NVAR(&_14$$4);
		_84$$4 = zephir_foreach_init(&_14$$4, &finishHandlers, 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		_86$$4 = zephir_foreach_cursor_at(&_14$$4, _84$$4, 0);
		while (1) {
			_85$$4 = zephir_foreach_next(&_14$$4, &_86$$4, 0, NULL);
			if (!_85$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&finish);
			ZVAL_COPY_DEREF(&finish, _85$$4);
				_87$$46 = Z_TYPE_P(&finish) == IS_OBJECT;
				if (_87$$46) {
					_87$$46 = zephir_instance_of_ev(&finish, phalcon_mvc_micro_middlewareinterface_ce);
				}
				if (_87$$46) {
					ZEPHIR_CALL_METHOD_CACHED(&status, &finish, "call", &_zephir_call_cache[28], this_ptr);
					zephir_check_call_status_or_jump(try_end_1);
				} else {
					if (UNEXPECTED(!(zephir_is_callable(&finish)))) {
						ZEPHIR_INIT_NVAR(&_88$$49);
						object_init_ex(&_88$$49, phalcon_mvc_micro_exceptions_handlernotcallable_ce);
						zephir_constructor_start(&_88$$49);
						ZEPHIR_INIT_NVAR(&_89$$49);
						ZVAL_STRING(&_89$$49, "finish");
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_88$$49, "__construct", &_zephir_call_cache[29], &_89$$49);
						zephir_check_call_status_or_jump(try_end_1);
						zephir_constructor_finish(&_88$$49);
						zephir_throw_exception_debug(&_88$$49, "phalcon/Mvc/Micro.zep", 673);
						goto try_end_1;

					}
					ZEPHIR_INIT_NVAR(&_90$$48);
					zephir_create_array(&_90$$48, 1, 0);
					zephir_array_fast_append(&_90$$48, this_ptr);
					ZEPHIR_INIT_NVAR(&status);
					ZEPHIR_CALL_USER_FUNC_ARRAY(&status, &finish, &_90$$48);
					zephir_check_call_status_or_jump(try_end_1);
				}
				zephir_read_property_cached(&_91$$46, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "stopped"), 1016, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				if (zephir_is_true(&_91$$46)) {
					break;
				}
		}
		ZEPHIR_INIT_NVAR(&_14$$4);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_92);
		ZVAL_OBJ(&_92, EG(exception));
		Z_ADDREF_P(&_92);
		if (zephir_is_instance_of(&_92, SL("Throwable"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_92);
			zephir_read_property_cached(&_93$$51, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_93$$51) != IS_NULL) {
				zephir_read_property_cached(&_94$$52, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), 1014, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_95$$52);
				ZVAL_STRING(&_95$$52, "micro:beforeException");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_94$$52, "fire", &_zephir_call_cache[30], &_95$$52, this_ptr, &e);
				zephir_check_call_status();
			}
			zephir_read_property_cached(&_96$$51, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "errorHandler"), 1007, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_96$$51) != IS_NULL) {
				zephir_read_property_cached(&_97$$53, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "errorHandler"), 1007, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(zephir_is_callable(&_97$$53)))) {
					ZEPHIR_INIT_VAR(&_98$$54);
					object_init_ex(&_98$$54, phalcon_mvc_micro_exceptions_errorhandlernotcallable_ce);
					zephir_constructor_start(&_98$$54);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_98$$54, "__construct", &_zephir_call_cache[31]);
					zephir_check_call_status();
					zephir_constructor_finish(&_98$$54);
					zephir_throw_exception_debug(&_98$$54, "phalcon/Mvc/Micro.zep", 709);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&_99$$53);
				zephir_read_property_cached(&_99$$53, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "errorHandler"), 1007, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_100$$53);
				zephir_create_array(&_100$$53, 1, 0);
				zephir_array_fast_append(&_100$$53, &e);
				ZEPHIR_INIT_NVAR(&returnedValue);
				ZEPHIR_CALL_USER_FUNC_ARRAY(&returnedValue, &_99$$53, &_100$$53);
				zephir_check_call_status();
				if (Z_TYPE_P(&returnedValue) == IS_OBJECT) {
					if (!(zephir_instance_of_ev(&returnedValue, phalcon_http_responseinterface_ce))) {
						zephir_throw_exception_debug(&e, "phalcon/Mvc/Micro.zep", 722);
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					if (!ZEPHIR_IS_FALSE_IDENTICAL(&returnedValue)) {
						zephir_throw_exception_debug(&e, "phalcon/Mvc/Micro.zep", 726);
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				if (!ZEPHIR_IS_FALSE_IDENTICAL(&returnedValue)) {
					zephir_throw_exception_debug(&e, "phalcon/Mvc/Micro.zep", 731);
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "responseHandler"), 1018, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		zephir_read_property_cached(&_101$$62, this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "responseHandler"), 1018, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(zephir_is_callable(&_101$$62)))) {
			ZEPHIR_INIT_VAR(&_102$$63);
			object_init_ex(&_102$$63, phalcon_mvc_micro_exceptions_responsehandlernotcallable_ce);
			zephir_constructor_start(&_102$$63);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_102$$63, "__construct", &_zephir_call_cache[32]);
			zephir_check_call_status();
			zephir_constructor_finish(&_102$$63);
			zephir_throw_exception_debug(&_102$$63, "phalcon/Mvc/Micro.zep", 742);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_103$$62, this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "responseHandler"), 1018, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&returnedValue);
		ZEPHIR_CALL_USER_FUNC(&returnedValue, &_103$$62);
		zephir_check_call_status();
	} else {
		if (Z_TYPE_P(&returnedValue) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_105$$65);
			ZVAL_STRING(&_105$$65, "response");
			ZEPHIR_CALL_METHOD_CACHED(&_104$$65, &container, "getShared", &_zephir_call_cache[33], &_105$$65);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&response, &_104$$65);
			ZEPHIR_CALL_METHOD_CACHED(&_104$$65, &response, "isSent", &_zephir_call_cache[34]);
			zephir_check_call_status();
			if (!(zephir_is_true(&_104$$65))) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &response, "setContent", &_zephir_call_cache[35], &returnedValue);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(NULL, &response, "send", &_zephir_call_cache[36]);
				zephir_check_call_status();
			}
		}
		_106$$64 = Z_TYPE_P(&returnedValue) == IS_OBJECT;
		if (_106$$64) {
			_106$$64 = zephir_instance_of_ev(&returnedValue, phalcon_http_responseinterface_ce);
		}
		_107$$64 = _106$$64;
		if (_107$$64) {
			ZEPHIR_CALL_METHOD_CACHED(&_108$$64, &returnedValue, "isSent", &_zephir_call_cache[37]);
			zephir_check_call_status();
			_107$$64 = !zephir_is_true(&_108$$64);
		}
		if (_107$$64) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &returnedValue, "send", &_zephir_call_cache[38]);
			zephir_check_call_status();
		}
	}
	RETURN_CCTOR(&returnedValue);
}

/**
 * Checks if a service is registered in the DI
 */
PHP_METHOD(Phalcon_Mvc_Micro, hasService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval serviceName_zv, _0;
	zend_string *serviceName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&serviceName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(serviceName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&serviceName_zv);
	ZVAL_STR_COPY(&serviceName_zv, serviceName);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "has", &_zephir_call_cache[1], &serviceName_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is HEAD
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, head)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addHead");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Maps a route to a handler without any HTTP method constraint
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, map)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "add");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Mounts a collection of handlers
 */
PHP_METHOD(Phalcon_Mvc_Micro, mount)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zend_bool _9$$7, _10$$7;
	zephir_foreach_cursor _7;
	HashPosition _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *collection, collection_sub, mainHandler, handlers, lazyHandler, prefix, methods, pattern, subHandler, realHandler, prefixedPattern, route, handler, name, _2, _4, *_6, _0$$3, _1$$4, _3$$5, _8$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&collection_sub);
	ZVAL_UNDEF(&mainHandler);
	ZVAL_UNDEF(&handlers);
	ZVAL_UNDEF(&lazyHandler);
	ZVAL_UNDEF(&prefix);
	ZVAL_UNDEF(&methods);
	ZVAL_UNDEF(&pattern);
	ZVAL_UNDEF(&subHandler);
	ZVAL_UNDEF(&realHandler);
	ZVAL_UNDEF(&prefixedPattern);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&handler);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_8$$8);
	ZEND_TLS zephir_method_cache _zephir_call_cache[11];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(collection, phalcon_mvc_micro_collectioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	zephir_fetch_params(1, 1, 0, &collection);
	ZEPHIR_CALL_METHOD_CACHED(&mainHandler, collection, "getHandler", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&mainHandler))) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_micro_exceptions_missingcollectionmainhandler_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/Micro.zep", 815);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&handlers, collection, "getHandlers", &_zephir_call_cache[2]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&handlers))) {
		ZEPHIR_INIT_VAR(&_1$$4);
		object_init_ex(&_1$$4, phalcon_mvc_micro_exceptions_nohandlerstomount_ce);
		zephir_constructor_start(&_1$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$4);
		zephir_throw_exception_debug(&_1$$4, "phalcon/Mvc/Micro.zep", 821);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, collection, "isLazy", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (zephir_is_true(&_2)) {
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, phalcon_mvc_micro_lazyloader_ce);
		zephir_constructor_start(&_3$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[5], &mainHandler);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$5);
		ZEPHIR_CPY_WRT(&lazyHandler, &_3$$5);
		ZEPHIR_INIT_NVAR(&_3$$5);
	} else {
		ZEPHIR_CPY_WRT(&lazyHandler, &mainHandler);
	}
	ZEPHIR_CALL_METHOD_CACHED(&prefix, collection, "getPrefix", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	_5 = zephir_foreach_init(&_4, &handlers, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_foreach_cursor_at(&_4, _5, 0);
	while (1) {
		_6 = zephir_foreach_next(&_4, &_7, 0, NULL);
		if (!_6) {
			break;
		}
		ZEPHIR_INIT_NVAR(&handler);
		ZVAL_COPY_DEREF(&handler, _6);
			if (UNEXPECTED(Z_TYPE_P(&handler) != IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_8$$8);
				object_init_ex(&_8$$8, phalcon_mvc_micro_exceptions_invalidregisteredhandler_ce);
				zephir_constructor_start(&_8$$8);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$8, "__construct", &_zephir_call_cache[7]);
				zephir_check_call_status();
				zephir_constructor_finish(&_8$$8);
				zephir_throw_exception_debug(&_8$$8, "phalcon/Mvc/Micro.zep", 840);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&methods);
			zephir_array_fetch_long(&methods, &handler, 0, PH_NOISY, "phalcon/Mvc/Micro.zep", 843);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&pattern);
			zephir_array_fetch_long(&pattern, &handler, 1, PH_NOISY, "phalcon/Mvc/Micro.zep", 844);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&subHandler);
			zephir_array_fetch_long(&subHandler, &handler, 2, PH_NOISY, "phalcon/Mvc/Micro.zep", 845);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&name);
			zephir_array_fetch_long(&name, &handler, 3, PH_NOISY, "phalcon/Mvc/Micro.zep", 846);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&realHandler);
			zephir_create_array(&realHandler, 2, 0);
			zephir_array_fast_append(&realHandler, &lazyHandler);
			zephir_array_fast_append(&realHandler, &subHandler);
			if (!(ZEPHIR_IS_EMPTY(&prefix))) {
				if (ZEPHIR_IS_STRING_IDENTICAL(&pattern, "/")) {
					ZEPHIR_CPY_WRT(&prefixedPattern, &prefix);
				} else {
					ZEPHIR_INIT_NVAR(&prefixedPattern);
					ZEPHIR_CONCAT_VV(&prefixedPattern, &prefix, &pattern);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				ZEPHIR_CPY_WRT(&prefixedPattern, &pattern);
			}
			ZEPHIR_CALL_METHOD_CACHED(&route, this_ptr, "map", &_zephir_call_cache[8], &prefixedPattern, &realHandler);
			zephir_check_call_status();
			_9$$7 = Z_TYPE_P(&methods) == IS_STRING;
			if (_9$$7) {
				_9$$7 = !ZEPHIR_IS_STRING_IDENTICAL(&methods, "");
			}
			_10$$7 = _9$$7;
			if (!(_10$$7)) {
				_10$$7 = Z_TYPE_P(&methods) == IS_ARRAY;
			}
			if (_10$$7) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "via", &_zephir_call_cache[9], &methods);
				zephir_check_call_status();
			}
			if (Z_TYPE_P(&name) == IS_STRING) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &route, "setName", &_zephir_call_cache[10], &name);
				zephir_check_call_status();
			}
	}
	ZEPHIR_INIT_NVAR(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Sets a handler that will be called when the router does not match any of
 * the defined routes
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, notFound)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "notFoundHandler"), 1017, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Check if a service is registered in the internal services container using
 * the array syntax
 *
 * @param mixed offset
 */
PHP_METHOD(Phalcon_Mvc_Micro, offsetExists)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *offset, offset_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&offset_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(offset)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &offset);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "hasService", &_zephir_call_cache[0], offset);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Allows to obtain a shared service in the internal services container
 * using the array syntax
 *
 *```php
 * var_dump(
 *     $app["request"]
 * );
 *```
 *
 * @param mixed offset
 */
PHP_METHOD(Phalcon_Mvc_Micro, offsetGet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *offset, offset_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&offset_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(offset)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &offset);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getService", &_zephir_call_cache[0], offset);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Allows to register a shared service in the internal services container
 * using the array syntax
 *
 *```php
 *    $app["request"] = new \Phalcon\Http\Request();
 *```
 */
PHP_METHOD(Phalcon_Mvc_Micro, offsetSet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *offset, offset_sub, *value, value_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&offset_sub);
	ZVAL_UNDEF(&value_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(offset)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &offset, &value);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setService", &_zephir_call_cache[0], offset, value);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Removes a service from the internal services container using the array
 * syntax
 */
PHP_METHOD(Phalcon_Mvc_Micro, offsetUnset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *offset, offset_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&offset_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(offset)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &offset);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "remove", &_zephir_call_cache[1], offset);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is OPTIONS
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, options)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addOptions");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is PATCH
 *
 * @param callable $handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, patch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addPatch");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is POST
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, post)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addPost");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Maps a route to a handler that only matches if the HTTP method is PUT
 *
 * @param callable $handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, put)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval routePattern_zv, *handler, handler_sub, _0;
	zend_string *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handler = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "addPut");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "addRoute", &_zephir_call_cache[0], &_0, &routePattern_zv, handler);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets externally the handler that must be called by the matched route
 *
 * @param callable activeHandler
 *
 * @phpstan-return static
 */
PHP_METHOD(Phalcon_Mvc_Micro, setActiveHandler)
{
	zval *activeHandler, activeHandler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&activeHandler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(activeHandler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &activeHandler);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "activeHandler"), 1012, activeHandler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the DependencyInjector container
 */
PHP_METHOD(Phalcon_Mvc_Micro, setDI)
{
	zval *container, container_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, container);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Sets the events manager
 */
PHP_METHOD(Phalcon_Mvc_Micro, setEventsManager)
{
	zval *eventsManager, eventsManager_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&eventsManager_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(eventsManager, phalcon_events_managerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &eventsManager);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "eventsManager"), 1014, eventsManager);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Sets model binder
 *
 * ```php
 * $micro = new Micro($di);
 *
 * $micro->setModelBinder(
 *     new Binder(),
 *     'cache'
 * );
 * ```
 */
PHP_METHOD(Phalcon_Mvc_Micro, setModelBinder)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *modelBinder, modelBinder_sub, *cache = NULL, cache_sub, __$null, _0$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&modelBinder_sub);
	ZVAL_UNDEF(&cache_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(modelBinder, phalcon_mvc_model_binderinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(cache)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &modelBinder, &cache);
	if (!cache) {
		cache = &cache_sub;
		ZEPHIR_CPY_WRT(cache, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(cache);
	}
	if (Z_TYPE_P(cache) == IS_STRING) {
		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "getService", &_zephir_call_cache[0], cache);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(cache, &_0$$3);
	}
	_1 = Z_TYPE_P(cache) == IS_OBJECT;
	if (_1) {
		_1 = zephir_instance_of_ev(cache, phalcon_cache_adapter_adapterinterface_ce);
	}
	if (_1) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, modelBinder, "setCache", &_zephir_call_cache[1], cache);
		zephir_check_call_status();
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelBinder"), 1009, modelBinder);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Appends a custom 'response' handler to be called instead of the default
 * response handler
 *
 * @param callable handler
 */
PHP_METHOD(Phalcon_Mvc_Micro, setResponseHandler)
{
	zval *handler, handler_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handler);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "responseHandler"), 1018, handler);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets a service from the DI
 */
PHP_METHOD(Phalcon_Mvc_Micro, setService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool isShared = 0;
	zval serviceName_zv, *definition, definition_sub, *isShared_param = NULL, _0, _1;
	zend_string *serviceName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&serviceName_zv);
	ZVAL_UNDEF(&definition_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_STR(serviceName)
		Z_PARAM_ZVAL(definition)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(isShared)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	definition = ZEND_CALL_ARG(execute_data, 2);
	if (ZEND_NUM_ARGS() > 2) {
		isShared_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&serviceName_zv);
	ZVAL_STR_COPY(&serviceName_zv, serviceName);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "checkDiContainer", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (isShared) {
		ZVAL_BOOL(&_1, 1);
	} else {
		ZVAL_BOOL(&_1, 0);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "set", &_zephir_call_cache[1], &serviceName_zv, definition, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Stops the middleware execution avoiding than other middlewares be
 * executed
 */
PHP_METHOD(Phalcon_Mvc_Micro, stop)
{
	zval __$true, __$false;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	if (1) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "stopped"), 1016, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "stopped"), 1016, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
}

/**
 * Helper method to route an action
 *
 * @param string         method
 * @param string         routePattern
 * @param array|callable handler
 *
 * @return RouteInterface
 */
PHP_METHOD(Phalcon_Mvc_Micro, addRoute)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval method_zv, routePattern_zv, *handler, handler_sub, router, route, _0;
	zend_string *method = NULL, *routePattern = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&method_zv);
	ZVAL_UNDEF(&routePattern_zv);
	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&router);
	ZVAL_UNDEF(&route);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(method)
		Z_PARAM_STR(routePattern)
		Z_PARAM_ZVAL(handler)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	handler = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&method_zv);
	ZVAL_STR_COPY(&method_zv, method);
	zephir_memory_observe(&routePattern_zv);
	ZVAL_STR_COPY(&routePattern_zv, routePattern);
	ZEPHIR_CALL_METHOD_CACHED(&router, this_ptr, "getRouter", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_ZVAL(&route, &router, &method_zv, NULL, 0, &routePattern_zv);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, &route, "getRouteId", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "handlers"), 1015, &_0, handler);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&route);
}

/**
 * @return void
 */
PHP_METHOD(Phalcon_Mvc_Micro, checkDiContainer)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_di_factorydefault_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1011, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

