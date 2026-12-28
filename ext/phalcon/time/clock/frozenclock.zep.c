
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
#include "ext/date/php_date.h"
#include "kernel/fcall.h"
#include "kernel/exception.h"
#include "kernel/operators.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by lcobucci/clock
 *
 * @link    https://github.com/lcobucci/clock
 * @license https://github.com/lcobucci/clock/blob/3.7.x/LICENSE
 */
ZEPHIR_INIT_CLASS(Phalcon_Time_Clock_FrozenClock)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Time\\Clock, FrozenClock, phalcon, time_clock_frozenclock, phalcon_time_clock_frozenclock_method_entry, ZEND_ACC_FINAL_CLASS);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_time_clock_frozenclock_ce, SL("now"), &_zc0, ZEND_ACC_PRIVATE, 0, SL("DateTimeImmutable"));
	}

	zend_class_implements(phalcon_time_clock_frozenclock_ce, 1, phalcon_time_clock_clockinterface_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Time_Clock_FrozenClock, __construct)
{
	zval *now, now_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&now_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(now, php_date_get_immutable_ce())
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &now);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "now"), 1401, now);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Return a new object of now with the current timezone
 */
PHP_METHOD(Phalcon_Time_Clock_FrozenClock, fromSystemTimezone)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	object_init_ex(return_value, phalcon_time_clock_frozenclock_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, php_date_get_immutable_ce());
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, php_date_get_timezone_ce());
	zephir_constructor_start(&_1);
	ZEPHIR_CALL_FUNCTION(&_2, "date_default_timezone_get", NULL, 78);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "now");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[1], &_3, &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[2], &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Return a new object of now with UTC
 */
PHP_METHOD(Phalcon_Time_Clock_FrozenClock, fromUTC)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	object_init_ex(return_value, phalcon_time_clock_frozenclock_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, php_date_get_immutable_ce());
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, php_date_get_timezone_ce());
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "UTC");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "now");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[1], &_2, &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[2], &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Mutates the clock to a new value. All consumers receive the same modification
 *
 * @throws InvalidModifier
 */
PHP_METHOD(Phalcon_Time_Clock_FrozenClock, adjust)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval modifier_zv, ex, modified, _1, _0$$3, _2$$4, _3$$6;
	zend_string *modifier = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&modifier_zv);
	ZVAL_UNDEF(&ex);
	ZVAL_UNDEF(&modified);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(modifier)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&modifier_zv);
	ZVAL_STR_COPY(&modifier_zv, modifier);
	/* try_start_1: */

		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "now"), 1401, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_CALL_METHOD_CACHED(&modified, &_0$$3, "modify", &_zephir_call_cache[0], &modifier_zv);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Throwable"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&ex, &_1);
			ZEPHIR_INIT_VAR(&_2$$4);
			object_init_ex(&_2$$4, phalcon_time_clock_exceptions_invalidmodifier_ce);
			zephir_constructor_start(&_2$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[1], &modifier_zv, &ex);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$4);
			zephir_throw_exception_debug(&_2$$4, "phalcon/Time/Clock/FrozenClock.zep", 67);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&modified))) {
		ZEPHIR_INIT_VAR(&_3$$6);
		object_init_ex(&_3$$6, phalcon_time_clock_exceptions_invalidmodifier_ce);
		zephir_constructor_start(&_3$$6);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$6, "__construct", &_zephir_call_cache[2], &modifier_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$6);
		zephir_throw_exception_debug(&_3$$6, "phalcon/Time/Clock/FrozenClock.zep", 71);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "now"), 1401, &modified);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Return the current clock
 */
PHP_METHOD(Phalcon_Time_Clock_FrozenClock, now)
{

	RETURN_MEMBER(getThis(), "now");
}

/**
 * Sets the clock to a new value. All consumers receive the same modification
 */
PHP_METHOD(Phalcon_Time_Clock_FrozenClock, set)
{
	zval *now, now_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&now_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(now, php_date_get_immutable_ce())
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &now);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "now"), 1401, now);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

