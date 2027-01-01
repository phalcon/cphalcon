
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
#include "kernel/concat.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/iterator.h"
#include "kernel/array.h"
#include "kernel/exception.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * This is the base class to each database dialect. This implements
 * common methods to transform intermediate code into its RDBMS related syntax
 *
 * @phpstan-import-type db_bind_counts from DbTypes
 * @phpstan-import-type db_column_list from DbTypes
 * @phpstan-import-type db_column_names from DbTypes
 * @phpstan-import-type db_custom_functions from DbTypes
 * @phpstan-import-type db_expression from DbTypes
 * @phpstan-import-type db_joins from DbTypes
 * @phpstan-import-type db_limit_expression from DbTypes
 * @phpstan-import-type db_limit_number from DbTypes
 * @phpstan-import-type db_select_definition from DbTypes
 * @phpstan-import-type db_table_name from DbTypes
 * @phpstan-import-type db_view_definition from DbTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Db_Dialect)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Db, Dialect, phalcon, db_dialect, phalcon_db_dialect_method_entry, ZEND_ACC_EXPLICIT_ABSTRACT_CLASS);

	/**
	 * @var string
	 */
	zend_declare_property_null(phalcon_db_dialect_ce, SL("escapeChar"), ZEND_ACC_PROTECTED);
	/**
	 * @var array
	 *
	 * @phpstan-var db_custom_functions
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_db_dialect_ce, SL("customFunctions"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * Dialect-specific operators that a concrete dialect must opt into
	 * via supportedOperators; using one elsewhere throws.
	 *
	 * @var array
	 *
	 * @phpstan-var list<string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 10);
		add_next_index_stringl(&_zc0, SL("@@"));
		add_next_index_stringl(&_zc0, SL("@>"));
		add_next_index_stringl(&_zc0, SL("<@"));
		add_next_index_stringl(&_zc0, SL("&&"));
		add_next_index_stringl(&_zc0, SL("||"));
		add_next_index_stringl(&_zc0, SL("->"));
		add_next_index_stringl(&_zc0, SL("->>"));
		add_next_index_stringl(&_zc0, SL("#>"));
		add_next_index_stringl(&_zc0, SL("#>>"));
		zephir_declare_property_array(phalcon_db_dialect_ce, SL("guardedOperators"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * Subset of guardedOperators that this dialect emits. Overridden per
	 * dialect.
	 *
	 * @var array
	 *
	 * @phpstan-var list<string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_db_dialect_ce, SL("supportedOperators"), &_zc0, ZEND_ACC_PROTECTED);
	}

	zend_class_implements(phalcon_db_dialect_ce, 1, phalcon_db_dialectinterface_ce);
	return SUCCESS;
}

/**
 * Generate SQL to create a new savepoint
 */
PHP_METHOD(Phalcon_Db_Dialect, createSavepoint)
{
	zval name_zv;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	ZEPHIR_CONCAT_SV(return_value, "SAVEPOINT ", &name_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

/**
 * Escape identifiers
 */
PHP_METHOD(Phalcon_Db_Dialect, escape)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[22];
	zephir_foreach_cursor _21;
	HashPosition _18;
	zval _16;
	zend_bool _7, _8, _9, _10, _11, _12, _4$$5, _22$$8, _23$$8, _24$$8, _25$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval escapeChar, _3$$4, _6$$6, _14$$7, _27$$8;
	zval str_zv, *escapeChar_param = NULL, parts, key, part, newParts, trimmed, _0, _1, _17, *_19, _20, _2$$4, _5$$6, _13$$7, _15$$7, _26$$8, _28$$8;
	zend_string *str = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&str_zv);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&newParts);
	ZVAL_UNDEF(&trimmed);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_26$$8);
	ZVAL_UNDEF(&_28$$8);
	ZVAL_UNDEF(&escapeChar);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_27$$8);
	ZVAL_UNDEF(&_16);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(str)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR_OR_NULL(escapeChar_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 22, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		escapeChar_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&str_zv);
	ZVAL_STR_COPY(&str_zv, str);
	if (!escapeChar_param || Z_TYPE_P(escapeChar_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&escapeChar);
	} else {
		zephir_get_strval(&escapeChar, escapeChar_param);
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "db.escape_identifiers");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_0, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		RETURN_MM_STR(zend_string_copy(str));
	}
	if (ZEPHIR_IS_EMPTY(&escapeChar)) {
		zephir_memory_observe(&_2$$4);
		zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "escapeChar"), 121, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_3$$4, &_2$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&escapeChar, &_3$$4);
	}
	if (!(zephir_memnstr_str(&str_zv, SL("."), "phalcon/Db/Dialect.zep", 101))) {
		_4$$5 = !ZEPHIR_IS_STRING(&escapeChar, "");
		if (_4$$5) {
			_4$$5 = !ZEPHIR_IS_STRING(&str_zv, "*");
		}
		if (_4$$5) {
			ZEPHIR_INIT_VAR(&_5$$6);
			ZEPHIR_INIT_VAR(&_6$$6);
			ZEPHIR_CONCAT_VV(&_6$$6, &escapeChar, &escapeChar);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_fast_str_replace(&_5$$6, &escapeChar, &_6$$6, &str_zv);
			ZEPHIR_CONCAT_VVV(return_value, &escapeChar, &_5$$6, &escapeChar);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		RETURN_MM_STR(zend_string_copy(str));
	}
	ZEPHIR_INIT_VAR(&trimmed);
	zephir_fast_trim(&trimmed, &str_zv, &escapeChar, ZEPHIR_TRIM_BOTH);
	_7 = !ZEPHIR_IS_STRING(&escapeChar, "");
	if (_7) {
		_7 = !ZEPHIR_IS_STRING_IDENTICAL(&trimmed, "");
	}
	_8 = _7;
	if (_8) {
		_8 = !(zephir_memnstr(&trimmed, &escapeChar, "phalcon/Db/Dialect.zep", 119));
	}
	_9 = _8;
	if (_9) {
		_9 = !(zephir_memnstr_str(&trimmed, SL("*"), "phalcon/Db/Dialect.zep", 120));
	}
	_10 = _9;
	if (_10) {
		_10 = !(zephir_memnstr_str(&trimmed, SL(".."), "phalcon/Db/Dialect.zep", 121));
	}
	_11 = _10;
	if (_11) {
		_11 = !(zephir_start_with_str(&trimmed, SL(".")));
	}
	_12 = _11;
	if (_12) {
		_12 = !(zephir_end_with_str(&trimmed, SL(".")));
	}
	if (_12) {
		ZEPHIR_INIT_VAR(&_13$$7);
		ZEPHIR_INIT_VAR(&_14$$7);
		ZEPHIR_CONCAT_VSV(&_14$$7, &escapeChar, ".", &escapeChar);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_15$$7);
		ZVAL_STRING(&_15$$7, ".");
		zephir_fast_str_replace(&_13$$7, &_15$$7, &_14$$7, &trimmed);
		ZEPHIR_CONCAT_VVV(return_value, &escapeChar, &_13$$7, &escapeChar);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_INIT_NVAR(&_1);
	zephir_fast_explode_str(&_1, SL("."), &trimmed, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_arrval(&_16, &_1);
	ZEPHIR_CPY_WRT(&parts, &_16);
	ZEPHIR_CPY_WRT(&newParts, &parts);
	ZEPHIR_INIT_NVAR(&_17);
	_18 = zephir_foreach_init(&_17, &parts, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_21 = zephir_foreach_cursor_at(&_17, _18, 0);
	while (1) {
		_19 = zephir_foreach_next(&_17, &_21, 0, &_20);
		if (!_19) {
			break;
		}
		ZEPHIR_INIT_NVAR(&part);
		ZVAL_COPY_DEREF(&part, _19);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_20);
			_22$$8 = ZEPHIR_IS_STRING(&escapeChar, "");
			if (!(_22$$8)) {
				_23$$8 = ZEPHIR_IS_STRING(&part, "");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_22$$8 = _23$$8;
			}
			_24$$8 = _22$$8;
			if (!(_24$$8)) {
				_25$$8 = ZEPHIR_IS_STRING(&part, "*");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_24$$8 = _25$$8;
			}
			if (_24$$8) {
				continue;
			}
			ZEPHIR_INIT_NVAR(&_26$$8);
			ZEPHIR_INIT_NVAR(&_27$$8);
			ZEPHIR_CONCAT_VV(&_27$$8, &escapeChar, &escapeChar);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_fast_str_replace(&_26$$8, &escapeChar, &_27$$8, &part);
			ZEPHIR_INIT_NVAR(&_28$$8);
			ZEPHIR_CONCAT_VVV(&_28$$8, &escapeChar, &_26$$8, &escapeChar);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&newParts, &key, &_28$$8, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_fast_join_str(return_value, SL("."), &newParts);
	RETURN_MM();
}

/**
 * Escape Schema
 */
PHP_METHOD(Phalcon_Db_Dialect, escapeSchema)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval escapeChar, _4, _3$$4;
	zval str_zv, *escapeChar_param = NULL, _0, _1, _5, _2$$4;
	zend_string *str = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&str_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&escapeChar);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(str)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_STR_OR_NULL(escapeChar_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		escapeChar_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&str_zv);
	ZVAL_STR_COPY(&str_zv, str);
	if (!escapeChar_param || Z_TYPE_P(escapeChar_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&escapeChar);
	} else {
		zephir_get_strval(&escapeChar, escapeChar_param);
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "db.escape_identifiers");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_0, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		RETURN_MM_STR(zend_string_copy(str));
	}
	if (ZEPHIR_IS_STRING(&escapeChar, "")) {
		zephir_memory_observe(&_2$$4);
		zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "escapeChar"), 121, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_3$$4, &_2$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&escapeChar, &_3$$4);
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&_4);
	ZEPHIR_CONCAT_VV(&_4, &escapeChar, &escapeChar);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	zephir_fast_trim(&_5, &str_zv, &escapeChar, ZEPHIR_TRIM_BOTH);
	zephir_fast_str_replace(&_1, &escapeChar, &_4, &_5);
	ZEPHIR_CONCAT_VVV(return_value, &escapeChar, &_1, &escapeChar);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Returns a SQL modified with a FOR UPDATE clause. The optional `modifier`
 * appends a row-lock disposition keyword.
 *
 *```php
 * $sql = $dialect->forUpdate("SELECT * FROM co_invoices");
 * echo $sql; // SELECT * FROM co_invoices FOR UPDATE
 *
 * $sql = $dialect->forUpdate(
 *     "SELECT * FROM co_invoices",
 *     Dialect::LOCK_NOWAIT
 * );
 * echo $sql; // SELECT * FROM co_invoices FOR UPDATE NOWAIT
 *
 * $sql = $dialect->forUpdate(
 *     "SELECT * FROM co_invoices",
 *     Dialect::LOCK_SKIP_LOCKED
 * );
 * echo $sql; // SELECT * FROM co_invoices FOR UPDATE SKIP LOCKED
 *```
 */
PHP_METHOD(Phalcon_Db_Dialect, forUpdate)
{
	zval sqlQuery_zv, modifier_zv;
	zend_string *sqlQuery = NULL, *modifier = NULL;

	ZVAL_UNDEF(&sqlQuery_zv);
	ZVAL_UNDEF(&modifier_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(sqlQuery)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(modifier)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&sqlQuery_zv, sqlQuery);
	if (!modifier) {
		modifier = ZEPHIR_INTERNED(_zephir_interned[0], "");
		ZVAL_STR(&modifier_zv, modifier);
	} else {
		ZVAL_STR(&modifier_zv, modifier);
	}
	if (!ZEPHIR_IS_STRING_IDENTICAL(&modifier_zv, "")) {
		ZEPHIR_CONCAT_VSV(return_value, &sqlQuery_zv, " FOR UPDATE ", &modifier_zv);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
		return;
	}
	ZEPHIR_CONCAT_VS(return_value, &sqlQuery_zv, " FOR UPDATE");
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

/**
 * Gets a list of columns with escaped identifiers
 *
 * ```php
 * echo $dialect->getColumnList(
 *     [
 *         "column1",
 *         "column",
 *     ]
 * );
 * ```
 *
 * @phpstan-param db_column_list $columnList
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getColumnList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *columnList_param = NULL, escapeChar_zv, *bindCounts_param = NULL, column, _0, *_2, _4$$3;
	zval columnList, bindCounts, columns;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&columnList);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(columnList, columnList_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	columnList_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&columnList, columnList_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&columns);
	array_init(&columns);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &columnList, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _2);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "getSqlColumn", &_zephir_call_cache[0], &column, &escapeChar_zv, &bindCounts);
			zephir_check_call_status();
			zephir_array_append(&columns, &_4$$3, PH_SEPARATE, "phalcon/Db/Dialect.zep", 217);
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
	zephir_fast_join_str(return_value, SL(", "), &columns);
	RETURN_MM();
}

/**
 * Returns registered functions
 *
 * @phpstan-return db_custom_functions
 */
PHP_METHOD(Phalcon_Db_Dialect, getCustomFunctions)
{

	RETURN_MEMBER_TYPED(getThis(), "customFunctions", IS_ARRAY);
}

/**
 * Resolve Column expressions
 *
 * @phpstan-param db_expression  $column
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlColumn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _1, _11, _12, _13, _4$$7, _5$$7, _6$$7, _7$$4, _8$$4, _9$$4, _10$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts;
	zend_string *escapeChar = NULL;
	zval *column, column_sub, escapeChar_zv, *bindCounts_param = NULL, columnExpression, columnAlias, columnField, columnDomain, columnSql, _0$$3, _2$$5, _3$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&columnExpression);
	ZVAL_UNDEF(&columnAlias);
	ZVAL_UNDEF(&columnField);
	ZVAL_UNDEF(&columnDomain);
	ZVAL_UNDEF(&columnSql);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$6);
	ZVAL_UNDEF(&bindCounts);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(column)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	column = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&columnExpression);
	ZVAL_NULL(&columnExpression);
	if (Z_TYPE_P(column) != IS_ARRAY) {
		ZVAL_NULL(&_0$$3);
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareQualified", &_zephir_call_cache[0], column, &_0$$3, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	_1 = zephir_array_isset_value_key(column, ZEPHIR_INTERNED(_zephir_interned[0], "type"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		zephir_memory_observe(&columnField);
		zephir_array_fetch_long(&columnField, column, 0, PH_NOISY, "phalcon/Db/Dialect.zep", 252);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&columnField) == IS_ARRAY) {
			ZEPHIR_INIT_VAR(&_2$$5);
			zephir_create_array(&_2$$5, 2, 0);
			zephir_array_add_key_stringl(&_2$$5, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("scalar"));
			zephir_array_update_key(&_2$$5, ZEPHIR_INTERNED(_zephir_interned[1], "value"), &columnField, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&columnExpression, &_2$$5);
		} else if (ZEPHIR_IS_STRING_IDENTICAL(&columnField, "*")) {
			ZEPHIR_INIT_VAR(&_3$$6);
			zephir_create_array(&_3$$6, 1, 0);
			zephir_array_add_key_stringl(&_3$$6, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("all"));
			ZEPHIR_CPY_WRT(&columnExpression, &_3$$6);
		} else {
			zephir_memory_observe(&columnDomain);
			_4$$7 = zephir_array_isset_long_fetch(&columnDomain, column, 1, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_STRING_IDENTICAL(&columnDomain, "")) {
				ZEPHIR_INIT_NVAR(&columnDomain);
				ZVAL_NULL(&columnDomain);
			}
			ZEPHIR_CALL_METHOD_CACHED(&columnSql, this_ptr, "prepareQualified", &_zephir_call_cache[1], &columnField, &columnDomain, &escapeChar_zv);
			zephir_check_call_status();
			zephir_memory_observe(&columnAlias);
			_5$$7 = zephir_array_isset_long_fetch(&columnAlias, column, 2, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_6$$7 = _5$$7;
			if (_6$$7) {
				_6$$7 = zephir_is_true(&columnAlias);
			}
			if (_6$$7) {
				ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareColumnAlias", &_zephir_call_cache[2], &columnSql, &columnAlias, &escapeChar_zv);
				zephir_check_call_status();
				RETURN_MM();
			}
			RETURN_CCTOR(&columnSql);
		}
		ZEPHIR_OBS_NVAR(&columnDomain);
		_7$$4 = zephir_array_isset_long_fetch(&columnDomain, column, 1, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$4 = _7$$4;
		if (_8$$4) {
			_8$$4 = !ZEPHIR_IS_STRING_IDENTICAL(&columnDomain, "");
		}
		if (_8$$4) {
			zephir_array_update_key(&columnExpression, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &columnDomain, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_OBS_NVAR(&columnAlias);
		_9$$4 = zephir_array_isset_long_fetch(&columnAlias, column, 2, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_10$$4 = _9$$4;
		if (_10$$4) {
			_10$$4 = zephir_is_true(&columnAlias);
		}
		if (_10$$4) {
			zephir_array_update_key(&columnExpression, ZEPHIR_INTERNED(_zephir_interned[3], "sqlAlias"), &columnAlias, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_CPY_WRT(&columnExpression, column);
	}
	ZEPHIR_CALL_METHOD_CACHED(&columnSql, this_ptr, "getSqlExpression", &_zephir_call_cache[3], &columnExpression, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&columnAlias);
	_11 = zephir_array_isset_key_fetch(&columnAlias, &columnExpression, ZEPHIR_INTERNED(_zephir_interned[3], "sqlAlias"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = _11;
	if (!(_12)) {
		ZEPHIR_OBS_NVAR(&columnAlias);
		_13 = zephir_array_isset_key_fetch(&columnAlias, &columnExpression, ZEPHIR_INTERNED(_zephir_interned[4], "alias"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_12 = _13;
	}
	if (_12) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareColumnAlias", &_zephir_call_cache[4], &columnSql, &columnAlias, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	RETURN_CCTOR(&columnSql);
}

/**
 * Transforms an intermediate representation for an expression into a database system valid expression
 *
 * @phpstan-param db_expression  $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zend_bool _0, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17$$7, _18$$7, _23$$9, _24$$10, _25$$10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, i = 0, _26$$10;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, type, times, postTimes, rawValue, value, nestedDefinition, _34, _1$$3, _19$$7, _22$$7, _20$$8, _21$$8, _30$$9, _27$$10, _28$$12, _29$$12, _31$$15, _32$$15, _33$$19;
	zval expression, bindCounts, placeholders;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&placeholders);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&times);
	ZVAL_UNDEF(&postTimes);
	ZVAL_UNDEF(&rawValue);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&nestedDefinition);
	ZVAL_UNDEF(&_34);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_22$$7);
	ZVAL_UNDEF(&_20$$8);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_30$$9);
	ZVAL_UNDEF(&_27$$10);
	ZVAL_UNDEF(&_28$$12);
	ZVAL_UNDEF(&_29$$12);
	ZVAL_UNDEF(&_31$$15);
	ZVAL_UNDEF(&_32$$15);
	ZVAL_UNDEF(&_33$$19);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&type);
	_0 = zephir_array_isset_key_fetch(&type, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_db_exceptions_invalidsqlexpression_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Db/Dialect.zep", 350);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = ZEPHIR_IS_STRING(&type, "scalar");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) { goto zephir_switch_0_clause_0; }
	_3 = ZEPHIR_IS_STRING(&type, "object");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) { goto zephir_switch_0_clause_1; }
	_4 = ZEPHIR_IS_STRING(&type, "qualified");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) { goto zephir_switch_0_clause_2; }
	_5 = ZEPHIR_IS_STRING(&type, "literal");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) { goto zephir_switch_0_clause_3; }
	_6 = ZEPHIR_IS_STRING(&type, "placeholder");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) { goto zephir_switch_0_clause_4; }
	_7 = ZEPHIR_IS_STRING(&type, "binary-op");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) { goto zephir_switch_0_clause_5; }
	_8 = ZEPHIR_IS_STRING(&type, "unary-op");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) { goto zephir_switch_0_clause_6; }
	_9 = ZEPHIR_IS_STRING(&type, "parentheses");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) { goto zephir_switch_0_clause_7; }
	_10 = ZEPHIR_IS_STRING(&type, "functionCall");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_10) { goto zephir_switch_0_clause_8; }
	_11 = ZEPHIR_IS_STRING(&type, "list");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_11) { goto zephir_switch_0_clause_9; }
	_12 = ZEPHIR_IS_STRING(&type, "all");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_12) { goto zephir_switch_0_clause_10; }
	_13 = ZEPHIR_IS_STRING(&type, "select");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_13) { goto zephir_switch_0_clause_11; }
	_14 = ZEPHIR_IS_STRING(&type, "cast");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_14) { goto zephir_switch_0_clause_12; }
	_15 = ZEPHIR_IS_STRING(&type, "convert");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_15) { goto zephir_switch_0_clause_13; }
	_16 = ZEPHIR_IS_STRING(&type, "case");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_16) { goto zephir_switch_0_clause_14; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionScalar", &_zephir_call_cache[1], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionObject", &_zephir_call_cache[2], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_2: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionQualified", &_zephir_call_cache[3], &expression, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_3: ;
		_17$$7 = zephir_array_isset_value_key(&expression, ZEPHIR_INTERNED(_zephir_interned[1], "escape"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_18$$7 = _17$$7;
		if (_18$$7) {
			zephir_memory_observe(&_19$$7);
			zephir_array_fetch_key(&_19$$7, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "escape"), PH_NOISY, "phalcon/Db/Dialect.zep", 384);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_18$$7 = zephir_is_true(&_19$$7);
		}
		if (_18$$7) {
			zephir_memory_observe(&_21$$8);
			zephir_array_fetch_key(&_21$$8, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 386);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_20$$8, this_ptr, "escapeStringLiteral", &_zephir_call_cache[4], &_21$$8);
			zephir_check_call_status();
			ZEPHIR_CONCAT_SVS(return_value, "'", &_20$$8, "'");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		zephir_memory_observe(&_22$$7);
		zephir_array_fetch_key(&_22$$7, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 390);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_22$$7);
	zephir_switch_0_clause_4: ;
		zephir_memory_observe(&times);
		_23$$9 = zephir_array_isset_key_fetch(&times, &expression, ZEPHIR_INTERNED(_zephir_interned[3], "times"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_23$$9) {
			ZEPHIR_INIT_VAR(&placeholders);
			array_init(&placeholders);
			zephir_memory_observe(&rawValue);
			zephir_array_fetch_key(&rawValue, &expression, ZEPHIR_INTERNED(_zephir_interned[4], "rawValue"), PH_NOISY, "phalcon/Db/Dialect.zep", 396);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&value);
			zephir_array_fetch_key(&value, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 397);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&postTimes);
			_24$$10 = zephir_array_isset_fetch(&postTimes, &bindCounts, &rawValue, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_24$$10) {
				ZEPHIR_CPY_WRT(&times, &postTimes);
			}
			ZEPHIR_CPY_WRT(&_27$$10, &times);
			_26$$10 = 1;
			_25$$10 = 0;
			if (ZEPHIR_GE_LONG(&_27$$10, _26$$10)) {
				while (1) {
					if (_25$$10) {
						_26$$10++;
						if (!(ZEPHIR_GE_LONG(&_27$$10, _26$$10))) {
							break;
						}
					} else {
						_25$$10 = 1;
					}
					i = _26$$10;
					ZEPHIR_INIT_NVAR(&_28$$12);
					ZVAL_LONG(&_28$$12, ((i - 1)));
					ZEPHIR_INIT_NVAR(&_29$$12);
					ZEPHIR_CONCAT_VV(&_29$$12, &value, &_28$$12);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&placeholders, &_29$$12, PH_SEPARATE, "phalcon/Db/Dialect.zep", 404);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			zephir_fast_join_str(return_value, SL(", "), &placeholders);
			RETURN_MM();
		}
		zephir_memory_observe(&_30$$9);
		zephir_array_fetch_key(&_30$$9, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 410);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_30$$9);
	zephir_switch_0_clause_5: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionBinaryOperations", &_zephir_call_cache[5], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_6: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionUnaryOperations", &_zephir_call_cache[6], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_7: ;
		zephir_memory_observe(&_32$$15);
		zephir_array_fetch_key(&_32$$15, &expression, ZEPHIR_INTERNED(_zephir_interned[5], "left"), PH_NOISY, "phalcon/Db/Dialect.zep", 436);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_31$$15, this_ptr, "getSqlExpression", &_zephir_call_cache[7], &_32$$15, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		ZEPHIR_CONCAT_SVS(return_value, "(", &_31$$15, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_8: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionFunctionCall", &_zephir_call_cache[8], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_9: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionList", &_zephir_call_cache[9], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_10: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionAll", &_zephir_call_cache[10], &expression, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_11: ;
		zephir_memory_observe(&nestedDefinition);
		zephir_array_fetch_key(&nestedDefinition, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 475);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(ZEPHIR_IS_EMPTY(&bindCounts))) {
			zephir_array_update_key(&nestedDefinition, ZEPHIR_INTERNED(_zephir_interned[6], "bindCounts"), &bindCounts, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_CALL_METHOD_CACHED(&_33$$19, this_ptr, "select", &_zephir_call_cache[11], &nestedDefinition);
		zephir_check_call_status();
		ZEPHIR_CONCAT_SVS(return_value, "(", &_33$$19, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_12: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionCastValue", &_zephir_call_cache[12], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_13: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionConvertValue", &_zephir_call_cache[13], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_14: ;
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpressionCase", &_zephir_call_cache[14], &expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_end: ;

	ZEPHIR_INIT_VAR(&_34);
	object_init_ex(&_34, phalcon_db_exceptions_invalidsqlexpressiontype_ce);
	zephir_constructor_start(&_34);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_34, "__construct", &_zephir_call_cache[15], &type);
	zephir_check_call_status();
	zephir_constructor_finish(&_34);
	zephir_throw_exception_debug(&_34, "phalcon/Db/Dialect.zep", 512);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Transform an intermediate representation of a schema/table into a
 * database system valid expression
 *
 * @phpstan-param db_table_name $table
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlTable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0$$3, _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *table, table_sub, escapeChar_zv, tableName, schemaName, aliasName;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&tableName);
	ZVAL_UNDEF(&schemaName);
	ZVAL_UNDEF(&aliasName);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(table)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	table = ZEND_CALL_ARG(execute_data, 1);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (Z_TYPE_P(table) == IS_ARRAY) {
		zephir_memory_observe(&tableName);
		zephir_array_fetch_long(&tableName, table, 0, PH_NOISY, "phalcon/Db/Dialect.zep", 530);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&schemaName);
		_0$$3 = zephir_array_isset_long_fetch(&schemaName, table, 1, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&aliasName);
		_1$$3 = zephir_array_isset_long_fetch(&aliasName, table, 2, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareTable", &_zephir_call_cache[0], &tableName, &schemaName, &aliasName, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "escape", &_zephir_call_cache[1], table, &escapeChar_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Generates the SQL for LIMIT clause
 *
 * ```php
 * // SELECT * FROM co_invoices LIMIT 10
 * echo $dialect->limit(
 *     "SELECT * FROM co_invoices",
 *     10
 * );
 *
 * // SELECT * FROM co_invoices LIMIT 10 OFFSET 50
 * echo $dialect->limit(
 *     "SELECT * FROM co_invoices",
 *     [10, 50]
 * );
 * ```
 *
 * @phpstan-param db_limit_number $number
 */
PHP_METHOD(Phalcon_Db_Dialect, limit)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _3$$3, _4$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *sqlQuery_param = NULL, *number, number_sub, _0$$3, _1$$3, _2$$3, _5$$3, _6$$4, _7$$4, _8$$4, _9;
	zval sqlQuery;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&sqlQuery);
	ZVAL_UNDEF(&number_sub);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_STR(sqlQuery_param)
		Z_PARAM_ZVAL(number)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 2, 0, &sqlQuery_param, &number);
	zephir_get_strval(&sqlQuery, sqlQuery_param);
	if (Z_TYPE_P(number) == IS_ARRAY) {
		zephir_memory_observe(&_1$$3);
		zephir_array_fetch_long(&_1$$3, number, 0, PH_NOISY, "phalcon/Db/Dialect.zep", 581);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "getLimitValue", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_2$$3);
		ZEPHIR_CONCAT_SV(&_2$$3, " LIMIT ", &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&sqlQuery, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3$$3 = zephir_array_isset_value_long(number, 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$3 = _3$$3;
		if (_4$$3) {
			zephir_memory_observe(&_5$$3);
			zephir_array_fetch_long(&_5$$3, number, 1, PH_NOISY, "phalcon/Db/Dialect.zep", 583);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_4$$3 = ((zephir_fast_strlen_ev(&_5$$3)) ? 1 : 0);
		}
		if (_4$$3) {
			zephir_memory_observe(&_7$$4);
			zephir_array_fetch_long(&_7$$4, number, 1, PH_NOISY, "phalcon/Db/Dialect.zep", 584);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_6$$4, this_ptr, "getLimitValue", &_zephir_call_cache[1], &_7$$4);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_8$$4);
			ZEPHIR_CONCAT_SV(&_8$$4, " OFFSET ", &_6$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&sqlQuery, &_8$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		RETURN_CTOR(&sqlQuery);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "getLimitValue", &_zephir_call_cache[2], number);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSV(return_value, &sqlQuery, " LIMIT ", &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Renders a LIMIT/OFFSET value: a bound placeholder passes through, any
 * other value is coerced to an integer to prevent SQL injection.
 */
PHP_METHOD(Phalcon_Db_Dialect, getLimitValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _5;
	zend_long _4;
	zend_bool _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value = NULL, value_sub, _1, _3;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &value);
	ZEPHIR_SEPARATE_PARAM(value);
	_0 = Z_TYPE_P(value) == IS_STRING;
	if (_0) {
		ZEPHIR_INIT_VAR(&_1);
		zephir_substr(&_1, value, 0 , 1 , 0);
		_2 = ZEPHIR_IS_STRING_IDENTICAL(&_1, ":");
		if (!(_2)) {
			ZEPHIR_INIT_VAR(&_3);
			zephir_substr(&_3, value, 0 , 1 , 0);
			_2 = ZEPHIR_IS_STRING_IDENTICAL(&_3, "?");
		}
		_0 = _2;
	}
	if (_0) {
		RETVAL_ZVAL(value, 1, 0);
		RETURN_MM();
	}
	_4 = zephir_get_intval(value);
	ZEPHIR_INIT_NVAR(value);
	ZVAL_LONG(value, _4);
	zephir_cast_to_string(&_5, value);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_5);
}

/**
 * Registers custom SQL functions
 */
PHP_METHOD(Phalcon_Db_Dialect, registerCustomFunction)
{
	zval name_zv, *customFunction, customFunction_sub;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&customFunction_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		ZEPHIR_Z_PARAM_CALLABLE(customFunction)
	ZEND_PARSE_PARAMETERS_END();
	customFunction = ZEND_CALL_ARG(execute_data, 2);
	ZVAL_STR(&name_zv, name);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "customFunctions"), 122, &name_zv, customFunction);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Generates SQL to create a materialized view. Supported by PostgreSQL
 * (`CREATE MATERIALIZED VIEW name AS <sql>`). Other dialects inherit
 * this throw - MySQL and SQLite have no materialized-view concept.
 *
 * @phpstan-param db_view_definition $definition
 */
PHP_METHOD(Phalcon_Db_Dialect, createMaterializedView)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval definition;
	zval viewName_zv, *definition_param = NULL, schemaName_zv, _0;
	zend_string *viewName = NULL, *schemaName = NULL;

	ZVAL_UNDEF(&viewName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&definition);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_STR(viewName)
		ZEPHIR_Z_PARAM_ARRAY(definition, definition_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schemaName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	definition_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&viewName_zv);
	ZVAL_STR_COPY(&viewName_zv, viewName);
	zephir_get_arrval(&definition, definition_param);
	if (!schemaName) {
		ZVAL_NULL(&schemaName_zv);
	} else {
		zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_db_exceptions_materializedviewsnotsupported_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Db/Dialect.zep", 630);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Generates SQL to drop a materialized view. Supported by PostgreSQL.
 */
PHP_METHOD(Phalcon_Db_Dialect, dropMaterializedView)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool ifExists = 1;
	zval viewName_zv, schemaName_zv, *ifExists_param = NULL, _0;
	zend_string *viewName = NULL, *schemaName = NULL;

	ZVAL_UNDEF(&viewName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(viewName)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schemaName)
		Z_PARAM_BOOL(ifExists)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		ifExists_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&viewName_zv);
	ZVAL_STR_COPY(&viewName_zv, viewName);
	if (!schemaName) {
		ZVAL_NULL(&schemaName_zv);
	} else {
		zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_db_exceptions_materializedviewsnotsupported_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Db/Dialect.zep", 638);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Generates SQL to refresh a materialized view. Supported by
 * PostgreSQL. Pass `concurrent = true` for `REFRESH MATERIALIZED VIEW
 * CONCURRENTLY ...`, which avoids blocking concurrent SELECTs (requires
 * the view to have a unique index).
 */
PHP_METHOD(Phalcon_Db_Dialect, refreshMaterializedView)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool concurrent = 0;
	zval viewName_zv, schemaName_zv, *concurrent_param = NULL, _0;
	zend_string *viewName = NULL, *schemaName = NULL;

	ZVAL_UNDEF(&viewName_zv);
	ZVAL_UNDEF(&schemaName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(viewName)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schemaName)
		Z_PARAM_BOOL(concurrent)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		concurrent_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&viewName_zv);
	ZVAL_STR_COPY(&viewName_zv, viewName);
	if (!schemaName) {
		ZVAL_NULL(&schemaName_zv);
	} else {
		zephir_memory_observe(&schemaName_zv);
	ZVAL_STR_COPY(&schemaName_zv, schemaName);
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_db_exceptions_materializedviewsnotsupported_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Db/Dialect.zep", 649);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Appends an `ON CONFLICT (col, ...) DO UPDATE SET col = excluded.col`
 * upsert clause to the supplied INSERT statement. The syntax is the
 * SQL standard form recognized by PostgreSQL (9.5+) and SQLite (3.24+).
 * MySQL overrides this method to throw because its `ON DUPLICATE KEY
 * UPDATE` has a different shape (deferred to parser item #23).
 *
 * @phpstan-param db_column_names $conflictColumns
 * @phpstan-param db_column_names $updateColumns
 */
PHP_METHOD(Phalcon_Db_Dialect, onConflictUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _7$$5, _9$$5;
	zephir_foreach_cursor _5;
	HashPosition _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval conflictColumns, updateColumns, assignments;
	zval sqlQuery_zv, *conflictColumns_param = NULL, *updateColumns_param = NULL, col, _2, *_4, _11, _12, _0$$3, _1$$4, _6$$5, _8$$5, _10$$5;
	zend_string *sqlQuery = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&sqlQuery_zv);
	ZVAL_UNDEF(&col);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&conflictColumns);
	ZVAL_UNDEF(&updateColumns);
	ZVAL_UNDEF(&assignments);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_9$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(sqlQuery)
		ZEPHIR_Z_PARAM_ARRAY(conflictColumns, conflictColumns_param)
		ZEPHIR_Z_PARAM_ARRAY(updateColumns, updateColumns_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	conflictColumns_param = ZEND_CALL_ARG(execute_data, 2);
	updateColumns_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&sqlQuery_zv);
	ZVAL_STR_COPY(&sqlQuery_zv, sqlQuery);
	zephir_get_arrval(&conflictColumns, conflictColumns_param);
	zephir_get_arrval(&updateColumns, updateColumns_param);
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&conflictColumns))) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_db_exceptions_conflicttargetcolumnrequired_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Db/Dialect.zep", 668);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&updateColumns))) {
		ZEPHIR_INIT_VAR(&_1$$4);
		object_init_ex(&_1$$4, phalcon_db_exceptions_conflictupdatecolumnrequired_ce);
		zephir_constructor_start(&_1$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$4);
		zephir_throw_exception_debug(&_1$$4, "phalcon/Db/Dialect.zep", 672);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&assignments);
	array_init(&assignments);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &updateColumns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_5, 0, NULL);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&col);
		ZVAL_COPY_DEREF(&col, _4);
			zephir_cast_to_string(&_7$$5, &col);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_6$$5, this_ptr, "escape", &_zephir_call_cache[2], &_7$$5);
			zephir_check_call_status();
			zephir_cast_to_string(&_9$$5, &col);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_8$$5, this_ptr, "escape", &_zephir_call_cache[3], &_9$$5);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_10$$5);
			ZEPHIR_CONCAT_VSV(&_10$$5, &_6$$5, " = excluded.", &_8$$5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&assignments, &_10$$5, PH_SEPARATE, "phalcon/Db/Dialect.zep", 678);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_11, this_ptr, "getColumnList", &_zephir_call_cache[4], &conflictColumns);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_12);
	zephir_fast_join_str(&_12, SL(", "), &assignments);
	ZEPHIR_CONCAT_VSVSSV(return_value, &sqlQuery_zv, " ON CONFLICT (", &_11, ")", " DO UPDATE SET ", &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Returns a SQL statement extended with a `RETURNING` clause so the
 * INSERT/UPDATE/DELETE returns rows. Supported by PostgreSQL and
 * SQLite 3.35+. Pass `["*"]` for `RETURNING *`, or a list of column
 * names. The base implementation throws - MySQL inherits it because
 * MySQL has no RETURNING construct.
 *
 * @phpstan-param db_column_names $columns
 */
PHP_METHOD(Phalcon_Db_Dialect, returning)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval columns;
	zval sqlQuery_zv, *columns_param = NULL, _0;
	zend_string *sqlQuery = NULL;

	ZVAL_UNDEF(&sqlQuery_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&columns);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(sqlQuery)
		ZEPHIR_Z_PARAM_ARRAY(columns, columns_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	columns_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&sqlQuery_zv);
	ZVAL_STR_COPY(&sqlQuery_zv, sqlQuery);
	zephir_get_arrval(&columns, columns_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_db_exceptions_returningnotsupported_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Db/Dialect.zep", 697);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Generate SQL to release a savepoint
 */
PHP_METHOD(Phalcon_Db_Dialect, releaseSavepoint)
{
	zval name_zv;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	ZEPHIR_CONCAT_SV(return_value, "RELEASE SAVEPOINT ", &name_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

/**
 * Generate SQL to rollback a savepoint
 */
PHP_METHOD(Phalcon_Db_Dialect, rollbackSavepoint)
{
	zval name_zv;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	ZEPHIR_CONCAT_SV(return_value, "ROLLBACK TO SAVEPOINT ", &name_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	return;
}

/**
 * Builds a SELECT statement
 *
 * @phpstan-param db_select_definition $definition
 */
PHP_METHOD(Phalcon_Db_Dialect, select)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[24];
	zend_bool _0, _1, _2, _3, _6, _7, _10, _11, _13, _14, _16, _17, _19, _20, _22, _23, _25, _26;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *definition_param = NULL, tables, columns, sql, distinct, joins, where, escapeChar, groupBy, having, orderBy, limit, forUpdate, bindCounts, _4, _5, _8$$10, _9$$10, _12$$11, _15$$12, _18$$13, _21$$14;
	zval definition, parts, _24$$15;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&_24$$15);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&distinct);
	ZVAL_UNDEF(&joins);
	ZVAL_UNDEF(&where);
	ZVAL_UNDEF(&escapeChar);
	ZVAL_UNDEF(&groupBy);
	ZVAL_UNDEF(&having);
	ZVAL_UNDEF(&orderBy);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&forUpdate);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8$$10);
	ZVAL_UNDEF(&_9$$10);
	ZVAL_UNDEF(&_12$$11);
	ZVAL_UNDEF(&_15$$12);
	ZVAL_UNDEF(&_18$$13);
	ZVAL_UNDEF(&_21$$14);
	ZEND_TLS zend_string *_zephir_interned[14];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(definition, definition_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 24, __func__);
	zephir_fetch_params(1, 1, 0, &definition_param);
	zephir_get_arrval(&definition, definition_param);
	zephir_memory_observe(&tables);
	_0 = zephir_array_isset_key_fetch(&tables, &definition, ZEPHIR_INTERNED(_zephir_interned[0], "tables"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_db_exceptions_missingdefinitionkey_ce, "tables", "phalcon/Db/Dialect.zep", 728);
		return;
	}
	zephir_memory_observe(&columns);
	_1 = zephir_array_isset_key_fetch(&columns, &definition, ZEPHIR_INTERNED(_zephir_interned[1], "columns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_db_exceptions_missingdefinitionkey_ce, "columns", "phalcon/Db/Dialect.zep", 732);
		return;
	}
	zephir_memory_observe(&distinct);
	_2 = zephir_array_isset_key_fetch(&distinct, &definition, ZEPHIR_INTERNED(_zephir_interned[2], "distinct"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_INIT_VAR(&sql);
		if (zephir_is_true(&distinct)) {
			ZVAL_STRING(&sql, "SELECT DISTINCT");
		} else {
			ZVAL_STRING(&sql, "SELECT ALL");
		}
	} else {
		ZEPHIR_INIT_NVAR(&sql);
		ZVAL_STRING(&sql, "SELECT");
	}
	zephir_memory_observe(&bindCounts);
	_3 = zephir_array_isset_key_fetch(&bindCounts, &definition, ZEPHIR_INTERNED(_zephir_interned[3], "bindCounts"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&bindCounts) != IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&bindCounts);
		array_init(&bindCounts);
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "escapeChar"), 121, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&escapeChar, &_4);
	ZEPHIR_INIT_VAR(&parts);
	zephir_create_array(&parts, 3, 0);
	zephir_array_fast_append(&parts, &sql);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getColumnList", &_zephir_call_cache[0], &columns, &escapeChar, &bindCounts);
	zephir_check_call_status();
	zephir_array_fast_append(&parts, &_5);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getSqlExpressionFrom", &_zephir_call_cache[1], &tables, &escapeChar);
	zephir_check_call_status();
	zephir_array_fast_append(&parts, &_5);
	zephir_memory_observe(&joins);
	_6 = zephir_array_isset_key_fetch(&joins, &definition, ZEPHIR_INTERNED(_zephir_interned[5], "joins"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = _6;
	if (_7) {
		_7 = zephir_is_true(&joins);
	}
	if (_7) {
		zephir_memory_observe(&_9$$10);
		zephir_array_fetch_key(&_9$$10, &definition, ZEPHIR_INTERNED(_zephir_interned[5], "joins"), PH_NOISY, "phalcon/Db/Dialect.zep", 765);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_8$$10, this_ptr, "getSqlExpressionJoins", &_zephir_call_cache[2], &_9$$10, &escapeChar, &bindCounts);
		zephir_check_call_status();
		zephir_array_append(&parts, &_8$$10, PH_SEPARATE, "phalcon/Db/Dialect.zep", 765);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&where);
	_10 = zephir_array_isset_key_fetch(&where, &definition, ZEPHIR_INTERNED(_zephir_interned[6], "where"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = _10;
	if (_11) {
		_11 = zephir_is_true(&where);
	}
	if (_11) {
		ZEPHIR_CALL_METHOD_CACHED(&_12$$11, this_ptr, "getSqlExpressionWhere", &_zephir_call_cache[3], &where, &escapeChar, &bindCounts);
		zephir_check_call_status();
		zephir_array_append(&parts, &_12$$11, PH_SEPARATE, "phalcon/Db/Dialect.zep", 769);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&groupBy);
	_13 = zephir_array_isset_key_fetch(&groupBy, &definition, ZEPHIR_INTERNED(_zephir_interned[7], "group"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_14 = _13;
	if (_14) {
		_14 = zephir_is_true(&groupBy);
	}
	if (_14) {
		ZEPHIR_CALL_METHOD_CACHED(&_15$$12, this_ptr, "getSqlExpressionGroupBy", &_zephir_call_cache[4], &groupBy, &escapeChar);
		zephir_check_call_status();
		zephir_array_append(&parts, &_15$$12, PH_SEPARATE, "phalcon/Db/Dialect.zep", 773);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&having);
	_16 = zephir_array_isset_key_fetch(&having, &definition, ZEPHIR_INTERNED(_zephir_interned[8], "having"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_17 = _16;
	if (_17) {
		_17 = zephir_is_true(&having);
	}
	if (_17) {
		ZEPHIR_CALL_METHOD_CACHED(&_18$$13, this_ptr, "getSqlExpressionHaving", &_zephir_call_cache[5], &having, &escapeChar, &bindCounts);
		zephir_check_call_status();
		zephir_array_append(&parts, &_18$$13, PH_SEPARATE, "phalcon/Db/Dialect.zep", 777);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&orderBy);
	_19 = zephir_array_isset_key_fetch(&orderBy, &definition, ZEPHIR_INTERNED(_zephir_interned[9], "order"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_20 = _19;
	if (_20) {
		_20 = zephir_is_true(&orderBy);
	}
	if (_20) {
		ZEPHIR_CALL_METHOD_CACHED(&_21$$14, this_ptr, "getSqlExpressionOrderBy", &_zephir_call_cache[6], &orderBy, &escapeChar, &bindCounts);
		zephir_check_call_status();
		zephir_array_append(&parts, &_21$$14, PH_SEPARATE, "phalcon/Db/Dialect.zep", 781);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&sql);
	zephir_fast_join_str(&sql, SL(" "), &parts);
	zephir_memory_observe(&limit);
	_22 = zephir_array_isset_key_fetch(&limit, &definition, ZEPHIR_INTERNED(_zephir_interned[10], "limit"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_23 = _22;
	if (_23) {
		_23 = zephir_is_true(&limit);
	}
	if (_23) {
		ZEPHIR_INIT_VAR(&_24$$15);
		zephir_create_array(&_24$$15, 2, 0);
		zephir_array_update_key(&_24$$15, ZEPHIR_INTERNED(_zephir_interned[11], "sql"), &sql, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_24$$15, ZEPHIR_INTERNED(_zephir_interned[12], "value"), &limit, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&sql, this_ptr, "getSqlExpressionLimit", &_zephir_call_cache[7], &_24$$15, &escapeChar, &bindCounts);
		zephir_check_call_status();
	}
	zephir_memory_observe(&forUpdate);
	_25 = zephir_array_isset_key_fetch(&forUpdate, &definition, ZEPHIR_INTERNED(_zephir_interned[13], "forUpdate"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_26 = _25;
	if (_26) {
		_26 = zephir_is_true(&forUpdate);
	}
	if (_26) {
		zephir_concat_self_str(&sql, SL(" FOR UPDATE"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&sql);
}

/**
 * Checks whether the platform supports savepoints
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsSavepoints)
{

	RETURN_BOOL(1);
}

/**
 * Checks whether the platform supports releasing savepoints.
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsReleaseSavepoints)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "supportsSavePoints", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Checks whether the platform supports the full `ALTER TABLE` matrix:
 * modifying existing columns and adding or dropping foreign keys, primary
 * keys, and check constraints. SQLite returns false - those operations
 * throw a dedicated `Sqlite*NotSupported` exception there (basic
 * `ADD COLUMN` remains available).
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsAlterTable)
{

	RETURN_BOOL(1);
}

/**
 * Checks whether the platform supports materialized views. Only PostgreSQL
 * returns true; `createMaterializedView()` throws on the other dialects.
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsMaterializedViews)
{

	RETURN_BOOL(0);
}

/**
 * Checks whether the platform supports the `ON CONFLICT (...) DO UPDATE`
 * upsert clause. MySQL returns false; `onConflictUpdate()` throws there.
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsOnConflictUpdate)
{

	RETURN_BOOL(1);
}

/**
 * Checks whether the platform supports the `RETURNING` clause. MySQL
 * returns false; `returning()` throws there.
 */
PHP_METHOD(Phalcon_Db_Dialect, supportsReturning)
{

	RETURN_BOOL(0);
}

/**
 * Escape a string literal for a single quoted SQL string. The standard
 * way doubles the single quotes. A dialect where the backslash is an
 * escape character must override this method.
 */
PHP_METHOD(Phalcon_Db_Dialect, escapeStringLiteral)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval value_zv, _0, _1, _2;
	zend_string *value = NULL;

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "'");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "''");
	ZEPHIR_INIT_VAR(&_2);
	zephir_fast_str_replace(&_2, &_0, &_1, &value_zv);
	RETURN_CCTOR(&_2);
}

/**
 * Returns the size of the column enclosed in parentheses
 */
PHP_METHOD(Phalcon_Db_Dialect, getColumnSize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *column, column_sub, _0;

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &column);
	ZEPHIR_CALL_METHOD_CACHED(&_0, column, "getSize", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVS(return_value, "(", &_0, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Returns the column size and scale enclosed in parentheses
 */
PHP_METHOD(Phalcon_Db_Dialect, getColumnSizeAndScale)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *column, column_sub, _0, _1;

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &column);
	ZEPHIR_CALL_METHOD_CACHED(&_0, column, "getSize", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, column, "getScale", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVSVS(return_value, "(", &_0, ",", &_1, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Checks the column type and if not string it returns the type reference
 */
PHP_METHOD(Phalcon_Db_Dialect, checkColumnType)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *column, column_sub, _0;

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &column);
	ZEPHIR_CALL_METHOD_CACHED(&_0, column, "getType", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(column, "getTypeReference", &_zephir_call_cache[1]);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(column, "getType", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Checks the column type and returns the updated SQL statement
 */
PHP_METHOD(Phalcon_Db_Dialect, checkColumnTypeSql)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *column, column_sub, _0;

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &column);
	ZEPHIR_CALL_METHOD_CACHED(&_0, column, "getType", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) != IS_STRING) {
		RETURN_MM_STRING("");
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(column, "getType", &_zephir_call_cache[1]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Builds a CHECK constraint clause from a `CheckInterface`, using the
 * provided escape character for the constraint name (so each dialect
 * gets its native quoting). Returns the clause body - the dialect's
 * `createTable()` / `addCheck()` is expected to prefix `ADD` or place
 * the result on its own line as appropriate.
 */
PHP_METHOD(Phalcon_Db_Dialect, getCheckClause)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval clause;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *check, check_sub, escapeChar_zv, name, _1, _2, _0$$3;

	ZVAL_UNDEF(&check_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&clause);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(check, phalcon_db_checkinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	check = ZEND_CALL_ARG(execute_data, 1);
	if (!escapeChar) {
		escapeChar = ZEPHIR_INTERNED(_zephir_interned[0], "`");
		ZVAL_STR(&escapeChar_zv, escapeChar);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	ZEPHIR_CALL_METHOD_CACHED(&name, check, "getName", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&clause);
	ZVAL_STRING(&clause, "");
	if (!ZEPHIR_IS_STRING_IDENTICAL(&name, "")) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CONCAT_SVVVS(&_0$$3, "CONSTRAINT ", &escapeChar_zv, &name, &escapeChar_zv, " ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_get_strval(&clause, &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, check, "getExpression", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CONCAT_SVS(&_2, "CHECK (", &_1, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_concat_self(&clause, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&clause);
}

/**
 * Builds the per-index parenthesized column list, honoring per-column
 * sort directions when the index declares any. Returns the bare
 * comma-separated `getColumnList()` output when no directions are set,
 * preserving the legacy rendering exactly. When directions are set,
 * each column is followed by ` ASC` or ` DESC`; trailing positions
 * absent from the directions array default to `ASC`.
 */
PHP_METHOD(Phalcon_Db_Dialect, getIndexColumnList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zval _13$$12;
	zephir_foreach_cursor _3, _9;
	HashPosition _1, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, i = 0;
	zend_bool wrapExpressions = 1, hasExpression = 0, _5, _4$$3, _10$$6, _12$$11, _14$$12;
	zval *index, index_sub, *wrapExpressions_param = NULL, columns, directions, parts, column, direction, upper, rendered, _0, *_2, _6, *_8, _11$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&index_sub);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&directions);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&direction);
	ZVAL_UNDEF(&upper);
	ZVAL_UNDEF(&rendered);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_13$$12);
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(index, phalcon_db_indexinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(wrapExpressions)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 1, 1, &index, &wrapExpressions_param);
	ZEPHIR_CALL_METHOD_CACHED(&columns, index, "getColumns", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&directions, index, "getDirections", &_zephir_call_cache[1]);
	zephir_check_call_status();
	hasExpression = 0;
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &columns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _2);
			_4$$3 = Z_TYPE_P(&column) == IS_OBJECT;
			if (_4$$3) {
				_4$$3 = zephir_instance_of_ev(&column, phalcon_db_rawvalue_ce);
			}
			if (_4$$3) {
				hasExpression = 1;
				break;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = !hasExpression;
	if (_5) {
		_5 = ZEPHIR_IS_EMPTY(&directions);
	}
	if (_5) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getColumnList", &_zephir_call_cache[2], &columns);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&parts);
	array_init(&parts);
	i = 0;
	ZEPHIR_INIT_NVAR(&_6);
	_7 = zephir_foreach_init(&_6, &columns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_6, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_6, &_9, 0, NULL);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _8);
			_10$$6 = Z_TYPE_P(&column) == IS_OBJECT;
			if (_10$$6) {
				_10$$6 = zephir_instance_of_ev(&column, phalcon_db_rawvalue_ce);
			}
			if (_10$$6) {
				if (wrapExpressions) {
					ZEPHIR_CALL_METHOD_CACHED(&_11$$8, &column, "getValue", &_zephir_call_cache[3]);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&rendered);
					ZEPHIR_CONCAT_SVS(&rendered, "(", &_11$$8, ")");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_CALL_METHOD_CACHED(&rendered, &column, "getValue", &_zephir_call_cache[4]);
					zephir_check_call_status();
				}
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&rendered, this_ptr, "escape", &_zephir_call_cache[5], &column);
				zephir_check_call_status();
			}
			if (!(ZEPHIR_IS_EMPTY(&directions))) {
				ZEPHIR_OBS_NVAR(&direction);
				_12$$11 = zephir_array_isset_long_fetch(&direction, &directions, i, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_12$$11) {
					zephir_cast_to_string(&_13$$12, &direction);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&upper);
					zephir_fast_strtoupper(&upper, &_13$$12);
					_14$$12 = ZEPHIR_IS_STRING(&upper, "DESC");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_14$$12) {
						zephir_concat_self_str(&rendered, SL(" DESC"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_concat_self_str(&rendered, SL(" ASC"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					zephir_concat_self_str(&rendered, SL(" ASC"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			zephir_array_append(&parts, &rendered, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1000);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			i = (i + 1);
	}
	ZEPHIR_INIT_NVAR(&_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_fast_join_str(return_value, SL(", "), &parts);
	RETURN_MM();
}

/**
 * Builds the `GENERATED ALWAYS AS (<expr>) VIRTUAL|STORED` clause for a
 * generated/computed column. Returns an empty string when the column is
 * not generated. When `forceStored` is `true` the clause is always emitted
 * as `STORED` regardless of the column's `isGenerationStored()` flag -
 * PostgreSQL uses this since it only supports stored generated columns.
 */
PHP_METHOD(Phalcon_Db_Dialect, getGeneratedClause)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval storage;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool forceStored = 0, _1;
	zval *column, column_sub, *forceStored_param = NULL, expression, _0, _2;

	ZVAL_UNDEF(&column_sub);
	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&storage);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(column, phalcon_db_columninterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(forceStored)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 1, &column, &forceStored_param);
	ZEPHIR_CALL_METHOD_CACHED(&_0, column, "isGenerated", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		RETURN_MM_STRING("");
	}
	ZEPHIR_CALL_METHOD_CACHED(&expression, column, "getGenerationExpression", &_zephir_call_cache[1]);
	zephir_check_call_status();
	_1 = forceStored;
	if (!(_1)) {
		ZEPHIR_CALL_METHOD_CACHED(&_2, column, "isGenerationStored", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_1 = zephir_is_true(&_2);
	}
	if (_1) {
		ZEPHIR_INIT_VAR(&storage);
		ZVAL_STRING(&storage, "STORED");
	} else {
		ZEPHIR_INIT_NVAR(&storage);
		ZVAL_STRING(&storage, "VIRTUAL");
	}
	ZEPHIR_CONCAT_SVSV(return_value, " GENERATED ALWAYS AS (", &expression, ") ", &storage);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve *
 *
 * @phpstan-param db_expression $expression
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionAll)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, domain, _1;
	zval expression;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&domain);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	zephir_memory_observe(&domain);
	_0 = zephir_array_isset_key_fetch(&domain, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "domain"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "*");
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareQualified", &_zephir_call_cache[0], &_1, &domain, &escapeChar_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolve binary operations expressions
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionBinaryOperations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _1, _2, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, left, right, operator, _0, _3, _6, _7, _5$$3;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&operator);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_5$$3);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&operator);
	zephir_array_fetch_key(&operator, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "op"), PH_NOISY, "phalcon/Db/Dialect.zep", 1064);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "guardedOperators"), 123, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_fast_in_array(&operator, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = _1;
	if (_2) {
		zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "supportedOperators"), 124, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = zephir_fast_in_array(&operator, &_3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2 = !(_4);
	}
	if (_2) {
		ZEPHIR_INIT_VAR(&_5$$3);
		object_init_ex(&_5$$3, phalcon_db_exceptions_unsupportedoperator_ce);
		zephir_constructor_start(&_5$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$3, "__construct", &_zephir_call_cache[0], &operator);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$3);
		zephir_throw_exception_debug(&_5$$3, "phalcon/Db/Dialect.zep", 1067);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch_key(&_6, &expression, ZEPHIR_INTERNED(_zephir_interned[3], "left"), PH_NOISY, "phalcon/Db/Dialect.zep", 1071);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&left, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &_6, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	zephir_memory_observe(&_7);
	zephir_array_fetch_key(&_7, &expression, ZEPHIR_INTERNED(_zephir_interned[4], "right"), PH_NOISY, "phalcon/Db/Dialect.zep", 1077);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&right, this_ptr, "getSqlExpression", &_zephir_call_cache[2], &_7, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSVSV(return_value, &left, " ", &operator, " ", &right);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve CASE expressions
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionCase)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zend_bool _9$$3;
	zephir_foreach_cursor _7;
	HashPosition _5;
	zval sql;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, whenClause, whenClauses, _0, _1, _2, _3, _4, *_6, _8$$3, _10$$4, _11$$4, _12$$4, _13$$4, _14$$4, _15$$5, _16$$5, _17$$5;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&whenClause);
	ZVAL_UNDEF(&whenClauses);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$5);
	ZVAL_UNDEF(&_17$$5);
	ZVAL_UNDEF(&sql);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), PH_NOISY, "phalcon/Db/Dialect.zep", 1102);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &_1, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZEPHIR_CONCAT_SV(&_2, "CASE ", &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_strval(&sql, &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "when-clauses"), PH_NOISY, "phalcon/Db/Dialect.zep", 1104);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(&whenClauses, "array_values", NULL, 17, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	_5 = zephir_foreach_init(&_4, &whenClauses, 0);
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
		ZEPHIR_INIT_NVAR(&whenClause);
		ZVAL_COPY_DEREF(&whenClause, _6);
			ZEPHIR_OBS_NVAR(&_8$$3);
			zephir_array_fetch_key(&_8$$3, &whenClause, ZEPHIR_INTERNED(_zephir_interned[2], "type"), PH_NOISY, "phalcon/Db/Dialect.zep", 1107);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_9$$3 = ZEPHIR_IS_STRING(&_8$$3, "when");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_9$$3) {
				ZEPHIR_OBS_NVAR(&_11$$4);
				zephir_array_fetch_key(&_11$$4, &whenClause, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), PH_NOISY, "phalcon/Db/Dialect.zep", 1109);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_10$$4, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &_11$$4, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_13$$4);
				zephir_array_fetch_key(&_13$$4, &whenClause, ZEPHIR_INTERNED(_zephir_interned[3], "then"), PH_NOISY, "phalcon/Db/Dialect.zep", 1111);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_12$$4, this_ptr, "getSqlExpression", &_zephir_call_cache[2], &_13$$4, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_14$$4);
				ZEPHIR_CONCAT_SVSV(&_14$$4, " WHEN ", &_10$$4, " THEN ", &_12$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&sql, &_14$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_16$$5);
				zephir_array_fetch_key(&_16$$5, &whenClause, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), PH_NOISY, "phalcon/Db/Dialect.zep", 1113);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_15$$5, this_ptr, "getSqlExpression", &_zephir_call_cache[3], &_16$$5, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_17$$5);
				ZEPHIR_CONCAT_SV(&_17$$5, " ELSE ", &_15$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&sql, &_17$$5);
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
	ZEPHIR_CONCAT_VS(return_value, &sql, " END");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve CAST of values
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionCastValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, left, right, _0, _1;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "left"), PH_NOISY, "phalcon/Db/Dialect.zep", 1137);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&left, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &_0, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "right"), PH_NOISY, "phalcon/Db/Dialect.zep", 1143);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&right, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &_1, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVSVS(return_value, "CAST(", &left, " AS ", &right, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve CONVERT of values encodings
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionConvertValue)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, left, right, _0, _1;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "left"), PH_NOISY, "phalcon/Db/Dialect.zep", 1168);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&left, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &_0, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "right"), PH_NOISY, "phalcon/Db/Dialect.zep", 1174);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&right, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &_1, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVSVS(return_value, "CONVERT(", &left, " USING ", &right, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve a FROM clause
 *
 * @phpstan-param array<array-key, db_table_name>|string $expression
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionFrom)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _3$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, table, tables, _0$$3, *_2$$3, _5$$3, _4$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (Z_TYPE_P(expression) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&tables);
		array_init(&tables);
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, expression, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_3$$3, 0, NULL);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&table);
			ZVAL_COPY_DEREF(&table, _2$$3);
				ZEPHIR_CALL_METHOD_CACHED(&_4$$4, this_ptr, "getSqlTable", &_zephir_call_cache[0], &table, &escapeChar_zv);
				zephir_check_call_status();
				zephir_array_append(&tables, &_4$$4, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1195);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_5$$3);
		zephir_fast_join_str(&_5$$3, SL(", "), &tables);
		ZEPHIR_CPY_WRT(&tables, &_5$$3);
	} else {
		ZEPHIR_CPY_WRT(&tables, expression);
	}
	ZEPHIR_CONCAT_SV(return_value, "FROM ", &tables);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve function calls
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionFunctionCall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _1, _2, _3, _5$$4, _6$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, __$false, name, customFunction, arguments, _0, _7$$4;
	zval expression, bindCounts, _4$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&customFunction);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_7$$4);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&name);
	zephir_array_fetch_key(&name, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Db/Dialect.zep", 1222);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&customFunction);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "customFunctions"), 122, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&customFunction, &_0, &name, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		ZEPHIR_RETURN_CALL_ZVAL_FUNCTION(&customFunction, NULL, 0, this_ptr, &expression, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	zephir_memory_observe(&arguments);
	_2 = zephir_array_isset_key_fetch(&arguments, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = _2;
	if (_3) {
		_3 = Z_TYPE_P(&arguments) == IS_ARRAY;
	}
	if (_3) {
		ZEPHIR_INIT_VAR(&_4$$4);
		zephir_create_array(&_4$$4, 3, 0);
		zephir_array_add_key_stringl(&_4$$4, ZEPHIR_INTERNED(_zephir_interned[3], "type"), SL("list"));
		zephir_array_update_key(&_4$$4, ZEPHIR_INTERNED(_zephir_interned[4], "parentheses"), &__$false, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_4$$4, ZEPHIR_INTERNED(_zephir_interned[5], "value"), &arguments, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&arguments, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &_4$$4, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		_5$$4 = zephir_array_isset_value_key(&expression, ZEPHIR_INTERNED(_zephir_interned[6], "distinct"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_6$$4 = _5$$4;
		if (_6$$4) {
			zephir_memory_observe(&_7$$4);
			zephir_array_fetch_key(&_7$$4, &expression, ZEPHIR_INTERNED(_zephir_interned[6], "distinct"), PH_NOISY, "phalcon/Db/Dialect.zep", 1239);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_6$$4 = zephir_is_true(&_7$$4);
		}
		if (_6$$4) {
			ZEPHIR_CONCAT_VSVS(return_value, &name, "(DISTINCT ", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		ZEPHIR_CONCAT_VSVS(return_value, &name, "(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_CONCAT_VS(return_value, &name, "()");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve a GROUP BY clause
 *
 * @param array|string expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param array<array-key, mixed>|string $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionGroupBy)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _3$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, *bindCounts_param = NULL, field, fields, _0$$3, *_2$$3, _6$$3, _4$$5, _5$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&bindCounts);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	if (Z_TYPE_P(expression) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&fields);
		array_init(&fields);
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, expression, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_3$$3, 0, NULL);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _2$$3);
				if (UNEXPECTED(Z_TYPE_P(&field) != IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_4$$5);
					object_init_ex(&_4$$5, phalcon_db_exceptions_invalidgroupbyexpression_ce);
					zephir_constructor_start(&_4$$5);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$5, "__construct", &_zephir_call_cache[0]);
					zephir_check_call_status();
					zephir_constructor_finish(&_4$$5);
					zephir_throw_exception_debug(&_4$$5, "phalcon/Db/Dialect.zep", 1270);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_5$$4, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &field, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				zephir_array_append(&fields, &_5$$4, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1277);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_6$$3);
		zephir_fast_join_str(&_6$$3, SL(", "), &fields);
		ZEPHIR_CPY_WRT(&fields, &_6$$3);
	} else {
		ZEPHIR_CPY_WRT(&fields, expression);
	}
	ZEPHIR_CONCAT_SV(return_value, "GROUP BY ", &fields);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve a HAVING clause
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionHaving)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, _0;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &expression, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SV(return_value, "HAVING ", &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve a JOINs clause
 *
 * @param array|string expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_joins $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionJoins)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _4$$3, _5$$3, _13$$3, _14$$3, _6$$4;
	zephir_foreach_cursor _3, _10$$6;
	HashPosition _1, _8$$6;
	zval sql;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, *bindCounts_param = NULL, condition, join, joinCondition, joinTable, joinType, joinConditionsArray, _0, *_2, _15$$3, _16$$3, _7$$6, *_9$$6, _12$$6, _11$$7;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&condition);
	ZVAL_UNDEF(&join);
	ZVAL_UNDEF(&joinCondition);
	ZVAL_UNDEF(&joinTable);
	ZVAL_UNDEF(&joinType);
	ZVAL_UNDEF(&joinConditionsArray);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&sql);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&joinType);
	ZVAL_STRING(&joinType, "");
	ZEPHIR_INIT_VAR(&sql);
	ZVAL_STRING(&sql, "");
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, expression, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&join);
		ZVAL_COPY_DEREF(&join, _2);
			ZEPHIR_OBS_NVAR(&joinConditionsArray);
			_4$$3 = zephir_array_isset_key_fetch(&joinConditionsArray, &join, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_5$$3 = _4$$3;
			if (_5$$3) {
				_5$$3 = !(ZEPHIR_IS_EMPTY(&joinConditionsArray));
			}
			if (_5$$3) {
				_6$$4 = zephir_array_isset_value_long(&joinConditionsArray, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_6$$4)) {
					ZEPHIR_CALL_METHOD_CACHED(&joinCondition, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &joinConditionsArray, &escapeChar_zv, &bindCounts);
					zephir_check_call_status();
				} else {
					ZEPHIR_INIT_NVAR(&joinCondition);
					array_init(&joinCondition);
					ZEPHIR_INIT_NVAR(&_7$$6);
					_8$$6 = zephir_foreach_init(&_7$$6, &joinConditionsArray, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_10$$6 = zephir_foreach_cursor_at(&_7$$6, _8$$6, 0);
					while (1) {
						_9$$6 = zephir_foreach_next(&_7$$6, &_10$$6, 0, NULL);
						if (!_9$$6) {
							break;
						}
						ZEPHIR_INIT_NVAR(&condition);
						ZVAL_COPY_DEREF(&condition, _9$$6);
							ZEPHIR_CALL_METHOD_CACHED(&_11$$7, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &condition, &escapeChar_zv, &bindCounts);
							zephir_check_call_status();
							zephir_array_append(&joinCondition, &_11$$7, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1342);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_7$$6);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_12$$6);
					zephir_fast_join_str(&_12$$6, SL(" AND "), &joinCondition);
					ZEPHIR_CPY_WRT(&joinCondition, &_12$$6);
				}
			} else {
				ZEPHIR_INIT_NVAR(&joinCondition);
				ZVAL_LONG(&joinCondition, 1);
			}
			ZEPHIR_OBS_NVAR(&joinType);
			_13$$3 = zephir_array_isset_key_fetch(&joinType, &join, ZEPHIR_INTERNED(_zephir_interned[1], "type"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_14$$3 = _13$$3;
			if (_14$$3) {
				_14$$3 = zephir_is_true(&joinType);
			}
			if (_14$$3) {
				zephir_concat_self_str(&joinType, SL(" "));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_15$$3);
			zephir_array_fetch_key(&_15$$3, &join, ZEPHIR_INTERNED(_zephir_interned[2], "source"), PH_NOISY, "phalcon/Db/Dialect.zep", 1355);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&joinTable, this_ptr, "getSqlTable", &_zephir_call_cache[2], &_15$$3, &escapeChar_zv);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_16$$3);
			ZEPHIR_CONCAT_SVSVSV(&_16$$3, " ", &joinType, "JOIN ", &joinTable, " ON ", &joinCondition);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&sql, &_16$$3);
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
	RETURN_CTOR(&sql);
}

/**
 * Resolve a LIMIT clause
 *
 * @param array|string expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_limit_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionLimit)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _0, _3$$4, _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts, _6;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, *bindCounts_param = NULL, sql, value, limit, offset, _1$$4, _2$$5, _5$$7;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&offset);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_5$$7);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&sql);
	ZVAL_STRING(&sql, "");
	ZEPHIR_INIT_VAR(&offset);
	ZVAL_NULL(&offset);
	zephir_memory_observe(&value);
	zephir_array_fetch_key(&value, expression, ZEPHIR_INTERNED(_zephir_interned[0], "value"), PH_NOISY, "phalcon/Db/Dialect.zep", 1379);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_array_isset_value_key(expression, ZEPHIR_INTERNED(_zephir_interned[1], "sql"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_OBS_NVAR(&sql);
		zephir_array_fetch_key(&sql, expression, ZEPHIR_INTERNED(_zephir_interned[1], "sql"), PH_NOISY, "phalcon/Db/Dialect.zep", 1382);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(&value) == IS_ARRAY) {
		zephir_memory_observe(&_1$$4);
		zephir_array_fetch_key(&_1$$4, &value, ZEPHIR_INTERNED(_zephir_interned[2], "number"), PH_NOISY, "phalcon/Db/Dialect.zep", 1386);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&_1$$4) == IS_ARRAY) {
			zephir_memory_observe(&_2$$5);
			zephir_array_fetch_key(&_2$$5, &value, ZEPHIR_INTERNED(_zephir_interned[2], "number"), PH_NOISY, "phalcon/Db/Dialect.zep", 1388);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&limit, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &_2$$5, &escapeChar_zv, &bindCounts);
			zephir_check_call_status();
		} else {
			ZEPHIR_OBS_NVAR(&limit);
			zephir_array_fetch_key(&limit, &value, ZEPHIR_INTERNED(_zephir_interned[2], "number"), PH_NOISY, "phalcon/Db/Dialect.zep", 1393);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_OBS_NVAR(&offset);
		_3$$4 = zephir_array_isset_key_fetch(&offset, &value, ZEPHIR_INTERNED(_zephir_interned[3], "offset"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$4 = _3$$4;
		if (_4$$4) {
			_4$$4 = Z_TYPE_P(&offset) == IS_ARRAY;
		}
		if (_4$$4) {
			ZEPHIR_CALL_METHOD_CACHED(&_5$$7, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &offset, &escapeChar_zv, &bindCounts);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&offset, &_5$$7);
		}
	} else {
		ZEPHIR_CPY_WRT(&limit, &value);
	}
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_fast_append(&_6, &limit);
	zephir_array_fast_append(&_6, &offset);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "limit", &_zephir_call_cache[2], &sql, &_6);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolve Lists
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_foreach_cursor _8$$4;
	HashPosition _6$$4;
	zend_bool _0, _1, _2, _3, _4, _10$$4, _11$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, item, values, separator, _14, _5$$4, *_7$$4, _12$$4, _13$$4, _9$$5;
	zval expression, bindCounts, items;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&separator);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_9$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&items);
	array_init(&items);
	ZEPHIR_INIT_VAR(&separator);
	ZVAL_STRING(&separator, ", ");
	_0 = zephir_array_isset_value_key(&expression, ZEPHIR_INTERNED(_zephir_interned[0], "separator"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_OBS_NVAR(&separator);
		zephir_array_fetch_key(&separator, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "separator"), PH_NOISY, "phalcon/Db/Dialect.zep", 1435);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&values);
	_1 = zephir_array_isset_long_fetch(&values, &expression, 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = _1;
	if (!(_2)) {
		ZEPHIR_OBS_NVAR(&values);
		_3 = zephir_array_isset_key_fetch(&values, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2 = _3;
	}
	_4 = _2;
	if (_4) {
		_4 = Z_TYPE_P(&values) == IS_ARRAY;
	}
	if (_4) {
		ZEPHIR_INIT_NVAR(&_5$$4);
		_6$$4 = zephir_foreach_init(&_5$$4, &values, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$4 = zephir_foreach_cursor_at(&_5$$4, _6$$4, 0);
		while (1) {
			_7$$4 = zephir_foreach_next(&_5$$4, &_8$$4, 0, NULL);
			if (!_7$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&item);
			ZVAL_COPY_DEREF(&item, _7$$4);
				ZEPHIR_CALL_METHOD_CACHED(&_9$$5, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &item, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				zephir_array_append(&items, &_9$$5, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1441);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_5$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_10$$4 = zephir_array_isset_value_key(&expression, ZEPHIR_INTERNED(_zephir_interned[2], "parentheses"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_11$$4 = _10$$4;
		if (_11$$4) {
			zephir_memory_observe(&_12$$4);
			zephir_array_fetch_key(&_12$$4, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "parentheses"), PH_NOISY, "phalcon/Db/Dialect.zep", 1444);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_11$$4 = ZEPHIR_IS_FALSE_IDENTICAL(&_12$$4);
		}
		if (_11$$4) {
			zephir_fast_join(return_value, &separator, &items);
			RETURN_MM();
		}
		ZEPHIR_INIT_VAR(&_13$$4);
		zephir_fast_join(&_13$$4, &separator, &items);
		ZEPHIR_CONCAT_SVS(return_value, "(", &_13$$4, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_14);
	object_init_ex(&_14, phalcon_db_exceptions_invalidlistexpression_ce);
	zephir_constructor_start(&_14);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_14, "__construct", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_constructor_finish(&_14);
	zephir_throw_exception_debug(&_14, "phalcon/Db/Dialect.zep", 1451);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Resolve object expressions
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0, _1, _2, _3, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, domain, objectExpression;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&domain);
	ZVAL_UNDEF(&objectExpression);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&domain);
	ZVAL_NULL(&domain);
	ZEPHIR_INIT_VAR(&objectExpression);
	zephir_create_array(&objectExpression, 1, 0);
	zephir_array_add_key_stringl(&objectExpression, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("all"));
	ZEPHIR_OBS_NVAR(&domain);
	_0 = zephir_array_isset_key_fetch(&domain, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "column"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = _0;
	if (!(_1)) {
		ZEPHIR_OBS_NVAR(&domain);
		_2 = zephir_array_isset_key_fetch(&domain, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = _2;
	}
	_3 = _1;
	if (_3) {
		_4 = !ZEPHIR_IS_STRING(&domain, "");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3 = _4;
	}
	if (_3) {
		zephir_array_update_key(&objectExpression, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &domain, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpression", &_zephir_call_cache[0], &objectExpression, &escapeChar_zv, &bindCounts);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolve an ORDER BY clause
 *
 * @param array|string expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param array<array-key, mixed>|string $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionOrderBy)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _6$$4, _7$$4, _8$$4;
	zephir_foreach_cursor _3$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, *bindCounts_param = NULL, field, fields, type, fieldSql, _0$$3, *_2$$3, _10$$3, _4$$5, _5$$4, _9$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&fieldSql);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&bindCounts);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	ZEPHIR_INIT_VAR(&fieldSql);
	ZVAL_NULL(&fieldSql);
	if (Z_TYPE_P(expression) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&fields);
		array_init(&fields);
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, expression, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_3$$3, 0, NULL);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _2$$3);
				if (UNEXPECTED(Z_TYPE_P(&field) != IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_4$$5);
					object_init_ex(&_4$$5, phalcon_db_exceptions_invalidorderbyexpression_ce);
					zephir_constructor_start(&_4$$5);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$5, "__construct", &_zephir_call_cache[0]);
					zephir_check_call_status();
					zephir_constructor_finish(&_4$$5);
					zephir_throw_exception_debug(&_4$$5, "phalcon/Db/Dialect.zep", 1503);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_5$$4);
				zephir_array_fetch_long(&_5$$4, &field, 0, PH_NOISY, "phalcon/Db/Dialect.zep", 1507);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&fieldSql, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &_5$$4, &escapeChar_zv, &bindCounts);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&type);
				_6$$4 = zephir_array_isset_long_fetch(&type, &field, 1, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_7$$4 = _6$$4;
				if (_7$$4) {
					_8$$4 = !ZEPHIR_IS_STRING(&type, "");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_7$$4 = _8$$4;
				}
				if (_7$$4) {
					ZEPHIR_INIT_NVAR(&_9$$6);
					ZEPHIR_CONCAT_SV(&_9$$6, " ", &type);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&fieldSql, &_9$$6);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_array_append(&fields, &fieldSql, PH_SEPARATE, "phalcon/Db/Dialect.zep", 1519);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_10$$3);
		zephir_fast_join_str(&_10$$3, SL(", "), &fields);
		ZEPHIR_CPY_WRT(&fields, &_10$$3);
	} else {
		ZEPHIR_CPY_WRT(&fields, expression);
	}
	ZEPHIR_CONCAT_SV(return_value, "ORDER BY ", &fields);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Resolve qualified expressions
 *
 * @phpstan-param db_expression $expression
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionQualified)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, column, domain;
	zval expression;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&domain);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	zephir_memory_observe(&column);
	zephir_array_fetch_key(&column, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Db/Dialect.zep", 1539);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&domain);
	_0 = zephir_array_isset_key_fetch(&domain, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "domain"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_INIT_NVAR(&domain);
		ZVAL_NULL(&domain);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "prepareQualified", &_zephir_call_cache[0], &column, &domain, &escapeChar_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolve Column expressions
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionScalar)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, value, _1$$3, _3$$4;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	_0 = zephir_array_isset_value_key(&expression, ZEPHIR_INTERNED(_zephir_interned[0], "column"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_memory_observe(&_1$$3);
		zephir_array_fetch_key(&_1$$3, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "column"), PH_NOISY, "phalcon/Db/Dialect.zep", 1566);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlColumn", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
		RETURN_MM();
	}
	zephir_memory_observe(&value);
	_2 = zephir_array_isset_key_fetch(&value, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_2))) {
		ZEPHIR_INIT_VAR(&_3$$4);
		object_init_ex(&_3$$4, phalcon_db_exceptions_invalidsqlexpression_ce);
		zephir_constructor_start(&_3$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$4);
		zephir_throw_exception_debug(&_3$$4, "phalcon/Db/Dialect.zep", 1570);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&value) == IS_ARRAY) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getSqlExpression", &_zephir_call_cache[2], &value, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		RETURN_MM();
	}
	RETURN_CCTOR(&value);
}

/**
 * Resolve unary operations expressions
 *
 * @param array expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionUnaryOperations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zend_bool _0, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *escapeChar = NULL;
	zval *expression_param = NULL, escapeChar_zv, *bindCounts_param = NULL, left, right, _6, _1$$3, _2$$3, _4$$4, _5$$4;
	zval expression, bindCounts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	expression_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&expression, expression_param);
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	zephir_memory_observe(&left);
	_0 = zephir_array_isset_key_fetch(&left, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "left"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, this_ptr, "getSqlExpression", &_zephir_call_cache[0], &left, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		zephir_memory_observe(&_2$$3);
		zephir_array_fetch_key(&_2$$3, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "op"), PH_NOISY, "phalcon/Db/Dialect.zep", 1600);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CONCAT_VSV(return_value, &_1$$3, " ", &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	zephir_memory_observe(&right);
	_3 = zephir_array_isset_key_fetch(&right, &expression, ZEPHIR_INTERNED(_zephir_interned[2], "right"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		zephir_memory_observe(&_4$$4);
		zephir_array_fetch_key(&_4$$4, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "op"), PH_NOISY, "phalcon/Db/Dialect.zep", 1607);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_5$$4, this_ptr, "getSqlExpression", &_zephir_call_cache[1], &right, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VSV(return_value, &_4$$4, " ", &_5$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_6);
	object_init_ex(&_6, phalcon_db_exceptions_invalidunaryexpression_ce);
	zephir_constructor_start(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_6, "__construct", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_constructor_finish(&_6);
	zephir_throw_exception_debug(&_6, "phalcon/Db/Dialect.zep", 1610);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Resolve a WHERE clause
 *
 * @param array|string expression
 * @param string|null escapeChar
 * @param array bindCounts
 *
 * @return string
 *
 * @phpstan-param db_expression|string $expression
 * @phpstan-param db_bind_counts $bindCounts
 */
PHP_METHOD(Phalcon_Db_Dialect, getSqlExpressionWhere)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval bindCounts;
	zend_string *escapeChar = NULL;
	zval *expression, expression_sub, escapeChar_zv, *bindCounts_param = NULL, whereSql;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression_sub);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&whereSql);
	ZVAL_UNDEF(&bindCounts);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(expression)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(escapeChar)
		ZEPHIR_Z_PARAM_ARRAY(bindCounts, bindCounts_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	expression = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		bindCounts_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!bindCounts_param) {
		ZEPHIR_INIT_VAR(&bindCounts);
		array_init(&bindCounts);
	} else {
		zephir_get_arrval(&bindCounts, bindCounts_param);
	}
	if (Z_TYPE_P(expression) == IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&whereSql, this_ptr, "getSqlExpression", &_zephir_call_cache[0], expression, &escapeChar_zv, &bindCounts);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&whereSql, expression);
	}
	ZEPHIR_CONCAT_SV(return_value, "WHERE ", &whereSql);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Prepares column for this RDBMS
 */
PHP_METHOD(Phalcon_Db_Dialect, prepareColumnAlias)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval qualified_zv, alias_zv, escapeChar_zv, _0$$3;
	zend_string *qualified = NULL, *alias = NULL, *escapeChar = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&qualified_zv);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(qualified)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(alias)
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&qualified_zv);
	ZVAL_STR_COPY(&qualified_zv, qualified);
	if (!alias) {
		ZVAL_NULL(&alias_zv);
	} else {
		zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!ZEPHIR_IS_STRING(&alias_zv, "")) {
		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, this_ptr, "escape", &_zephir_call_cache[0], &alias_zv, &escapeChar_zv);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VSV(return_value, &qualified_zv, " AS ", &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	RETURN_MM_STR(zend_string_copy(qualified));
}

/**
 * Prepares table for this RDBMS
 */
PHP_METHOD(Phalcon_Db_Dialect, prepareTable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *schema = NULL, *alias = NULL, *escapeChar = NULL;
	zval *table_param = NULL, schema_zv, alias_zv, escapeChar_zv, _0, _1$$3, _2$$3, _3$$4, _4$$4;
	zval table;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&schema_zv);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		ZEPHIR_Z_PARAM_STR(table_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(schema)
		Z_PARAM_STR_OR_NULL(alias)
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	table_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_strval(&table, table_param);
	if (!schema) {
		ZVAL_NULL(&schema_zv);
	} else {
		zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	}
	if (!alias) {
		ZVAL_NULL(&alias_zv);
	} else {
		zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "escape", &_zephir_call_cache[0], &table, &escapeChar_zv);
	zephir_check_call_status();
	zephir_get_strval(&table, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_STRING(&schema_zv, "")) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, this_ptr, "escapeSchema", &_zephir_call_cache[1], &schema_zv, &escapeChar_zv);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_2$$3);
		ZEPHIR_CONCAT_VSV(&_2$$3, &_1$$3, ".", &table);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_get_strval(&table, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!ZEPHIR_IS_STRING(&alias_zv, "")) {
		ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "escape", &_zephir_call_cache[2], &alias_zv, &escapeChar_zv);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_4$$4);
		ZEPHIR_CONCAT_VSV(&_4$$4, &table, " AS ", &_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_get_strval(&table, &_4$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&table);
}

/**
 * Prepares qualified for this RDBMS
 */
PHP_METHOD(Phalcon_Db_Dialect, prepareQualified)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval column_zv, domain_zv, escapeChar_zv;
	zend_string *column = NULL, *domain = NULL, *escapeChar = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&column_zv);
	ZVAL_UNDEF(&domain_zv);
	ZVAL_UNDEF(&escapeChar_zv);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_STR(column)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(domain)
		Z_PARAM_STR_OR_NULL(escapeChar)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&column_zv);
	ZVAL_STR_COPY(&column_zv, column);
	if (!domain) {
		ZVAL_NULL(&domain_zv);
	} else {
		zephir_memory_observe(&domain_zv);
	ZVAL_STR_COPY(&domain_zv, domain);
	}
	if (!escapeChar) {
		ZVAL_NULL(&escapeChar_zv);
	} else {
		zephir_memory_observe(&escapeChar_zv);
	ZVAL_STR_COPY(&escapeChar_zv, escapeChar);
	}
	if (!ZEPHIR_IS_STRING(&domain_zv, "")) {
		ZEPHIR_INIT_VAR(&_0$$3);
		ZEPHIR_CONCAT_VSV(&_0$$3, &domain_zv, ".", &column_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "escape", &_zephir_call_cache[0], &_0$$3, &escapeChar_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "escape", &_zephir_call_cache[1], &column_zv, &escapeChar_zv);
	zephir_check_call_status();
	RETURN_MM();
}

