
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/iterator.h"
#include "kernel/main.h"
#include "kernel/array.h"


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
 * Composes guards (authentication) and access gates (authorization)
 * behind a single facade. Guard-specific behavior is reached through
 * Manager::guard(); callers narrow with instanceof against the
 * relevant capability interface (GuardStateful, BasicAuth, etc.).
 *
 * @phpstan-import-type auth_credentials from AuthTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Auth_Manager)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Auth, Manager, phalcon, auth_manager, phalcon_auth_manager_method_entry, 0);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_auth_manager_ce, SL("accessFactory"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Auth\\Access\\AccessLocator"));
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_auth_manager_ce, SL("activeAccess"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Contracts\\Auth\\Access\\Access"));
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_auth_manager_ce, SL("defaultGuard"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Contracts\\Auth\\Guard\\Guard"));
	}

	/**
	 * @var array<string, Guard>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_auth_manager_ce, SL("guards"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_auth_manager_ce, 1, phalcon_contracts_auth_manager_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Auth_Manager, __construct)
{
	zval *accessFactory, accessFactory_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&accessFactory_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(accessFactory, phalcon_auth_access_accesslocator_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &accessFactory);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "accessFactory"), 485, accessFactory);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, access)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval accessName_zv, _0, _1, _3, _4, _5, _6, _7, _8, _2$$3;
	zend_string *accessName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&accessName_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(accessName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_memory_observe(&accessName_zv);
	ZVAL_STR_COPY(&accessName_zv, accessName);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "accessFactory"), 485, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "has", &_zephir_call_cache[0], &accessName_zv);
	zephir_check_call_status();
	if (!zephir_is_true(&_1)) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_auth_exceptions_accessnotregistered_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[1], &accessName_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Auth/Manager.zep", 60);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "accessFactory"), 485, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_4, &_3, "newInstance", &_zephir_call_cache[2], &accessName_zv);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeAccess"), 486, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeAccess"), 486, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_6);
	array_init(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_5, "setExceptActions", &_zephir_call_cache[3], &_6);
	zephir_check_call_status();
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "activeAccess"), 486, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_8);
	array_init(&_8);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_7, "setOnlyActions", &_zephir_call_cache[4], &_8);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * @phpstan-param array<string, class-string<Access>> $accessList
 */
PHP_METHOD(Phalcon_Auth_Manager, addAccessList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *accessList_param = NULL, className, name, _0, *_2, _3, _5$$3;
	zval accessList;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&accessList);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(accessList, accessList_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &accessList_param);
	zephir_get_arrval(&accessList, accessList_param);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &accessList, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_4, 0, &_3);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&className);
		ZVAL_COPY_DEREF(&className, _2);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_3);
			zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "accessFactory"), 485, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$3, "register", &_zephir_call_cache[0], &name, &className);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

PHP_METHOD(Phalcon_Auth_Manager, addGuard)
{
	zend_bool isDefault = 0;
	zval nameGuard_zv, *guard, guard_sub, *isDefault_param = NULL;
	zend_string *nameGuard = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&nameGuard_zv);
	ZVAL_UNDEF(&guard_sub);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_STR(nameGuard)
		Z_PARAM_OBJECT_OF_CLASS(guard, phalcon_contracts_auth_guard_guard_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(isDefault)
	ZEND_PARSE_PARAMETERS_END();
	guard = ZEND_CALL_ARG(execute_data, 2);
	if (ZEND_NUM_ARGS() > 2) {
		isDefault_param = ZEND_CALL_ARG(execute_data, 3);
	}
	ZVAL_STR(&nameGuard_zv, nameGuard);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "guards"), 487, &nameGuard_zv, guard);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	if (isDefault) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "defaultGuard"), 488, guard);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	RETURN_THISW();
}

/**
 * @phpstan-param auth_credentials $credentials
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, attempt)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool remember = 0;
	zval *credentials_param = NULL, *remember_param = NULL, _0, _1;
	zval credentials;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&credentials);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(credentials, credentials_param)
		Z_PARAM_BOOL(remember)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &credentials_param, &remember_param);
	if (!credentials_param) {
		ZEPHIR_INIT_VAR(&credentials);
		array_init(&credentials);
	} else {
		zephir_get_arrval(&credentials, credentials_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "requireStatefulGuard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (remember) {
		ZVAL_BOOL(&_1, 1);
	} else {
		ZVAL_BOOL(&_1, 0);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "attempt", &_zephir_call_cache[1], &credentials, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Auth_Manager, check)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "guard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "check", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, except)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval actions, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&actions);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	ZEPHIR_INIT_VAR(&actions);
	zephir_get_args_from(&actions, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "requireActiveAccess", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "setExceptActions", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_1, "array_values", NULL, 18, &actions);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setExceptActions", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	RETURN_THIS();
}

PHP_METHOD(Phalcon_Auth_Manager, getAccess)
{

	RETURN_MEMBER(getThis(), "activeAccess");
}

/**
 * @return array<string, class-string<Access>>
 */
PHP_METHOD(Phalcon_Auth_Manager, getAccessList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "accessFactory"), 485, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getAll", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Auth_Manager, getDefaultGuard)
{

	RETURN_MEMBER(getThis(), "defaultGuard");
}

/**
 * @return array<string, Guard>
 */
PHP_METHOD(Phalcon_Auth_Manager, getGuards)
{

	RETURN_MEMBER_TYPED(getThis(), "guards", IS_ARRAY);
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, guard)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, _0$$3, _1$$4, _2, _5, _6, _4$$5;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_4$$5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	if (!name) {
		ZVAL_NULL(&name_zv);
	} else {
		zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	}
	if (Z_TYPE_P(&name_zv) == IS_NULL) {
		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultGuard"), 488, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_0$$3) == IS_NULL) {
			ZEPHIR_INIT_VAR(&_1$$4);
			object_init_ex(&_1$$4, phalcon_auth_exceptions_defaultguardnotregistered_ce);
			zephir_constructor_start(&_1$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_1$$4);
			zephir_throw_exception_debug(&_1$$4, "phalcon/Auth/Manager.zep", 161);
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_MEMBER(getThis(), "defaultGuard");
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "guards"), 487, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value(&_2, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_3)) {
		ZEPHIR_INIT_VAR(&_4$$5);
		object_init_ex(&_4$$5, phalcon_auth_exceptions_guardnotdefined_ce);
		zephir_constructor_start(&_4$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$5, "__construct", &_zephir_call_cache[1], &name_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$5);
		zephir_throw_exception_debug(&_4$$5, "phalcon/Auth/Manager.zep", 168);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "guards"), 487, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch(&_6, &_5, &name_zv, PH_NOISY, "phalcon/Auth/Manager.zep", 171);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_6);
}

PHP_METHOD(Phalcon_Auth_Manager, id)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "guard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "id", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Auth_Manager, logout)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "requireStatefulGuard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "logout", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, only)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval actions, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&actions);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, -1)
	ZEND_PARSE_PARAMETERS_END();
	if (UNEXPECTED(!zephir_verify_variadic_args(0, IS_UNDEF))) {
		RETURN_THROWS();
	}
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	ZEPHIR_INIT_VAR(&actions);
	zephir_get_args_from(&actions, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "requireActiveAccess", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "setOnlyActions", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_1, "array_values", NULL, 18, &actions);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setOnlyActions", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	RETURN_THIS();
}

PHP_METHOD(Phalcon_Auth_Manager, setAccess)
{
	zval *access, access_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&access_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(access, phalcon_contracts_auth_access_access_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &access);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "activeAccess"), 486, access);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

PHP_METHOD(Phalcon_Auth_Manager, setDefaultGuard)
{
	zval *guard, guard_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&guard_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(guard, phalcon_contracts_auth_guard_guard_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &guard);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "defaultGuard"), 488, guard);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

PHP_METHOD(Phalcon_Auth_Manager, user)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "guard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "user", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @phpstan-param auth_credentials $credentials
 */
PHP_METHOD(Phalcon_Auth_Manager, validate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *credentials_param = NULL, _0;
	zval credentials;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&credentials);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(credentials, credentials_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 0, 1, &credentials_param);
	if (!credentials_param) {
		ZEPHIR_INIT_VAR(&credentials);
		array_init(&credentials);
	} else {
		zephir_get_arrval(&credentials, credentials_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "guard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "validate", &_zephir_call_cache[1], &credentials);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, requireActiveAccess)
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

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "activeAccess"), 486, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_auth_exceptions_activeaccessrequired_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Auth/Manager.zep", 227);
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER(getThis(), "activeAccess");
}

/**
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Manager, requireStatefulGuard)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval guard, _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&guard);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&guard, this_ptr, "guard", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Phalcon\\Contracts\\Auth\\Guard\\GuardStateful");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "Default guard");
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "GuardStateful");
	ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_auth_exceptions_doesnotimplement_ce, "assert", &_zephir_call_cache[1], &guard, &_0, &_1, &_2);
	zephir_check_call_status();
	RETURN_CCTOR(&guard);
}

