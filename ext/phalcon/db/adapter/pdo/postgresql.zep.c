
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
#include "kernel/string.h"
#include "kernel/concat.h"
#include "kernel/exception.h"
#include "kernel/iterator.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Specific functions for the PostgreSQL database system
 *
 * ```php
 * use Phalcon\Db\Adapter\Pdo\Postgresql;
 *
 * $config = [
 *     "host"     => "localhost",
 *     "dbname"   => "blog",
 *     "port"     => 5432,
 *     "username" => "postgres",
 *     "password" => "secret",
 * ];
 *
 * $connection = new Postgresql($config);
 * ```
 *
 * @phpstan-import-type db_descriptor from DbTypes
 * @phpstan-import-type db_dsn_defaults from DbTypes
 * @phpstan-import-type db_table_definition from DbTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Db_Adapter_Pdo_Postgresql)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Db\\Adapter\\Pdo, Postgresql, phalcon, db_adapter_pdo_postgresql, phalcon_db_adapter_pdo_abstractpdo_ce, phalcon_db_adapter_pdo_postgresql_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "postgresql", sizeof("postgresql") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_postgresql_ce, SL("dialectType"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "pgsql", sizeof("pgsql") - 1);
		zephir_declare_typed_property(phalcon_db_adapter_pdo_postgresql_ce, SL("type"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Constructor for Phalcon\Db\Adapter\Pdo\Postgresql
 *
 * @phpstan-param db_descriptor $descriptor
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, __construct)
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
		ZVAL_STRING(&_1$$3, "Postgres does not allow the charset to be changed in the DSN.");
		ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", NULL, 8, &_1$$3);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_db_adapter_pdo_postgresql_ce, getThis(), "__construct", &_zephir_call_cache[0], &descriptor);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * This method is automatically called in Phalcon\Db\Adapter\Pdo
 * constructor. Call it when you need to restore a database connection.
 *
 * @phpstan-param db_descriptor $descriptor
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, connect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1, _2, _3, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *descriptor_param = NULL, __$null, schema, sql, _4, _6, _0$$3;
	zval descriptor;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&descriptor);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(descriptor, descriptor_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 0, 1, &descriptor_param);
	if (!descriptor_param) {
		ZEPHIR_INIT_VAR(&descriptor);
		array_init(&descriptor);
	} else {
		zephir_get_arrval(&descriptor, descriptor_param);
	}
	if (ZEPHIR_IS_EMPTY(&descriptor)) {
		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "descriptor"), 624, PH_NOISY_CC | PH_READONLY);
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
	zephir_memory_observe(&schema);
	_1 = zephir_array_isset_key_fetch(&schema, &descriptor, ZEPHIR_INTERNED(_zephir_interned[1], "schema"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_array_unset_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[1], "schema"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&schema);
		ZVAL_NULL(&schema);
	}
	_2 = zephir_array_isset_value_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "password"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = _2;
	if (_3) {
		zephir_memory_observe(&_4);
		zephir_array_fetch_key(&_4, &descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "password"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 87);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3 = Z_TYPE_P(&_4) == IS_STRING;
	}
	_5 = _3;
	if (_5) {
		zephir_memory_observe(&_6);
		zephir_array_fetch_key(&_6, &descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "password"), PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 88);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5 = zephir_fast_strlen_ev(&_6) == 0;
	}
	if (_5) {
		zephir_array_update_key(&descriptor, ZEPHIR_INTERNED(_zephir_interned[2], "password"), &__$null, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_db_adapter_pdo_postgresql_ce, getThis(), "connect", &_zephir_call_cache[0], &descriptor);
	zephir_check_call_status();
	if (!(ZEPHIR_IS_EMPTY(&schema))) {
		ZEPHIR_INIT_VAR(&sql);
		ZEPHIR_CONCAT_SVS(&sql, "SET search_path TO '", &schema, "'");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "execute", &_zephir_call_cache[1], &sql);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Creates a table
 *
 * @phpstan-param db_table_definition $definition
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, createTable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zephir_foreach_cursor _7$$6;
	HashPosition _5$$6;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval definition;
	zval tableName_zv, schemaName_zv, *definition_param = NULL, sql, queries, query, exception, columns, _3, _1$$3, _2$$4, _4$$6, *_6$$6, _8$$7, _9$$5, _10$$11, _11$$11;
	zend_string *tableName = NULL, *schemaName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&tableName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&queries);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$11);
	ZVAL_UNDEF(&_11$$11);
	ZVAL_UNDEF(&definition);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(tableName)
		Z_PARAM_STR(schemaName)
		ZEPHIR_Z_PARAM_ARRAY(definition, definition_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	definition_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&tableName_zv);
	ZVAL_STR_COPY(&tableName_zv, tableName);
	zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	zephir_get_arrval(&definition, definition_param);
	zephir_memory_observe(&columns);
	_0 = zephir_array_isset_key_fetch(&columns, &definition, ZEPHIR_INTERNED(_zephir_interned[0], "columns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_db_exceptions_tablemusthavecolumn_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 111);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&columns))) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_db_exceptions_tablemusthavecolumn_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 115);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "dialect"), 625, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&sql, &_3, "createTable", &_zephir_call_cache[2], &tableName_zv, &schemaName_zv, &definition);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&queries);
	zephir_fast_explode_str(&queries, SL(";"), &sql, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_fast_count_int(&queries) > 1) {

		/* try_start_1: */

			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "begin", &_zephir_call_cache[3]);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_INIT_NVAR(&_4$$6);
			_5$$6 = zephir_foreach_init(&_4$$6, &queries, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			_7$$6 = zephir_foreach_cursor_at(&_4$$6, _5$$6, 0);
			while (1) {
				_6$$6 = zephir_foreach_next(&_4$$6, &_7$$6, 0, NULL);
				if (!_6$$6) {
					break;
				}
				ZEPHIR_INIT_NVAR(&query);
				ZVAL_COPY_DEREF(&query, _6$$6);
					if (ZEPHIR_IS_EMPTY(&query)) {
						continue;
					}
					ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "query", &_zephir_call_cache[4]);
					zephir_check_call_status_or_jump(try_end_1);
					ZEPHIR_INIT_NVAR(&_8$$7);
					ZEPHIR_CONCAT_VS(&_8$$7, &query, ";");
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "query", &_zephir_call_cache[4], &_8$$7);
					zephir_check_call_status_or_jump(try_end_1);
			}
			ZEPHIR_INIT_NVAR(&_4$$6);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "commit", &_zephir_call_cache[5]);
			zephir_check_call_status_or_jump(try_end_1);
			RETURN_MM();

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_VAR(&_9$$5);
			ZVAL_OBJ(&_9$$5, EG(exception));
			Z_ADDREF_P(&_9$$5);
			if (zephir_is_instance_of(&_9$$5, SL("Throwable"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&exception, &_9$$5);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "rollback", &_zephir_call_cache[6]);
				zephir_check_call_status();
				zephir_throw_exception_debug(&exception, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 138);
				ZEPHIR_MM_RESTORE();
				return;
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[7]);
		zephir_check_call_status();
		zephir_memory_observe(&_10$$11);
		zephir_array_fetch_long(&_10$$11, &queries, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 141);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_11$$11);
		ZEPHIR_CONCAT_VS(&_11$$11, &_10$$11, ";");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[7], &_11$$11);
		zephir_check_call_status();
		RETURN_MM();
	}
	RETURN_MM_BOOL(1);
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
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, describeColumns)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[82];
	zephir_foreach_cursor _6;
	HashPosition _4;
	zend_bool isGenerated = 0, _7$$3, _58$$3, _60$$3, _62$$3, _63$$3, _65$$49, _66$$49, _69$$52;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_75 = NULL, *_78 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval table_zv, schema_zv, __$true, __$false, __$null, columns, columnType, fields, field, definition, oldColumn, columnName, charSize, numericSize, numericScale, generationExpression, _0, _1, _2, _3, *_5, _59$$3, _61$$3, _79$$3, _81$$3, _8$$4, _9$$4, _10$$5, _11$$5, _12$$6, _13$$6, _14$$7, _15$$7, _16$$8, _17$$8, _18$$9, _19$$9, _20$$10, _21$$11, _22$$12, _23$$12, _24$$13, _25$$13, _26$$14, _27$$14, _28$$15, _29$$15, _30$$16, _31$$16, _32$$17, _33$$18, _34$$19, _35$$20, _36$$21, _37$$22, _38$$23, _39$$24, _40$$25, _41$$26, _42$$27, _43$$28, _44$$29, _45$$30, _46$$31, _47$$32, _48$$33, _49$$34, _50$$35, _51$$36, _52$$37, _53$$38, _54$$39, _55$$40, _56$$41, _57$$42, _64$$48, _67$$49, _68$$52, _70$$52, _71$$54, _72$$54, _73$$54, _74$$54, _76$$54, _77$$54, _80$$56;
	zend_string *table = NULL, *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_zv);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&columnType);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&oldColumn);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&charSize);
	ZVAL_UNDEF(&numericSize);
	ZVAL_UNDEF(&numericScale);
	ZVAL_UNDEF(&generationExpression);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_59$$3);
	ZVAL_UNDEF(&_61$$3);
	ZVAL_UNDEF(&_79$$3);
	ZVAL_UNDEF(&_81$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_17$$8);
	ZVAL_UNDEF(&_18$$9);
	ZVAL_UNDEF(&_19$$9);
	ZVAL_UNDEF(&_20$$10);
	ZVAL_UNDEF(&_21$$11);
	ZVAL_UNDEF(&_22$$12);
	ZVAL_UNDEF(&_23$$12);
	ZVAL_UNDEF(&_24$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_28$$15);
	ZVAL_UNDEF(&_29$$15);
	ZVAL_UNDEF(&_30$$16);
	ZVAL_UNDEF(&_31$$16);
	ZVAL_UNDEF(&_32$$17);
	ZVAL_UNDEF(&_33$$18);
	ZVAL_UNDEF(&_34$$19);
	ZVAL_UNDEF(&_35$$20);
	ZVAL_UNDEF(&_36$$21);
	ZVAL_UNDEF(&_37$$22);
	ZVAL_UNDEF(&_38$$23);
	ZVAL_UNDEF(&_39$$24);
	ZVAL_UNDEF(&_40$$25);
	ZVAL_UNDEF(&_41$$26);
	ZVAL_UNDEF(&_42$$27);
	ZVAL_UNDEF(&_43$$28);
	ZVAL_UNDEF(&_44$$29);
	ZVAL_UNDEF(&_45$$30);
	ZVAL_UNDEF(&_46$$31);
	ZVAL_UNDEF(&_47$$32);
	ZVAL_UNDEF(&_48$$33);
	ZVAL_UNDEF(&_49$$34);
	ZVAL_UNDEF(&_50$$35);
	ZVAL_UNDEF(&_51$$36);
	ZVAL_UNDEF(&_52$$37);
	ZVAL_UNDEF(&_53$$38);
	ZVAL_UNDEF(&_54$$39);
	ZVAL_UNDEF(&_55$$40);
	ZVAL_UNDEF(&_56$$41);
	ZVAL_UNDEF(&_57$$42);
	ZVAL_UNDEF(&_64$$48);
	ZVAL_UNDEF(&_67$$49);
	ZVAL_UNDEF(&_68$$52);
	ZVAL_UNDEF(&_70$$52);
	ZVAL_UNDEF(&_71$$54);
	ZVAL_UNDEF(&_72$$54);
	ZVAL_UNDEF(&_73$$54);
	ZVAL_UNDEF(&_74$$54);
	ZVAL_UNDEF(&_76$$54);
	ZVAL_UNDEF(&_77$$54);
	ZVAL_UNDEF(&_80$$56);
	ZEND_TLS zend_string *_zephir_interned[15];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 82, __func__);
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
	ZEPHIR_INIT_VAR(&columns);
	array_init(&columns);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 625, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "describeColumns", &_zephir_call_cache[0], &table_zv, &schema_zv);
	zephir_check_call_status();
	ZVAL_LONG(&_2, 3);
	ZEPHIR_CALL_METHOD_CACHED(&fields, this_ptr, "fetchAll", &_zephir_call_cache[1], &_1, &_2);
	zephir_check_call_status();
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
			ZEPHIR_INIT_NVAR(&definition);
			zephir_create_array(&definition, 1, 0);
			zephir_array_add_key_long(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), 2);
			ZEPHIR_OBS_NVAR(&columnType);
			zephir_array_fetch_long(&columnType, &field, 1, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 188);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&charSize);
			zephir_array_fetch_long(&charSize, &field, 2, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 189);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&numericSize);
			zephir_array_fetch_long(&numericSize, &field, 3, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 190);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&numericScale);
			zephir_array_fetch_long(&numericScale, &field, 4, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 191);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$3 = 1;
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("boolean"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 209)) { goto zephir_switch_0_clause_0; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("bigint"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 221)) { goto zephir_switch_0_clause_1; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("mediumint"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 231)) { goto zephir_switch_0_clause_2; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("smallint"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 241)) { goto zephir_switch_0_clause_3; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("tinyint"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 251)) { goto zephir_switch_0_clause_4; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("int"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 264)) { goto zephir_switch_0_clause_5; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("bit"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 274)) { goto zephir_switch_0_clause_6; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("enum"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 283)) { goto zephir_switch_0_clause_7; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("datetime"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 291)) { goto zephir_switch_0_clause_8; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("date"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 300)) { goto zephir_switch_0_clause_9; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("decimal"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 310)) { goto zephir_switch_0_clause_10; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("numeric"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 311)) { goto zephir_switch_0_clause_11; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("double precision"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 322)) { goto zephir_switch_0_clause_12; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("float"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 333)) { goto zephir_switch_0_clause_13; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("real"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 334)) { goto zephir_switch_0_clause_14; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("mediumblob"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 345)) { goto zephir_switch_0_clause_15; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("longblob"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 353)) { goto zephir_switch_0_clause_16; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("tinyblob"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 361)) { goto zephir_switch_0_clause_17; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("blob"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 369)) { goto zephir_switch_0_clause_18; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("timestamp"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 377)) { goto zephir_switch_0_clause_19; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("time"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 385)) { goto zephir_switch_0_clause_20; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("jsonb"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 393)) { goto zephir_switch_0_clause_21; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("json"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 401)) { goto zephir_switch_0_clause_22; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("longtext"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 409)) { goto zephir_switch_0_clause_23; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("mediumtext"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 417)) { goto zephir_switch_0_clause_24; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("tinytext"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 425)) { goto zephir_switch_0_clause_25; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("text"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 433)) { goto zephir_switch_0_clause_26; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("varying"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 441)) { goto zephir_switch_0_clause_27; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("varchar"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 442)) { goto zephir_switch_0_clause_28; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("char"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 451)) { goto zephir_switch_0_clause_29; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("uuid"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 460)) { goto zephir_switch_0_clause_30; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("bytea"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 468)) { goto zephir_switch_0_clause_31; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("inet"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 476)) { goto zephir_switch_0_clause_32; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("cidr"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 484)) { goto zephir_switch_0_clause_33; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("macaddr"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 492)) { goto zephir_switch_0_clause_34; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("int4range"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 501)) { goto zephir_switch_0_clause_35; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("int8range"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 506)) { goto zephir_switch_0_clause_36; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("numrange"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 511)) { goto zephir_switch_0_clause_37; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("tstzrange"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 516)) { goto zephir_switch_0_clause_38; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("tsrange"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 521)) { goto zephir_switch_0_clause_39; }
			if (_7$$3 == zephir_memnstr_str(&columnType, SL("daterange"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 526)) { goto zephir_switch_0_clause_40; }
			goto zephir_switch_0_clause_41;
			zephir_switch_0_clause_0: ;
				ZEPHIR_INIT_NVAR(&_8$$4);
				ZVAL_LONG(&_8$$4, 8);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_8$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_9$$4);
				ZVAL_LONG(&_9$$4, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_9$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				ZEPHIR_INIT_NVAR(&_10$$5);
				ZVAL_LONG(&_10$$5, 14);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_10$$5, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_11$$5);
				ZVAL_LONG(&_11$$5, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_11$$5, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_INIT_NVAR(&_12$$6);
				ZVAL_LONG(&_12$$6, 21);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_12$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_13$$6);
				ZVAL_LONG(&_13$$6, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_13$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&_14$$7);
				ZVAL_LONG(&_14$$7, 22);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_14$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_15$$7);
				ZVAL_LONG(&_15$$7, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_15$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_INIT_NVAR(&_16$$8);
				ZVAL_LONG(&_16$$8, 26);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_16$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_17$$8);
				ZVAL_LONG(&_17$$8, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_17$$8, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_5: ;
				ZEPHIR_INIT_NVAR(&_18$$9);
				ZVAL_LONG(&_18$$9, 0);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_18$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_19$$9);
				ZVAL_LONG(&_19$$9, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_19$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_6: ;
				ZEPHIR_INIT_NVAR(&_20$$10);
				ZVAL_LONG(&_20$$10, 19);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_20$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &numericSize, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_INIT_NVAR(&_21$$11);
				ZVAL_LONG(&_21$$11, 18);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_21$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_8: ;
				ZEPHIR_INIT_NVAR(&_22$$12);
				ZVAL_LONG(&_22$$12, 4);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_22$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_23$$12);
				ZVAL_LONG(&_23$$12, 0);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &_23$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_9: ;
				ZEPHIR_INIT_NVAR(&_24$$13);
				ZVAL_LONG(&_24$$13, 1);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_24$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_25$$13);
				ZVAL_LONG(&_25$$13, 0);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &_25$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_10: ;
			zephir_switch_0_clause_11: ;
				ZEPHIR_INIT_NVAR(&_26$$14);
				ZVAL_LONG(&_26$$14, 3);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_26$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &numericSize, PH_COPY | PH_SEPARATE);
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
				goto zephir_switch_0_end;
			zephir_switch_0_clause_12: ;
				ZEPHIR_INIT_NVAR(&_28$$15);
				ZVAL_LONG(&_28$$15, 9);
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
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &numericSize, PH_COPY | PH_SEPARATE);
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
				goto zephir_switch_0_end;
			zephir_switch_0_clause_13: ;
			zephir_switch_0_clause_14: ;
				ZEPHIR_INIT_NVAR(&_30$$16);
				ZVAL_LONG(&_30$$16, 7);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_30$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[3], "isNumeric"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &numericSize, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_31$$16);
				ZVAL_LONG(&_31$$16, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[1], "bindType"), &_31$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_15: ;
				ZEPHIR_INIT_NVAR(&_32$$17);
				ZVAL_LONG(&_32$$17, 12);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_32$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_16: ;
				ZEPHIR_INIT_NVAR(&_33$$18);
				ZVAL_LONG(&_33$$18, 13);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_33$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_17: ;
				ZEPHIR_INIT_NVAR(&_34$$19);
				ZVAL_LONG(&_34$$19, 10);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_34$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_18: ;
				ZEPHIR_INIT_NVAR(&_35$$20);
				ZVAL_LONG(&_35$$20, 11);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_35$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_19: ;
				ZEPHIR_INIT_NVAR(&_36$$21);
				ZVAL_LONG(&_36$$21, 17);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_36$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_20: ;
				ZEPHIR_INIT_NVAR(&_37$$22);
				ZVAL_LONG(&_37$$22, 20);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_37$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_21: ;
				ZEPHIR_INIT_NVAR(&_38$$23);
				ZVAL_LONG(&_38$$23, 16);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_38$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_22: ;
				ZEPHIR_INIT_NVAR(&_39$$24);
				ZVAL_LONG(&_39$$24, 15);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_39$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_23: ;
				ZEPHIR_INIT_NVAR(&_40$$25);
				ZVAL_LONG(&_40$$25, 24);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_40$$25, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_24: ;
				ZEPHIR_INIT_NVAR(&_41$$26);
				ZVAL_LONG(&_41$$26, 23);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_41$$26, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_25: ;
				ZEPHIR_INIT_NVAR(&_42$$27);
				ZVAL_LONG(&_42$$27, 25);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_42$$27, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_26: ;
				ZEPHIR_INIT_NVAR(&_43$$28);
				ZVAL_LONG(&_43$$28, 6);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_43$$28, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_27: ;
			zephir_switch_0_clause_28: ;
				ZEPHIR_INIT_NVAR(&_44$$29);
				ZVAL_LONG(&_44$$29, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_44$$29, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &charSize, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_29: ;
				ZEPHIR_INIT_NVAR(&_45$$30);
				ZVAL_LONG(&_45$$30, 5);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_45$$30, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &charSize, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_30: ;
				ZEPHIR_INIT_NVAR(&_46$$31);
				ZVAL_LONG(&_46$$31, 29);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_46$$31, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_31: ;
				ZEPHIR_INIT_NVAR(&_47$$32);
				ZVAL_LONG(&_47$$32, 30);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_47$$32, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_32: ;
				ZEPHIR_INIT_NVAR(&_48$$33);
				ZVAL_LONG(&_48$$33, 31);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_48$$33, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_33: ;
				ZEPHIR_INIT_NVAR(&_49$$34);
				ZVAL_LONG(&_49$$34, 32);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_49$$34, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_34: ;
				ZEPHIR_INIT_NVAR(&_50$$35);
				ZVAL_LONG(&_50$$35, 33);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_50$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_35: ;
				ZEPHIR_INIT_NVAR(&_51$$36);
				ZVAL_LONG(&_51$$36, 34);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_51$$36, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_36: ;
				ZEPHIR_INIT_NVAR(&_52$$37);
				ZVAL_LONG(&_52$$37, 35);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_52$$37, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_37: ;
				ZEPHIR_INIT_NVAR(&_53$$38);
				ZVAL_LONG(&_53$$38, 36);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_53$$38, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_38: ;
				ZEPHIR_INIT_NVAR(&_54$$39);
				ZVAL_LONG(&_54$$39, 38);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_54$$39, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_39: ;
				ZEPHIR_INIT_NVAR(&_55$$40);
				ZVAL_LONG(&_55$$40, 37);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_55$$40, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_40: ;
				ZEPHIR_INIT_NVAR(&_56$$41);
				ZVAL_LONG(&_56$$41, 39);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_56$$41, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_41: ;
				ZEPHIR_INIT_NVAR(&_57$$42);
				ZVAL_LONG(&_57$$42, 2);
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[2], "type"), &_57$$42, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_end: ;

			_58$$3 = zephir_memnstr_str(&columnType, SL("ARRAY"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 547);
			if (!(_58$$3)) {
				_58$$3 = zephir_memnstr_str(&columnType, SL("[]"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 547);
			}
			if (_58$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[5], "array"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (Z_TYPE_P(&oldColumn) == IS_NULL) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[6], "first"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[7], "after"), &oldColumn, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_59$$3);
			zephir_array_fetch_long(&_59$$3, &field, 6, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 563);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_60$$3 = ZEPHIR_IS_STRING(&_59$$3, "PRI");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_60$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[8], "primary"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_61$$3);
			zephir_array_fetch_long(&_61$$3, &field, 5, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 570);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_62$$3 = ZEPHIR_IS_STRING(&_61$$3, "YES");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_62$$3) {
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[9], "notNull"), &__$false, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			isGenerated = 0;
			_63$$3 = zephir_array_isset_value_long(&field, 11);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_63$$3) {
				ZEPHIR_OBS_NVAR(&_64$$48);
				zephir_array_fetch_long(&_64$$48, &field, 11, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 581);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				isGenerated = (ZEPHIR_IS_STRING_IDENTICAL(&_64$$48, "ALWAYS"));
			}
			if (isGenerated) {
				_65$$49 = zephir_array_isset_value_long(&field, 12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_66$$49 = _65$$49;
				if (_66$$49) {
					ZEPHIR_OBS_NVAR(&_67$$49);
					zephir_array_fetch_long(&_67$$49, &field, 12, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 585);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_66$$49 = Z_TYPE_P(&_67$$49) != IS_NULL;
				}
				if (_66$$49) {
					ZEPHIR_OBS_NVAR(&generationExpression);
					zephir_array_fetch_long(&generationExpression, &field, 12, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 586);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&generationExpression);
					ZVAL_STRING(&generationExpression, "");
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[10], "generated"), &generationExpression, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[11], "generationStored"), &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_68$$52);
				zephir_array_fetch_long(&_68$$52, &field, 7, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 597);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_69$$52 = ZEPHIR_IS_STRING(&_68$$52, "auto_increment");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_69$$52) {
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[12], "autoIncrement"), &__$true, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&_70$$52);
				zephir_array_fetch_long(&_70$$52, &field, 9, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 604);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&_70$$52) != IS_NULL) {
					ZEPHIR_OBS_NVAR(&_71$$54);
					zephir_array_fetch_long(&_71$$54, &field, 9, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 609);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_72$$54);
					ZVAL_STRING(&_72$$54, "/(?:^')|(?:'?::[[:alnum:][:space:]]+$)/");
					ZEPHIR_INIT_NVAR(&_73$$54);
					ZVAL_STRING(&_73$$54, "");
					ZEPHIR_CALL_FUNCTION(&_74$$54, "preg_replace", &_75, 2, &_72$$54, &_73$$54, &_71$$54);
					zephir_check_call_status();
					zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[13], "default"), &_74$$54, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_fetch_key(&_76$$54, &definition, ZEPHIR_INTERNED(_zephir_interned[13], "default"), PH_NOISY | PH_READONLY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 611);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_72$$54);
					ZVAL_STRING(&_72$$54, "null");
					ZEPHIR_CALL_FUNCTION(&_77$$54, "strcasecmp", &_78, 35, &_76$$54, &_72$$54);
					zephir_check_call_status();
					if (ZEPHIR_IS_LONG(&_77$$54, 0)) {
						zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[13], "default"), &__$null, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
			ZEPHIR_OBS_NVAR(&_79$$3);
			zephir_array_fetch_long(&_79$$3, &field, 10, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 620);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&_79$$3) != IS_NULL) {
				ZEPHIR_OBS_NVAR(&_80$$56);
				zephir_array_fetch_long(&_80$$56, &field, 10, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 621);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&definition, ZEPHIR_INTERNED(_zephir_interned[14], "comment"), &_80$$56, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&columnName);
			zephir_array_fetch_long(&columnName, &field, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 627);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_81$$3);
			object_init_ex(&_81$$3, phalcon_db_column_ce);
			zephir_constructor_start(&_81$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_81$$3, "__construct", &_zephir_call_cache[2], &columnName, &definition);
			zephir_check_call_status();
			zephir_constructor_finish(&_81$$3);
			zephir_array_append(&columns, &_81$$3, PH_SEPARATE, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 628);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&oldColumn, &columnName);
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&columns);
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
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, describeReferences)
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
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 625, PH_NOISY_CC | PH_READONLY);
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
 * Returns the default identity value to be inserted in an identity column
 *
 *```php
 * // Inserting a new invoice with a valid default value for the column 'inv_id'
 * $success = $connection->insert(
 *     "co_invoices",
 *     [
 *         $connection->getDefaultIdValue(),
 *         "Test Invoice",
 *         100,
 *     ],
 *     [
 *         "inv_id",
 *         "inv_title",
 *         "inv_total",
 *     ]
 * );
 *```
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, getDefaultIdValue)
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
	ZVAL_STRING(&_0, "DEFAULT");
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Modifies a table column based on a definition
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, modifyColumn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zephir_foreach_cursor _4$$4;
	HashPosition _2$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval tableName_zv, schemaName_zv, *column, column_sub, *currentColumn = NULL, currentColumn_sub, __$null, sql, queries, query, exception, _0, _1$$4, *_3$$4, _5$$5, _6$$3, _7$$9, _8$$9, _9$$9;
	zend_string *tableName = NULL, *schemaName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&tableName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&currentColumn_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&queries);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_8$$9);
	ZVAL_UNDEF(&_9$$9);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_STR(tableName)
		Z_PARAM_STR(schemaName)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(currentColumn, phalcon_db_columninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	column = ZEND_CALL_ARG(execute_data, 3);
	if (ZEND_NUM_ARGS() > 3) {
		currentColumn = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&tableName_zv);
	ZVAL_STR_COPY(&tableName_zv, tableName);
	zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	if (!currentColumn) {
		currentColumn = &currentColumn_sub;
		currentColumn = &__$null;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dialect"), 625, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&sql, &_0, "modifyColumn", &_zephir_call_cache[0], &tableName_zv, &schemaName_zv, column, currentColumn);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&queries);
	zephir_fast_explode_str(&queries, SL(";"), &sql, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_fast_count_int(&queries) > 1) {

		/* try_start_1: */

			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "begin", &_zephir_call_cache[1]);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_INIT_NVAR(&_1$$4);
			_2$$4 = zephir_foreach_init(&_1$$4, &queries, 0);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			_4$$4 = zephir_foreach_cursor_at(&_1$$4, _2$$4, 0);
			while (1) {
				_3$$4 = zephir_foreach_next(&_1$$4, &_4$$4, 0, NULL);
				if (!_3$$4) {
					break;
				}
				ZEPHIR_INIT_NVAR(&query);
				ZVAL_COPY_DEREF(&query, _3$$4);
					if (ZEPHIR_IS_EMPTY(&query)) {
						continue;
					}
					ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "query", &_zephir_call_cache[2]);
					zephir_check_call_status_or_jump(try_end_1);
					ZEPHIR_INIT_NVAR(&_5$$5);
					ZEPHIR_CONCAT_VS(&_5$$5, &query, ";");
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "query", &_zephir_call_cache[2], &_5$$5);
					zephir_check_call_status_or_jump(try_end_1);
			}
			ZEPHIR_INIT_NVAR(&_1$$4);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "commit", &_zephir_call_cache[3]);
			zephir_check_call_status_or_jump(try_end_1);
			RETURN_MM();

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_VAR(&_6$$3);
			ZVAL_OBJ(&_6$$3, EG(exception));
			Z_ADDREF_P(&_6$$3);
			if (zephir_is_instance_of(&_6$$3, SL("Throwable"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&exception, &_6$$3);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "rollback", &_zephir_call_cache[4]);
				zephir_check_call_status();
				zephir_throw_exception_debug(&exception, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 708);
				ZEPHIR_MM_RESTORE();
				return;
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_INIT_VAR(&_7$$9);
		if (!(ZEPHIR_IS_EMPTY(&sql))) {
			ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_memory_observe(&_8$$9);
			zephir_array_fetch_long(&_8$$9, &queries, 0, PH_NOISY, "phalcon/Db/Adapter/Pdo/Postgresql.zep", 711);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_9$$9);
			ZEPHIR_CONCAT_VS(&_9$$9, &_8$$9, ";");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_7$$9, this_ptr, "execute", &_zephir_call_cache[5], &_9$$9);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&_7$$9);
			ZVAL_BOOL(&_7$$9, 1);
		}
		RETURN_CCTOR(&_7$$9);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Check whether the database system requires a sequence to produce
 * auto-numeric values
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, supportSequences)
{

	RETURN_BOOL(1);
}

/**
 * Check whether the database system requires an explicit value for identity
 * columns
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, useExplicitIdValue)
{

	RETURN_BOOL(1);
}

/**
 * Returns PDO adapter DSN defaults as a key-value map.
 *
 * @phpstan-return db_dsn_defaults
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, getDsnDefaults)
{

	array_init(return_value);
	return;
}

/**
 * Recognizes a PostgreSQL connection-loss failure by SQLSTATE
 * (connection exception class 08, or admin/crash shutdown 57P0x) with a
 * message fallback.
 */
PHP_METHOD(Phalcon_Db_Adapter_Pdo_Postgresql, isConnectionError)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _2, _3, _4, _5, _6;
	zval _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *exception, exception_sub, sqlState, message, _0;

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&sqlState);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	ZEPHIR_CALL_METHOD_CACHED(&_0, exception, "getCode", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_cast_to_string(&_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&sqlState, &_1);
	_2 = ZEPHIR_IS_STRING_IDENTICAL(&sqlState, "08003");
	if (!(_2)) {
		_2 = ZEPHIR_IS_STRING_IDENTICAL(&sqlState, "08006");
	}
	_3 = _2;
	if (!(_3)) {
		_3 = ZEPHIR_IS_STRING_IDENTICAL(&sqlState, "57P01");
	}
	_4 = _3;
	if (!(_4)) {
		_4 = ZEPHIR_IS_STRING_IDENTICAL(&sqlState, "57P02");
	}
	_5 = _4;
	if (!(_5)) {
		_5 = ZEPHIR_IS_STRING_IDENTICAL(&sqlState, "57P03");
	}
	if (_5) {
		RETURN_MM_BOOL(1);
	}
	ZEPHIR_CALL_METHOD_CACHED(&message, exception, "getMessage", &_zephir_call_cache[1]);
	zephir_check_call_status();
	_6 = zephir_memnstr_str(&message, SL("server closed the connection unexpectedly"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 763);
	if (!(_6)) {
		_6 = zephir_memnstr_str(&message, SL("no connection to the server"), "phalcon/Db/Adapter/Pdo/Postgresql.zep", 764);
	}
	RETURN_MM_BOOL(_6);
}

