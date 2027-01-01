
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
#include "kernel/string.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "ext/pdo/php_pdo_driver.h"
#include "kernel/iterator.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by AtlasPHP
 *
 * @link    https://github.com/atlasphp/Atlas.Pdo
 * @license https://github.com/atlasphp/Atlas.Pdo/blob/1.x/LICENSE.md
 */
/**
 * Provides array quoting, profiling, a new `perform()` method, new `fetch*()`
 * methods
 *
 * @phpstan-import-type datamapper_connection_arguments from DataMapperTypes
 * @phpstan-import-type datamapper_pdo_options from DataMapperTypes
 * @phpstan-import-type datamapper_queries from DataMapperTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_DataMapper_Pdo_Connection)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\DataMapper\\Pdo, Connection, phalcon, datamapper_pdo_connection, phalcon_datamapper_pdo_connection_abstractconnection_ce, phalcon_datamapper_pdo_connection_method_entry, 0);

	/**
	 * @var array
	 *
	 * @phpstan-var datamapper_connection_arguments
	 * @psalm-suppress InvalidPropertyAssignmentValue
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_datamapper_pdo_connection_ce, SL("arguments"), &_zc0, ZEND_ACC_PROTECTED);
	}

	return SUCCESS;
}

/**
 * Constructor.
 *
 * This overrides the parent so that it can take connection attributes as a
 * constructor parameter, and set them after connection.
 *
 * @param string            $dsn
 * @param string            $username
 * @param string            $password
 * @param array             $options
 * @param array             $queries
 * @param ProfilerInterface $profiler
 *
 * @phpstan-param datamapper_pdo_options $options
 * @phpstan-param datamapper_queries     $queries
 */
PHP_METHOD(Phalcon_DataMapper_Pdo_Connection, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _1, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options, queries, available, _8;
	zval dsn_zv, username_zv, password_zv, *options_param = NULL, *queries_param = NULL, *profiler = NULL, profiler_sub, __$true, __$null, parts, _0, _4, _2$$3, _3$$3, _6$$4, _7$$4, _9$$5;
	zend_string *dsn = NULL, *username = NULL, *password = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&dsn_zv);
	ZVAL_UNDEF(&username_zv);
	ZVAL_UNDEF(&password_zv);
	ZVAL_UNDEF(&profiler_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&queries);
	ZVAL_UNDEF(&available);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 6)
		Z_PARAM_STR(dsn)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(username)
		Z_PARAM_STR_OR_NULL(password)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
		ZEPHIR_Z_PARAM_ARRAY(queries, queries_param)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(profiler, phalcon_datamapper_pdo_profiler_profilerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	if (ZEND_NUM_ARGS() > 3) {
		options_param = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		queries_param = ZEND_CALL_ARG(execute_data, 5);
	}
	if (ZEND_NUM_ARGS() > 5) {
		profiler = ZEND_CALL_ARG(execute_data, 6);
	}
	zephir_memory_observe(&dsn_zv);
	ZVAL_STR_COPY(&dsn_zv, dsn);
	if (!username) {
		ZVAL_NULL(&username_zv);
	} else {
		zephir_memory_observe(&username_zv);
	ZVAL_STR_COPY(&username_zv, username);
	}
	if (!password) {
		ZVAL_NULL(&password_zv);
	} else {
		zephir_memory_observe(&password_zv);
	ZVAL_STR_COPY(&password_zv, password);
	}
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	if (!queries_param) {
		ZEPHIR_INIT_VAR(&queries);
		array_init(&queries);
	} else {
		zephir_get_arrval(&queries, queries_param);
	}
	if (!profiler) {
		profiler = &profiler_sub;
		ZEPHIR_CPY_WRT(profiler, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(profiler);
	}
	ZEPHIR_INIT_VAR(&parts);
	zephir_fast_explode_str(&parts, SL(":"), &dsn_zv, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&available);
	zephir_create_array(&available, 4, 0);
	zephir_array_update_key(&available, ZEPHIR_INTERNED(_zephir_interned[0], "mysql"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&available, ZEPHIR_INTERNED(_zephir_interned[1], "pgsql"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&available, ZEPHIR_INTERNED(_zephir_interned[2], "sqlite"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&available, ZEPHIR_INTERNED(_zephir_interned[3], "mssql"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, &parts, 0, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 76);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&available, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_datamapper_pdo_exception_drivernotsupported_ce);
		zephir_constructor_start(&_2$$3);
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch_long(&_3$$3, &parts, 0, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 77);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0], &_3$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/DataMapper/Pdo/Connection.zep", 77);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	zephir_get_class_constant(&_4, zephir_fetch_class_str_ex(SL("PDO"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("ATTR_ERRMODE"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_array_isset_value(&options, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_5)) {
		ZEPHIR_INIT_VAR(&_6$$4);
		zephir_get_class_constant(&_6$$4, zephir_fetch_class_str_ex(SL("PDO"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("ERRMODE_EXCEPTION"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_7$$4);
		zephir_get_class_constant(&_7$$4, zephir_fetch_class_str_ex(SL("PDO"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("ATTR_ERRMODE"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_zval(&options, &_7$$4, &_6$$4, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 5, 0);
	zephir_array_fast_append(&_8, &dsn_zv);
	zephir_array_fast_append(&_8, &username_zv);
	zephir_array_fast_append(&_8, &password_zv);
	zephir_array_fast_append(&_8, &options);
	zephir_array_fast_append(&_8, &queries);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), 591, &_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(profiler) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_9$$5);
		object_init_ex(&_9$$5, phalcon_datamapper_pdo_profiler_profiler_ce);
		zephir_constructor_start(&_9$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$5, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$5);
		ZEPHIR_CPY_WRT(profiler, &_9$$5);
		ZEPHIR_INIT_NVAR(&_9$$5);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setProfiler", &_zephir_call_cache[2], profiler);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * The purpose of this method is to hide sensitive data from stack traces.
 *
 * @return array
 *
 * @phpstan-return array{arguments: datamapper_connection_arguments}
 */
PHP_METHOD(Phalcon_DataMapper_Pdo_Connection, __debugInfo)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _4;
	zval dsn, _0, _1, _2, _3, _5, _6, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&dsn);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_long(&_1, &_0, 0, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 113);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "~(password\\s*=\\s*)(?:[^;]|;;)*+~i");
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "$1****");
	ZEPHIR_CALL_FUNCTION(&dsn, "preg_replace", NULL, 2, &_2, &_3, &_1);
	zephir_check_call_status();
	zephir_create_array(return_value, 1, 0);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 5, 0);
	zephir_array_fast_append(&_4, &dsn);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "****");
	zephir_array_fast_append(&_4, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "****");
	zephir_array_fast_append(&_4, &_2);
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_long(&_6, &_5, 3, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 120);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_4, &_6);
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_6);
	zephir_array_fetch_long(&_6, &_7, 4, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 122);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(&_4, &_6);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), &_4, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Connects to the database.
 */
PHP_METHOD(Phalcon_DataMapper_Pdo_Connection, connect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[18];
	zephir_foreach_cursor _14$$3;
	HashPosition _12$$3;
	zval dsn, options, password, query, queries, username, _0, _1$$3, _2$$3, _3$$3, _4$$3, _5$$3, _6$$3, _7$$3, _8$$3, _9$$3, _10$$3, _11$$3, *_13$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&dsn);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&password);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&queries);
	ZVAL_UNDEF(&username);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 18, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "pdo"), 592, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "dm:beforeConnect");
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireBefore", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
		zephir_memory_observe(&_2$$3);
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "profiler"), 593, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(&_2$$3, "start", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "connect");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "start", &_zephir_call_cache[1], &_1$$3);
		ZEPHIR_INIT_NVAR(&_2$$3);
		zephir_check_call_status();
		zephir_read_property_cached(&_3$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&dsn);
		zephir_array_fetch_long(&dsn, &_3$$3, 0, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 139);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_4$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&username);
		zephir_array_fetch_long(&username, &_4$$3, 1, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 140);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&password);
		zephir_array_fetch_long(&password, &_5$$3, 2, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 141);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_6$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&options);
		zephir_array_fetch_long(&options, &_6$$3, 3, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 142);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_7$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 591, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&queries);
		zephir_array_fetch_long(&queries, &_7$$3, 4, PH_NOISY, "phalcon/DataMapper/Pdo/Connection.zep", 143);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		object_init_ex(&_1$$3, php_pdo_get_dbh_ce());
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[2], &dsn, &username, &password, &options);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "pdo"), 592, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_8$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "profiler"), 593, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$3, "finish", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_9$$3);
		ZVAL_STRING(&_9$$3, "dm:afterConnect");
		ZVAL_NULL(&_10$$3);
		ZVAL_BOOL(&_11$$3, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireManagerEvent", &_zephir_call_cache[4], &_9$$3, &_10$$3, &_11$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_9$$3);
		_12$$3 = zephir_foreach_init(&_9$$3, &queries, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_14$$3 = zephir_foreach_cursor_at(&_9$$3, _12$$3, 0);
		while (1) {
			_13$$3 = zephir_foreach_next(&_9$$3, &_14$$3, 0, NULL);
			if (!_13$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&query);
			ZVAL_COPY_DEREF(&query, _13$$3);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "exec", &_zephir_call_cache[5], &query);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_9$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Disconnects from the database.
 */
PHP_METHOD(Phalcon_DataMapper_Pdo_Connection, disconnect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$null, _0, _1, _2, _3, _4;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "dm:beforeDisconnect");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireBefore", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "profiler"), 593, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_1, "start", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "disconnect");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "start", &_zephir_call_cache[1], &_0);
	ZEPHIR_INIT_NVAR(&_1);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "pdo"), 592, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "profiler"), 593, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "finish", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "dm:afterDisconnect");
	ZVAL_NULL(&_3);
	ZVAL_BOOL(&_4, 0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireManagerEvent", &_zephir_call_cache[3], &_0, &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

