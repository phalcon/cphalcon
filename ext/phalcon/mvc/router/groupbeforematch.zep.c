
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * The before-match condition of a route that is in a group with its own
 * condition. Both conditions must accept the request.
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Router_GroupBeforeMatch)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Router, GroupBeforeMatch, phalcon, mvc_router_groupbeforematch, phalcon_mvc_router_groupbeforematch_method_entry, ZEND_ACC_FINAL_CLASS);

	/**
	 * @var mixed
	 */
	zend_declare_property_null(phalcon_mvc_router_groupbeforematch_ce, SL("group"), ZEND_ACC_PRIVATE);
	/**
	 * @var mixed
	 */
	zend_declare_property_null(phalcon_mvc_router_groupbeforematch_ce, SL("route"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

/**
 * @param mixed group The condition of the group
 * @param mixed route The condition of the route
 */
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, __construct)
{
	zval *group, group_sub, *route, route_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&group_sub);
	ZVAL_UNDEF(&route_sub);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(group)
		Z_PARAM_ZVAL(route)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(2, 0, &group, &route);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "group"), 1172, group);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "route"), 1173, route);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @throws BeforeMatchNotCallable
 */
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval uri_zv, *route, route_sub, *router, router_sub, beforeMatch, conditions, _0, _1, *_3, _5$$4, _6$$3;
	zend_string *uri = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_zv);
	ZVAL_UNDEF(&route_sub);
	ZVAL_UNDEF(&router_sub);
	ZVAL_UNDEF(&beforeMatch);
	ZVAL_UNDEF(&conditions);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(uri)
		Z_PARAM_OBJECT_OF_CLASS(route, phalcon_mvc_router_routeinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(router, phalcon_mvc_routerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	route = ZEND_CALL_ARG(execute_data, 2);
	router = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	ZEPHIR_INIT_VAR(&conditions);
	zephir_create_array(&conditions, 2, 0);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "group"), 1172, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&conditions, &_0);
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "route"), 1173, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&conditions, &_0);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &conditions, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&beforeMatch);
		ZVAL_COPY_DEREF(&beforeMatch, _3);
			if (UNEXPECTED(!(zephir_is_callable(&beforeMatch)))) {
				ZEPHIR_INIT_NVAR(&_5$$4);
				object_init_ex(&_5$$4, phalcon_mvc_router_exceptions_beforematchnotcallable_ce);
				zephir_constructor_start(&_5$$4);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$4, "__construct", &_zephir_call_cache[0]);
				zephir_check_call_status();
				zephir_constructor_finish(&_5$$4);
				zephir_throw_exception_debug(&_5$$4, "phalcon/Mvc/Router/GroupBeforeMatch.zep", 53);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_ZVAL_FUNCTION(&_6$$3, &beforeMatch, NULL, 0, &uri_zv, route, router);
			zephir_check_call_status();
			if (!(zephir_is_true(&_6$$3))) {
				RETURN_MM_BOOL(0);
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * The router writes its cache file with `var_export()`
 *
 * @phpstan-param array{group: mixed, route: mixed} $data
 */
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, __set_state)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, _0, _1;
	zval data;

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &data_param);
	zephir_get_arrval(&data, data_param);
	object_init_ex(return_value, phalcon_mvc_router_groupbeforematch_ce);
	zephir_constructor_start(return_value);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &data, ZEPHIR_INTERNED(_zephir_interned[0], "group"), PH_NOISY, "phalcon/Mvc/Router/GroupBeforeMatch.zep", 71);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &data, ZEPHIR_INTERNED(_zephir_interned[1], "route"), PH_NOISY, "phalcon/Mvc/Router/GroupBeforeMatch.zep", 71);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0], &_0, &_1);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Returns the condition of the route
 */
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, getRouteCondition)
{

	RETURN_MEMBER(getThis(), "route");
}

/**
 * Checks if one of the conditions is a closure. A closure cannot be cached.
 */
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, hasClosure)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _1;
	zval _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "group"), 1172, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_is_instance_of(&_0, SL("Closure"));
	if (!(_1)) {
		zephir_memory_observe(&_2);
		zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "route"), 1173, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = zephir_is_instance_of(&_2, SL("Closure"));
	}
	RETURN_MM_BOOL(_1);
}

