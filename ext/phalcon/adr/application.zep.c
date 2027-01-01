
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
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/iterator.h"
#include "Zend/zend_closures.h"
#include "kernel/exception.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Based on the Action Domain Responder pattern
 * @link    https://pmjones.io/adr/
 */
/**
 * ADR composition root. Owns (or accepts) a container, exposes a small
 * registration surface that hides the container's definition API, configures
 * the convention router, and handles the request through the ADR flow.
 *
 * When no container is supplied one is created with the ADR defaults
 * (`AdrProvider`) registered. Type-hinted dependencies autowire; only scalar
 * parameters need to be declared via `define()`.
 *
 * @phpstan-import-type adr_definition_params from ADRTypes
 * @phpstan-import-type adr_middleware_map from ADRTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Application)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR, Application, phalcon, adr_application, phalcon_adr_application_method_entry, ZEND_ACC_FINAL_CLASS);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_adr_application_ce, SL("actionDirectory"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_adr_application_ce, SL("baseNamespace"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_application_ce, SL("container"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Container\\Container"));
	}

	/**
	 * @phpstan-var adr_middleware_map
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_adr_application_ce, SL("middlewareMap"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_adr_application_ce, SL("wordSeparator"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	zend_class_implements(phalcon_adr_application_ce, 1, phalcon_contracts_adr_application_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_ADR_Application, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *container = NULL, container_sub, __$null, _0$$3, _1$$3, _2$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(container, phalcon_container_container_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &container);
	if (!container) {
		container = &container_sub;
		ZEPHIR_CPY_WRT(container, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(container);
	}
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_container_containerfactory_ce);
		if (zephir_has_constructor(&_0$$3)) {
			zephir_constructor_start(&_0$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_0$$3);
		}

		ZEPHIR_RESOLVE_METHOD_CACHED(&_0$$3, "addProvider", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_adr_container_adrprovider_ce);
		if (zephir_has_constructor(&_2$$3)) {
			zephir_constructor_start(&_2$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$3);
		}

		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &_0$$3, "addProvider", &_zephir_call_cache[1], &_2$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(container, &_1$$3, "newContainer", &_zephir_call_cache[3]);
		zephir_check_call_status();
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, container);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Bind an interface to a concrete class.
 */
PHP_METHOD(Phalcon_ADR_Application, bind)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval interfaceName_zv, concrete_zv, _0;
	zend_string *interfaceName = NULL, *concrete = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&interfaceName_zv);
	ZVAL_UNDEF(&concrete_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(interfaceName)
		Z_PARAM_STR(concrete)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&interfaceName_zv);
	ZVAL_STR_COPY(&interfaceName_zv, interfaceName);
	zephir_memory_observe(&concrete_zv);
	ZVAL_STR_COPY(&concrete_zv, concrete);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "bind", &_zephir_call_cache[0], &interfaceName_zv, &concrete_zv);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Register a class together with explicit values for its constructor
 * parameters. Type-hinted dependencies autowire; only the supplied
 * (usually scalar) parameters are declared. Lazy values (e.g.
 * `new Phalcon\Container\Resolver\Lazy\Env(...)`) may be passed as values.
 *
 * @phpstan-param adr_definition_params $parameters
 */
PHP_METHOD(Phalcon_ADR_Application, define)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval parameters;
	zval className_zv, *parameters_param = NULL, definition, param, value, _0, _1, *_3, _4;
	zend_string *className = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&param);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&parameters);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(className)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(parameters, parameters_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		parameters_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&className_zv);
	ZVAL_STR_COPY(&className_zv, className);
	if (!parameters_param) {
		ZEPHIR_INIT_VAR(&parameters);
		array_init(&parameters);
	} else {
		zephir_get_arrval(&parameters, parameters_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&definition, &_0, "set", &_zephir_call_cache[0], &className_zv, &className_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &parameters, 0);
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
		ZEPHIR_INIT_NVAR(&param);
		ZVAL_COPY_VALUE(&param, &_4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &definition, "setArgument", &_zephir_call_cache[1], &param, &value);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Register a post-build extender (decorator) for a service.
 */
PHP_METHOD(Phalcon_ADR_Application, extend)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, *extender, extender_sub, _0;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&extender_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_OBJECT_OF_CLASS(extender, zend_ce_closure)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	extender = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "extend", &_zephir_call_cache[0], &name_zv, extender);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Register a factory closure for a service.
 */
PHP_METHOD(Phalcon_ADR_Application, factory)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, *factory, factory_sub, _0;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&factory_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_OBJECT_OF_CLASS(factory, zend_ce_closure)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	factory = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "set", &_zephir_call_cache[0], &name_zv, factory);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Returns the underlying container for definition-level access.
 */
PHP_METHOD(Phalcon_ADR_Application, getContainer)
{

	RETURN_MEMBER(getThis(), "container");
}

/**
 * Routes the request, writes the matched attributes onto it, dispatches
 * the Action and returns the response. A single try/catch routes any error
 * through the error responder; if that itself fails, a bare 500 is returned
 * so nothing escapes uncaught.
 */
PHP_METHOD(Phalcon_ADR_Application, handle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[39];
	zephir_foreach_cursor _20$$7;
	HashPosition _17$$7;
	zend_bool _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *request, request_sub, attributes, dispatcher, events, exception, key, match, response, router, value, _0, _1, _2, _6, _8, _10, _32, _3$$3, _5$$4, _7$$5, _9$$6, _11$$8, _12$$7, _13$$7, _14$$7, _15$$7, _16$$7, *_18$$7, _19$$7, _22$$7, _23$$7, _21$$9, _24$$11, _25$$11, _26$$11, _27$$10, _28$$10, _29$$12, _30$$12, _31$$12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&request_sub);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&dispatcher);
	ZVAL_UNDEF(&events);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&match);
	ZVAL_UNDEF(&response);
	ZVAL_UNDEF(&router);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_22$$7);
	ZVAL_UNDEF(&_23$$7);
	ZVAL_UNDEF(&_21$$9);
	ZVAL_UNDEF(&_24$$11);
	ZVAL_UNDEF(&_25$$11);
	ZVAL_UNDEF(&_26$$11);
	ZVAL_UNDEF(&_27$$10);
	ZVAL_UNDEF(&_28$$10);
	ZVAL_UNDEF(&_29$$12);
	ZVAL_UNDEF(&_30$$12);
	ZVAL_UNDEF(&_31$$12);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[28];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request, phalcon_contracts_http_attributerequest_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 39, __func__);
	zephir_fetch_params(1, 1, 0, &request);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "get", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "Phalcon\\Contracts\\ADR\\Router\\Router");
	ZEPHIR_CALL_METHOD_CACHED(&router, &_0, "get", &_zephir_call_cache[0], &_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "get", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "Phalcon\\Contracts\\ADR\\Dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(&dispatcher, &_0, "get", &_zephir_call_cache[1], &_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "get", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "Phalcon\\Contracts\\Events\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(&events, &_0, "get", &_zephir_call_cache[2], &_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "baseNamespace"), 349, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_STRING_IDENTICAL(&_2, "")) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&router, "setBaseNamespace", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_read_property_cached(&_3$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "baseNamespace"), 349, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &router, "setBaseNamespace", &_zephir_call_cache[3], &_3$$3);
		zephir_check_call_status();
	}
	_4 = zephir_isempty_property_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "middlewareMap"), 350);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_4)) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&router, "setMiddlewareMap", &_zephir_call_cache[4]);
		zephir_check_call_status();
		zephir_read_property_cached(&_5$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "middlewareMap"), 350, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &router, "setMiddlewareMap", &_zephir_call_cache[4], &_5$$4);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "actionDirectory"), 351, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_STRING_IDENTICAL(&_6, "")) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&router, "setActionDirectory", &_zephir_call_cache[5]);
		zephir_check_call_status();
		zephir_read_property_cached(&_7$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "actionDirectory"), 351, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &router, "setActionDirectory", &_zephir_call_cache[5], &_7$$5);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "wordSeparator"), 352, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_STRING_IDENTICAL(&_8, "")) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&router, "setWordSeparator", &_zephir_call_cache[6]);
		zephir_check_call_status();
		zephir_read_property_cached(&_9$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "wordSeparator"), 352, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &router, "setWordSeparator", &_zephir_call_cache[6], &_9$$6);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_10, request, "getAttributes", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_10, "clear", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&events, "fire", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "application:beforeHandle");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &events, "fire", &_zephir_call_cache[9], &_1, this_ptr, request);
	zephir_check_call_status();

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(&match, &router, "match", &_zephir_call_cache[10], request);
		zephir_check_call_status_or_jump(try_end_1);
		if (Z_TYPE_P(&match) == IS_NULL) {
			ZEPHIR_INIT_VAR(&_11$$8);
			object_init_ex(&_11$$8, phalcon_adr_exceptions_routenotfound_ce);
			zephir_constructor_start(&_11$$8);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$8, "__construct", &_zephir_call_cache[11]);
			zephir_check_call_status_or_jump(try_end_1);
			zephir_constructor_finish(&_11$$8);
			zephir_throw_exception_debug(&_11$$8, "phalcon/ADR/Application.zep", 169);
			goto try_end_1;

		}
		zephir_memory_observe(&_12$$7);
		zephir_read_property_cached(&_12$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(&_12$$7, "get", &_zephir_call_cache[12]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_INIT_VAR(&_14$$7);
		ZVAL_STRING(&_14$$7, "Phalcon\\Contracts\\ADR\\Router\\AttributeFilter");
		ZEPHIR_CALL_METHOD_CACHED(&_13$$7, &_12$$7, "get", &_zephir_call_cache[12], &_14$$7);
		ZEPHIR_INIT_NVAR(&_12$$7);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_RESOLVE_METHOD_CACHED(&_13$$7, "filter", &_zephir_call_cache[13]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_15$$7, &match, "getAction", &_zephir_call_cache[14]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_16$$7, &match, "getAttributes", &_zephir_call_cache[15]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&attributes, &_13$$7, "filter", &_zephir_call_cache[13], &_15$$7, &_16$$7);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_INIT_NVAR(&_14$$7);
		_17$$7 = zephir_foreach_init(&_14$$7, &attributes, 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		_20$$7 = zephir_foreach_cursor_at(&_14$$7, _17$$7, 0);
		while (1) {
			_18$$7 = zephir_foreach_next(&_14$$7, &_20$$7, 0, &_19$$7);
			if (!_18$$7) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _18$$7);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_19$$7);
				ZEPHIR_CALL_METHOD_CACHED(&_21$$9, request, "getAttributes", &_zephir_call_cache[16]);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$9, "set", &_zephir_call_cache[17], &key, &value);
				zephir_check_call_status_or_jump(try_end_1);
		}
		ZEPHIR_INIT_NVAR(&_14$$7);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(&dispatcher, "dispatch", &_zephir_call_cache[18]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_22$$7, &match, "getAction", &_zephir_call_cache[19]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_23$$7, &match, "getMiddleware", &_zephir_call_cache[20]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&response, &dispatcher, "dispatch", &_zephir_call_cache[18], &_22$$7, request, &_23$$7);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Throwable"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&exception, &_1);

			/* try_start_2: */

				zephir_memory_observe(&_24$$11);
				zephir_read_property_cached(&_24$$11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_2;
				}
				ZEPHIR_RESOLVE_METHOD_CACHED(&_24$$11, "get", &_zephir_call_cache[21]);
				zephir_check_call_status_or_jump(try_end_2);
				ZEPHIR_INIT_VAR(&_26$$11);
				ZVAL_STRING(&_26$$11, "Phalcon\\ADR\\ErrorResponder");
				ZEPHIR_CALL_METHOD_CACHED(&_25$$11, &_24$$11, "get", &_zephir_call_cache[21], &_26$$11);
				ZEPHIR_INIT_NVAR(&_24$$11);
				zephir_check_call_status_or_jump(try_end_2);
				ZEPHIR_RESOLVE_METHOD_CACHED(&_25$$11, "handle", &_zephir_call_cache[22]);
				zephir_check_call_status_or_jump(try_end_2);
				ZEPHIR_INIT_NVAR(&_26$$11);
				object_init_ex(&_26$$11, phalcon_http_response_ce);
				zephir_constructor_start(&_26$$11);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_26$$11, "__construct", &_zephir_call_cache[23]);
				zephir_check_call_status_or_jump(try_end_2);
				zephir_constructor_finish(&_26$$11);
				ZEPHIR_CALL_METHOD_CACHED(&response, &_25$$11, "handle", &_zephir_call_cache[22], request, &_26$$11, &exception);
				zephir_check_call_status_or_jump(try_end_2);

			try_end_2:

			if (EG(exception)) {
				ZEPHIR_INIT_VAR(&_27$$10);
				ZVAL_OBJ(&_27$$10, EG(exception));
				Z_ADDREF_P(&_27$$10);
				ZEPHIR_INIT_VAR(&_28$$10);
				if (zephir_is_instance_of(&_27$$10, SL("Throwable"))) {
					zend_clear_exception();
					ZEPHIR_CPY_WRT(&_28$$10, &_27$$10);
					ZEPHIR_INIT_VAR(&_29$$12);
					object_init_ex(&_29$$12, phalcon_http_response_ce);
					zephir_constructor_start(&_29$$12);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_29$$12, "__construct", &_zephir_call_cache[24]);
					zephir_check_call_status();
					zephir_constructor_finish(&_29$$12);
					ZEPHIR_CPY_WRT(&response, &_29$$12);
					ZEPHIR_INIT_NVAR(&_29$$12);
					ZVAL_LONG(&_31$$12, 500);
					ZEPHIR_CALL_METHOD_CACHED(&_30$$12, &response, "setStatusCode", &_zephir_call_cache[25], &_31$$12);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_29$$12);
					ZVAL_STRING(&_29$$12, "Internal Server Error");
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_30$$12, "setContent", &_zephir_call_cache[26], &_29$$12);
					zephir_check_call_status();
				} else {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&events, "fire", &_zephir_call_cache[27]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_32);
	ZVAL_STRING(&_32, "application:afterHandle");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &events, "fire", &_zephir_call_cache[27], &_32, this_ptr, &response);
	zephir_check_call_status();
	RETURN_CCTOR(&response);
}

/**
 * Attach a guard (middleware) to every Action under a namespace prefix.
 */
PHP_METHOD(Phalcon_ADR_Application, secureWith)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval guard_zv, prefix_zv, list, _0, _2$$3;
	zend_string *guard = NULL, *prefix = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&guard_zv);
	ZVAL_UNDEF(&prefix_zv);
	ZVAL_UNDEF(&list);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(guard)
		Z_PARAM_STR(prefix)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&guard_zv);
	ZVAL_STR_COPY(&guard_zv, guard);
	zephir_memory_observe(&prefix_zv);
	ZVAL_STR_COPY(&prefix_zv, prefix);
	ZEPHIR_INIT_VAR(&list);
	array_init(&list);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "middlewareMap"), 350, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&_0, &prefix_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "middlewareMap"), 350, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&list);
		zephir_array_fetch(&list, &_2$$3, &prefix_zv, PH_NOISY, "phalcon/ADR/Application.zep", 212);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_array_append(&list, &guard_zv, PH_SEPARATE, "phalcon/ADR/Application.zep", 215);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "middlewareMap"), 350, &prefix_zv, &list);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Register a service with a raw definition (class-string, closure or value).
 */
PHP_METHOD(Phalcon_ADR_Application, set)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, *definition, definition_sub, _0;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(definition)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	definition = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 348, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "set", &_zephir_call_cache[0], &name_zv, definition);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Set the filesystem root that backs the base namespace.
 */
PHP_METHOD(Phalcon_ADR_Application, setActionDirectory)
{
	zval actionDirectory_zv;
	zend_string *actionDirectory = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&actionDirectory_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(actionDirectory)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&actionDirectory_zv, actionDirectory);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "actionDirectory"), 351, &actionDirectory_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Set the base namespace the convention router derives Actions from.
 */
PHP_METHOD(Phalcon_ADR_Application, setBaseNamespace)
{
	zval baseNamespace_zv;
	zend_string *baseNamespace = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&baseNamespace_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(baseNamespace)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&baseNamespace_zv, baseNamespace);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "baseNamespace"), 349, &baseNamespace_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Set the single delimiter between words in a path segment.
 */
PHP_METHOD(Phalcon_ADR_Application, setWordSeparator)
{
	zval wordSeparator_zv;
	zend_string *wordSeparator = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&wordSeparator_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(wordSeparator)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&wordSeparator_zv, wordSeparator);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "wordSeparator"), 352, &wordSeparator_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

