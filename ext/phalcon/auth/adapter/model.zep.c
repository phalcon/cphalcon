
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
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"
#include "kernel/string.h"
#include "kernel/exception.h"
#include "kernel/concat.h"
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
 * Phalcon Model-backed adapter.
 *
 * @phpstan-import-type auth_credentials from AuthTypes
 * @phpstan-import-type mvc_model_find_parameters from MvcTypes
 *
 * @extends AbstractAdapter<ModelAdapterConfig>
 */
ZEPHIR_INIT_CLASS(Phalcon_Auth_Adapter_Model)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Auth\\Adapter, Model, phalcon, auth_adapter_model, phalcon_auth_adapter_abstractadapter_ce, phalcon_auth_adapter_model_method_entry, 0);

	zend_class_implements(phalcon_auth_adapter_model_ce, 1, phalcon_contracts_auth_adapter_rememberadapter_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Auth_Adapter_Model, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *hasher, hasher_sub, *config, config_sub;

	ZVAL_UNDEF(&hasher_sub);
	ZVAL_UNDEF(&config_sub);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(hasher, phalcon_contracts_encryption_security_security_ce)
		Z_PARAM_OBJECT_OF_CLASS(config, phalcon_auth_adapter_config_modeladapterconfig_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &hasher, &config);
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_auth_adapter_model_ce, getThis(), "__construct", &_zephir_call_cache[0], hasher, config);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Phalcon_Auth_Adapter_Model, fromOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zval *hasher, hasher_sub, *options_param = NULL, idColumn, _0, _1, _2, _3, _4;

	ZVAL_UNDEF(&hasher_sub);
	ZVAL_UNDEF(&idColumn);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(hasher, phalcon_contracts_encryption_security_security_ce)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 2, 0, &hasher, &options_param);
	zephir_get_arrval(&options, options_param);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "idColumn");
	ZEPHIR_CALL_CE_STATIC_CACHED(&idColumn, phalcon_auth_internal_options_ce, "stringOrNull", &_zephir_call_cache[0], &options, &_0);
	zephir_check_call_status();
	object_init_ex(return_value, zephir_get_called_scope(execute_data));
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(return_value);
	zephir_check_call_status();
	zephir_constructor_start(return_value);
	ZEPHIR_INIT_NVAR(&_0);
	object_init_ex(&_0, phalcon_auth_adapter_config_modeladapterconfig_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "model");
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "model adapter");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_1, phalcon_auth_internal_options_ce, "requireString", &_zephir_call_cache[1], &options, &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	if (Z_TYPE_P(&idColumn) != IS_NULL) {
		ZEPHIR_CPY_WRT(&_4, &idColumn);
	} else {
		ZEPHIR_INIT_NVAR(&_4);
		ZVAL_STRING(&_4, "id");
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[2], &_1, &_4);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[3], hasher, &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Create and persist a new remember token for the user.
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Auth_Adapter_Model, createRememberToken)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *user, user_sub, _0, _1, _2, _3, _4, _5;

	ZVAL_UNDEF(&user_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(user, phalcon_contracts_auth_authuser_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &user);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Phalcon\\Contracts\\Auth\\AuthRemember");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "User model");
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "AuthRemember");
	ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_auth_exceptions_doesnotimplement_ce, "assert", &_zephir_call_cache[0], user, &_0, &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(user, "createRememberToken", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 30);
	ZEPHIR_CALL_FUNCTION(&_4, "random_bytes", NULL, 70, &_3);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_5, "bin2hex", NULL, 71, &_4);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(user, "createRememberToken", &_zephir_call_cache[1], &_5);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Find a user matching the given credentials (excluding 'password' key).
 *
 * @phpstan-param auth_credentials $credentials
 */
PHP_METHOD(Phalcon_Auth_Adapter_Model, retrieveByCredentials)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zend_bool _12, _13;
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *credentials_param = NULL, key, value, found, _0, *_2, _3, _11, _5$$3, _6$$3, _7$$3, _9$$3, _8$$5;
	zval credentials, bind, conditions, _10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&credentials);
	ZVAL_UNDEF(&bind);
	ZVAL_UNDEF(&conditions);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&found);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(credentials, credentials_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_fetch_params(1, 1, 0, &credentials_param);
	zephir_get_arrval(&credentials, credentials_param);
	ZEPHIR_INIT_VAR(&conditions);
	array_init(&conditions);
	ZEPHIR_INIT_VAR(&bind);
	array_init(&bind);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &credentials, 0);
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
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _2);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_3);
			if (ZEPHIR_IS_STRING_IDENTICAL(&key, "password")) {
				continue;
			}
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_INIT_NVAR(&_6$$3);
			ZEPHIR_INIT_NVAR(&_7$$3);
			ZVAL_INTERNED_STR(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[0], "/^[a-zA-Z_][a-zA-Z0-9_]*$/D"));
			zephir_preg_match(&_6$$3, &_7$$3, &key, &_5$$3, 0, NULL, NULL);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!zephir_is_true(&_6$$3))) {
				ZEPHIR_INIT_NVAR(&_8$$5);
				object_init_ex(&_8$$5, phalcon_auth_exceptions_invalidcredentialkey_ce);
				zephir_constructor_start(&_8$$5);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$5, "__construct", &_zephir_call_cache[0], &key);
				zephir_check_call_status();
				zephir_constructor_finish(&_8$$5);
				zephir_throw_exception_debug(&_8$$5, "phalcon/Auth/Adapter/Model.zep", 100);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_9$$3);
			ZEPHIR_CONCAT_SVSVS(&_9$$3, "[", &key, "] = :", &key, ":");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&conditions, &_9$$3, PH_SEPARATE, "phalcon/Auth/Adapter/Model.zep", 103);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&bind, &key, &value, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_EMPTY(&conditions)) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 2, 0);
	ZEPHIR_INIT_VAR(&_11);
	zephir_fast_join_str(&_11, SL(" AND "), &conditions);
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[1], "conditions"), &_11, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[2], "bind"), &bind, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&found, this_ptr, "findFirstAsAuthUser", &_zephir_call_cache[1], &_10);
	zephir_check_call_status();
	_12 = Z_TYPE_P(&found) == IS_NULL;
	if (_12) {
		ZEPHIR_INIT_NVAR(&_11);
		ZVAL_INTERNED_STR(&_11, ZEPHIR_INTERNED(_zephir_interned[3], "password"));
		_13 = zephir_array_key_exists(&credentials, &_11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_12 = _13;
	}
	if (_12) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "burnHash", &_zephir_call_cache[2]);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&found);
}

/**
 * @param int|string $id
 */
PHP_METHOD(Phalcon_Auth_Adapter_Model, retrieveById)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _0, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *id, id_sub, _1, _2, _3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&id_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(id)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &id);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "config"), 461, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "getIdColumn", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_SVS(&_3, "[", &_2, "] = :id:");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "conditions"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[2], "id"), id, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[3], "bind"), &_4, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "findFirstAsAuthUser", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Retrieve a user by the remember-me cookie payload.
 *
 * @param int|string $id
 */
PHP_METHOD(Phalcon_Auth_Adapter_Model, retrieveByToken)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *token = NULL, *userAgent = NULL;
	zval *id, id_sub, token_zv, userAgent_zv, tokenRow, user, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&id_sub);
	ZVAL_UNDEF(&token_zv);
	ZVAL_UNDEF(&userAgent_zv);
	ZVAL_UNDEF(&tokenRow);
	ZVAL_UNDEF(&user);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_ZVAL(id)
		Z_PARAM_STR(token)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(userAgent)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	id = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&token_zv);
	ZVAL_STR_COPY(&token_zv, token);
	if (!userAgent) {
		ZVAL_NULL(&userAgent_zv);
	} else {
		zephir_memory_observe(&userAgent_zv);
	ZVAL_STR_COPY(&userAgent_zv, userAgent);
	}
	ZEPHIR_CALL_METHOD_CACHED(&user, this_ptr, "retrieveById", &_zephir_call_cache[0], id);
	zephir_check_call_status();
	if (Z_TYPE_P(&user) == IS_NULL) {
		RETURN_MM_NULL();
	}
	if (!((zephir_instance_of_ev(&user, phalcon_contracts_auth_authremember_ce)))) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CALL_METHOD_CACHED(&tokenRow, &user, "getRememberToken", &_zephir_call_cache[1], &token_zv);
	zephir_check_call_status();
	if (Z_TYPE_P(&tokenRow) == IS_NULL) {
		RETURN_MM_NULL();
	}
	_0 = Z_TYPE_P(&userAgent_zv) != IS_NULL;
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1, &tokenRow, "getUserAgent", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_0 = !ZEPHIR_IS_IDENTICAL(&_1, &userAgent_zv);
	}
	if (_0) {
		RETURN_MM_NULL();
	}
	RETURN_CCTOR(&user);
}

/**
 * Runs findFirst() with the given parameters and normalizes the result to
 * an ?AuthUser: a missing record yields null, a record that is not an
 * AuthUser throws.
 *
 * @phpstan-param mvc_model_find_parameters $parameters
 *
 * @throws DoesNotImplement
 */
PHP_METHOD(Phalcon_Auth_Adapter_Model, findFirstAsAuthUser)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _2;
	zend_class_entry *_1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters_param = NULL, found, modelClass, _0, _3, _4, _5;
	zval parameters;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&parameters);
	ZVAL_UNDEF(&found);
	ZVAL_UNDEF(&modelClass);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(parameters, parameters_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &parameters_param);
	zephir_get_arrval(&parameters, parameters_param);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "config"), 461, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&modelClass, &_0, "getModel", &_zephir_call_cache[0]);
	zephir_check_call_status();
	_1 = zephir_fetch_class(&modelClass);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_CE_STATIC_THIS_CACHED(&found, _1, getThis(), "findFirst", &_zephir_call_cache[1], &parameters);
	zephir_check_call_status();
	_2 = ZEPHIR_IS_FALSE_IDENTICAL(&found);
	if (!(_2)) {
		_2 = Z_TYPE_P(&found) == IS_NULL;
	}
	if (_2) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Auth\\AuthUser");
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "User model");
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "AuthUser");
	ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_auth_exceptions_doesnotimplement_ce, "assert", &_zephir_call_cache[2], &found, &_3, &_4, &_5);
	zephir_check_call_status();
	RETURN_CCTOR(&found);
}

