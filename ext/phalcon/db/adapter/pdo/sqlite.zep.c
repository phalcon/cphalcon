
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/main.h"
#include "kernel/exception.h"
#include "kernel/iterator.h"
#include "kernel/string.h"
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
 * Specific functions for the SQLite database system
 *
 * ```php
 * use Phalcon\Db\Adapter\Pdo\Sqlite;
 *
 * $connection = new Sqlite(
 *     [
 *         "dbname" => "/tmp/test.sqlite",
 *     ]
 * );
 * ```
 *
 * @phpstan-import-type db_dsn_defaults from DbTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Db_Adapter_Pdo_Sqlite)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Db\\Adapter\\Pdo, Sqlite, phalcon, db_adapter_pdo_sqlite, phalcon_db_adapter_pdo_abstractpdo_ce, phalcon_db_adapter_pdo_sqlite_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "sqlite", sizeof("sqlite") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_sqlite_ce, SL("dialectType"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "sqlite", sizeof("sqlite") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_sqlite_ce, SL("type"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Constructor for Phalcon\Db\Adapter\Pdo\Sqlite
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *descriptor_param = NULL, _1$$3;
	zval descriptor;

	ZVAL_UNDEF(&descriptor);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(descriptor, descriptor_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &descriptor_param);
	zephir_get_arrval(&descriptor, descriptor_param);
	_0 = zephir_array_isset_value_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[0], "charset"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "SQLite does not allow the charset to be changed in the DSN.");
		ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", NULL, 7, &_1$$3);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_db_adapter_pdo_sqlite_ce, getThis(), "__construct", &_zephir_call_cache[0], &descriptor);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * This method is automatically called in Phalcon\Db\Adapter\Pdo
 * constructor. Call it when you need to restore a database connection.
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, connect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *descriptor_param = NULL, dbname, _0$$3, _3$$5;
	zval descriptor;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&descriptor);
	ZVAL_UNDEF(&dbname);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_3$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(descriptor, descriptor_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &descriptor_param);
	if (!descriptor_param) {
		ZEPHIR_INIT_VAR(&descriptor);
		array_init(&descriptor);
	} else {
		zephir_get_arrval(&descriptor, descriptor_param);
	}
	if (ZEPHIR_IS_EMPTY(&descriptor)) {
		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "descriptor"), 623, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(Z_TYPE_P(&_0$$3) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_0$$3, "descriptor", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&descriptor, &_0$$3);
	}
	zephir_memory_observe(&dbname);
	_1 = zephir_array_isset_key_fetch(&dbname, &descriptor, ZEPHIR_INTERNED(_zephir_interned[1], "dbname"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_array_update_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "dsn"), &dbname, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_unset_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[1], "dbname"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		_2 = zephir_array_isset_value_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "dsn"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_2))) {
			ZEPHIR_INIT_VAR(&_3$$5);
			object_init_ex(&_3$$5, phalcon_db_exceptions_missingsqlitedatabase_ce);
			zephir_constructor_start(&_3$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_3$$5);
			zephir_throw_exception_debug(&_3$$5, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 77);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_db_adapter_pdo_sqlite_ce, getThis(), "connect", &_zephir_call_cache[1], &descriptor);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns an array of Phalcon\Db\Column objects describing a table
 *
 * ```php
 * print_r(
 *     $connection->describeColumns("posts")
 * );
 * ```
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, describeColumns)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[62];
	zephir_foreach_cursor _6, _11;
	HashPosition _4, _9;
	zend_bool compositeKey = 0, _46$$5, _48$$5, _19$$8, _40$$26, _42$$26, _52$$36, _54$$36;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_58 = NULL, *_63 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, hiddenFlag = 0;
	zval table_zv, schema_zv, __$true, __$false, columns, columnType, fields, field, definition, oldColumn, sizePattern, matches, matchOne, matchTwo, columnName, _0, _1, _2, _3, *_5, _8, *_10, _7$$3, _12$$5, _44$$5, _45$$5, _13$$6, _14$$6, _15$$7, _16$$7, _17$$8, _18$$8, _20$$8, _21$$10, _22$$11, _23$$12, _24$$13, _25$$13, _26$$14, _27$$14, _28$$15, _29$$15, _30$$16, _31$$17, _32$$18, _33$$19, _34$$20, _35$$21, _36$$22, _37$$23, _38$$24, _39$$25, _41$$27, _43$$28, _47$$34, _49$$35, _50$$35, _51$$36, _53$$36, _55$$36, _56$$36, _57$$36, _59$$37, _60$$37, _61$$37, _62$$37;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&columnType);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&oldColumn);
	ZVAL_UNDEF(&sizePattern);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&matchOne);
	ZVAL_UNDEF(&matchTwo);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_44$$5);
	ZVAL_UNDEF(&_45$$5);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$6);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_17$$8);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_20$$8);
	ZVAL_UNDEF(&_21$$10);
	ZVAL_UNDEF(&_22$$11);
	ZVAL_UNDEF(&_23$$12);
	ZVAL_UNDEF(&_24$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_28$$15);
	ZVAL_UNDEF(&_29$$15);
	ZVAL_UNDEF(&_30$$16);
	ZVAL_UNDEF(&_31$$17);
	ZVAL_UNDEF(&_32$$18);
	ZVAL_UNDEF(&_33$$19);
	ZVAL_UNDEF(&_34$$20);
	ZVAL_UNDEF(&_35$$21);
	ZVAL_UNDEF(&_36$$22);
	ZVAL_UNDEF(&_37$$23);
	ZVAL_UNDEF(&_38$$24);
	ZVAL_UNDEF(&_39$$25);
	ZVAL_UNDEF(&_41$$27);
	ZVAL_UNDEF(&_43$$28);
	ZVAL_UNDEF(&_47$$34);
	ZVAL_UNDEF(&_49$$35);
	ZVAL_UNDEF(&_50$$35);
	ZVAL_UNDEF(&_51$$36);
	ZVAL_UNDEF(&_53$$36);
	ZVAL_UNDEF(&_55$$36);
	ZVAL_UNDEF(&_56$$36);
	ZVAL_UNDEF(&_57$$36);
	ZVAL_UNDEF(&_59$$37);
	ZVAL_UNDEF(&_60$$37);
	ZVAL_UNDEF(&_61$$37);
	ZVAL_UNDEF(&_62$$37);
	ZEND_TLS zend_string *_zephir_interned[15];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 62, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZVAL_NULL(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	ZEPHIR_INIT_VAR(&oldColumn);
	ZVAL_NULL(&oldColumn);
	ZEPHIR_INIT_VAR(&sizePattern);
	ZVAL_STRING(&sizePattern, "#\\(([0-9]+)(?:,\\s*([0-9]+))*\\)#");
	ZEPHIR_INIT_VAR(&columns);
	array_init(&columns);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "describeColumns", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&fields, this_ptr, "fetchAll", &_zephir_call_cache[1], &_1, &_2);
	zephir_check_call_status();
	compositeKey = 0;
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &fields, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _5);
			ZEPHIR_OBS_NVAR(&_7$$3);
			zephir_array_fetch_long(&_7$$3, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 119);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_GT_LONG(&_7$$3, 1)) {
				compositeKey = 1;
				break;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_8);
	_9 = zephir_foreach_init(&_8, &fields, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_foreach_cursor_at(&_8, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_8, &_11, 0, NULL);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _10);
			ZEPHIR_INIT_NVAR(&definition);
			zephir_create_array(&definition, 1, 0);
			zephir_array_add_key_long(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), 2);
			ZEPHIR_OBS_NVAR(&columnType);
			zephir_array_fetch_long(&columnType, &field, 2, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 138);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_12$$5);
			zephir_fast_strtolower(&_12$$5, &columnType);
			ZEPHIR_CPY_WRT(&columnType, &_12$$5);
			if (zephir_memnstr_str(&columnType, SL("bigint"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 154)) {
				ZEPHIR_INIT_NVAR(&_13$$6);
				ZVAL_LONG(&_13$$6, 14);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_13$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_14$$6);
				ZVAL_LONG(&_14$$6, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_14$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("tinyint(1)"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 161)) {
				ZEPHIR_INIT_NVAR(&_15$$7);
				ZVAL_LONG(&_15$$7, 8);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_15$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_16$$7);
				ZVAL_LONG(&_16$$7, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_16$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&columnType);
				ZVAL_STRING(&columnType, "boolean");
			} else if (zephir_memnstr_str(&columnType, SL("int"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 168)) {
				ZEPHIR_INIT_NVAR(&_17$$8);
				ZVAL_LONG(&_17$$8, 0);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_17$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_18$$8);
				ZVAL_LONG(&_18$$8, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_18$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_19$$8 = !compositeKey;
				if (_19$$8) {
					ZEPHIR_OBS_NVAR(&_20$$8);
					zephir_array_fetch_long(&_20$$8, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 176);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_19$$8 = zephir_is_true(&_20$$8);
				}
				if (_19$$8) {
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "autoIncrement"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else if (zephir_memnstr_str(&columnType, SL("enum"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 183)) {
				ZEPHIR_INIT_NVAR(&_21$$10);
				ZVAL_LONG(&_21$$10, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_21$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("datetime"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 192)) {
				ZEPHIR_INIT_NVAR(&_22$$11);
				ZVAL_LONG(&_22$$11, 4);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_22$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("date"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 197)) {
				ZEPHIR_INIT_NVAR(&_23$$12);
				ZVAL_LONG(&_23$$12, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_23$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("decimal"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 206)) {
				ZEPHIR_INIT_NVAR(&_24$$13);
				ZVAL_LONG(&_24$$13, 3);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_24$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_25$$13);
				ZVAL_LONG(&_25$$13, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_25$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("float"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 213)) {
				ZEPHIR_INIT_NVAR(&_26$$14);
				ZVAL_LONG(&_26$$14, 7);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_26$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_27$$14);
				ZVAL_LONG(&_27$$14, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_27$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("real"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 220)) {
				ZEPHIR_INIT_NVAR(&_28$$15);
				ZVAL_LONG(&_28$$15, 7);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_28$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_29$$15);
				ZVAL_LONG(&_29$$15, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_29$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("timestamp"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 231)) {
				ZEPHIR_INIT_NVAR(&_30$$16);
				ZVAL_LONG(&_30$$16, 17);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_30$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("varchar"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 240)) {
				ZEPHIR_INIT_NVAR(&_31$$17);
				ZVAL_LONG(&_31$$17, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_31$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("char"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 245)) {
				ZEPHIR_INIT_NVAR(&_32$$18);
				ZVAL_LONG(&_32$$18, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_32$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("text"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 250)) {
				ZEPHIR_INIT_NVAR(&_33$$19);
				ZVAL_LONG(&_33$$19, 6);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_33$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("tinyblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 261)) {
				ZEPHIR_INIT_NVAR(&_34$$20);
				ZVAL_LONG(&_34$$20, 10);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_34$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("mediumblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 263)) {
				ZEPHIR_INIT_NVAR(&_35$$21);
				ZVAL_LONG(&_35$$21, 12);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_35$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("longblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 265)) {
				ZEPHIR_INIT_NVAR(&_36$$22);
				ZVAL_LONG(&_36$$22, 13);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_36$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("blob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 267)) {
				ZEPHIR_INIT_NVAR(&_37$$23);
				ZVAL_LONG(&_37$$23, 11);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_37$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_38$$24);
				ZVAL_LONG(&_38$$24, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_38$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (zephir_memnstr_str(&columnType, SL("("), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 281)) {
				ZEPHIR_INIT_NVAR(&matches);
				ZVAL_NULL(&matches);
				ZEPHIR_OBSERVE_IF_UNDEF(&matches);
				ZEPHIR_INIT_NVAR(&_39$$25);
				zephir_preg_match(&_39$$25, &sizePattern, &columnType, &matches, 0, NULL, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&_39$$25)) {
					ZEPHIR_OBS_NVAR(&matchOne);
					_40$$26 = zephir_array_isset_long_fetch(&matchOne, &matches, 1, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_40$$26) {
						ZEPHIR_INIT_NVAR(&_41$$27);
						ZVAL_LONG(&_41$$27, zephir_get_intval(&matchOne));
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[5], "size"), &_41$$27, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					ZEPHIR_OBS_NVAR(&matchTwo);
					_42$$26 = zephir_array_isset_long_fetch(&matchTwo, &matches, 2, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_42$$26) {
						ZEPHIR_INIT_NVAR(&_43$$28);
						ZVAL_LONG(&_43$$28, zephir_get_intval(&matchTwo));
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[6], "scale"), &_43$$28, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
			if (zephir_memnstr_str(&columnType, SL("unsigned"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 297)) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[7], "unsigned"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (Z_TYPE_P(&oldColumn) == IS_NULL) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[8], "first"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[9], "after"), &oldColumn, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_44$$5);
			zephir_array_fetch_long(&_44$$5, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 313);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (zephir_is_true(&_44$$5)) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[10], "primary"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_45$$5);
			zephir_array_fetch_long(&_45$$5, &field, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 320);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_45$$5, 0)) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[11], "notNull"), &__$false, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			hiddenFlag = 0;
			_46$$5 = zephir_array_isset_value_long(&field, 6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_46$$5) {
				ZEPHIR_OBS_NVAR(&_47$$34);
				zephir_array_fetch_long(&_47$$34, &field, 6, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 333);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				hiddenFlag = zephir_get_intval(&_47$$34);
			}
			_48$$5 = hiddenFlag == 2;
			if (!(_48$$5)) {
				_48$$5 = hiddenFlag == 3;
			}
			if (_48$$5) {
				ZEPHIR_INIT_NVAR(&_49$$35);
				ZVAL_STRING(&_49$$35, "");
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[12], "generated"), &_49$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_50$$35);
				ZVAL_BOOL(&_50$$35, (hiddenFlag == 3));
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[13], "generationStored"), &_50$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_51$$36);
				zephir_array_fetch_long(&_51$$36, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_52$$36 = Z_TYPE_P(&_51$$36) != IS_NULL;
				if (_52$$36) {
					ZEPHIR_OBS_NVAR(&_53$$36);
					zephir_array_fetch_long(&_53$$36, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_52$$36 = !ZEPHIR_IS_STRING_IDENTICAL(&_53$$36, "");
				}
				_54$$36 = _52$$36;
				if (_54$$36) {
					ZEPHIR_OBS_NVAR(&_55$$36);
					zephir_array_fetch_long(&_55$$36, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_56$$36);
					ZVAL_STRING(&_56$$36, "null");
					ZEPHIR_CALL_FUNCTION(&_57$$36, "strcasecmp", &_58, 35, &_55$$36, &_56$$36);
					zephir_check_call_status();
					_54$$36 = !ZEPHIR_IS_LONG_IDENTICAL(&_57$$36, 0);
				}
				if (_54$$36) {
					ZEPHIR_OBS_NVAR(&_59$$37);
					zephir_array_fetch_long(&_59$$37, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 350);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_60$$37);
					ZVAL_STRING(&_60$$37, "/(?:^')|(?:'$)/");
					ZEPHIR_INIT_NVAR(&_61$$37);
					ZVAL_STRING(&_61$$37, "");
					ZEPHIR_CALL_FUNCTION(&_62$$37, "preg_replace", &_63, 2, &_60$$37, &_61$$37, &_59$$37);
					zephir_check_call_status();
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[14], "default"), &_62$$37, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			ZEPHIR_OBS_NVAR(&columnName);
			zephir_array_fetch_long(&columnName, &field, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 357);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_12$$5);
			object_init_ex(&_12$$5, phalcon_db_column_ce);
			zephir_constructor_start(&_12$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$5, "__construct", &_zephir_call_cache[2], &columnName, &definition);
			zephir_check_call_status();
			zephir_constructor_finish(&_12$$5);
			zephir_array_append(&columns, &_12$$5, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 358);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&oldColumn, &columnName);
	}
	ZEPHIR_INIT_NVAR(&_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&columns);
}

/**
 * Lists table indexes
 *
 * ```php
 * print_r(
 *     $connection->describeIndexes("co_orders_x_products")
 * );
 * ```
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, describeIndexes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[36];
	zend_bool _8$$3, _11$$3;
	zephir_foreach_cursor _7, _32, _19$$3;
	HashPosition _5, _30, _17$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, indexes, index, keyName, indexObjects, name, columns, describeIndexes, describeIndex, indexSql, _0, _1, _2, _3, _4, *_6, _29, *_31, _10$$3, _13$$3, _14$$3, _15$$3, _16$$3, *_18$$3, _21$$3, _22$$3, _9$$4, _12$$6, _20$$7, _23$$8, _24$$8, _25$$8, _26$$9, _27$$10, _28$$11, _33$$12, _34$$12, _35$$12;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_UNDEF(&indexes);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&keyName);
	ZVAL_UNDEF(&indexObjects);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&describeIndexes);
	ZVAL_UNDEF(&describeIndex);
	ZVAL_UNDEF(&indexSql);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_21$$3);
	ZVAL_UNDEF(&_22$$3);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_20$$7);
	ZVAL_UNDEF(&_23$$8);
	ZVAL_UNDEF(&_24$$8);
	ZVAL_UNDEF(&_25$$8);
	ZVAL_UNDEF(&_26$$9);
	ZVAL_UNDEF(&_27$$10);
	ZVAL_UNDEF(&_28$$11);
	ZVAL_UNDEF(&_33$$12);
	ZVAL_UNDEF(&_34$$12);
	ZVAL_UNDEF(&_35$$12);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 36, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZVAL_NULL(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	ZEPHIR_INIT_VAR(&indexes);
	array_init(&indexes);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "describeIndexes", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 2);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fetchAll", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	_5 = zephir_foreach_init(&_4, &_0, 0);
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
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_DEREF(&index, _6);
			ZEPHIR_OBS_NVAR(&keyName);
			zephir_array_fetch_key(&keyName, &index, ZEPHIR_INTERNED(_zephir_interned[1], "name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 382);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$3 = zephir_array_isset_value(&indexes, &keyName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_8$$3)) {
				ZEPHIR_INIT_NVAR(&_9$$4);
				array_init(&_9$$4);
				zephir_array_update_zval(&indexes, &keyName, &_9$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_fetch(&_10$$3, &indexes, &keyName, PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 388);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_11$$3 = zephir_array_isset_value_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[2], "columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_11$$3)) {
				ZEPHIR_INIT_NVAR(&columns);
				array_init(&columns);
			} else {
				zephir_array_fetch(&_12$$6, &indexes, &keyName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&columns);
				zephir_array_fetch_key(&columns, &_12$$6, ZEPHIR_INTERNED(_zephir_interned[2], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_read_property_cached(&_13$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_14$$3, &_13$$3, "describeIndex", &_zephir_call_cache[2], &keyName);
			zephir_check_call_status();
			ZVAL_LONG(&_15$$3, 2);
			ZEPHIR_CALL_METHOD_CACHED(&describeIndexes, this_ptr, "fetchAll", &_zephir_call_cache[3], &_14$$3, &_15$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_16$$3);
			_17$$3 = zephir_foreach_init(&_16$$3, &describeIndexes, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_19$$3 = zephir_foreach_cursor_at(&_16$$3, _17$$3, 0);
			while (1) {
				_18$$3 = zephir_foreach_next(&_16$$3, &_19$$3, 0, NULL);
				if (!_18$$3) {
					break;
				}
				ZEPHIR_INIT_NVAR(&describeIndex);
				ZVAL_COPY_DEREF(&describeIndex, _18$$3);
					ZEPHIR_OBS_NVAR(&_20$$7);
					zephir_array_fetch_key(&_20$$7, &describeIndex, ZEPHIR_INTERNED(_zephir_interned[1], "name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&columns, &_20$$7, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_16$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_multi(&indexes, &columns, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[2], "columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_read_property_cached(&_15$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_21$$3, &_15$$3, "listIndexesSql", &_zephir_call_cache[4], &table_zv, &schema_zv, &keyName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&indexSql, this_ptr, "fetchColumn", &_zephir_call_cache[5], &_21$$3);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_22$$3);
			zephir_array_fetch_key(&_22$$3, &index, ZEPHIR_INTERNED(_zephir_interned[3], "unique"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 409);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (zephir_is_true(&_22$$3)) {
				ZEPHIR_INIT_NVAR(&_23$$8);
				ZEPHIR_INIT_NVAR(&_24$$8);
				ZEPHIR_INIT_NVAR(&_25$$8);
				ZVAL_INTERNED_STR(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[4], "# UNIQUE #i"));
				zephir_preg_match(&_24$$8, &_25$$8, &indexSql, &_23$$8, 0, NULL, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&_24$$8)) {
					ZEPHIR_INIT_NVAR(&_26$$9);
					ZVAL_STRING(&_26$$9, "UNIQUE");
					zephir_array_update_multi(&indexes, &_26$$9, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[5], "type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_27$$10);
					ZVAL_STRING(&_27$$10, "PRIMARY");
					zephir_array_update_multi(&indexes, &_27$$10, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[5], "type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				ZEPHIR_INIT_NVAR(&_28$$11);
				ZVAL_STRING(&_28$$11, "");
				zephir_array_update_multi(&indexes, &_28$$11, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[5], "type"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&indexObjects);
	array_init(&indexObjects);
	ZEPHIR_INIT_NVAR(&_29);
	_30 = zephir_foreach_init(&_29, &indexes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_32 = zephir_foreach_cursor_at(&_29, _30, 0);
	while (1) {
		_31 = zephir_foreach_next(&_29, &_32, 0, &_3);
		if (!_31) {
			break;
		}
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_DEREF(&index, _31);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_3);
			ZEPHIR_INIT_NVAR(&_33$$12);
			object_init_ex(&_33$$12, phalcon_db_index_ce);
			zephir_constructor_start(&_33$$12);
			ZEPHIR_OBS_NVAR(&_34$$12);
			zephir_array_fetch_key(&_34$$12, &index, ZEPHIR_INTERNED(_zephir_interned[2], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 425);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_35$$12);
			zephir_array_fetch_key(&_35$$12, &index, ZEPHIR_INTERNED(_zephir_interned[5], "type"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 427);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_33$$12, "__construct", &_zephir_call_cache[6], &name, &_34$$12, &_35$$12);
			zephir_check_call_status();
			zephir_constructor_finish(&_33$$12);
			zephir_array_update_zval(&indexObjects, &name, &_33$$12, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&indexObjects);
}

/**
 * Lists table references
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, describeReferences)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[40];
	zval _29$$3, _35$$11;
	zend_bool _9$$3, _14$$6, _27$$6;
	zephir_foreach_cursor _7, _33, _22$$7;
	HashPosition _5, _31, _20$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, position = 0, _24$$9;
	zval table_zv, schema_zv, references, reference, arrayReference, constraintName, referenceObjects, name, referencedSchema, referencedTable, columns, referencedColumns, referencedColumn, primaryKeys, primaryKey, column, _0, _1, _2, _3, _4, *_6, _30, *_32, _8$$3, _28$$3, _10$$5, _11$$5, _12$$5, _13$$5, _26$$6, _15$$7, _16$$7, _17$$7, _18$$7, _19$$7, *_21$$7, _23$$8, _25$$9, _34$$11, _36$$11;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_UNDEF(&references);
	ZVAL_UNDEF(&reference);
	ZVAL_UNDEF(&arrayReference);
	ZVAL_UNDEF(&constraintName);
	ZVAL_UNDEF(&referenceObjects);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&referencedSchema);
	ZVAL_UNDEF(&referencedTable);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&referencedColumns);
	ZVAL_UNDEF(&referencedColumn);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&primaryKey);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_28$$3);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_26$$6);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_23$$8);
	ZVAL_UNDEF(&_25$$9);
	ZVAL_UNDEF(&_34$$11);
	ZVAL_UNDEF(&_36$$11);
	ZVAL_UNDEF(&_29$$3);
	ZVAL_UNDEF(&_35$$11);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 40, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZVAL_NULL(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	ZEPHIR_INIT_VAR(&references);
	array_init(&references);
	ZEPHIR_INIT_VAR(&primaryKeys);
	array_init(&primaryKeys);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "describeReferences", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fetchAll", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	_5 = zephir_foreach_init(&_4, &_0, 0);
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
		ZEPHIR_INIT_NVAR(&reference);
		ZVAL_COPY_DEREF(&reference, _6);
			ZEPHIR_OBS_NVAR(&_8$$3);
			zephir_array_fetch_long(&_8$$3, &reference, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 452);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&constraintName);
			ZEPHIR_CONCAT_SV(&constraintName, "foreign_key_", &_8$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_9$$3 = zephir_array_isset_value(&references, &constraintName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_9$$3)) {
				ZEPHIR_INIT_NVAR(&referencedSchema);
				ZVAL_NULL(&referencedSchema);
				ZEPHIR_OBS_NVAR(&referencedTable);
				zephir_array_fetch_long(&referencedTable, &reference, 2, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 456);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&columns);
				array_init(&columns);
				ZEPHIR_INIT_NVAR(&referencedColumns);
				array_init(&referencedColumns);
			} else {
				zephir_array_fetch(&_10$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedSchema);
				zephir_array_fetch_key(&referencedSchema, &_10$$5, ZEPHIR_INTERNED(_zephir_interned[1], "referencedSchema"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_11$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedTable);
				zephir_array_fetch_key(&referencedTable, &_11$$5, ZEPHIR_INTERNED(_zephir_interned[2], "referencedTable"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_12$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&columns);
				zephir_array_fetch_key(&columns, &_12$$5, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_13$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedColumns);
				zephir_array_fetch_key(&referencedColumns, &_13$$5, ZEPHIR_INTERNED(_zephir_interned[4], "referencedColumns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&referencedColumn);
			zephir_array_fetch_long(&referencedColumn, &reference, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 466);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&referencedColumn) == IS_NULL) {
				ZEPHIR_OBS_NVAR(&primaryKey);
				_14$$6 = zephir_array_isset_fetch(&primaryKey, &primaryKeys, &referencedTable, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_14$$6)) {
					ZEPHIR_INIT_NVAR(&primaryKey);
					array_init(&primaryKey);
					zephir_read_property_cached(&_16$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 624, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_17$$7, &_16$$7, "describeColumns", &_zephir_call_cache[2], &referencedTable);
					zephir_check_call_status();
					ZVAL_LONG(&_18$$7, 3);
					ZEPHIR_CALL_METHOD_CACHED(&_15$$7, this_ptr, "fetchAll", &_zephir_call_cache[3], &_17$$7, &_18$$7);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_19$$7);
					_20$$7 = zephir_foreach_init(&_19$$7, &_15$$7, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_22$$7 = zephir_foreach_cursor_at(&_19$$7, _20$$7, 0);
					while (1) {
						_21$$7 = zephir_foreach_next(&_19$$7, &_22$$7, 0, NULL);
						if (!_21$$7) {
							break;
						}
						ZEPHIR_INIT_NVAR(&column);
						ZVAL_COPY_DEREF(&column, _21$$7);
							ZEPHIR_OBS_NVAR(&_23$$8);
							zephir_array_fetch_long(&_23$$8, &column, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 479);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							position = zephir_get_intval(&_23$$8);
							if (position > 0) {
								_24$$9 = (position - 1);
								ZEPHIR_OBS_NVAR(&_25$$9);
								zephir_array_fetch_long(&_25$$9, &column, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 482);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_long(&primaryKey, _24$$9, &_25$$9, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
					}
					ZEPHIR_INIT_NVAR(&_19$$7);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_zval(&primaryKeys, &referencedTable, &primaryKey, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_26$$6);
				zephir_array_fetch_long(&_26$$6, &reference, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 489);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				position = zephir_get_intval(&_26$$6);
				ZEPHIR_OBS_NVAR(&referencedColumn);
				_27$$6 = zephir_array_isset_long_fetch(&referencedColumn, &primaryKey, position, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_27$$6)) {
					ZEPHIR_INIT_NVAR(&referencedColumn);
					ZVAL_NULL(&referencedColumn);
				}
			}
			ZEPHIR_OBS_NVAR(&_28$$3);
			zephir_array_fetch_long(&_28$$3, &reference, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&columns, &_28$$3, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&referencedColumns, &referencedColumn, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 497);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_29$$3);
			zephir_create_array(&_29$$3, 4, 0);
			zephir_array_update_key(&_29$$3, ZEPHIR_INTERNED(_zephir_interned[1], "referencedSchema"), &referencedSchema, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_29$$3, ZEPHIR_INTERNED(_zephir_interned[2], "referencedTable"), &referencedTable, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_29$$3, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), &columns, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_29$$3, ZEPHIR_INTERNED(_zephir_interned[4], "referencedColumns"), &referencedColumns, PH_COPY | PH_SEPARATE);
			zephir_array_update_zval(&references, &constraintName, &_29$$3, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&referenceObjects);
	array_init(&referenceObjects);
	ZEPHIR_INIT_NVAR(&_30);
	_31 = zephir_foreach_init(&_30, &references, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_33 = zephir_foreach_cursor_at(&_30, _31, 0);
	while (1) {
		_32 = zephir_foreach_next(&_30, &_33, 0, &_3);
		if (!_32) {
			break;
		}
		ZEPHIR_INIT_NVAR(&arrayReference);
		ZVAL_COPY_DEREF(&arrayReference, _32);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_3);
			ZEPHIR_INIT_NVAR(&_34$$11);
			object_init_ex(&_34$$11, phalcon_db_reference_ce);
			zephir_constructor_start(&_34$$11);
			ZEPHIR_INIT_NVAR(&_35$$11);
			zephir_create_array(&_35$$11, 4, 0);
			ZEPHIR_OBS_NVAR(&_36$$11);
			zephir_array_fetch_key(&_36$$11, &arrayReference, ZEPHIR_INTERNED(_zephir_interned[1], "referencedSchema"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 513);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_35$$11, ZEPHIR_INTERNED(_zephir_interned[1], "referencedSchema"), &_36$$11, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_36$$11);
			zephir_array_fetch_key(&_36$$11, &arrayReference, ZEPHIR_INTERNED(_zephir_interned[2], "referencedTable"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 514);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_35$$11, ZEPHIR_INTERNED(_zephir_interned[2], "referencedTable"), &_36$$11, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_36$$11);
			zephir_array_fetch_key(&_36$$11, &arrayReference, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 515);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_35$$11, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), &_36$$11, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_36$$11);
			zephir_array_fetch_key(&_36$$11, &arrayReference, ZEPHIR_INTERNED(_zephir_interned[4], "referencedColumns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 517);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_35$$11, ZEPHIR_INTERNED(_zephir_interned[4], "referencedColumns"), &_36$$11, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_34$$11, "__construct", &_zephir_call_cache[4], &name, &_35$$11);
			zephir_check_call_status();
			zephir_constructor_finish(&_34$$11);
			zephir_array_update_zval(&referenceObjects, &name, &_34$$11, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_30);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&referenceObjects);
}

/**
 * Returns the default value to make the RBDM use the default value declared
 * in the table definition
 *
 *```php
 * // Inserting a new invoice with a valid default value for the column 'inv_total'
 * $success = $connection->insert(
 *     "co_invoices",
 *     [
 *         "Test Invoice",
 *         $connection->getDefaultValue(),
 *     ],
 *     [
 *         "inv_title",
 *         "inv_total",
 *     ]
 * );
 *```
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, getDefaultValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	object_init_ex(return_value, phalcon_db_rawvalue_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "NULL");
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Check whether the database system requires an explicit value for identity
 * columns
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, useExplicitIdValue)
{

	RETURN_BOOL(1);
}

/**
 * SQLite does not support the DEFAULT keyword
 *
 * @deprecated Will re removed in the next version
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, supportsDefaultValue)
{

	RETURN_BOOL(0);
}

/**
 * Returns PDO adapter DSN defaults as a key-value map.
 *
 * @phpstan-return db_dsn_defaults
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, getDsnDefaults)
{

	array_init(return_value);
	return;
}

