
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
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *descriptor_param = NULL, _1$$3;
	zval descriptor;

	ZVAL_UNDEF(&descriptor);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(descriptor, descriptor_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 0, &descriptor_param);
	zephir_get_arrval(&descriptor, descriptor_param);
	_0 = zephir_array_isset_value_string(&descriptor, SL("charset"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "SQLite does not allow the charset to be changed in the DSN.");
		ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", NULL, 8, &_1$$3);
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
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("descriptor", 10, 1);
	}

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(descriptor, descriptor_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 0, 1, &descriptor_param);
	if (!descriptor_param) {
		ZEPHIR_INIT_VAR(&descriptor);
		array_init(&descriptor);
	} else {
		zephir_get_arrval(&descriptor, descriptor_param);
	}
	if (ZEPHIR_IS_EMPTY(&descriptor)) {
		zephir_read_property_cached(&_0$$3, this_ptr, _zephir_prop_0, 614, PH_NOISY_CC | PH_READONLY);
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
	_1 = zephir_array_isset_string_fetch(&dbname, &descriptor, SL("dbname"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_array_update_string(&descriptor, SL("dsn"), &dbname, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_unset_string(&descriptor, SL("dbname"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		_2 = zephir_array_isset_value_string(&descriptor, SL("dsn"));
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
	zend_bool compositeKey = 0, _8, _66, _47$$7, _49$$7, _20$$10, _41$$28, _43$$28, _53$$38, _55$$38, _102$$40, _104$$40, _75$$43, _96$$61, _98$$61, _108$$71, _110$$71;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_59 = NULL, *_64 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, hiddenFlag = 0;
	zval table_zv, schema_zv, __$true, __$false, columns, columnType, fields, field, definition, oldColumn, sizePattern, matches, matchOne, matchTwo, columnName, _0, _1, _2, *_3, _4, *_5, _7, *_10, _11, *_12, _65, _6$$3, _9$$5, _13$$7, _45$$7, _46$$7, _14$$8, _15$$8, _16$$9, _17$$9, _18$$10, _19$$10, _21$$10, _22$$12, _23$$13, _24$$14, _25$$15, _26$$15, _27$$16, _28$$16, _29$$17, _30$$17, _31$$18, _32$$19, _33$$20, _34$$21, _35$$22, _36$$23, _37$$24, _38$$25, _39$$26, _40$$27, _42$$29, _44$$30, _48$$36, _50$$37, _51$$37, _52$$38, _54$$38, _56$$38, _57$$38, _58$$38, _60$$39, _61$$39, _62$$39, _63$$39, _67$$40, _68$$40, _100$$40, _101$$40, _69$$41, _70$$41, _71$$42, _72$$42, _73$$43, _74$$43, _76$$43, _77$$45, _78$$46, _79$$47, _80$$48, _81$$48, _82$$49, _83$$49, _84$$50, _85$$50, _86$$51, _87$$52, _88$$53, _89$$54, _90$$55, _91$$56, _92$$57, _93$$58, _94$$59, _95$$60, _97$$62, _99$$63, _103$$69, _105$$70, _106$$70, _107$$71, _109$$71, _111$$71, _112$$71, _113$$71, _114$$72, _115$$72, _116$$72, _117$$72;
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
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_65);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_45$$7);
	ZVAL_UNDEF(&_46$$7);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_17$$9);
	ZVAL_UNDEF(&_18$$10);
	ZVAL_UNDEF(&_19$$10);
	ZVAL_UNDEF(&_21$$10);
	ZVAL_UNDEF(&_22$$12);
	ZVAL_UNDEF(&_23$$13);
	ZVAL_UNDEF(&_24$$14);
	ZVAL_UNDEF(&_25$$15);
	ZVAL_UNDEF(&_26$$15);
	ZVAL_UNDEF(&_27$$16);
	ZVAL_UNDEF(&_28$$16);
	ZVAL_UNDEF(&_29$$17);
	ZVAL_UNDEF(&_30$$17);
	ZVAL_UNDEF(&_31$$18);
	ZVAL_UNDEF(&_32$$19);
	ZVAL_UNDEF(&_33$$20);
	ZVAL_UNDEF(&_34$$21);
	ZVAL_UNDEF(&_35$$22);
	ZVAL_UNDEF(&_36$$23);
	ZVAL_UNDEF(&_37$$24);
	ZVAL_UNDEF(&_38$$25);
	ZVAL_UNDEF(&_39$$26);
	ZVAL_UNDEF(&_40$$27);
	ZVAL_UNDEF(&_42$$29);
	ZVAL_UNDEF(&_44$$30);
	ZVAL_UNDEF(&_48$$36);
	ZVAL_UNDEF(&_50$$37);
	ZVAL_UNDEF(&_51$$37);
	ZVAL_UNDEF(&_52$$38);
	ZVAL_UNDEF(&_54$$38);
	ZVAL_UNDEF(&_56$$38);
	ZVAL_UNDEF(&_57$$38);
	ZVAL_UNDEF(&_58$$38);
	ZVAL_UNDEF(&_60$$39);
	ZVAL_UNDEF(&_61$$39);
	ZVAL_UNDEF(&_62$$39);
	ZVAL_UNDEF(&_63$$39);
	ZVAL_UNDEF(&_67$$40);
	ZVAL_UNDEF(&_68$$40);
	ZVAL_UNDEF(&_100$$40);
	ZVAL_UNDEF(&_101$$40);
	ZVAL_UNDEF(&_69$$41);
	ZVAL_UNDEF(&_70$$41);
	ZVAL_UNDEF(&_71$$42);
	ZVAL_UNDEF(&_72$$42);
	ZVAL_UNDEF(&_73$$43);
	ZVAL_UNDEF(&_74$$43);
	ZVAL_UNDEF(&_76$$43);
	ZVAL_UNDEF(&_77$$45);
	ZVAL_UNDEF(&_78$$46);
	ZVAL_UNDEF(&_79$$47);
	ZVAL_UNDEF(&_80$$48);
	ZVAL_UNDEF(&_81$$48);
	ZVAL_UNDEF(&_82$$49);
	ZVAL_UNDEF(&_83$$49);
	ZVAL_UNDEF(&_84$$50);
	ZVAL_UNDEF(&_85$$50);
	ZVAL_UNDEF(&_86$$51);
	ZVAL_UNDEF(&_87$$52);
	ZVAL_UNDEF(&_88$$53);
	ZVAL_UNDEF(&_89$$54);
	ZVAL_UNDEF(&_90$$55);
	ZVAL_UNDEF(&_91$$56);
	ZVAL_UNDEF(&_92$$57);
	ZVAL_UNDEF(&_93$$58);
	ZVAL_UNDEF(&_94$$59);
	ZVAL_UNDEF(&_95$$60);
	ZVAL_UNDEF(&_97$$62);
	ZVAL_UNDEF(&_99$$63);
	ZVAL_UNDEF(&_103$$69);
	ZVAL_UNDEF(&_105$$70);
	ZVAL_UNDEF(&_106$$70);
	ZVAL_UNDEF(&_107$$71);
	ZVAL_UNDEF(&_109$$71);
	ZVAL_UNDEF(&_111$$71);
	ZVAL_UNDEF(&_112$$71);
	ZVAL_UNDEF(&_113$$71);
	ZVAL_UNDEF(&_114$$72);
	ZVAL_UNDEF(&_115$$72);
	ZVAL_UNDEF(&_116$$72);
	ZVAL_UNDEF(&_117$$72);
	ZEND_TLS zephir_method_cache _zephir_call_cache[12];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("dialect", 7, 1);
	}

	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZEPHIR_INIT_VAR(&schema_zv);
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
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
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
	if (Z_TYPE_P(&fields) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_4);
		zephir_string_to_char_array(&_4, &fields);
		_3 = &_4;
	} else {
		_3 = &fields;
	}
	zephir_is_iterable(_3, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 126);
	if (Z_TYPE_P(_3) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_3), _5)
		{
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY(&field, _5);
			ZEPHIR_OBS_NVAR(&_6$$3);
			zephir_array_fetch_long(&_6$$3, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 119);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_GT_LONG(&_6$$3, 1)) {
				compositeKey = 1;
				break;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, _3, "rewind", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_8 = 1;
		while (1) {
			if (_8) {
				_8 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _3, "next", &_zephir_call_cache[3]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_7, _3, "valid", &_zephir_call_cache[4]);
			zephir_check_call_status();
			if (!zend_is_true(&_7)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&field, _3, "current", &_zephir_call_cache[5]);
			zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_9$$5);
				zephir_array_fetch_long(&_9$$5, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 119);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_GT_LONG(&_9$$5, 1)) {
					compositeKey = 1;
					break;
				}
		}
	}
	if (Z_TYPE_P(&fields) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_11);
		zephir_string_to_char_array(&_11, &fields);
		_10 = &_11;
	} else {
		_10 = &fields;
	}
	zephir_is_iterable(_10, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 362);
	if (Z_TYPE_P(_10) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_10), _12)
		{
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY(&field, _12);
			ZEPHIR_INIT_NVAR(&definition);
			zephir_create_array(&definition, 1, 0);
			add_assoc_long_ex(&definition, SL("bindType"), 2);
			ZEPHIR_OBS_NVAR(&columnType);
			zephir_array_fetch_long(&columnType, &field, 2, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 138);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_13$$7);
			zephir_fast_strtolower(&_13$$7, &columnType);
			ZEPHIR_CPY_WRT(&columnType, &_13$$7);
			if (zephir_memnstr_str(&columnType, SL("bigint"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 154)) {
				ZEPHIR_INIT_NVAR(&_14$$8);
				ZVAL_LONG(&_14$$8, 14);
				zephir_array_update_string(&definition, SL("type"), &_14$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_15$$8);
				ZVAL_LONG(&_15$$8, 2);
				zephir_array_update_string(&definition, SL("bindType"), &_15$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("tinyint(1)"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 161)) {
				ZEPHIR_INIT_NVAR(&_16$$9);
				ZVAL_LONG(&_16$$9, 8);
				zephir_array_update_string(&definition, SL("type"), &_16$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_17$$9);
				ZVAL_LONG(&_17$$9, 5);
				zephir_array_update_string(&definition, SL("bindType"), &_17$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&columnType);
				ZVAL_STRING(&columnType, "boolean");
			} else if (zephir_memnstr_str(&columnType, SL("int"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 168)) {
				ZEPHIR_INIT_NVAR(&_18$$10);
				ZVAL_LONG(&_18$$10, 0);
				zephir_array_update_string(&definition, SL("type"), &_18$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_19$$10);
				ZVAL_LONG(&_19$$10, 1);
				zephir_array_update_string(&definition, SL("bindType"), &_19$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_20$$10 = !compositeKey;
				if (_20$$10) {
					ZEPHIR_OBS_NVAR(&_21$$10);
					zephir_array_fetch_long(&_21$$10, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 176);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_20$$10 = zephir_is_true(&_21$$10);
				}
				if (_20$$10) {
					zephir_array_update_string(&definition, SL("autoIncrement"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else if (zephir_memnstr_str(&columnType, SL("enum"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 183)) {
				ZEPHIR_INIT_NVAR(&_22$$12);
				ZVAL_LONG(&_22$$12, 5);
				zephir_array_update_string(&definition, SL("type"), &_22$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("datetime"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 192)) {
				ZEPHIR_INIT_NVAR(&_23$$13);
				ZVAL_LONG(&_23$$13, 4);
				zephir_array_update_string(&definition, SL("type"), &_23$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("date"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 197)) {
				ZEPHIR_INIT_NVAR(&_24$$14);
				ZVAL_LONG(&_24$$14, 1);
				zephir_array_update_string(&definition, SL("type"), &_24$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("decimal"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 206)) {
				ZEPHIR_INIT_NVAR(&_25$$15);
				ZVAL_LONG(&_25$$15, 3);
				zephir_array_update_string(&definition, SL("type"), &_25$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_26$$15);
				ZVAL_LONG(&_26$$15, 32);
				zephir_array_update_string(&definition, SL("bindType"), &_26$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("float"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 213)) {
				ZEPHIR_INIT_NVAR(&_27$$16);
				ZVAL_LONG(&_27$$16, 7);
				zephir_array_update_string(&definition, SL("type"), &_27$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_28$$16);
				ZVAL_LONG(&_28$$16, 32);
				zephir_array_update_string(&definition, SL("bindType"), &_28$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("real"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 220)) {
				ZEPHIR_INIT_NVAR(&_29$$17);
				ZVAL_LONG(&_29$$17, 7);
				zephir_array_update_string(&definition, SL("type"), &_29$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_30$$17);
				ZVAL_LONG(&_30$$17, 32);
				zephir_array_update_string(&definition, SL("bindType"), &_30$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("timestamp"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 231)) {
				ZEPHIR_INIT_NVAR(&_31$$18);
				ZVAL_LONG(&_31$$18, 17);
				zephir_array_update_string(&definition, SL("type"), &_31$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("varchar"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 240)) {
				ZEPHIR_INIT_NVAR(&_32$$19);
				ZVAL_LONG(&_32$$19, 2);
				zephir_array_update_string(&definition, SL("type"), &_32$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("char"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 245)) {
				ZEPHIR_INIT_NVAR(&_33$$20);
				ZVAL_LONG(&_33$$20, 5);
				zephir_array_update_string(&definition, SL("type"), &_33$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("text"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 250)) {
				ZEPHIR_INIT_NVAR(&_34$$21);
				ZVAL_LONG(&_34$$21, 6);
				zephir_array_update_string(&definition, SL("type"), &_34$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("tinyblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 261)) {
				ZEPHIR_INIT_NVAR(&_35$$22);
				ZVAL_LONG(&_35$$22, 10);
				zephir_array_update_string(&definition, SL("type"), &_35$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("mediumblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 263)) {
				ZEPHIR_INIT_NVAR(&_36$$23);
				ZVAL_LONG(&_36$$23, 12);
				zephir_array_update_string(&definition, SL("type"), &_36$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("longblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 265)) {
				ZEPHIR_INIT_NVAR(&_37$$24);
				ZVAL_LONG(&_37$$24, 13);
				zephir_array_update_string(&definition, SL("type"), &_37$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (zephir_memnstr_str(&columnType, SL("blob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 267)) {
				ZEPHIR_INIT_NVAR(&_38$$25);
				ZVAL_LONG(&_38$$25, 11);
				zephir_array_update_string(&definition, SL("type"), &_38$$25, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_39$$26);
				ZVAL_LONG(&_39$$26, 2);
				zephir_array_update_string(&definition, SL("type"), &_39$$26, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (zephir_memnstr_str(&columnType, SL("("), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 281)) {
				ZEPHIR_INIT_NVAR(&matches);
				ZVAL_NULL(&matches);
				ZEPHIR_INIT_NVAR(&_40$$27);
				zephir_preg_match(&_40$$27, &sizePattern, &columnType, &matches, 0, 0 , 0 );
				if (zephir_is_true(&_40$$27)) {
					ZEPHIR_OBS_NVAR(&matchOne);
					_41$$28 = zephir_array_isset_long_fetch(&matchOne, &matches, 1, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_41$$28) {
						ZEPHIR_INIT_NVAR(&_42$$29);
						ZVAL_LONG(&_42$$29, zephir_get_intval(&matchOne));
						zephir_array_update_string(&definition, SL("size"), &_42$$29, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					ZEPHIR_OBS_NVAR(&matchTwo);
					_43$$28 = zephir_array_isset_long_fetch(&matchTwo, &matches, 2, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_43$$28) {
						ZEPHIR_INIT_NVAR(&_44$$30);
						ZVAL_LONG(&_44$$30, zephir_get_intval(&matchTwo));
						zephir_array_update_string(&definition, SL("scale"), &_44$$30, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
			if (zephir_memnstr_str(&columnType, SL("unsigned"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 297)) {
				zephir_array_update_string(&definition, SL("unsigned"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (Z_TYPE_P(&oldColumn) == IS_NULL) {
				zephir_array_update_string(&definition, SL("first"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_string(&definition, SL("after"), &oldColumn, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_45$$7);
			zephir_array_fetch_long(&_45$$7, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 313);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (zephir_is_true(&_45$$7)) {
				zephir_array_update_string(&definition, SL("primary"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_46$$7);
			zephir_array_fetch_long(&_46$$7, &field, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 320);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_46$$7, 0)) {
				zephir_array_update_string(&definition, SL("notNull"), &__$false, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			hiddenFlag = 0;
			_47$$7 = zephir_array_isset_value_long(&field, 6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_47$$7) {
				ZEPHIR_OBS_NVAR(&_48$$36);
				zephir_array_fetch_long(&_48$$36, &field, 6, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 333);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				hiddenFlag = zephir_get_intval(&_48$$36);
			}
			_49$$7 = hiddenFlag == 2;
			if (!(_49$$7)) {
				_49$$7 = hiddenFlag == 3;
			}
			if (_49$$7) {
				ZEPHIR_INIT_NVAR(&_50$$37);
				ZVAL_STRING(&_50$$37, "");
				zephir_array_update_string(&definition, SL("generated"), &_50$$37, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_51$$37);
				ZVAL_BOOL(&_51$$37, (hiddenFlag == 3));
				zephir_array_update_string(&definition, SL("generationStored"), &_51$$37, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_52$$38);
				zephir_array_fetch_long(&_52$$38, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_53$$38 = Z_TYPE_P(&_52$$38) != IS_NULL;
				if (_53$$38) {
					ZEPHIR_OBS_NVAR(&_54$$38);
					zephir_array_fetch_long(&_54$$38, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_53$$38 = !ZEPHIR_IS_STRING_IDENTICAL(&_54$$38, "");
				}
				_55$$38 = _53$$38;
				if (_55$$38) {
					ZEPHIR_OBS_NVAR(&_56$$38);
					zephir_array_fetch_long(&_56$$38, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_57$$38);
					ZVAL_STRING(&_57$$38, "null");
					ZEPHIR_CALL_FUNCTION(&_58$$38, "strcasecmp", &_59, 35, &_56$$38, &_57$$38);
					zephir_check_call_status();
					_55$$38 = !ZEPHIR_IS_LONG_IDENTICAL(&_58$$38, 0);
				}
				if (_55$$38) {
					ZEPHIR_OBS_NVAR(&_60$$39);
					zephir_array_fetch_long(&_60$$39, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 350);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_61$$39);
					ZVAL_STRING(&_61$$39, "/(?:^')|(?:'$)/");
					ZEPHIR_INIT_NVAR(&_62$$39);
					ZVAL_STRING(&_62$$39, "");
					ZEPHIR_CALL_FUNCTION(&_63$$39, "preg_replace", &_64, 2, &_61$$39, &_62$$39, &_60$$39);
					zephir_check_call_status();
					zephir_array_update_string(&definition, SL("default"), &_63$$39, PH_COPY | PH_SEPARATE);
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
			ZEPHIR_INIT_NVAR(&_13$$7);
			object_init_ex(&_13$$7, phalcon_db_column_ce);
			zephir_constructor_start(&_13$$7);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$7, "__construct", &_zephir_call_cache[6], &columnName, &definition);
			zephir_check_call_status();
			zephir_constructor_finish(&_13$$7);
			zephir_array_append(&columns, &_13$$7, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 358);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&oldColumn, &columnName);
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, _10, "rewind", &_zephir_call_cache[7]);
		zephir_check_call_status();
		_66 = 1;
		while (1) {
			if (_66) {
				_66 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _10, "next", &_zephir_call_cache[8]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_65, _10, "valid", &_zephir_call_cache[9]);
			zephir_check_call_status();
			if (!zend_is_true(&_65)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&field, _10, "current", &_zephir_call_cache[10]);
			zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_67$$40);
				zephir_create_array(&_67$$40, 1, 0);
				add_assoc_long_ex(&_67$$40, SL("bindType"), 2);
				ZEPHIR_CPY_WRT(&definition, &_67$$40);
				ZEPHIR_OBS_NVAR(&columnType);
				zephir_array_fetch_long(&columnType, &field, 2, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 138);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_68$$40);
				zephir_fast_strtolower(&_68$$40, &columnType);
				ZEPHIR_CPY_WRT(&columnType, &_68$$40);
				if (zephir_memnstr_str(&columnType, SL("bigint"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 154)) {
					ZEPHIR_INIT_NVAR(&_69$$41);
					ZVAL_LONG(&_69$$41, 14);
					zephir_array_update_string(&definition, SL("type"), &_69$$41, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_70$$41);
					ZVAL_LONG(&_70$$41, 2);
					zephir_array_update_string(&definition, SL("bindType"), &_70$$41, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("tinyint(1)"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 161)) {
					ZEPHIR_INIT_NVAR(&_71$$42);
					ZVAL_LONG(&_71$$42, 8);
					zephir_array_update_string(&definition, SL("type"), &_71$$42, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_72$$42);
					ZVAL_LONG(&_72$$42, 5);
					zephir_array_update_string(&definition, SL("bindType"), &_72$$42, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&columnType);
					ZVAL_STRING(&columnType, "boolean");
				} else if (zephir_memnstr_str(&columnType, SL("int"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 168)) {
					ZEPHIR_INIT_NVAR(&_73$$43);
					ZVAL_LONG(&_73$$43, 0);
					zephir_array_update_string(&definition, SL("type"), &_73$$43, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_74$$43);
					ZVAL_LONG(&_74$$43, 1);
					zephir_array_update_string(&definition, SL("bindType"), &_74$$43, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_75$$43 = !compositeKey;
					if (_75$$43) {
						ZEPHIR_OBS_NVAR(&_76$$43);
						zephir_array_fetch_long(&_76$$43, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 176);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_75$$43 = zephir_is_true(&_76$$43);
					}
					if (_75$$43) {
						zephir_array_update_string(&definition, SL("autoIncrement"), &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else if (zephir_memnstr_str(&columnType, SL("enum"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 183)) {
					ZEPHIR_INIT_NVAR(&_77$$45);
					ZVAL_LONG(&_77$$45, 5);
					zephir_array_update_string(&definition, SL("type"), &_77$$45, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("datetime"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 192)) {
					ZEPHIR_INIT_NVAR(&_78$$46);
					ZVAL_LONG(&_78$$46, 4);
					zephir_array_update_string(&definition, SL("type"), &_78$$46, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("date"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 197)) {
					ZEPHIR_INIT_NVAR(&_79$$47);
					ZVAL_LONG(&_79$$47, 1);
					zephir_array_update_string(&definition, SL("type"), &_79$$47, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("decimal"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 206)) {
					ZEPHIR_INIT_NVAR(&_80$$48);
					ZVAL_LONG(&_80$$48, 3);
					zephir_array_update_string(&definition, SL("type"), &_80$$48, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_81$$48);
					ZVAL_LONG(&_81$$48, 32);
					zephir_array_update_string(&definition, SL("bindType"), &_81$$48, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("float"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 213)) {
					ZEPHIR_INIT_NVAR(&_82$$49);
					ZVAL_LONG(&_82$$49, 7);
					zephir_array_update_string(&definition, SL("type"), &_82$$49, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_83$$49);
					ZVAL_LONG(&_83$$49, 32);
					zephir_array_update_string(&definition, SL("bindType"), &_83$$49, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("real"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 220)) {
					ZEPHIR_INIT_NVAR(&_84$$50);
					ZVAL_LONG(&_84$$50, 7);
					zephir_array_update_string(&definition, SL("type"), &_84$$50, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_string(&definition, SL("isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_85$$50);
					ZVAL_LONG(&_85$$50, 32);
					zephir_array_update_string(&definition, SL("bindType"), &_85$$50, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("timestamp"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 231)) {
					ZEPHIR_INIT_NVAR(&_86$$51);
					ZVAL_LONG(&_86$$51, 17);
					zephir_array_update_string(&definition, SL("type"), &_86$$51, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("varchar"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 240)) {
					ZEPHIR_INIT_NVAR(&_87$$52);
					ZVAL_LONG(&_87$$52, 2);
					zephir_array_update_string(&definition, SL("type"), &_87$$52, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("char"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 245)) {
					ZEPHIR_INIT_NVAR(&_88$$53);
					ZVAL_LONG(&_88$$53, 5);
					zephir_array_update_string(&definition, SL("type"), &_88$$53, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("text"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 250)) {
					ZEPHIR_INIT_NVAR(&_89$$54);
					ZVAL_LONG(&_89$$54, 6);
					zephir_array_update_string(&definition, SL("type"), &_89$$54, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("tinyblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 261)) {
					ZEPHIR_INIT_NVAR(&_90$$55);
					ZVAL_LONG(&_90$$55, 10);
					zephir_array_update_string(&definition, SL("type"), &_90$$55, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("mediumblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 263)) {
					ZEPHIR_INIT_NVAR(&_91$$56);
					ZVAL_LONG(&_91$$56, 12);
					zephir_array_update_string(&definition, SL("type"), &_91$$56, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("longblob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 265)) {
					ZEPHIR_INIT_NVAR(&_92$$57);
					ZVAL_LONG(&_92$$57, 13);
					zephir_array_update_string(&definition, SL("type"), &_92$$57, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_memnstr_str(&columnType, SL("blob"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 267)) {
					ZEPHIR_INIT_NVAR(&_93$$58);
					ZVAL_LONG(&_93$$58, 11);
					zephir_array_update_string(&definition, SL("type"), &_93$$58, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_94$$59);
					ZVAL_LONG(&_94$$59, 2);
					zephir_array_update_string(&definition, SL("type"), &_94$$59, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				if (zephir_memnstr_str(&columnType, SL("("), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 281)) {
					ZEPHIR_INIT_NVAR(&matches);
					ZVAL_NULL(&matches);
					ZEPHIR_INIT_NVAR(&_95$$60);
					zephir_preg_match(&_95$$60, &sizePattern, &columnType, &matches, 0, 0 , 0 );
					if (zephir_is_true(&_95$$60)) {
						ZEPHIR_OBS_NVAR(&matchOne);
						_96$$61 = zephir_array_isset_long_fetch(&matchOne, &matches, 1, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_96$$61) {
							ZEPHIR_INIT_NVAR(&_97$$62);
							ZVAL_LONG(&_97$$62, zephir_get_intval(&matchOne));
							zephir_array_update_string(&definition, SL("size"), &_97$$62, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						ZEPHIR_OBS_NVAR(&matchTwo);
						_98$$61 = zephir_array_isset_long_fetch(&matchTwo, &matches, 2, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_98$$61) {
							ZEPHIR_INIT_NVAR(&_99$$63);
							ZVAL_LONG(&_99$$63, zephir_get_intval(&matchTwo));
							zephir_array_update_string(&definition, SL("scale"), &_99$$63, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
				}
				if (zephir_memnstr_str(&columnType, SL("unsigned"), "phalcon/Db/Adapter/Pdo/Sqlite.zep", 297)) {
					zephir_array_update_string(&definition, SL("unsigned"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				if (Z_TYPE_P(&oldColumn) == IS_NULL) {
					zephir_array_update_string(&definition, SL("first"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_update_string(&definition, SL("after"), &oldColumn, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_100$$40);
				zephir_array_fetch_long(&_100$$40, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 313);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&_100$$40)) {
					zephir_array_update_string(&definition, SL("primary"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_101$$40);
				zephir_array_fetch_long(&_101$$40, &field, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 320);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_LONG(&_101$$40, 0)) {
					zephir_array_update_string(&definition, SL("notNull"), &__$false, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				hiddenFlag = 0;
				_102$$40 = zephir_array_isset_value_long(&field, 6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_102$$40) {
					ZEPHIR_OBS_NVAR(&_103$$69);
					zephir_array_fetch_long(&_103$$69, &field, 6, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 333);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					hiddenFlag = zephir_get_intval(&_103$$69);
				}
				_104$$40 = hiddenFlag == 2;
				if (!(_104$$40)) {
					_104$$40 = hiddenFlag == 3;
				}
				if (_104$$40) {
					ZEPHIR_INIT_NVAR(&_105$$70);
					ZVAL_STRING(&_105$$70, "");
					zephir_array_update_string(&definition, SL("generated"), &_105$$70, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_106$$70);
					ZVAL_BOOL(&_106$$70, (hiddenFlag == 3));
					zephir_array_update_string(&definition, SL("generationStored"), &_106$$70, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_OBS_NVAR(&_107$$71);
					zephir_array_fetch_long(&_107$$71, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_108$$71 = Z_TYPE_P(&_107$$71) != IS_NULL;
					if (_108$$71) {
						ZEPHIR_OBS_NVAR(&_109$$71);
						zephir_array_fetch_long(&_109$$71, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_108$$71 = !ZEPHIR_IS_STRING_IDENTICAL(&_109$$71, "");
					}
					_110$$71 = _108$$71;
					if (_110$$71) {
						ZEPHIR_OBS_NVAR(&_111$$71);
						zephir_array_fetch_long(&_111$$71, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 345);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_112$$71);
						ZVAL_STRING(&_112$$71, "null");
						ZEPHIR_CALL_FUNCTION(&_113$$71, "strcasecmp", &_59, 35, &_111$$71, &_112$$71);
						zephir_check_call_status();
						_110$$71 = !ZEPHIR_IS_LONG_IDENTICAL(&_113$$71, 0);
					}
					if (_110$$71) {
						ZEPHIR_OBS_NVAR(&_114$$72);
						zephir_array_fetch_long(&_114$$72, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 350);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_115$$72);
						ZVAL_STRING(&_115$$72, "/(?:^')|(?:'$)/");
						ZEPHIR_INIT_NVAR(&_116$$72);
						ZVAL_STRING(&_116$$72, "");
						ZEPHIR_CALL_FUNCTION(&_117$$72, "preg_replace", &_64, 2, &_115$$72, &_116$$72, &_114$$72);
						zephir_check_call_status();
						zephir_array_update_string(&definition, SL("default"), &_117$$72, PH_COPY | PH_SEPARATE);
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
				ZEPHIR_INIT_NVAR(&_68$$40);
				object_init_ex(&_68$$40, phalcon_db_column_ce);
				zephir_constructor_start(&_68$$40);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_68$$40, "__construct", &_zephir_call_cache[11], &columnName, &definition);
				zephir_check_call_status();
				zephir_constructor_finish(&_68$$40);
				zephir_array_append(&columns, &_68$$40, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 358);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&oldColumn, &columnName);
		}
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
	zend_ulong _60;
	zend_bool _32, _7$$3, _10$$3, _20$$3, _33$$13, _36$$13, _46$$13;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, indexes, index, keyName, indexObjects, name, columns, describeIndexes, describeIndex, indexSql, _0, _1, _2, _3, *_4, _5, *_6, _31, *_57, _58, *_59, _9$$3, _12$$3, _13$$3, _14$$3, *_15$$3, _16$$3, *_17$$3, _19$$3, _22$$3, _23$$3, _8$$4, _11$$6, _18$$7, _21$$8, _24$$9, _25$$9, _26$$9, _27$$9, _28$$10, _29$$11, _30$$12, _35$$13, _38$$13, _39$$13, _40$$13, *_41$$13, _42$$13, *_43$$13, _45$$13, _48$$13, _49$$13, _34$$14, _37$$16, _44$$17, _47$$18, _50$$19, _51$$19, _52$$19, _53$$19, _54$$20, _55$$21, _56$$22, _62$$23, _63$$23, _64$$23;
	zend_string *table = NULL, *schema = NULL, *_61;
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
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_58);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_19$$3);
	ZVAL_UNDEF(&_22$$3);
	ZVAL_UNDEF(&_23$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_24$$9);
	ZVAL_UNDEF(&_25$$9);
	ZVAL_UNDEF(&_26$$9);
	ZVAL_UNDEF(&_27$$9);
	ZVAL_UNDEF(&_28$$10);
	ZVAL_UNDEF(&_29$$11);
	ZVAL_UNDEF(&_30$$12);
	ZVAL_UNDEF(&_35$$13);
	ZVAL_UNDEF(&_38$$13);
	ZVAL_UNDEF(&_39$$13);
	ZVAL_UNDEF(&_40$$13);
	ZVAL_UNDEF(&_42$$13);
	ZVAL_UNDEF(&_45$$13);
	ZVAL_UNDEF(&_48$$13);
	ZVAL_UNDEF(&_49$$13);
	ZVAL_UNDEF(&_34$$14);
	ZVAL_UNDEF(&_37$$16);
	ZVAL_UNDEF(&_44$$17);
	ZVAL_UNDEF(&_47$$18);
	ZVAL_UNDEF(&_50$$19);
	ZVAL_UNDEF(&_51$$19);
	ZVAL_UNDEF(&_52$$19);
	ZVAL_UNDEF(&_53$$19);
	ZVAL_UNDEF(&_54$$20);
	ZVAL_UNDEF(&_55$$21);
	ZVAL_UNDEF(&_56$$22);
	ZVAL_UNDEF(&_62$$23);
	ZVAL_UNDEF(&_63$$23);
	ZVAL_UNDEF(&_64$$23);
	ZEND_TLS zephir_method_cache _zephir_call_cache[23];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("dialect", 7, 1);
	}

	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZEPHIR_INIT_VAR(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	ZEPHIR_INIT_VAR(&indexes);
	array_init(&indexes);
	zephir_read_property_cached(&_1, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "describeIndexes", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 2);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fetchAll", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_5);
		zephir_string_to_char_array(&_5, &_0);
		_4 = &_5;
	} else {
		_4 = &_0;
	}
	zephir_is_iterable(_4, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 420);
	if (Z_TYPE_P(_4) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_4), _6)
		{
			ZEPHIR_INIT_NVAR(&index);
			ZVAL_COPY(&index, _6);
			ZEPHIR_OBS_NVAR(&keyName);
			zephir_array_fetch_string(&keyName, &index, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 382);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$3 = zephir_array_isset_value(&indexes, &keyName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_7$$3)) {
				ZEPHIR_INIT_NVAR(&_8$$4);
				array_init(&_8$$4);
				zephir_array_update_zval(&indexes, &keyName, &_8$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_fetch(&_9$$3, &indexes, &keyName, PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 388);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_10$$3 = zephir_array_isset_value_string(&_9$$3, SL("columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_10$$3)) {
				ZEPHIR_INIT_NVAR(&columns);
				array_init(&columns);
			} else {
				zephir_array_fetch(&_11$$6, &indexes, &keyName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&columns);
				zephir_array_fetch_string(&columns, &_11$$6, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_read_property_cached(&_12$$3, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_13$$3, &_12$$3, "describeIndex", &_zephir_call_cache[2], &keyName);
			zephir_check_call_status();
			ZVAL_LONG(&_14$$3, 2);
			ZEPHIR_CALL_METHOD_CACHED(&describeIndexes, this_ptr, "fetchAll", &_zephir_call_cache[3], &_13$$3, &_14$$3);
			zephir_check_call_status();
			if (Z_TYPE_P(&describeIndexes) == IS_STRING) {
				ZEPHIR_INIT_NVAR(&_16$$3);
				zephir_string_to_char_array(&_16$$3, &describeIndexes);
				_15$$3 = &_16$$3;
			} else {
				_15$$3 = &describeIndexes;
			}
			zephir_is_iterable(_15$$3, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 403);
			if (Z_TYPE_P(_15$$3) == IS_ARRAY) {
				ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_15$$3), _17$$3)
				{
					ZEPHIR_INIT_NVAR(&describeIndex);
					ZVAL_COPY(&describeIndex, _17$$3);
					ZEPHIR_OBS_NVAR(&_18$$7);
					zephir_array_fetch_string(&_18$$7, &describeIndex, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&columns, &_18$$7, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} ZEND_HASH_FOREACH_END();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _15$$3, "rewind", &_zephir_call_cache[4]);
				zephir_check_call_status();
				_20$$3 = 1;
				while (1) {
					if (_20$$3) {
						_20$$3 = 0;
					} else {
						ZEPHIR_CALL_METHOD_CACHED(NULL, _15$$3, "next", &_zephir_call_cache[5]);
						zephir_check_call_status();
					}
					ZEPHIR_CALL_METHOD_CACHED(&_19$$3, _15$$3, "valid", &_zephir_call_cache[6]);
					zephir_check_call_status();
					if (!zend_is_true(&_19$$3)) {
						break;
					}
					ZEPHIR_CALL_METHOD_CACHED(&describeIndex, _15$$3, "current", &_zephir_call_cache[7]);
					zephir_check_call_status();
						ZEPHIR_OBS_NVAR(&_21$$8);
						zephir_array_fetch_string(&_21$$8, &describeIndex, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&columns, &_21$$8, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
			}
			zephir_array_update_multi(&indexes, &columns, SL("zs"), 3, &keyName, SL("columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_read_property_cached(&_14$$3, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_22$$3, &_14$$3, "listIndexesSql", &_zephir_call_cache[8], &table_zv, &schema_zv, &keyName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&indexSql, this_ptr, "fetchColumn", &_zephir_call_cache[9], &_22$$3);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_23$$3);
			zephir_array_fetch_string(&_23$$3, &index, SL("unique"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 409);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (zephir_is_true(&_23$$3)) {
				ZEPHIR_INIT_NVAR(&_24$$9);
				ZEPHIR_INIT_NVAR(&_25$$9);
				ZVAL_STRING(&_25$$9, "# UNIQUE #i");
				ZEPHIR_INIT_NVAR(&_26$$9);
				ZEPHIR_INIT_NVAR(&_27$$9);
				ZVAL_STRING(&_27$$9, "# UNIQUE #i");
				zephir_preg_match(&_26$$9, &_27$$9, &indexSql, &_24$$9, 0, 0 , 0 );
				if (zephir_is_true(&_26$$9)) {
					ZEPHIR_INIT_NVAR(&_28$$10);
					ZVAL_STRING(&_28$$10, "UNIQUE");
					zephir_array_update_multi(&indexes, &_28$$10, SL("zs"), 3, &keyName, SL("type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_29$$11);
					ZVAL_STRING(&_29$$11, "PRIMARY");
					zephir_array_update_multi(&indexes, &_29$$11, SL("zs"), 3, &keyName, SL("type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				ZEPHIR_INIT_NVAR(&_30$$12);
				ZVAL_STRING(&_30$$12, "");
				zephir_array_update_multi(&indexes, &_30$$12, SL("zs"), 3, &keyName, SL("type"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, _4, "rewind", &_zephir_call_cache[10]);
		zephir_check_call_status();
		_32 = 1;
		while (1) {
			if (_32) {
				_32 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _4, "next", &_zephir_call_cache[11]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_31, _4, "valid", &_zephir_call_cache[12]);
			zephir_check_call_status();
			if (!zend_is_true(&_31)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&index, _4, "current", &_zephir_call_cache[13]);
			zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&keyName);
				zephir_array_fetch_string(&keyName, &index, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 382);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_33$$13 = zephir_array_isset_value(&indexes, &keyName);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_33$$13)) {
					ZEPHIR_INIT_NVAR(&_34$$14);
					array_init(&_34$$14);
					zephir_array_update_zval(&indexes, &keyName, &_34$$14, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_array_fetch(&_35$$13, &indexes, &keyName, PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 388);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_36$$13 = zephir_array_isset_value_string(&_35$$13, SL("columns"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_36$$13)) {
					ZEPHIR_INIT_NVAR(&columns);
					array_init(&columns);
				} else {
					zephir_array_fetch(&_37$$16, &indexes, &keyName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&columns);
					zephir_array_fetch_string(&columns, &_37$$16, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 391);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_read_property_cached(&_38$$13, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_39$$13, &_38$$13, "describeIndex", &_zephir_call_cache[14], &keyName);
				zephir_check_call_status();
				ZVAL_LONG(&_40$$13, 2);
				ZEPHIR_CALL_METHOD_CACHED(&describeIndexes, this_ptr, "fetchAll", &_zephir_call_cache[15], &_39$$13, &_40$$13);
				zephir_check_call_status();
				if (Z_TYPE_P(&describeIndexes) == IS_STRING) {
					ZEPHIR_INIT_NVAR(&_42$$13);
					zephir_string_to_char_array(&_42$$13, &describeIndexes);
					_41$$13 = &_42$$13;
				} else {
					_41$$13 = &describeIndexes;
				}
				zephir_is_iterable(_41$$13, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 403);
				if (Z_TYPE_P(_41$$13) == IS_ARRAY) {
					ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_41$$13), _43$$13)
					{
						ZEPHIR_INIT_NVAR(&describeIndex);
						ZVAL_COPY(&describeIndex, _43$$13);
						ZEPHIR_OBS_NVAR(&_44$$17);
						zephir_array_fetch_string(&_44$$17, &describeIndex, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&columns, &_44$$17, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} ZEND_HASH_FOREACH_END();
				} else {
					ZEPHIR_CALL_METHOD_CACHED(NULL, _41$$13, "rewind", &_zephir_call_cache[16]);
					zephir_check_call_status();
					_46$$13 = 1;
					while (1) {
						if (_46$$13) {
							_46$$13 = 0;
						} else {
							ZEPHIR_CALL_METHOD_CACHED(NULL, _41$$13, "next", &_zephir_call_cache[17]);
							zephir_check_call_status();
						}
						ZEPHIR_CALL_METHOD_CACHED(&_45$$13, _41$$13, "valid", &_zephir_call_cache[18]);
						zephir_check_call_status();
						if (!zend_is_true(&_45$$13)) {
							break;
						}
						ZEPHIR_CALL_METHOD_CACHED(&describeIndex, _41$$13, "current", &_zephir_call_cache[19]);
						zephir_check_call_status();
							ZEPHIR_OBS_NVAR(&_47$$18);
							zephir_array_fetch_string(&_47$$18, &describeIndex, SL("name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&columns, &_47$$18, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 400);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
				}
				zephir_array_update_multi(&indexes, &columns, SL("zs"), 3, &keyName, SL("columns"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_read_property_cached(&_40$$13, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_48$$13, &_40$$13, "listIndexesSql", &_zephir_call_cache[20], &table_zv, &schema_zv, &keyName);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&indexSql, this_ptr, "fetchColumn", &_zephir_call_cache[21], &_48$$13);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_49$$13);
				zephir_array_fetch_string(&_49$$13, &index, SL("unique"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 409);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&_49$$13)) {
					ZEPHIR_INIT_NVAR(&_50$$19);
					ZEPHIR_INIT_NVAR(&_51$$19);
					ZVAL_STRING(&_51$$19, "# UNIQUE #i");
					ZEPHIR_INIT_NVAR(&_52$$19);
					ZEPHIR_INIT_NVAR(&_53$$19);
					ZVAL_STRING(&_53$$19, "# UNIQUE #i");
					zephir_preg_match(&_52$$19, &_53$$19, &indexSql, &_50$$19, 0, 0 , 0 );
					if (zephir_is_true(&_52$$19)) {
						ZEPHIR_INIT_NVAR(&_54$$20);
						ZVAL_STRING(&_54$$20, "UNIQUE");
						zephir_array_update_multi(&indexes, &_54$$20, SL("zs"), 3, &keyName, SL("type"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_INIT_NVAR(&_55$$21);
						ZVAL_STRING(&_55$$21, "PRIMARY");
						zephir_array_update_multi(&indexes, &_55$$21, SL("zs"), 3, &keyName, SL("type"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					ZEPHIR_INIT_NVAR(&_56$$22);
					ZVAL_STRING(&_56$$22, "");
					zephir_array_update_multi(&indexes, &_56$$22, SL("zs"), 3, &keyName, SL("type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
	}
	ZEPHIR_INIT_VAR(&indexObjects);
	array_init(&indexObjects);
	if (Z_TYPE_P(&indexes) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_58);
		zephir_string_to_char_array(&_58, &indexes);
		_57 = &_58;
	} else {
		_57 = &indexes;
	}
	zephir_is_iterable(_57, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 430);
	ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(_57), _60, _61, _59)
	{
		ZEPHIR_INIT_NVAR(&name);
		if (_61 != NULL) { 
			ZVAL_STR_COPY(&name, _61);
		} else {
			ZVAL_LONG(&name, _60);
		}
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY(&index, _59);
		ZEPHIR_INIT_NVAR(&_62$$23);
		object_init_ex(&_62$$23, phalcon_db_index_ce);
		zephir_constructor_start(&_62$$23);
		ZEPHIR_OBS_NVAR(&_63$$23);
		zephir_array_fetch_string(&_63$$23, &index, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 425);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&_64$$23);
		zephir_array_fetch_string(&_64$$23, &index, SL("type"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 427);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_62$$23, "__construct", &_zephir_call_cache[22], &name, &_63$$23, &_64$$23);
		zephir_check_call_status();
		zephir_constructor_finish(&_62$$23);
		zephir_array_update_zval(&indexObjects, &name, &_62$$23, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} ZEND_HASH_FOREACH_END();
	RETURN_CCTOR(&indexObjects);
}

/**
 * Lists table references
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Sqlite, describeReferences)
{
	zval _32$$3, _60$$13, _67$$23;
	zend_ulong _64;
	zend_bool _34, _8$$3, _13$$6, _30$$6, _25$$7, _36$$13, _41$$16, _58$$16, _53$$17;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, position = 0, _22$$9, _27$$11, _50$$19, _55$$21;
	zval table_zv, schema_zv, references, reference, arrayReference, constraintName, referenceObjects, name, referencedSchema, referencedTable, columns, referencedColumns, referencedColumn, primaryKeys, primaryKey, column, _0, _1, _2, _3, *_4, _5, *_6, _33, *_61, _62, *_63, _7$$3, _31$$3, _9$$5, _10$$5, _11$$5, _12$$5, _29$$6, _14$$7, _15$$7, _16$$7, _17$$7, *_18$$7, _19$$7, *_20$$7, _24$$7, _21$$8, _23$$9, _26$$10, _28$$11, _35$$13, _59$$13, _37$$15, _38$$15, _39$$15, _40$$15, _57$$16, _42$$17, _43$$17, _44$$17, _45$$17, *_46$$17, _47$$17, *_48$$17, _52$$17, _49$$18, _51$$19, _54$$20, _56$$21, _66$$23, _68$$23;
	zend_string *table = NULL, *schema = NULL, *_65;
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
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_62);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_31$$3);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_29$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_24$$7);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_23$$9);
	ZVAL_UNDEF(&_26$$10);
	ZVAL_UNDEF(&_28$$11);
	ZVAL_UNDEF(&_35$$13);
	ZVAL_UNDEF(&_59$$13);
	ZVAL_UNDEF(&_37$$15);
	ZVAL_UNDEF(&_38$$15);
	ZVAL_UNDEF(&_39$$15);
	ZVAL_UNDEF(&_40$$15);
	ZVAL_UNDEF(&_57$$16);
	ZVAL_UNDEF(&_42$$17);
	ZVAL_UNDEF(&_43$$17);
	ZVAL_UNDEF(&_44$$17);
	ZVAL_UNDEF(&_45$$17);
	ZVAL_UNDEF(&_47$$17);
	ZVAL_UNDEF(&_52$$17);
	ZVAL_UNDEF(&_49$$18);
	ZVAL_UNDEF(&_51$$19);
	ZVAL_UNDEF(&_54$$20);
	ZVAL_UNDEF(&_56$$21);
	ZVAL_UNDEF(&_66$$23);
	ZVAL_UNDEF(&_68$$23);
	ZVAL_UNDEF(&_32$$3);
	ZVAL_UNDEF(&_60$$13);
	ZVAL_UNDEF(&_67$$23);
	ZEND_TLS zephir_method_cache _zephir_call_cache[19];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("dialect", 7, 1);
	}

	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZEPHIR_INIT_VAR(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	ZEPHIR_INIT_VAR(&references);
	array_init(&references);
	ZEPHIR_INIT_VAR(&primaryKeys);
	array_init(&primaryKeys);
	zephir_read_property_cached(&_1, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "describeReferences", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fetchAll", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_5);
		zephir_string_to_char_array(&_5, &_0);
		_4 = &_5;
	} else {
		_4 = &_0;
	}
	zephir_is_iterable(_4, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 507);
	if (Z_TYPE_P(_4) == IS_ARRAY) {
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_4), _6)
		{
			ZEPHIR_INIT_NVAR(&reference);
			ZVAL_COPY(&reference, _6);
			ZEPHIR_OBS_NVAR(&_7$$3);
			zephir_array_fetch_long(&_7$$3, &reference, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 452);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&constraintName);
			ZEPHIR_CONCAT_SV(&constraintName, "foreign_key_", &_7$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$3 = zephir_array_isset_value(&references, &constraintName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_8$$3)) {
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
				zephir_array_fetch(&_9$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedSchema);
				zephir_array_fetch_string(&referencedSchema, &_9$$5, SL("referencedSchema"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_10$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedTable);
				zephir_array_fetch_string(&referencedTable, &_10$$5, SL("referencedTable"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_11$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&columns);
				zephir_array_fetch_string(&columns, &_11$$5, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_12$$5, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&referencedColumns);
				zephir_array_fetch_string(&referencedColumns, &_12$$5, SL("referencedColumns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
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
				_13$$6 = zephir_array_isset_fetch(&primaryKey, &primaryKeys, &referencedTable, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_13$$6)) {
					ZEPHIR_INIT_NVAR(&primaryKey);
					array_init(&primaryKey);
					zephir_read_property_cached(&_15$$7, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_16$$7, &_15$$7, "describeColumns", &_zephir_call_cache[2], &referencedTable);
					zephir_check_call_status();
					ZVAL_LONG(&_17$$7, 3);
					ZEPHIR_CALL_METHOD_CACHED(&_14$$7, this_ptr, "fetchAll", &_zephir_call_cache[3], &_16$$7, &_17$$7);
					zephir_check_call_status();
					if (Z_TYPE_P(&_14$$7) == IS_STRING) {
						ZEPHIR_INIT_NVAR(&_19$$7);
						zephir_string_to_char_array(&_19$$7, &_14$$7);
						_18$$7 = &_19$$7;
					} else {
						_18$$7 = &_14$$7;
					}
					zephir_is_iterable(_18$$7, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 486);
					if (Z_TYPE_P(_18$$7) == IS_ARRAY) {
						ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_18$$7), _20$$7)
						{
							ZEPHIR_INIT_NVAR(&column);
							ZVAL_COPY(&column, _20$$7);
							ZEPHIR_OBS_NVAR(&_21$$8);
							zephir_array_fetch_long(&_21$$8, &column, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 479);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							position = zephir_get_intval(&_21$$8);
							if (position > 0) {
								_22$$9 = (position - 1);
								ZEPHIR_OBS_NVAR(&_23$$9);
								zephir_array_fetch_long(&_23$$9, &column, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 482);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_long(&primaryKey, _22$$9, &_23$$9, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						} ZEND_HASH_FOREACH_END();
					} else {
						ZEPHIR_CALL_METHOD_CACHED(NULL, _18$$7, "rewind", &_zephir_call_cache[4]);
						zephir_check_call_status();
						_25$$7 = 1;
						while (1) {
							if (_25$$7) {
								_25$$7 = 0;
							} else {
								ZEPHIR_CALL_METHOD_CACHED(NULL, _18$$7, "next", &_zephir_call_cache[5]);
								zephir_check_call_status();
							}
							ZEPHIR_CALL_METHOD_CACHED(&_24$$7, _18$$7, "valid", &_zephir_call_cache[6]);
							zephir_check_call_status();
							if (!zend_is_true(&_24$$7)) {
								break;
							}
							ZEPHIR_CALL_METHOD_CACHED(&column, _18$$7, "current", &_zephir_call_cache[7]);
							zephir_check_call_status();
								ZEPHIR_OBS_NVAR(&_26$$10);
								zephir_array_fetch_long(&_26$$10, &column, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 479);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								position = zephir_get_intval(&_26$$10);
								if (position > 0) {
									_27$$11 = (position - 1);
									ZEPHIR_OBS_NVAR(&_28$$11);
									zephir_array_fetch_long(&_28$$11, &column, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 482);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_update_long(&primaryKey, _27$$11, &_28$$11, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
						}
					}
					zephir_array_update_zval(&primaryKeys, &referencedTable, &primaryKey, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_29$$6);
				zephir_array_fetch_long(&_29$$6, &reference, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 489);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				position = zephir_get_intval(&_29$$6);
				ZEPHIR_OBS_NVAR(&referencedColumn);
				_30$$6 = zephir_array_isset_long_fetch(&referencedColumn, &primaryKey, position, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_30$$6)) {
					ZEPHIR_INIT_NVAR(&referencedColumn);
					ZVAL_NULL(&referencedColumn);
				}
			}
			ZEPHIR_OBS_NVAR(&_31$$3);
			zephir_array_fetch_long(&_31$$3, &reference, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&columns, &_31$$3, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&referencedColumns, &referencedColumn, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 497);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_32$$3);
			zephir_create_array(&_32$$3, 4, 0);
			zephir_array_update_string(&_32$$3, SL("referencedSchema"), &referencedSchema, PH_COPY | PH_SEPARATE);
			zephir_array_update_string(&_32$$3, SL("referencedTable"), &referencedTable, PH_COPY | PH_SEPARATE);
			zephir_array_update_string(&_32$$3, SL("columns"), &columns, PH_COPY | PH_SEPARATE);
			zephir_array_update_string(&_32$$3, SL("referencedColumns"), &referencedColumns, PH_COPY | PH_SEPARATE);
			zephir_array_update_zval(&references, &constraintName, &_32$$3, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, _4, "rewind", &_zephir_call_cache[8]);
		zephir_check_call_status();
		_34 = 1;
		while (1) {
			if (_34) {
				_34 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _4, "next", &_zephir_call_cache[9]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_33, _4, "valid", &_zephir_call_cache[10]);
			zephir_check_call_status();
			if (!zend_is_true(&_33)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&reference, _4, "current", &_zephir_call_cache[11]);
			zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_35$$13);
				zephir_array_fetch_long(&_35$$13, &reference, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 452);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&constraintName);
				ZEPHIR_CONCAT_SV(&constraintName, "foreign_key_", &_35$$13);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_36$$13 = zephir_array_isset_value(&references, &constraintName);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_36$$13)) {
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
					zephir_array_fetch(&_37$$15, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&referencedSchema);
					zephir_array_fetch_string(&referencedSchema, &_37$$15, SL("referencedSchema"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 460);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_fetch(&_38$$15, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&referencedTable);
					zephir_array_fetch_string(&referencedTable, &_38$$15, SL("referencedTable"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 461);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_fetch(&_39$$15, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&columns);
					zephir_array_fetch_string(&columns, &_39$$15, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 462);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_fetch(&_40$$15, &references, &constraintName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&referencedColumns);
					zephir_array_fetch_string(&referencedColumns, &_40$$15, SL("referencedColumns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 463);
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
					_41$$16 = zephir_array_isset_fetch(&primaryKey, &primaryKeys, &referencedTable, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_41$$16)) {
						ZEPHIR_INIT_NVAR(&primaryKey);
						array_init(&primaryKey);
						zephir_read_property_cached(&_43$$17, this_ptr, _zephir_prop_0, 615, PH_NOISY_CC | PH_READONLY);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_METHOD_CACHED(&_44$$17, &_43$$17, "describeColumns", &_zephir_call_cache[12], &referencedTable);
						zephir_check_call_status();
						ZVAL_LONG(&_45$$17, 3);
						ZEPHIR_CALL_METHOD_CACHED(&_42$$17, this_ptr, "fetchAll", &_zephir_call_cache[13], &_44$$17, &_45$$17);
						zephir_check_call_status();
						if (Z_TYPE_P(&_42$$17) == IS_STRING) {
							ZEPHIR_INIT_NVAR(&_47$$17);
							zephir_string_to_char_array(&_47$$17, &_42$$17);
							_46$$17 = &_47$$17;
						} else {
							_46$$17 = &_42$$17;
						}
						zephir_is_iterable(_46$$17, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 486);
						if (Z_TYPE_P(_46$$17) == IS_ARRAY) {
							ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_46$$17), _48$$17)
							{
								ZEPHIR_INIT_NVAR(&column);
								ZVAL_COPY(&column, _48$$17);
								ZEPHIR_OBS_NVAR(&_49$$18);
								zephir_array_fetch_long(&_49$$18, &column, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 479);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								position = zephir_get_intval(&_49$$18);
								if (position > 0) {
									_50$$19 = (position - 1);
									ZEPHIR_OBS_NVAR(&_51$$19);
									zephir_array_fetch_long(&_51$$19, &column, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 482);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_update_long(&primaryKey, _50$$19, &_51$$19, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
							} ZEND_HASH_FOREACH_END();
						} else {
							ZEPHIR_CALL_METHOD_CACHED(NULL, _46$$17, "rewind", &_zephir_call_cache[14]);
							zephir_check_call_status();
							_53$$17 = 1;
							while (1) {
								if (_53$$17) {
									_53$$17 = 0;
								} else {
									ZEPHIR_CALL_METHOD_CACHED(NULL, _46$$17, "next", &_zephir_call_cache[15]);
									zephir_check_call_status();
								}
								ZEPHIR_CALL_METHOD_CACHED(&_52$$17, _46$$17, "valid", &_zephir_call_cache[16]);
								zephir_check_call_status();
								if (!zend_is_true(&_52$$17)) {
									break;
								}
								ZEPHIR_CALL_METHOD_CACHED(&column, _46$$17, "current", &_zephir_call_cache[17]);
								zephir_check_call_status();
									ZEPHIR_OBS_NVAR(&_54$$20);
									zephir_array_fetch_long(&_54$$20, &column, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 479);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									position = zephir_get_intval(&_54$$20);
									if (position > 0) {
										_55$$21 = (position - 1);
										ZEPHIR_OBS_NVAR(&_56$$21);
										zephir_array_fetch_long(&_56$$21, &column, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 482);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_update_long(&primaryKey, _55$$21, &_56$$21, PH_COPY | PH_SEPARATE ZEPHIR_DEBUG_PARAMS_DUMMY);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									}
							}
						}
						zephir_array_update_zval(&primaryKeys, &referencedTable, &primaryKey, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					ZEPHIR_OBS_NVAR(&_57$$16);
					zephir_array_fetch_long(&_57$$16, &reference, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 489);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					position = zephir_get_intval(&_57$$16);
					ZEPHIR_OBS_NVAR(&referencedColumn);
					_58$$16 = zephir_array_isset_long_fetch(&referencedColumn, &primaryKey, position, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_58$$16)) {
						ZEPHIR_INIT_NVAR(&referencedColumn);
						ZVAL_NULL(&referencedColumn);
					}
				}
				ZEPHIR_OBS_NVAR(&_59$$13);
				zephir_array_fetch_long(&_59$$13, &reference, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&columns, &_59$$13, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 496);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&referencedColumns, &referencedColumn, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 497);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_60$$13);
				zephir_create_array(&_60$$13, 4, 0);
				zephir_array_update_string(&_60$$13, SL("referencedSchema"), &referencedSchema, PH_COPY | PH_SEPARATE);
				zephir_array_update_string(&_60$$13, SL("referencedTable"), &referencedTable, PH_COPY | PH_SEPARATE);
				zephir_array_update_string(&_60$$13, SL("columns"), &columns, PH_COPY | PH_SEPARATE);
				zephir_array_update_string(&_60$$13, SL("referencedColumns"), &referencedColumns, PH_COPY | PH_SEPARATE);
				zephir_array_update_zval(&references, &constraintName, &_60$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
	}
	ZEPHIR_INIT_VAR(&referenceObjects);
	array_init(&referenceObjects);
	if (Z_TYPE_P(&references) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_62);
		zephir_string_to_char_array(&_62, &references);
		_61 = &_62;
	} else {
		_61 = &references;
	}
	zephir_is_iterable(_61, 0, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 521);
	ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(_61), _64, _65, _63)
	{
		ZEPHIR_INIT_NVAR(&name);
		if (_65 != NULL) { 
			ZVAL_STR_COPY(&name, _65);
		} else {
			ZVAL_LONG(&name, _64);
		}
		ZEPHIR_INIT_NVAR(&arrayReference);
		ZVAL_COPY(&arrayReference, _63);
		ZEPHIR_INIT_NVAR(&_66$$23);
		object_init_ex(&_66$$23, phalcon_db_reference_ce);
		zephir_constructor_start(&_66$$23);
		ZEPHIR_INIT_NVAR(&_67$$23);
		zephir_create_array(&_67$$23, 4, 0);
		ZEPHIR_OBS_NVAR(&_68$$23);
		zephir_array_fetch_string(&_68$$23, &arrayReference, SL("referencedSchema"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 513);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_string(&_67$$23, SL("referencedSchema"), &_68$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_OBS_NVAR(&_68$$23);
		zephir_array_fetch_string(&_68$$23, &arrayReference, SL("referencedTable"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 514);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_string(&_67$$23, SL("referencedTable"), &_68$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_OBS_NVAR(&_68$$23);
		zephir_array_fetch_string(&_68$$23, &arrayReference, SL("columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 515);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_string(&_67$$23, SL("columns"), &_68$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_OBS_NVAR(&_68$$23);
		zephir_array_fetch_string(&_68$$23, &arrayReference, SL("referencedColumns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Sqlite.zep", 517);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_string(&_67$$23, SL("referencedColumns"), &_68$$23, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_66$$23, "__construct", &_zephir_call_cache[18], &name, &_67$$23);
		zephir_check_call_status();
		zephir_constructor_finish(&_66$$23);
		zephir_array_update_zval(&referenceObjects, &name, &_66$$23, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} ZEND_HASH_FOREACH_END();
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
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);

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

