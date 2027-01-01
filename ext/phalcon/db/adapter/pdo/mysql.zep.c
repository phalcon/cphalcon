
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
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/string.h"
#include "kernel/iterator.h"
#include "kernel/array.h"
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
 * Specific functions for the MySQL database system
 *
 *```php
 * use Phalcon\Db\Adapter\Pdo\Mysql;
 *
 * $config = [
 *     "host"     => "localhost",
 *     "dbname"   => "blog",
 *     "port"     => 3306,
 *     "username" => "sigma",
 *     "password" => "secret",
 * ];
 *
 * $connection = new Mysql($config);
 *```
 *
 * @phpstan-import-type db_dsn_defaults from DbTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Db_Adapter_Pdo_Mysql)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Db\\Adapter\\Pdo, Mysql, phalcon, db_adapter_pdo_mysql, phalcon_db_adapter_pdo_abstractpdo_ce, phalcon_db_adapter_pdo_mysql_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "mysql", sizeof("mysql") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_mysql_ce, SL("dialectType"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "mysql", sizeof("mysql") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_mysql_ce, SL("type"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Adds a foreign key to a table
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, addForeignKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval tableName_zv, schemaName_zv, *reference, reference_sub, foreignKeyCheck, _0, _1, _2, _4, _5, _3$$3;
	zend_string *tableName = NULL, *schemaName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&tableName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&reference_sub);
	ZVAL_UNDEF(&foreignKeyCheck);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(tableName)
		Z_PARAM_STR(schemaName)
		Z_PARAM_OBJECT_OF_CLASS(reference, phalcon_db_referenceinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	reference = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&tableName_zv);
	ZVAL_STR_COPY(&tableName_zv, tableName);
	zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "prepare", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 618, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "getForeignKeyChecks", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&foreignKeyCheck, this_ptr, "prepare", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, &foreignKeyCheck, "execute", &_zephir_call_cache[2]);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_2))) {
		ZEPHIR_INIT_VAR(&_3$$3);
		object_init_ex(&_3$$3, phalcon_db_exceptions_missingforeignkeychecks_ce);
		zephir_constructor_start(&_3$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$3, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$3);
		zephir_throw_exception_debug(&_3$$3, "phalcon/Db/Adapter/Pdo/Mysql.zep", 63);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 618, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, &_4, "addForeignKey", &_zephir_call_cache[5], &tableName_zv, &schemaName_zv, reference);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[4], &_5);
	zephir_check_call_status();
	RETURN_MM();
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
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, describeColumns)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[85];
	zephir_foreach_cursor _10;
	HashPosition _8;
	zval columns, definition;
	zval sizePattern, _6;
	zend_bool isMariaDb, _12$$3, _65$$3, _67$$3, _68$$3, _69$$3, _70$$3, _60$$42, _62$$42, _71$$51, _73$$54, _75$$54;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, __$true, __$false, columnName, columnType, defaultValue, extraValue, field, fields, generationExpression, matchOne, matchTwo, matches, oldColumn, _0, _1, _2, _3, _4, _5, _7, *_9, _11$$3, _64$$3, _66$$3, _80$$3, _82$$3, _13$$4, _14$$4, _15$$5, _16$$5, _17$$6, _18$$6, _19$$7, _20$$7, _21$$8, _22$$8, _23$$9, _24$$9, _25$$10, _26$$11, _27$$12, _28$$13, _29$$14, _30$$14, _31$$15, _32$$15, _33$$16, _34$$17, _35$$18, _36$$19, _37$$20, _38$$21, _39$$22, _40$$23, _41$$24, _42$$25, _43$$26, _44$$27, _45$$28, _46$$29, _47$$30, _48$$31, _49$$32, _50$$33, _51$$34, _52$$35, _53$$36, _54$$37, _55$$38, _56$$39, _57$$40, _58$$40, _59$$41, _61$$43, _63$$44, _72$$51, _74$$54, _76$$54, _77$$57, _78$$58, _79$$61, _81$$62;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&columnType);
	ZVAL_UNDEF(&defaultValue);
	ZVAL_UNDEF(&extraValue);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&generationExpression);
	ZVAL_UNDEF(&matchOne);
	ZVAL_UNDEF(&matchTwo);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&oldColumn);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_64$$3);
	ZVAL_UNDEF(&_66$$3);
	ZVAL_UNDEF(&_80$$3);
	ZVAL_UNDEF(&_82$$3);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$5);
	ZVAL_UNDEF(&_17$$6);
	ZVAL_UNDEF(&_18$$6);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_20$$7);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_22$$8);
	ZVAL_UNDEF(&_23$$9);
	ZVAL_UNDEF(&_24$$9);
	ZVAL_UNDEF(&_25$$10);
	ZVAL_UNDEF(&_26$$11);
	ZVAL_UNDEF(&_27$$12);
	ZVAL_UNDEF(&_28$$13);
	ZVAL_UNDEF(&_29$$14);
	ZVAL_UNDEF(&_30$$14);
	ZVAL_UNDEF(&_31$$15);
	ZVAL_UNDEF(&_32$$15);
	ZVAL_UNDEF(&_33$$16);
	ZVAL_UNDEF(&_34$$17);
	ZVAL_UNDEF(&_35$$18);
	ZVAL_UNDEF(&_36$$19);
	ZVAL_UNDEF(&_37$$20);
	ZVAL_UNDEF(&_38$$21);
	ZVAL_UNDEF(&_39$$22);
	ZVAL_UNDEF(&_40$$23);
	ZVAL_UNDEF(&_41$$24);
	ZVAL_UNDEF(&_42$$25);
	ZVAL_UNDEF(&_43$$26);
	ZVAL_UNDEF(&_44$$27);
	ZVAL_UNDEF(&_45$$28);
	ZVAL_UNDEF(&_46$$29);
	ZVAL_UNDEF(&_47$$30);
	ZVAL_UNDEF(&_48$$31);
	ZVAL_UNDEF(&_49$$32);
	ZVAL_UNDEF(&_50$$33);
	ZVAL_UNDEF(&_51$$34);
	ZVAL_UNDEF(&_52$$35);
	ZVAL_UNDEF(&_53$$36);
	ZVAL_UNDEF(&_54$$37);
	ZVAL_UNDEF(&_55$$38);
	ZVAL_UNDEF(&_56$$39);
	ZVAL_UNDEF(&_57$$40);
	ZVAL_UNDEF(&_58$$40);
	ZVAL_UNDEF(&_59$$41);
	ZVAL_UNDEF(&_61$$43);
	ZVAL_UNDEF(&_63$$44);
	ZVAL_UNDEF(&_72$$51);
	ZVAL_UNDEF(&_74$$54);
	ZVAL_UNDEF(&_76$$54);
	ZVAL_UNDEF(&_77$$57);
	ZVAL_UNDEF(&_78$$58);
	ZVAL_UNDEF(&_79$$61);
	ZVAL_UNDEF(&_81$$62);
	ZVAL_UNDEF(&sizePattern);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&definition);
	ZEND_TLS zend_string *_zephir_interned[18];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 85, __func__);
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
	isMariaDb = 0;
	ZEPHIR_INIT_VAR(&sizePattern);
	ZVAL_STRING(&sizePattern, "#\\(([0-9]+)(?:,\\s*([0-9]+))*\\)#");
	ZEPHIR_INIT_VAR(&columns);
	array_init(&columns);
	ZEPHIR_INIT_VAR(&definition);
	array_init(&definition);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 618, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "describeColumns", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&fields, this_ptr, "fetchAll", &_zephir_call_cache[1], &_1, &_2);
	zephir_check_call_status();
	zephir_memory_observe(&_3);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "pdo"), 619, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_3, "getAttribute", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	zephir_get_class_constant(&_5, zephir_fetch_class_str_ex(SL("PDO"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("ATTR_SERVER_VERSION"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_4, &_3, "getAttribute", &_zephir_call_cache[2], &_5);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_check_call_status();
	zephir_cast_to_string(&_6, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	isMariaDb = zephir_memnstr_str(&_6, SL("MariaDB"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 109);
	ZEPHIR_INIT_NVAR(&_7);
	_8 = zephir_foreach_init(&_7, &fields, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_7, _8, 0);
	while (1) {
		_9 = zephir_foreach_next(&_7, &_10, 0, NULL);
		if (!_9) {
			break;
		}
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _9);
			ZEPHIR_INIT_NVAR(&_11$$3);
			zephir_create_array(&_11$$3, 1, 0);
			zephir_array_add_key_long(&_11$$3, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), 2);
			ZEPHIR_CPY_WRT(&definition, &_11$$3);
			ZEPHIR_OBS_NVAR(&columnType);
			zephir_array_fetch_long(&columnType, &field, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 138);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_12$$3 = 1;
			if (_12$$3 == zephir_start_with_str(&columnType, SL("bigint"))) { goto zephir_switch_0_clause_0; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("mediumint"))) { goto zephir_switch_0_clause_1; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("smallint"))) { goto zephir_switch_0_clause_2; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("tinyint"))) { goto zephir_switch_0_clause_3; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("int"))) { goto zephir_switch_0_clause_4; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("bit"))) { goto zephir_switch_0_clause_5; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("enum"))) { goto zephir_switch_0_clause_6; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("datetime"))) { goto zephir_switch_0_clause_7; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("date"))) { goto zephir_switch_0_clause_8; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("decimal"))) { goto zephir_switch_0_clause_9; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("double"))) { goto zephir_switch_0_clause_10; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("float"))) { goto zephir_switch_0_clause_11; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("mediumblob"))) { goto zephir_switch_0_clause_12; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("longblob"))) { goto zephir_switch_0_clause_13; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("tinyblob"))) { goto zephir_switch_0_clause_14; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("blob"))) { goto zephir_switch_0_clause_15; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("timestamp"))) { goto zephir_switch_0_clause_16; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("time"))) { goto zephir_switch_0_clause_17; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("json"))) { goto zephir_switch_0_clause_18; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("longtext"))) { goto zephir_switch_0_clause_19; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("mediumtext"))) { goto zephir_switch_0_clause_20; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("tinytext"))) { goto zephir_switch_0_clause_21; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("text"))) { goto zephir_switch_0_clause_22; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("varchar"))) { goto zephir_switch_0_clause_23; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("char"))) { goto zephir_switch_0_clause_24; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("varbinary"))) { goto zephir_switch_0_clause_25; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("binary"))) { goto zephir_switch_0_clause_26; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("multipoint"))) { goto zephir_switch_0_clause_27; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("multilinestring"))) { goto zephir_switch_0_clause_28; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("multipolygon"))) { goto zephir_switch_0_clause_29; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("geometrycollection"))) { goto zephir_switch_0_clause_30; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("linestring"))) { goto zephir_switch_0_clause_31; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("polygon"))) { goto zephir_switch_0_clause_32; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("point"))) { goto zephir_switch_0_clause_33; }
			if (_12$$3 == zephir_start_with_str(&columnType, SL("geometry"))) { goto zephir_switch_0_clause_34; }
			goto zephir_switch_0_clause_35;
			zephir_switch_0_clause_0: ;
				ZEPHIR_INIT_NVAR(&_13$$4);
				ZVAL_LONG(&_13$$4, 14);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_13$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_14$$4);
				ZVAL_LONG(&_14$$4, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_14$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				ZEPHIR_INIT_NVAR(&_15$$5);
				ZVAL_LONG(&_15$$5, 21);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_15$$5, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_16$$5);
				ZVAL_LONG(&_16$$5, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_16$$5, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_INIT_NVAR(&_17$$6);
				ZVAL_LONG(&_17$$6, 22);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_17$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_18$$6);
				ZVAL_LONG(&_18$$6, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_18$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&_19$$7);
				ZVAL_LONG(&_19$$7, 26);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_19$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_20$$7);
				ZVAL_LONG(&_20$$7, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_20$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_INIT_NVAR(&_21$$8);
				ZVAL_LONG(&_21$$8, 0);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_21$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_22$$8);
				ZVAL_LONG(&_22$$8, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_22$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_5: ;
				ZEPHIR_INIT_NVAR(&_23$$9);
				ZVAL_LONG(&_23$$9, 19);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_23$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_24$$9);
				ZVAL_LONG(&_24$$9, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_24$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_6: ;
				ZEPHIR_INIT_NVAR(&_25$$10);
				ZVAL_LONG(&_25$$10, 18);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_25$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_INIT_NVAR(&_26$$11);
				ZVAL_LONG(&_26$$11, 4);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_26$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_8: ;
				ZEPHIR_INIT_NVAR(&_27$$12);
				ZVAL_LONG(&_27$$12, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_27$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_9: ;
				ZEPHIR_INIT_NVAR(&_28$$13);
				ZVAL_LONG(&_28$$13, 3);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_28$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_10: ;
				ZEPHIR_INIT_NVAR(&_29$$14);
				ZVAL_LONG(&_29$$14, 9);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_29$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_30$$14);
				ZVAL_LONG(&_30$$14, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_30$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_11: ;
				ZEPHIR_INIT_NVAR(&_31$$15);
				ZVAL_LONG(&_31$$15, 7);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_31$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_32$$15);
				ZVAL_LONG(&_32$$15, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "bindType"), &_32$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_12: ;
				ZEPHIR_INIT_NVAR(&_33$$16);
				ZVAL_LONG(&_33$$16, 12);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_33$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_13: ;
				ZEPHIR_INIT_NVAR(&_34$$17);
				ZVAL_LONG(&_34$$17, 13);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_34$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_14: ;
				ZEPHIR_INIT_NVAR(&_35$$18);
				ZVAL_LONG(&_35$$18, 10);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_35$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_15: ;
				ZEPHIR_INIT_NVAR(&_36$$19);
				ZVAL_LONG(&_36$$19, 11);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_36$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_16: ;
				ZEPHIR_INIT_NVAR(&_37$$20);
				ZVAL_LONG(&_37$$20, 17);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_37$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_17: ;
				ZEPHIR_INIT_NVAR(&_38$$21);
				ZVAL_LONG(&_38$$21, 20);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_38$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_18: ;
				ZEPHIR_INIT_NVAR(&_39$$22);
				ZVAL_LONG(&_39$$22, 15);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_39$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_19: ;
				ZEPHIR_INIT_NVAR(&_40$$23);
				ZVAL_LONG(&_40$$23, 24);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_40$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_20: ;
				ZEPHIR_INIT_NVAR(&_41$$24);
				ZVAL_LONG(&_41$$24, 23);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_41$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_21: ;
				ZEPHIR_INIT_NVAR(&_42$$25);
				ZVAL_LONG(&_42$$25, 25);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_42$$25, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_22: ;
				ZEPHIR_INIT_NVAR(&_43$$26);
				ZVAL_LONG(&_43$$26, 6);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_43$$26, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_23: ;
				ZEPHIR_INIT_NVAR(&_44$$27);
				ZVAL_LONG(&_44$$27, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_44$$27, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_24: ;
				ZEPHIR_INIT_NVAR(&_45$$28);
				ZVAL_LONG(&_45$$28, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_45$$28, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_25: ;
				ZEPHIR_INIT_NVAR(&_46$$29);
				ZVAL_LONG(&_46$$29, 28);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_46$$29, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_26: ;
				ZEPHIR_INIT_NVAR(&_47$$30);
				ZVAL_LONG(&_47$$30, 27);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_47$$30, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_27: ;
				ZEPHIR_INIT_NVAR(&_48$$31);
				ZVAL_LONG(&_48$$31, 44);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_48$$31, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_28: ;
				ZEPHIR_INIT_NVAR(&_49$$32);
				ZVAL_LONG(&_49$$32, 45);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_49$$32, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_29: ;
				ZEPHIR_INIT_NVAR(&_50$$33);
				ZVAL_LONG(&_50$$33, 46);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_50$$33, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_30: ;
				ZEPHIR_INIT_NVAR(&_51$$34);
				ZVAL_LONG(&_51$$34, 47);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_51$$34, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_31: ;
				ZEPHIR_INIT_NVAR(&_52$$35);
				ZVAL_LONG(&_52$$35, 42);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_52$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_32: ;
				ZEPHIR_INIT_NVAR(&_53$$36);
				ZVAL_LONG(&_53$$36, 43);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_53$$36, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_33: ;
				ZEPHIR_INIT_NVAR(&_54$$37);
				ZVAL_LONG(&_54$$37, 41);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_54$$37, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_34: ;
				ZEPHIR_INIT_NVAR(&_55$$38);
				ZVAL_LONG(&_55$$38, 40);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_55$$38, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_35: ;
				ZEPHIR_INIT_NVAR(&_56$$39);
				ZVAL_LONG(&_56$$39, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), &_56$$39, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_end: ;

			if (zephir_memnstr_str(&columnType, SL("("), "phalcon/Db/Adapter/Pdo/Mysql.zep", 446)) {
				ZEPHIR_INIT_NVAR(&matches);
				ZVAL_NULL(&matches);
				zephir_array_fetch_key(&_57$$40, &definition, ZEPHIR_INTERNED(_zephir_interned[3], "type"), PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 449);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_LONG(&_57$$40, 18)) {
					ZEPHIR_INIT_NVAR(&_59$$41);
					zephir_substr(&_59$$41, &columnType, 5 , -1 , 0);
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[5], "size"), &_59$$41, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_OBSERVE_IF_UNDEF(&matches);
					ZEPHIR_INIT_NVAR(&_58$$40);
					zephir_preg_match(&_58$$40, &sizePattern, &columnType, &matches, 0, NULL, NULL);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (zephir_is_true(&_58$$40)) {
						ZEPHIR_OBS_NVAR(&matchOne);
						_60$$42 = zephir_array_isset_long_fetch(&matchOne, &matches, 1, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_60$$42) {
							ZEPHIR_INIT_NVAR(&_61$$43);
							ZVAL_LONG(&_61$$43, zephir_get_intval(&matchOne));
							zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[5], "size"), &_61$$43, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						ZEPHIR_OBS_NVAR(&matchTwo);
						_62$$42 = zephir_array_isset_long_fetch(&matchTwo, &matches, 2, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_62$$42) {
							ZEPHIR_INIT_NVAR(&_63$$44);
							ZVAL_LONG(&_63$$44, zephir_get_intval(&matchTwo));
							zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[6], "scale"), &_63$$44, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
				}
			}
			if (zephir_memnstr_str(&columnType, SL("unsigned"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 465)) {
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
			ZEPHIR_OBS_NVAR(&_64$$3);
			zephir_array_fetch_long(&_64$$3, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 481);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_65$$3 = ZEPHIR_IS_STRING(&_64$$3, "PRI");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_65$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[10], "primary"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_66$$3);
			zephir_array_fetch_long(&_66$$3, &field, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 488);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_67$$3 = ZEPHIR_IS_STRING(&_66$$3, "YES");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_67$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[11], "notNull"), &__$false, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&extraValue);
			zephir_array_fetch_long(&extraValue, &field, 6, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 497);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_68$$3 = Z_TYPE_P(&extraValue) != IS_NULL;
			if (_68$$3) {
				_68$$3 = zephir_memnstr_str(&extraValue, SL("INVISIBLE"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 498);
			}
			if (_68$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[12], "invisible"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_69$$3 = Z_TYPE_P(&extraValue) != IS_NULL;
			if (_69$$3) {
				_70$$3 = zephir_memnstr_str(&extraValue, SL("VIRTUAL GENERATED"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 516);
				if (!(_70$$3)) {
					_70$$3 = zephir_memnstr_str(&extraValue, SL("STORED GENERATED"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 516);
				}
				_69$$3 = _70$$3;
			}
			if (_69$$3) {
				_71$$51 = zephir_array_isset_value_long(&field, 9);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_71$$51) {
					ZEPHIR_OBS_NVAR(&generationExpression);
					zephir_array_fetch_long(&generationExpression, &field, 9, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 518);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&generationExpression);
					ZVAL_STRING(&generationExpression, "");
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[13], "generated"), &generationExpression, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_72$$51);
				ZVAL_BOOL(&_72$$51, zephir_memnstr_str(&extraValue, SL("STORED"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 524));
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[14], "generationStored"), &_72$$51, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				_73$$54 = ZEPHIR_IS_STRING(&extraValue, "auto_increment");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_73$$54) {
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[15], "autoIncrement"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_74$$54);
				zephir_array_fetch_long(&_74$$54, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 544);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_75$$54 = Z_TYPE_P(&_74$$54) != IS_NULL;
				if (_75$$54) {
					ZEPHIR_OBS_NVAR(&_76$$54);
					zephir_array_fetch_long(&_76$$54, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 544);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_75$$54 = !ZEPHIR_IS_STRING_IDENTICAL(&_76$$54, "NULL");
				}
				if (_75$$54) {
					ZEPHIR_OBS_NVAR(&defaultValue);
					zephir_array_fetch_long(&defaultValue, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 545);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (isMariaDb) {
						ZEPHIR_CALL_METHOD_CACHED(&_77$$57, this_ptr, "unquoteDefault", &_zephir_call_cache[3], &defaultValue);
						zephir_check_call_status();
						ZEPHIR_CPY_WRT(&defaultValue, &_77$$57);
					}
					if (zephir_memnstr_str(&extraValue, SL("on update"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 551)) {
						ZEPHIR_INIT_NVAR(&_78$$58);
						ZEPHIR_CONCAT_VSV(&_78$$58, &defaultValue, " ", &extraValue);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[16], "default"), &_78$$58, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[16], "default"), &defaultValue, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					if (zephir_memnstr_str(&extraValue, SL("on update"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 557)) {
						ZEPHIR_INIT_NVAR(&_79$$61);
						ZEPHIR_CONCAT_SV(&_79$$61, "NULL ", &extraValue);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[16], "default"), &_79$$61, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
			ZEPHIR_OBS_NVAR(&_80$$3);
			zephir_array_fetch_long(&_80$$3, &field, 8, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 570);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_80$$3) != IS_NULL) {
				ZEPHIR_OBS_NVAR(&_81$$62);
				zephir_array_fetch_long(&_81$$62, &field, 8, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 571);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[17], "comment"), &_81$$62, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&columnName);
			zephir_array_fetch_long(&columnName, &field, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 577);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_82$$3);
			object_init_ex(&_82$$3, phalcon_db_column_ce);
			zephir_constructor_start(&_82$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_82$$3, "__construct", &_zephir_call_cache[4], &columnName, &definition);
			zephir_check_call_status();
			zephir_constructor_finish(&_82$$3);
			zephir_array_append(&columns, &_82$$3, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Mysql.zep", 578);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&oldColumn, &columnName);
	}
	ZEPHIR_INIT_NVAR(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&columns);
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
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, describeIndexes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[40];
	zval _21$$9;
	zephir_foreach_cursor _7, _39, _45$$17;
	HashPosition _5, _37, _43$$17;
	zval indexes, indexObjects, _48$$17;
	zend_bool invisible = 0, anyDirection = 0, _8$$3, _11$$3, _15$$3, _17$$3, _18$$3, _22$$3, _25$$3, _26$$3, _32$$3, _33$$3, _35$$3, _40$$17, _46$$19;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, __$true, columns, index, keyName, indexType, name, directions, collation, _0, _1, _2, _3, _4, *_6, _36, *_38, _10$$3, _13$$3, _14$$3, _19$$3, _27$$3, _34$$3, _9$$4, _12$$6, _16$$8, _20$$9, _23$$10, _24$$11, _28$$12, _29$$13, _30$$14, _31$$15, _42$$17, *_44$$17, _47$$17, _49$$17, _50$$17, _41$$18;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&keyName);
	ZVAL_UNDEF(&indexType);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&directions);
	ZVAL_UNDEF(&collation);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_36);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_19$$3);
	ZVAL_UNDEF(&_27$$3);
	ZVAL_UNDEF(&_34$$3);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_23$$10);
	ZVAL_UNDEF(&_24$$11);
	ZVAL_UNDEF(&_28$$12);
	ZVAL_UNDEF(&_29$$13);
	ZVAL_UNDEF(&_30$$14);
	ZVAL_UNDEF(&_31$$15);
	ZVAL_UNDEF(&_42$$17);
	ZVAL_UNDEF(&_47$$17);
	ZVAL_UNDEF(&_49$$17);
	ZVAL_UNDEF(&_50$$17);
	ZVAL_UNDEF(&_41$$18);
	ZVAL_UNDEF(&indexes);
	ZVAL_UNDEF(&indexObjects);
	ZVAL_UNDEF(&_48$$17);
	ZVAL_UNDEF(&_21$$9);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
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
	ZEPHIR_INIT_VAR(&indexes);
	array_init(&indexes);
	ZEPHIR_INIT_VAR(&indexObjects);
	array_init(&indexObjects);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 618, PH_NOISY_CC | PH_READONLY);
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
			zephir_array_fetch_key(&keyName, &index, ZEPHIR_INTERNED(_zephir_interned[1], "Key_name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 602);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&indexType);
			zephir_array_fetch_key(&indexType, &index, ZEPHIR_INTERNED(_zephir_interned[2], "Index_type"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 603);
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
			zephir_array_fetch(&_10$$3, &indexes, &keyName, PH_READONLY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 609);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_11$$3 = zephir_array_isset_value_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[3], "columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_11$$3)) {
				ZEPHIR_INIT_NVAR(&columns);
				array_init(&columns);
			} else {
				zephir_array_fetch(&_12$$6, &indexes, &keyName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 612);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&columns);
				zephir_array_fetch_key(&columns, &_12$$6, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 612);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_13$$3);
			zephir_array_fetch_key(&_13$$3, &index, ZEPHIR_INTERNED(_zephir_interned[4], "Column_name"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 615);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&columns, &_13$$3, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Mysql.zep", 615);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_multi(&indexes, &columns, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[3], "columns"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fetch(&_14$$3, &indexes, &keyName, PH_READONLY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 624);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_15$$3 = zephir_array_isset_value_key(&_14$$3, ZEPHIR_INTERNED(_zephir_interned[5], "directions"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_15$$3)) {
				ZEPHIR_INIT_NVAR(&directions);
				array_init(&directions);
			} else {
				zephir_array_fetch(&_16$$8, &indexes, &keyName, PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 627);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&directions);
				zephir_array_fetch_key(&directions, &_16$$8, ZEPHIR_INTERNED(_zephir_interned[5], "directions"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 627);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&collation);
			ZVAL_STRING(&collation, "");
			_17$$3 = zephir_array_isset_value_key(&index, ZEPHIR_INTERNED(_zephir_interned[6], "Collation"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_18$$3 = _17$$3;
			if (_18$$3) {
				ZEPHIR_OBS_NVAR(&_19$$3);
				zephir_array_fetch_key(&_19$$3, &index, ZEPHIR_INTERNED(_zephir_interned[6], "Collation"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 631);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_18$$3 = Z_TYPE_P(&_19$$3) != IS_NULL;
			}
			if (_18$$3) {
				ZEPHIR_OBS_NVAR(&_20$$9);
				zephir_array_fetch_key(&_20$$9, &index, ZEPHIR_INTERNED(_zephir_interned[6], "Collation"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 632);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_21$$9, &_20$$9);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&collation, &_21$$9);
			}
			_22$$3 = ZEPHIR_IS_STRING(&collation, "D");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_22$$3) {
				ZEPHIR_INIT_NVAR(&_23$$10);
				ZVAL_STRING(&_23$$10, "DESC");
				zephir_array_append(&directions, &_23$$10, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Mysql.zep", 636);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_24$$11);
				ZVAL_STRING(&_24$$11, "ASC");
				zephir_array_append(&directions, &_24$$11, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Mysql.zep", 638);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_update_multi(&indexes, &directions, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[5], "directions"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_25$$3 = ZEPHIR_IS_STRING(&keyName, "PRIMARY");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_25$$3) {
				ZEPHIR_INIT_NVAR(&_28$$12);
				ZVAL_STRING(&_28$$12, "PRIMARY");
				zephir_array_update_multi(&indexes, &_28$$12, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[8], "type"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				_26$$3 = ZEPHIR_IS_STRING(&indexType, "FULLTEXT");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_26$$3) {
					ZEPHIR_INIT_NVAR(&_29$$13);
					ZVAL_STRING(&_29$$13, "FULLTEXT");
					zephir_array_update_multi(&indexes, &_29$$13, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[8], "type"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_OBS_NVAR(&_27$$3);
					zephir_array_fetch_key(&_27$$3, &index, ZEPHIR_INTERNED(_zephir_interned[7], "Non_unique"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 647);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (ZEPHIR_IS_LONG(&_27$$3, 0)) {
						ZEPHIR_INIT_NVAR(&_30$$14);
						ZVAL_STRING(&_30$$14, "UNIQUE");
						zephir_array_update_multi(&indexes, &_30$$14, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[8], "type"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_INIT_NVAR(&_31$$15);
						ZVAL_STRING(&_31$$15, "");
						zephir_array_update_multi(&indexes, &_31$$15, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[8], "type"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
			_32$$3 = zephir_array_isset_value_key(&index, ZEPHIR_INTERNED(_zephir_interned[9], "Visible"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_33$$3 = _32$$3;
			if (_33$$3) {
				ZEPHIR_OBS_NVAR(&_34$$3);
				zephir_array_fetch_key(&_34$$3, &index, ZEPHIR_INTERNED(_zephir_interned[9], "Visible"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 658);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_35$$3 = ZEPHIR_IS_STRING(&_34$$3, "NO");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_33$$3 = _35$$3;
			}
			if (_33$$3) {
				zephir_array_update_multi(&indexes, &__$true, SL("zk"), 2, &keyName, ZEPHIR_INTERNED(_zephir_interned[10], "invisible"));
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
	ZEPHIR_INIT_NVAR(&_36);
	_37 = zephir_foreach_init(&_36, &indexes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_39 = zephir_foreach_cursor_at(&_36, _37, 0);
	while (1) {
		_38 = zephir_foreach_next(&_36, &_39, 0, &_3);
		if (!_38) {
			break;
		}
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_DEREF(&index, _38);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_3);
			invisible = 0;
			_40$$17 = zephir_array_isset_value_key(&index, ZEPHIR_INTERNED(_zephir_interned[10], "invisible"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_40$$17) {
				ZEPHIR_OBS_NVAR(&_41$$18);
				zephir_array_fetch_key(&_41$$18, &index, ZEPHIR_INTERNED(_zephir_interned[10], "invisible"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 666);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				invisible = zephir_get_boolval(&_41$$18);
			}
			ZEPHIR_OBS_NVAR(&directions);
			zephir_array_fetch_key(&directions, &index, ZEPHIR_INTERNED(_zephir_interned[5], "directions"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 674);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			anyDirection = 0;
			ZEPHIR_INIT_NVAR(&_42$$17);
			_43$$17 = zephir_foreach_init(&_42$$17, &directions, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_45$$17 = zephir_foreach_cursor_at(&_42$$17, _43$$17, 0);
			while (1) {
				_44$$17 = zephir_foreach_next(&_42$$17, &_45$$17, 0, NULL);
				if (!_44$$17) {
					break;
				}
				ZEPHIR_INIT_NVAR(&collation);
				ZVAL_COPY_DEREF(&collation, _44$$17);
					_46$$19 = ZEPHIR_IS_STRING(&collation, "DESC");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_46$$19) {
						anyDirection = 1;
						break;
					}
			}
			ZEPHIR_INIT_NVAR(&_42$$17);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(anyDirection)) {
				ZEPHIR_INIT_NVAR(&directions);
				array_init(&directions);
			}
			ZEPHIR_INIT_NVAR(&_47$$17);
			object_init_ex(&_47$$17, phalcon_db_index_ce);
			zephir_constructor_start(&_47$$17);
			ZEPHIR_INIT_NVAR(&_48$$17);
			zephir_create_array(&_48$$17, 4, 0);
			ZEPHIR_OBS_NVAR(&_49$$17);
			zephir_array_fetch_key(&_49$$17, &index, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 690);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_48$$17, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), &_49$$17, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_49$$17);
			zephir_array_fetch_key(&_49$$17, &index, ZEPHIR_INTERNED(_zephir_interned[8], "type"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 691);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_48$$17, ZEPHIR_INTERNED(_zephir_interned[8], "type"), &_49$$17, PH_COPY | PH_SEPARATE);
			ZEPHIR_INIT_NVAR(&_50$$17);
			ZVAL_BOOL(&_50$$17, invisible);
			zephir_array_update_key(&_48$$17, ZEPHIR_INTERNED(_zephir_interned[10], "invisible"), &_50$$17, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_48$$17, ZEPHIR_INTERNED(_zephir_interned[5], "directions"), &directions, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_47$$17, "__construct", &_zephir_call_cache[2], &name, &_48$$17);
			zephir_check_call_status();
			zephir_constructor_finish(&_47$$17);
			zephir_array_update_zval(&indexObjects, &name, &_47$$17, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_36);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&indexObjects);
}

/**
 * Lists table references
 *
 *```php
 * print_r(
 *     $connection->describeReferences("co_orders_x_products")
 * );
 *```
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, describeReferences)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, _0, _1, _2, _3;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&table_zv);
	ZVAL_STR_COPY(&table_zv, table);
	if (!schema) {
		ZVAL_NULL(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 618, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "describeReferences", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_3, 3);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "fetchAll", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "buildReferences", &_zephir_call_cache[2], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns PDO adapter DSN defaults as a key-value map.
 *
 * @phpstan-return db_dsn_defaults
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, getDsnDefaults)
{

	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_create_array(return_value, 1, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "charset"), SL("utf8mb4"));
	return;
}

/**
 * Recognizes a MySQL "server has gone away" / "Lost connection" failure
 * by the driver error code (2006 / 2013) with a message fallback.
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, isConnectionError)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1, _2, _5, _4$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, driverCode = 0;
	zval *exception, exception_sub, errorInfo, message, _0, _3$$3;

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&errorInfo);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, exception, ZEPHIR_INTERNED(_zephir_interned[0], "errorInfo"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&errorInfo, &_0);
	_1 = Z_TYPE_P(&errorInfo) == IS_ARRAY;
	if (_1) {
		_2 = zephir_array_isset_value_long(&errorInfo, 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = _2;
	}
	if (_1) {
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch_long(&_3$$3, &errorInfo, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Mysql.zep", 740);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		driverCode = zephir_get_intval(&_3$$3);
		_4$$3 = driverCode == 2006;
		if (!(_4$$3)) {
			_4$$3 = driverCode == 2013;
		}
		if (_4$$3) {
			RETURN_MM_BOOL(1);
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&message, exception, "getMessage", &_zephir_call_cache[0]);
	zephir_check_call_status();
	_5 = zephir_memnstr_str(&message, SL("server has gone away"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 749);
	if (!(_5)) {
		_5 = zephir_memnstr_str(&message, SL("Lost connection"), "phalcon/Db/Adapter/Pdo/Mysql.zep", 750);
	}
	RETURN_MM_BOOL(_5);
}

/**
 * Resolves a MariaDB `COLUMN_DEFAULT` literal to the value it represents.
 *
 * MariaDB quotes literal defaults to tell them apart from the expression
 * defaults it has supported since 10.2. Expression defaults arrive
 * unquoted, so an unmatched pair leaves the value untouched.
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Mysql, unquoteDefault)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval value_zv, _1, _3, _4, _5, _6, _7;
	zend_string *value = NULL;

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	_0 = zephir_fast_strlen_ev(&value_zv) < 2;
	if (!(_0)) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_substr(&_1, &value_zv, 0 , 1 , 0);
		_0 = !ZEPHIR_IS_STRING_IDENTICAL(&_1, "'");
	}
	_2 = _0;
	if (!(_2)) {
		ZEPHIR_INIT_VAR(&_3);
		zephir_substr(&_3, &value_zv, -1 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
		_2 = !ZEPHIR_IS_STRING_IDENTICAL(&_3, "'");
	}
	if (_2) {
		RETURN_MM_STR(zend_string_copy(value));
	}
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_INIT_VAR(&_5);
	zephir_substr(&_5, &value_zv, 1 , -1 , 0);
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "''");
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_STRING(&_7, "'");
	zephir_fast_str_replace(&_4, &_6, &_7, &_5);
	zephir_stripcslashes(return_value, &_4);
	RETURN_MM();
}

