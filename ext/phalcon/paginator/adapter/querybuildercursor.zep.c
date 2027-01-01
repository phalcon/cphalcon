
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
 * Cursor-based (keyset) pagination using a PHQL query builder as source of
 * data.
 *
 * Unlike offset pagination, this adapter does not use an ever-growing OFFSET.
 * It appends a WHERE condition on a unique, indexed cursor column so that each
 * page is an O(1) index seek regardless of depth.
 *
 * Limitations:
 * - No total count: `getTotalItems()` always returns 0.
 * - No random access: `getLast()` always returns 0. Pages must be traversed
 *   in order by following the cursor value returned in `getNext()`.
 * - The cursor column must be unique and indexed (e.g. a primary key).
 * - Items are returned as an array of associative arrays (via
 *   `Resultset::toArray()`), not as model objects.
 * - `cursorColumn` must match the PHQL-accessible column name exactly
 *   (e.g. `"inv_id"`).
 *
 * ```php
 * use Phalcon\Paginator\Adapter\QueryBuilderCursor;
 *
 * $builder = $this->modelsManager->createBuilder()
 *                 ->columns("inv_id, inv_title")
 *                 ->from(Invoices::class)
 *                 ->orderBy("inv_id");
 *
 * $paginator = new QueryBuilderCursor(
 *     [
 *         "builder"      => $builder,
 *         "limit"        => 20,
 *         "cursorColumn" => "inv_id",
 *         "cursor"       => null,  // first page; pass $page->getNext() for subsequent pages
 *     ]
 * );
 *
 * $page = $paginator->paginate();
 * // $page->getItems()   - array of rows for this page
 * // $page->getNext()    - cursor value to pass for the next page (0 means no more pages)
 * // $page->getCurrent() - cursor value used for this page (0 on first page)
 * ```
 *
 * @phpstan-import-type paginator_config from PaginatorTypes
 * @phpstan-import-type paginator_cursor_items from PaginatorTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Paginator_Adapter_QueryBuilderCursor)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Paginator\\Adapter, QueryBuilderCursor, phalcon, paginator_adapter_querybuildercursor, phalcon_paginator_adapter_abstractadapter_ce, phalcon_paginator_adapter_querybuildercursor_method_entry, 0);

	/**
	 * Paginator's data
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_paginator_adapter_querybuildercursor_ce, SL("builder"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Mvc\\Model\\Query\\Builder"));
	}

	/**
	 * The cursor value for the current page (null = first page)
	 *
	 * @var mixed
	 */
	zend_declare_property_null(phalcon_paginator_adapter_querybuildercursor_ce, SL("cursor"), ZEND_ACC_PROTECTED);
	/**
	 * The column used as the cursor (must be unique and indexed)
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_paginator_adapter_querybuildercursor_ce, SL("cursorColumn"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Phalcon\Paginator\Adapter\QueryBuilderCursor
 *
 * @param paginator_config $config = [
 *     'limit'        => 10,
 *     'builder'      => null,
 *     'cursorColumn' => 'id',
 *     'cursor'       => null
 * ]
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0, _1, _3, _4, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *config_param = NULL, builder, cursorColumn, cursor, _2$$5, _5$$7;
	zval config;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&config);
	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&cursorColumn);
	ZVAL_UNDEF(&cursor);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_5$$7);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(config, config_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &config_param);
	zephir_get_arrval(&config, config_param);
	_0 = zephir_array_isset_value_key(&config, ZEPHIR_INTERNED(_zephir_interned[0], "limit"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_paginator_exceptions_missingrequiredparameter_ce, "limit", "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 98);
		return;
	}
	zephir_memory_observe(&builder);
	_1 = zephir_array_isset_key_fetch(&builder, &config, ZEPHIR_INTERNED(_zephir_interned[1], "builder"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_paginator_exceptions_missingrequiredparameter_ce, "builder", "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 102);
		return;
	}
	if (UNEXPECTED(!((zephir_instance_of_ev(&builder, phalcon_mvc_model_query_builder_ce))))) {
		ZEPHIR_INIT_VAR(&_2$$5);
		object_init_ex(&_2$$5, phalcon_paginator_exceptions_invalidbuilderinstance_ce);
		zephir_constructor_start(&_2$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$5);
		zephir_throw_exception_debug(&_2$$5, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 106);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&cursorColumn);
	_3 = zephir_array_isset_key_fetch(&cursorColumn, &config, ZEPHIR_INTERNED(_zephir_interned[2], "cursorColumn"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_3))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_paginator_exceptions_missingrequiredparameter_ce, "cursorColumn", "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 110);
		return;
	}
	_4 = Z_TYPE_P(&cursorColumn) != IS_STRING;
	if (!(_4)) {
		_4 = ZEPHIR_IS_EMPTY(&cursorColumn);
	}
	if (UNEXPECTED(_4)) {
		ZEPHIR_INIT_VAR(&_5$$7);
		object_init_ex(&_5$$7, phalcon_paginator_exceptions_invalidcursorcolumn_ce);
		zephir_constructor_start(&_5$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$7, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$7);
		zephir_throw_exception_debug(&_5$$7, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 114);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "cursorColumn"), 1267, &cursorColumn);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&cursor);
	_6 = zephir_array_isset_key_fetch(&cursor, &config, ZEPHIR_INTERNED(_zephir_interned[3], "cursor"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "cursor"), 1268, &cursor);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_paginator_adapter_querybuildercursor_ce, getThis(), "__construct", &_zephir_call_cache[2], &config);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setQueryBuilder", &_zephir_call_cache[3], &builder);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Get the current page number
 *
 * Returns the cursor value used for this page cast to int, or 0 for the
 * first page. Use getCursor() to retrieve the raw cursor value.
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, getCurrentPage)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cursor"), 1268, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		RETURN_MM_LONG(0);
	}
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cursor"), 1268, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_LONG(zephir_get_intval(&_1));
}

/**
 * Get the cursor value for the current page (null on first page)
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, getCursor)
{

	RETURN_MEMBER(getThis(), "cursor");
}

/**
 * Get the cursor column name
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, getCursorColumn)
{

	RETURN_MEMBER_TYPED(getThis(), "cursorColumn", IS_STRING);
}

/**
 * Get query builder object
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, getQueryBuilder)
{

	RETURN_MEMBER(getThis(), "builder");
}

/**
 * Returns a slice of the resultset to show in the pagination
 *
 * Fetches `limit + 1` rows from the builder. If the extra row is present
 * a next page exists; it is discarded and the cursor value of the last
 * included row is stored in the `next` repository property.
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, paginate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zval _12, _5$$5;
	zval builder, query, result, items, lastItem, currentCursor, _0, _1, _2, _6, _13, _14, _3$$5, _4$$5, _7$$6, _8$$6, _10$$6, _11$$6, _9$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, nextCursor = 0, currentPage = 0, limit = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&lastItem);
	ZVAL_UNDEF(&currentCursor);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_5$$5);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "builder"), 1269, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	if (zephir_clone(&_1, &_0) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&builder, &_1);
	zephir_memory_observe(&_2);
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "limitRows"), 1270, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	limit = zephir_get_intval(&_2);
	zephir_memory_observe(&currentCursor);
	zephir_read_property_cached(&currentCursor, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "cursor"), 1268, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&currentCursor) == IS_NULL) {
		currentPage = 0;
	} else {
		currentPage = zephir_get_intval(&currentCursor);
	}
	if (Z_TYPE_P(&currentCursor) != IS_NULL) {
		ZEPHIR_RESOLVE_METHOD_CACHED(&builder, "andWhere", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_read_property_cached(&_3$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "cursorColumn"), 1267, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_4$$5);
		ZEPHIR_CONCAT_SVS(&_4$$5, "[", &_3$$5, "] > :cursor:");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_5$$5);
		zephir_create_array(&_5$$5, 1, 0);
		zephir_array_update_key(&_5$$5, ZEPHIR_INTERNED(_zephir_interned[2], "cursor"), &currentCursor, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "andWhere", &_zephir_call_cache[0], &_4$$5, &_5$$5);
		zephir_check_call_status();
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&builder, "limit", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZVAL_LONG(&_6, (limit + 1));
	ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "limit", &_zephir_call_cache[1], &_6);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&query, &builder, "getQuery", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&result, &query, "execute", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&items, &result, "toArray", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (zephir_fast_count_int(&items) > limit) {
		ZEPHIR_OBSERVE_IF_UNDEF(&items);
		ZEPHIR_MAKE_REF(&items);
		ZEPHIR_CALL_FUNCTION(NULL, "array_pop", NULL, 106, &items);
		ZEPHIR_UNREF(&items);
		zephir_check_call_status();
		zephir_memory_observe(&lastItem);
		zephir_array_fetch_long(&lastItem, &items, (zephir_fast_count_int(&items) - 1), PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 217);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_7$$6);
		zephir_memory_observe(&_8$$6);
		zephir_read_property_cached(&_8$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "cursorColumn"), 1267, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_fetch(&_7$$6, &lastItem, &_8$$6, PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 223);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(zephir_is_numeric(&_7$$6)))) {
			ZEPHIR_INIT_VAR(&_9$$7);
			object_init_ex(&_9$$7, phalcon_paginator_exceptions_invalidcursorcolumn_ce);
			zephir_constructor_start(&_9$$7);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$7, "__construct", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_constructor_finish(&_9$$7);
			zephir_throw_exception_debug(&_9$$7, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 224);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_10$$6);
		zephir_memory_observe(&_11$$6);
		zephir_read_property_cached(&_11$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "cursorColumn"), 1267, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_fetch(&_10$$6, &lastItem, &_11$$6, PH_NOISY, "phalcon/Paginator/Adapter/QueryBuilderCursor.zep", 227);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		nextCursor = zephir_get_intval(&_10$$6);
	} else {
		nextCursor = 0;
	}
	ZEPHIR_INIT_VAR(&_12);
	zephir_create_array(&_12, 8, 0);
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[4], "items"), &items, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_long(&_12, ZEPHIR_INTERNED(_zephir_interned[5], "total_items"), 0);
	zephir_memory_observe(&_13);
	zephir_read_property_cached(&_13, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "limitRows"), 1270, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[6], "limit"), &_13, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_long(&_12, ZEPHIR_INTERNED(_zephir_interned[7], "first"), 1);
	zephir_array_add_key_long(&_12, ZEPHIR_INTERNED(_zephir_interned[8], "previous"), 0);
	ZEPHIR_INIT_VAR(&_14);
	ZVAL_LONG(&_14, currentPage);
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[9], "current"), &_14, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_14);
	ZVAL_LONG(&_14, nextCursor);
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[10], "next"), &_14, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_long(&_12, ZEPHIR_INTERNED(_zephir_interned[11], "last"), 0);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getRepository", &_zephir_call_cache[6], &_12);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Set the cursor value for the next paginate() call
 *
 * Pass the value returned by Repository::getNext() to advance to the
 * next page, or null to restart from the first page.
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, setCursor)
{
	zval *cursor, cursor_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cursor_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(cursor)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &cursor);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cursor"), 1268, cursor);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Set query builder object
 */
PHP_METHOD(Phalcon_Paginator_Adapter_QueryBuilderCursor, setQueryBuilder)
{
	zval *builder, builder_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&builder_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(builder, phalcon_mvc_model_query_builder_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &builder);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "builder"), 1269, builder);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

