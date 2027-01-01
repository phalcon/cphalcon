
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
#include "kernel/array.h"
#include "kernel/exception.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/concat.h"
#include "kernel/math.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Pagination using a PHQL query builder as source of data
 *
 * ```php
 * use Phalcon\Paginator\Adapter\QueryBuilder;
 *
 * $builder = $this->modelsManager->createBuilder()
 *                 ->columns("inv_id, inv_title")
 *                 ->from(Invoices::class)
 *                 ->orderBy("inv_title");
 *
 * $paginator = new QueryBuilder(
 *     [
 *         "builder" => $builder,
 *         "limit"   => 20,
 *         "page"    => 1,
 *     ]
 * );
 *```
 *
 * @phpstan-import-type paginator_columns from PaginatorTypes
 * @phpstan-import-type paginator_config from PaginatorTypes
 * @phpstan-import-type paginator_count_object from PaginatorTypes
 * @phpstan-import-type paginator_count_row from PaginatorTypes
 * @phpstan-import-type paginator_group_by from PaginatorTypes
 * @phpstan-import-type paginator_query_sql from PaginatorTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Paginator_Adapter_QueryBuilder)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Paginator\\Adapter, QueryBuilder, phalcon, paginator_adapter_querybuilder, phalcon_paginator_adapter_abstractadapter_ce, phalcon_paginator_adapter_querybuilder_method_entry, 0);

	/**
	 * Paginator's data
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_paginator_adapter_querybuilder_ce, SL("builder"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Mvc\\Model\\Query\\Builder"));
	}

	/**
	 * Column list used only for COUNT rewriting when the builder carries a
	 * HAVING or GROUP BY clause. It supplies the columns for the subquery
	 * that counts the grouped/having result set and is ignored otherwise.
	 *
	 * @var paginator_columns|null
	 */
	zend_declare_property_null(phalcon_paginator_adapter_querybuilder_ce, SL("columns"), ZEND_ACC_PROTECTED);
	return SUCCESS;
}

/**
 * Phalcon\Paginator\Adapter\QueryBuilder
 *
 * The `columns` option is not a projection for the paginated rows; it is
 * consumed solely by the total-count rewrite when the builder has a
 * HAVING or GROUP BY clause (it becomes the column list of the counting
 * subquery). It has no effect on plain queries.
 *
 * @param paginator_config $config = [
 *     'limit' => 10,
 *     'builder' => null,
 *     'columns' => ''
 * ]
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilder, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0, _1, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *config_param = NULL, builder, columns, _2$$5;
	zval config;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&config);
	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&_2$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(config, config_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &config_param);
	zephir_get_arrval(&config, config_param);
	_0 = zephir_array_isset_value_key(&config, ZEPHIR_INTERNED(_zephir_interned[0], "limit"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_paginator_exceptions_missingrequiredparameter_ce, "limit", "phalcon/Paginator/Adapter/QueryBuilder.zep", 86);
		return;
	}
	zephir_memory_observe(&builder);
	_1 = zephir_array_isset_key_fetch(&builder, &config, ZEPHIR_INTERNED(_zephir_interned[1], "builder"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_paginator_exceptions_missingrequiredparameter_ce, "builder", "phalcon/Paginator/Adapter/QueryBuilder.zep", 90);
		return;
	}
	if (UNEXPECTED(!((zephir_instance_of_ev(&builder, phalcon_mvc_model_query_builder_ce))))) {
		ZEPHIR_INIT_VAR(&_2$$5);
		object_init_ex(&_2$$5, phalcon_paginator_exceptions_invalidbuilderinstance_ce);
		zephir_constructor_start(&_2$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$5);
		zephir_throw_exception_debug(&_2$$5, "phalcon/Paginator/Adapter/QueryBuilder.zep", 93);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&columns);
	_3 = zephir_array_isset_key_fetch(&columns, &config, ZEPHIR_INTERNED(_zephir_interned[2], "columns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "columns"), 1263, &columns);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_paginator_adapter_querybuilder_ce, getThis(), "__construct", &_zephir_call_cache[1], &config);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setQueryBuilder", &_zephir_call_cache[2], &builder);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Get the current page number
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilder, getCurrentPage)
{

	RETURN_MEMBER_TYPED(getThis(), "page", IS_LONG);
}

/**
 * Get query builder object
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilder, getQueryBuilder)
{

	RETURN_MEMBER(getThis(), "builder");
}

/**
 * Returns a slice of the resultset to show in the pagination
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilder, paginate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[65];
	zval _43, _14$$12, _16$$13, _21$$18, _25$$19, _27$$20;
	zend_bool hasHaving = 0, hasGroup = 0, hasMultipleGroups = 0, hasDistinct = 0, _2, _4, _29, _6$$10;
	zval originalBuilder, builder, totalBuilder, totalPages, limit, number, query, items, totalQuery, result, row, rowcount, next, sql, columns, db, model, modelClass, dbService, groups, groupColumn, builderColumns, distinctColumn, _0, _1, _3, _44, _45, _5$$9, _7$$10, _8$$10, _9$$10, _10$$11, _11$$11, _12$$11, _13$$11, _15$$12, _17$$13, _18$$14, _19$$18, _20$$18, _22$$18, _23$$19, _24$$19, _26$$19, _28$$20, _30$$22, _31$$23, _32$$23, _33$$21, _34$$21, _35$$21, _36$$21, _37$$21, _38$$21, _39$$21, _40$$24, _41$$24, _42$$24;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, previous = 0, numberPage = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&originalBuilder);
	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&totalBuilder);
	ZVAL_UNDEF(&totalPages);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&number);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&totalQuery);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&row);
	ZVAL_UNDEF(&rowcount);
	ZVAL_UNDEF(&next);
	ZVAL_UNDEF(&sql);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&db);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&modelClass);
	ZVAL_UNDEF(&dbService);
	ZVAL_UNDEF(&groups);
	ZVAL_UNDEF(&groupColumn);
	ZVAL_UNDEF(&builderColumns);
	ZVAL_UNDEF(&distinctColumn);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_44);
	ZVAL_UNDEF(&_45);
	ZVAL_UNDEF(&_5$$9);
	ZVAL_UNDEF(&_7$$10);
	ZVAL_UNDEF(&_8$$10);
	ZVAL_UNDEF(&_9$$10);
	ZVAL_UNDEF(&_10$$11);
	ZVAL_UNDEF(&_11$$11);
	ZVAL_UNDEF(&_12$$11);
	ZVAL_UNDEF(&_13$$11);
	ZVAL_UNDEF(&_15$$12);
	ZVAL_UNDEF(&_17$$13);
	ZVAL_UNDEF(&_18$$14);
	ZVAL_UNDEF(&_19$$18);
	ZVAL_UNDEF(&_20$$18);
	ZVAL_UNDEF(&_22$$18);
	ZVAL_UNDEF(&_23$$19);
	ZVAL_UNDEF(&_24$$19);
	ZVAL_UNDEF(&_26$$19);
	ZVAL_UNDEF(&_28$$20);
	ZVAL_UNDEF(&_30$$22);
	ZVAL_UNDEF(&_31$$23);
	ZVAL_UNDEF(&_32$$23);
	ZVAL_UNDEF(&_33$$21);
	ZVAL_UNDEF(&_34$$21);
	ZVAL_UNDEF(&_35$$21);
	ZVAL_UNDEF(&_36$$21);
	ZVAL_UNDEF(&_37$$21);
	ZVAL_UNDEF(&_38$$21);
	ZVAL_UNDEF(&_39$$21);
	ZVAL_UNDEF(&_40$$24);
	ZVAL_UNDEF(&_41$$24);
	ZVAL_UNDEF(&_42$$24);
	ZVAL_UNDEF(&_43);
	ZVAL_UNDEF(&_14$$12);
	ZVAL_UNDEF(&_16$$13);
	ZVAL_UNDEF(&_21$$18);
	ZVAL_UNDEF(&_25$$19);
	ZVAL_UNDEF(&_27$$20);
	ZEND_TLS zend_string *_zephir_interned[15];
	ZEND_TLS zephir_method_cache _zephir_call_cache[29];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 65, __func__);

	zephir_memory_observe(&originalBuilder);
	zephir_read_property_cached(&originalBuilder, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "builder"), 1264, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "columns"), 1263, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&columns, &_0);
	hasMultipleGroups = 0;
	ZEPHIR_INIT_VAR(&builder);
	if (zephir_clone(&builder, &originalBuilder) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&totalBuilder);
	if (zephir_clone(&totalBuilder, &builder) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&limit);
	zephir_read_property_cached(&limit, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "limitRows"), 1265, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "page"), 1266, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	numberPage = zephir_get_intval(&_1);
	if (!(numberPage)) {
		numberPage = 1;
	}
	ZEPHIR_INIT_VAR(&number);
	zephir_mul_zval_long(&number, &limit, ((numberPage - 1)));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = ZEPHIR_LT(&number, &limit);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "limit", &_zephir_call_cache[0], &limit);
		zephir_check_call_status();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "limit", &_zephir_call_cache[1], &limit, &number);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&query, &builder, "getQuery", &_zephir_call_cache[2]);
	zephir_check_call_status();
	if (numberPage == 1) {
		previous = 1;
	} else {
		previous = (numberPage - 1);
	}
	ZEPHIR_CALL_METHOD_CACHED(&items, &query, "execute", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, &totalBuilder, "getHaving", &_zephir_call_cache[4]);
	zephir_check_call_status();
	hasHaving = !(ZEPHIR_IS_EMPTY(&_3));
	ZEPHIR_CALL_METHOD_CACHED(&groups, &totalBuilder, "getGroupBy", &_zephir_call_cache[5]);
	zephir_check_call_status();
	hasGroup = !(ZEPHIR_IS_EMPTY(&groups));
	_4 = hasHaving;
	if (_4) {
		_4 = !hasGroup;
	}
	if (_4) {
		if (UNEXPECTED(ZEPHIR_IS_EMPTY(&columns))) {
			ZEPHIR_INIT_VAR(&_5$$9);
			object_init_ex(&_5$$9, phalcon_paginator_exceptions_missingcolumnsforhaving_ce);
			zephir_constructor_start(&_5$$9);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$9, "__construct", &_zephir_call_cache[6]);
			zephir_check_call_status();
			zephir_constructor_finish(&_5$$9);
			zephir_throw_exception_debug(&_5$$9, "phalcon/Paginator/Adapter/QueryBuilder.zep", 189);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "columns", &_zephir_call_cache[7], &columns);
		zephir_check_call_status();
	} else {
		hasDistinct = 0;
		ZEPHIR_CALL_METHOD_CACHED(&builderColumns, &builder, "getColumns", &_zephir_call_cache[8]);
		zephir_check_call_status();
		_6$$10 = Z_TYPE_P(&builderColumns) == IS_STRING;
		if (_6$$10) {
			ZEPHIR_INIT_VAR(&_7$$10);
			zephir_fast_trim(&_7$$10, &builderColumns, NULL , ZEPHIR_TRIM_BOTH);
			ZEPHIR_INIT_VAR(&_8$$10);
			ZVAL_STRING(&_8$$10, "DISTINCT ");
			ZEPHIR_CALL_FUNCTION(&_9$$10, "stripos", NULL, 171, &_7$$10, &_8$$10);
			zephir_check_call_status();
			_6$$10 = ZEPHIR_IS_LONG_IDENTICAL(&_9$$10, 0);
		}
		if (_6$$10) {
			ZEPHIR_INIT_VAR(&_10$$11);
			zephir_fast_trim(&_10$$11, &builderColumns, NULL , ZEPHIR_TRIM_BOTH);
			ZEPHIR_INIT_VAR(&_11$$11);
			zephir_substr(&_11$$11, &_10$$11, 9 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
			ZEPHIR_INIT_VAR(&distinctColumn);
			zephir_fast_trim(&distinctColumn, &_11$$11, NULL , ZEPHIR_TRIM_BOTH);
			hasDistinct = 1;
			ZEPHIR_INIT_VAR(&_12$$11);
			ZVAL_STRING(&_12$$11, ",");
			ZEPHIR_INIT_VAR(&_13$$11);
			zephir_fast_strpos(&_13$$11, &distinctColumn, &_12$$11, 0 );
			if (!ZEPHIR_IS_FALSE_IDENTICAL(&_13$$11)) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&totalBuilder, "columns", &_zephir_call_cache[9]);
				zephir_check_call_status();
				ZEPHIR_INIT_VAR(&_14$$12);
				zephir_create_array(&_14$$12, 1, 0);
				ZEPHIR_INIT_VAR(&_15$$12);
				ZEPHIR_CONCAT_SV(&_15$$12, "DISTINCT ", &distinctColumn);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fast_append(&_14$$12, &_15$$12);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "columns", &_zephir_call_cache[9], &_14$$12);
				zephir_check_call_status();
				hasMultipleGroups = 1;
			} else {
				ZEPHIR_RESOLVE_METHOD_CACHED(&totalBuilder, "columns", &_zephir_call_cache[10]);
				zephir_check_call_status();
				ZEPHIR_INIT_VAR(&_16$$13);
				zephir_create_array(&_16$$13, 1, 0);
				ZEPHIR_INIT_VAR(&_17$$13);
				ZEPHIR_CONCAT_SVS(&_17$$13, "COUNT(DISTINCT ", &distinctColumn, ") AS [rowcount]");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fast_append(&_16$$13, &_17$$13);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "columns", &_zephir_call_cache[10], &_16$$13);
				zephir_check_call_status();
			}
		}
		if (!(hasDistinct)) {
			ZEPHIR_INIT_VAR(&_18$$14);
			ZVAL_STRING(&_18$$14, "COUNT(*) [rowcount]");
			ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "columns", &_zephir_call_cache[11], &_18$$14);
			zephir_check_call_status();
		}
	}
	if (hasGroup) {
		ZEPHIR_INIT_VAR(&groupColumn);
		zephir_fast_join_str(&groupColumn, SL(", "), &groups);
		hasMultipleGroups = zephir_fast_count_int(&groups) > 1;
		if (!(hasHaving)) {
			if (!(ZEPHIR_IS_EMPTY(&columns))) {
				ZEPHIR_CPY_WRT(&groupColumn, &columns);
				hasMultipleGroups = 0;
			}
			if (hasMultipleGroups) {
				ZVAL_NULL(&_20$$18);
				ZEPHIR_CALL_METHOD_CACHED(&_19$$18, &totalBuilder, "groupBy", &_zephir_call_cache[12], &_20$$18);
				zephir_check_call_status();
				ZEPHIR_RESOLVE_METHOD_CACHED(&_19$$18, "columns", &_zephir_call_cache[13]);
				zephir_check_call_status();
				ZEPHIR_INIT_VAR(&_21$$18);
				zephir_create_array(&_21$$18, 1, 0);
				ZEPHIR_INIT_VAR(&_22$$18);
				ZEPHIR_CONCAT_SV(&_22$$18, "DISTINCT ", &groupColumn);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fast_append(&_21$$18, &_22$$18);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_19$$18, "columns", &_zephir_call_cache[13], &_21$$18);
				zephir_check_call_status();
			} else {
				ZVAL_NULL(&_24$$19);
				ZEPHIR_CALL_METHOD_CACHED(&_23$$19, &totalBuilder, "groupBy", &_zephir_call_cache[14], &_24$$19);
				zephir_check_call_status();
				ZEPHIR_RESOLVE_METHOD_CACHED(&_23$$19, "columns", &_zephir_call_cache[15]);
				zephir_check_call_status();
				ZEPHIR_INIT_VAR(&_25$$19);
				zephir_create_array(&_25$$19, 1, 0);
				ZEPHIR_INIT_VAR(&_26$$19);
				ZEPHIR_CONCAT_SVS(&_26$$19, "COUNT(DISTINCT ", &groupColumn, ") AS [rowcount]");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fast_append(&_25$$19, &_26$$19);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$19, "columns", &_zephir_call_cache[15], &_25$$19);
				zephir_check_call_status();
			}
		} else {
			ZEPHIR_RESOLVE_METHOD_CACHED(&totalBuilder, "columns", &_zephir_call_cache[16]);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_27$$20);
			zephir_create_array(&_27$$20, 1, 0);
			ZEPHIR_INIT_VAR(&_28$$20);
			ZEPHIR_CONCAT_SV(&_28$$20, "DISTINCT ", &groupColumn);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fast_append(&_27$$20, &_28$$20);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "columns", &_zephir_call_cache[16], &_27$$20);
			zephir_check_call_status();
		}
	}
	ZVAL_NULL(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &totalBuilder, "orderBy", &_zephir_call_cache[17], &_0);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&totalQuery, &totalBuilder, "getQuery", &_zephir_call_cache[18]);
	zephir_check_call_status();
	_29 = hasHaving;
	if (!(_29)) {
		_29 = hasMultipleGroups;
	}
	ZEPHIR_INIT_VAR(&rowcount);
	if (_29) {
		ZEPHIR_CALL_METHOD_CACHED(&sql, &totalQuery, "getSql", &_zephir_call_cache[19]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&modelClass, &builder, "getModels", &_zephir_call_cache[20]);
		zephir_check_call_status();
		if (UNEXPECTED(Z_TYPE_P(&modelClass) == IS_NULL)) {
			ZEPHIR_INIT_VAR(&_30$$22);
			object_init_ex(&_30$$22, phalcon_paginator_exceptions_buildermodelnotdefined_ce);
			zephir_constructor_start(&_30$$22);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_30$$22, "__construct", &_zephir_call_cache[21]);
			zephir_check_call_status();
			zephir_constructor_finish(&_30$$22);
			zephir_throw_exception_debug(&_30$$22, "phalcon/Paginator/Adapter/QueryBuilder.zep", 275);
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&modelClass) == IS_ARRAY) {
			ZEPHIR_CALL_FUNCTION(&_31$$23, "array_values", NULL, 18, &modelClass);
			zephir_check_call_status();
			zephir_memory_observe(&_32$$23);
			zephir_array_fetch_long(&_32$$23, &_31$$23, 0, PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilder.zep", 279);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&modelClass, &_32$$23);
		}
		ZEPHIR_INIT_VAR(&model);
		ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&model, &modelClass);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&dbService, &model, "getReadConnectionService", &_zephir_call_cache[22]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_33$$21, &totalBuilder, "getDI", &_zephir_call_cache[23]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&db, &_33$$21, "get", &_zephir_call_cache[24], &dbService);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(&db, "fetchOne", &_zephir_call_cache[25]);
		zephir_check_call_status();
		zephir_memory_observe(&_34$$21);
		zephir_array_fetch_key(&_34$$21, &sql, ZEPHIR_INTERNED(_zephir_interned[4], "sql"), PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilder.zep", 287);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_35$$21);
		ZEPHIR_CONCAT_SVS(&_35$$21, "SELECT COUNT(*) as \"rowcount\" FROM (", &_34$$21, ") as T1");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_36$$21);
		zephir_array_fetch_key(&_36$$21, &sql, ZEPHIR_INTERNED(_zephir_interned[5], "bind"), PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilder.zep", 290);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_37$$21, 2);
		ZEPHIR_CALL_METHOD_CACHED(&row, &db, "fetchOne", &_zephir_call_cache[25], &_35$$21, &_37$$21, &_36$$21);
		zephir_check_call_status();
		if (zephir_is_true(&row)) {
			zephir_memory_observe(&_38$$21);
			zephir_array_fetch_key(&_38$$21, &row, ZEPHIR_INTERNED(_zephir_interned[6], "rowcount"), PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilder.zep", 292);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&rowcount, zephir_get_intval(&_38$$21));
		} else {
			ZVAL_LONG(&rowcount, 0);
		}
		ZEPHIR_INIT_VAR(&_39$$21);
		div_function(&_39$$21, &rowcount, &limit);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_DOUBLE(&_37$$21, zephir_ceil(&_39$$21));
		ZEPHIR_INIT_VAR(&totalPages);
		ZVAL_LONG(&totalPages, zephir_get_intval(&_37$$21));
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&result, &totalQuery, "execute", &_zephir_call_cache[26]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&row, &result, "getFirst", &_zephir_call_cache[27]);
		zephir_check_call_status();
		if (zephir_is_true(&row)) {
			zephir_memory_observe(&_40$$24);
			zephir_read_property_cached(&_40$$24, &row, ZEPHIR_INTERNED(_zephir_interned[6], "rowcount"), 0, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&rowcount);
			ZVAL_LONG(&rowcount, zephir_get_intval(&_40$$24));
		} else {
			ZEPHIR_INIT_NVAR(&rowcount);
			ZVAL_LONG(&rowcount, 0);
		}
		ZEPHIR_INIT_VAR(&_41$$24);
		div_function(&_41$$24, &rowcount, &limit);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_DOUBLE(&_42$$24, zephir_ceil(&_41$$24));
		ZEPHIR_INIT_NVAR(&totalPages);
		ZVAL_LONG(&totalPages, zephir_get_intval(&_42$$24));
	}
	if (ZEPHIR_GT_LONG(&totalPages, numberPage)) {
		ZEPHIR_INIT_VAR(&next);
		ZVAL_LONG(&next, (numberPage + 1));
	} else {
		ZEPHIR_CPY_WRT(&next, &totalPages);
	}
	ZEPHIR_INIT_VAR(&_43);
	zephir_create_array(&_43, 8, 0);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[7], "items"), &items, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[8], "total_items"), &rowcount, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_44);
	zephir_read_property_cached(&_44, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "limitRows"), 1265, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[9], "limit"), &_44, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_long(&_43, ZEPHIR_INTERNED(_zephir_interned[10], "first"), 1);
	ZEPHIR_INIT_VAR(&_45);
	ZVAL_LONG(&_45, previous);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[11], "previous"), &_45, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_45);
	ZVAL_LONG(&_45, numberPage);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[12], "current"), &_45, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[13], "next"), &next, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_43, ZEPHIR_INTERNED(_zephir_interned[14], "last"), &totalPages, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getRepository", &_zephir_call_cache[28], &_43);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Set query builder object
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilder, setQueryBuilder)
{
	zval *builder, builder_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&builder_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(builder, phalcon_mvc_model_query_builder_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &builder);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "builder"), 1264, builder);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

