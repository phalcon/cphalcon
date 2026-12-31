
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/iterator.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/string.h"
#include "kernel/exception.h"
#include "kernel/main.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Loads model relations in bulk - a bounded number of queries per relation
 * node rather than one per record - and applies the result to records as they
 * are hydrated.
 *
 * @phpstan-import-type mvc_eager_map from MvcTypes
 * @phpstan-import-type mvc_eager_map_node from MvcTypes
 * @phpstan-import-type mvc_eager_node from MvcTypes
 * @phpstan-import-type mvc_eager_parents from MvcTypes
 * @phpstan-import-type mvc_model_parameters from MvcTypes
 * @phpstan-import-type mvc_query_columns from MvcTypes
 * @phpstan-import-type mvc_relation_fields from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Eager_Loader)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model\\Eager, Loader, phalcon, mvc_model_eager_loader, phalcon_mvc_model_eager_loader_method_entry, 0);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_eager_loader_ce, SL("manager"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Mvc\\Model\\ManagerInterface"));
	}

	/**
	 * Maximum number of rows a single relation node may return before the load
	 * is refused. Guards against a to-many hop that follows a to-one hop, which
	 * can fan out to an entire table.
	 *
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_eager_loader_ce, SL("MAX_ROWS_PER_LEVEL"), 100000);

	return SUCCESS;
}

PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, __construct)
{
	zval *manager, manager_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(manager, phalcon_mvc_model_managerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &manager);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1042, manager);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Applies a pre-built eager map to a single record.
 *
 * Shared by Resultset\Simple::current(), which stamps records as they are
 * hydrated, and by the loader itself, which stamps instances it retains.
 *
 * Both Model and Row implement readAttribute(), so key extraction is
 * uniform; only the write differs. A Row is what a column-restricted
 * select produces, and it has no relation cache.
 *
 * @param object $record ModelInterface or Row
 *
 * @phpstan-param mvc_eager_map $eagerMap
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, apply)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zend_bool _12$$5;
	zephir_foreach_cursor _4, _8$$3;
	HashPosition _1, _6$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_11 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval eagerMap, values;
	zval *record, record_sub, *eagerMap_param = NULL, __$null, __$true, alias, field, fields, lookup, node, records, related, _0, *_2, _3, _5$$3, *_7$$3, _10$$3, _9$$4;

	ZVAL_UNDEF(&record_sub);
	ZVAL_NULL(&__$null);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&lookup);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&related);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&eagerMap);
	ZVAL_UNDEF(&values);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(record)
		ZEPHIR_Z_PARAM_ARRAY(eagerMap, eagerMap_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_fetch_params(1, 2, 0, &record, &eagerMap_param);
	zephir_get_arrval(&eagerMap, eagerMap_param);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &eagerMap, 0);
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
		ZEPHIR_INIT_NVAR(&node);
		ZVAL_COPY_DEREF(&node, _2);
		ZEPHIR_INIT_NVAR(&alias);
		ZVAL_COPY_VALUE(&alias, &_3);
			ZEPHIR_OBS_NVAR(&fields);
			zephir_array_fetch_key(&fields, &node, ZEPHIR_INTERNED(_zephir_interned[0], "fields"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 75);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&values);
			array_init(&values);
			ZEPHIR_INIT_NVAR(&_5$$3);
			_6$$3 = zephir_foreach_init(&_5$$3, &fields, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$3 = zephir_foreach_cursor_at(&_5$$3, _6$$3, 0);
			while (1) {
				_7$$3 = zephir_foreach_next(&_5$$3, &_8$$3, 0, NULL);
				if (!_7$$3) {
					break;
				}
				ZEPHIR_INIT_NVAR(&field);
				ZVAL_COPY_DEREF(&field, _7$$3);
					ZEPHIR_CALL_METHOD_CACHED(&_9$$4, record, "readAttribute", &_zephir_call_cache[0], &field);
					zephir_check_call_status();
					zephir_array_append(&values, &_9$$4, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 79);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&records);
			zephir_array_fetch_key(&records, &node, ZEPHIR_INTERNED(_zephir_interned[1], "records"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 82);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&related);
			zephir_array_fetch_key(&related, &node, ZEPHIR_INTERNED(_zephir_interned[2], "empty"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 83);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_FUNCTION(&_10$$3, "in_array", &_11, 35, &__$null, &values, &__$true);
			zephir_check_call_status();
			if (!(zephir_is_true(&_10$$3))) {
				ZEPHIR_CALL_SELF_CACHED(&lookup, "buildKey", &_zephir_call_cache[1], &values);
				zephir_check_call_status();
				_12$$5 = zephir_array_isset_value(&records, &lookup);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_12$$5) {
					ZEPHIR_OBS_NVAR(&related);
					zephir_array_fetch(&related, &records, &lookup, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 89);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			if (zephir_instance_of_ev(record, phalcon_mvc_modelinterface_ce)) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, record, "setRelated", &_zephir_call_cache[2], &alias, &related);
				zephir_check_call_status();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, record, "writeAttribute", &_zephir_call_cache[3], &alias, &related);
				zephir_check_call_status();
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Builds the lookup key for a set of key-field values.
 *
 * Always a string. A single value is cast, which also neutralizes the
 * PostgreSQL-integer / MySQL-string mismatch for the same column. Multiple
 * values are length-prefixed so ["a|b", "c"] cannot collide with
 * ["a", "b|c"].
 *
 * @phpstan-param array<array-key, mixed> $values
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, buildKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zephir_foreach_cursor _5;
	HashPosition _3;
	zval key, _1$$3, _6$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *values_param = NULL, part, value, _2, *_4, _0$$3, _7$$4, _8$$4;
	zval values;

	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_6$$4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);
	zephir_fetch_params(1, 1, 0, &values_param);
	zephir_get_arrval(&values, values_param);
	if (zephir_fast_count_int(&values) == 1) {
		zephir_memory_observe(&_0$$3);
		zephir_array_fetch_long(&_0$$3, &values, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 117);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_1$$3, &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&_1$$3);
	}
	ZEPHIR_INIT_VAR(&key);
	ZVAL_STRING(&key, "");
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &values, 0);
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
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _4);
			zephir_cast_to_string(&_6$$4, &value);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&part, &_6$$4);
			ZEPHIR_INIT_NVAR(&_7$$4);
			ZVAL_LONG(&_7$$4, zephir_fast_strlen_ev(&part));
			ZEPHIR_INIT_NVAR(&_8$$4);
			ZEPHIR_CONCAT_VVSV(&_8$$4, &key, &_7$$4, ":", &part);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_get_strval(&key, &_8$$4);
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
	RETURN_CTOR(&key);
}

/**
 * Loads a relation tree for a root resultset.
 *
 * The resultset is materialized first: at this point the statement has run
 * but no row has been consumed, so fetching every row costs nothing extra
 * and gives the key values without a second pass over the cursor.
 *
 * @phpstan-param array<string, mixed> $tree
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, loadResultset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval tree;
	zend_string *modelName = NULL;
	zval *resultset, resultset_sub, modelName_zv, *tree_param = NULL, _1, _2, _3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&resultset_sub);
	ZVAL_UNDEF(&modelName_zv);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&tree);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(resultset, phalcon_mvc_model_resultset_simple_ce)
		Z_PARAM_STR(modelName)
		ZEPHIR_Z_PARAM_ARRAY(tree, tree_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	resultset = ZEND_CALL_ARG(execute_data, 1);
	tree_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&modelName_zv);
	ZVAL_STR_COPY(&modelName_zv, modelName);
	zephir_get_arrval(&tree, tree_param);
	_0 = ZEPHIR_IS_EMPTY(&tree);
	if (!(_0)) {
		ZEPHIR_CALL_METHOD_CACHED(&_1, resultset, "count", &_zephir_call_cache[0]);
		zephir_check_call_status();
		_0 = ZEPHIR_IS_LONG_IDENTICAL(&_1, 0);
	}
	if (_0) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, resultset, "materialize", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(resultset, "setEagerMap", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, resultset, "toArray", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "buildMap", &_zephir_call_cache[4], &_3, &modelName_zv, &tree);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, resultset, "setEagerMap", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Builds one level of the map.
 *
 * @phpstan-param mvc_eager_parents    $parents
 * @phpstan-param array<string, mixed> $tree
 * @phpstan-return mvc_eager_map
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, buildMap)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *modelName = NULL;
	zval *parents_param = NULL, modelName_zv, *tree_param = NULL, alias, node, relation, _0, *_2, _3, _5$$3, _7$$3, _8$$3, _6$$4;
	zval parents, tree, map;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&parents);
	ZVAL_UNDEF(&tree);
	ZVAL_UNDEF(&map);
	ZVAL_UNDEF(&modelName_zv);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_6$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(parents, parents_param)
		Z_PARAM_STR(modelName)
		ZEPHIR_Z_PARAM_ARRAY(tree, tree_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	parents_param = ZEND_CALL_ARG(execute_data, 1);
	tree_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_get_arrval(&parents, parents_param);
	zephir_memory_observe(&modelName_zv);
	ZVAL_STR_COPY(&modelName_zv, modelName);
	zephir_get_arrval(&tree, tree_param);
	ZEPHIR_INIT_VAR(&map);
	array_init(&map);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &tree, 0);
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
		ZEPHIR_INIT_NVAR(&node);
		ZVAL_COPY_DEREF(&node, _2);
		ZEPHIR_INIT_NVAR(&alias);
		ZVAL_COPY_VALUE(&alias, &_3);
			zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1042, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&relation, &_5$$3, "getRelationByAlias", &_zephir_call_cache[0], &modelName_zv, &alias);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&relation) != IS_OBJECT)) {
				ZEPHIR_INIT_NVAR(&_6$$4);
				object_init_ex(&_6$$4, phalcon_mvc_model_exceptions_unknowneagerrelation_ce);
				zephir_constructor_start(&_6$$4);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$4, "__construct", &_zephir_call_cache[1], &modelName_zv, &alias);
				zephir_check_call_status();
				zephir_constructor_finish(&_6$$4);
				zephir_throw_exception_debug(&_6$$4, "phalcon/Mvc/Model/Eager/Loader.zep", 176);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_7$$3);
			zephir_fast_strtolower(&_7$$3, &alias);
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, this_ptr, "buildNode", &_zephir_call_cache[2], &relation, &alias, &parents, &node);
			zephir_check_call_status();
			zephir_array_update_zval(&map, &_7$$3, &_8$$3, PH_COPY | PH_SEPARATE);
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
	RETURN_CTOR(&map);
}

/**
 * Builds a single map node: one query, indexed by the referenced field.
 *
 * @phpstan-param mvc_eager_parents $parents
 * @phpstan-param mvc_eager_node    $node
 * @phpstan-return mvc_eager_map_node
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, buildNode)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[36];
	zephir_foreach_cursor _12, _24$$9, _28$$11;
	HashPosition _9, _21$$9, _26$$11;
	zend_bool isMany = 0, _16, _17;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, position = 0;
	zval parents, node, childModels, index, records;
	zend_string *alias = NULL;
	zval *relation, relation_sub, alias_zv, *parents_param = NULL, *node_param = NULL, childMap, children, emptyResult, fields, keys, keyValue, positions, record, referencedFields, sub, children2, _0, _1, _2, _3, _4, _6, _7, _8, *_10, _11, _5$$4, _13$$6, _14$$7, _15$$7, _18$$8, _19$$8, _20$$9, *_22$$9, _23$$9, _25$$11, *_27$$11;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&relation_sub);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&childMap);
	ZVAL_UNDEF(&children);
	ZVAL_UNDEF(&emptyResult);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&keys);
	ZVAL_UNDEF(&keyValue);
	ZVAL_UNDEF(&positions);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&sub);
	ZVAL_UNDEF(&children2);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_19$$8);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_23$$9);
	ZVAL_UNDEF(&_25$$11);
	ZVAL_UNDEF(&parents);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&childModels);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&records);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[21];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(relation, phalcon_mvc_model_relationinterface_ce)
		Z_PARAM_STR(alias)
		ZEPHIR_Z_PARAM_ARRAY(parents, parents_param)
		ZEPHIR_Z_PARAM_ARRAY(node, node_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 36, __func__);
	relation = ZEND_CALL_ARG(execute_data, 1);
	parents_param = ZEND_CALL_ARG(execute_data, 3);
	node_param = ZEND_CALL_ARG(execute_data, 4);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	zephir_get_arrval(&parents, parents_param);
	zephir_get_arrval(&node, node_param);
	ZEPHIR_CALL_METHOD_CACHED(&_0, relation, "isThrough", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "buildThroughNode", &_zephir_call_cache[1], relation, &alias_zv, &parents, &node);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, relation, "getFields", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&fields, this_ptr, "normalizeFields", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, relation, "getReferencedFields", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedFields, this_ptr, "normalizeFields", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&keys, this_ptr, "collectKeys", &_zephir_call_cache[6], &parents, &fields, &alias_zv);
	zephir_check_call_status();
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &node, ZEPHIR_INTERNED(_zephir_interned[0], "options"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 225);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&children, this_ptr, "fetchReferenced", &_zephir_call_cache[7], relation, &alias_zv, &keys, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&childModels);
	array_init(&childModels);
	ZEPHIR_INIT_VAR(&index);
	array_init(&index);
	position = 0;
	ZEPHIR_CALL_METHOD_CACHED(NULL, &children, "rewind", &_zephir_call_cache[8]);
	zephir_check_call_status();
	while (1) {
		ZEPHIR_CALL_METHOD_CACHED(&_4, &children, "valid", &_zephir_call_cache[9]);
		zephir_check_call_status();
		if (!(zephir_is_true(&_4))) {
			break;
		}
		ZEPHIR_CALL_METHOD_CACHED(&record, &children, "current", &_zephir_call_cache[10]);
		zephir_check_call_status();
		zephir_array_append(&childModels, &record, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 236);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&keyValue, this_ptr, "recordKey", &_zephir_call_cache[11], &record, &referencedFields);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_5$$4);
		ZVAL_LONG(&_5$$4, position);
		zephir_array_update_multi(&index, &_5$$4, SL("za"), 2, &keyValue);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		position++;
		ZEPHIR_CALL_METHOD_CACHED(NULL, &children, "next", &_zephir_call_cache[12]);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_6, relation, "getType", &_zephir_call_cache[13]);
	zephir_check_call_status();
	isMany = ZEPHIR_IS_LONG_IDENTICAL(&_6, 2);
	if (isMany) {
		ZEPHIR_INIT_VAR(&_7);
		array_init(&_7);
		ZEPHIR_CALL_METHOD_CACHED(&emptyResult, &children, "sliceRows", &_zephir_call_cache[14], &_7);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&emptyResult);
		ZVAL_NULL(&emptyResult);
	}
	ZEPHIR_INIT_VAR(&records);
	array_init(&records);
	ZEPHIR_INIT_NVAR(&_8);
	_9 = zephir_foreach_init(&_8, &index, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_8, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_8, &_12, 0, &_11);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&positions);
		ZVAL_COPY_DEREF(&positions, _10);
		ZEPHIR_INIT_NVAR(&keyValue);
		ZVAL_COPY_VALUE(&keyValue, &_11);
			if (isMany) {
				ZEPHIR_CALL_METHOD_CACHED(&_13$$6, &children, "sliceRows", &_zephir_call_cache[15], &positions);
				zephir_check_call_status();
				zephir_array_update_zval(&records, &keyValue, &_13$$6, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_14$$7);
				ZEPHIR_OBS_NVAR(&_15$$7);
				zephir_array_fetch_long(&_15$$7, &positions, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 256);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_14$$7, &childModels, &_15$$7, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 256);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&records, &keyValue, &_14$$7, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_16 = zephir_isempty_dim_key(&node, ZEPHIR_INTERNED(_zephir_interned[1], "children"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_17 = !(_16);
	if (_17) {
		_17 = !(ZEPHIR_IS_EMPTY(&childModels));
	}
	if (_17) {
		ZEPHIR_CALL_METHOD_CACHED(&_18$$8, relation, "getReferencedModel", &_zephir_call_cache[16]);
		zephir_check_call_status();
		zephir_memory_observe(&_19$$8);
		zephir_array_fetch_key(&_19$$8, &node, ZEPHIR_INTERNED(_zephir_interned[1], "children"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 270);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&childMap, this_ptr, "buildMap", &_zephir_call_cache[17], &childModels, &_18$$8, &_19$$8);
		zephir_check_call_status();
		if (isMany) {
			ZEPHIR_INIT_NVAR(&_20$$9);
			_21$$9 = zephir_foreach_init(&_20$$9, &records, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_24$$9 = zephir_foreach_cursor_at(&_20$$9, _21$$9, 0);
			while (1) {
				_22$$9 = zephir_foreach_next(&_20$$9, &_24$$9, 0, &_23$$9);
				if (!_22$$9) {
					break;
				}
				ZEPHIR_INIT_NVAR(&sub);
				ZVAL_COPY_DEREF(&sub, _22$$9);
				ZEPHIR_INIT_NVAR(&keyValue);
				ZVAL_COPY_VALUE(&keyValue, &_23$$9);
					ZEPHIR_CPY_WRT(&children2, &sub);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &children2, "setEagerMap", &_zephir_call_cache[18], &childMap);
					zephir_check_call_status();
			}
			ZEPHIR_INIT_NVAR(&_20$$9);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &emptyResult, "setEagerMap", &_zephir_call_cache[19], &childMap);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&_25$$11);
			_26$$11 = zephir_foreach_init(&_25$$11, &childModels, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_28$$11 = zephir_foreach_cursor_at(&_25$$11, _26$$11, 0);
			while (1) {
				_27$$11 = zephir_foreach_next(&_25$$11, &_28$$11, 0, NULL);
				if (!_27$$11) {
					break;
				}
				ZEPHIR_INIT_NVAR(&record);
				ZVAL_COPY_DEREF(&record, _27$$11);
					ZEPHIR_CALL_SELF_CACHED(NULL, "apply", &_zephir_call_cache[20], &record, &childMap);
					zephir_check_call_status();
			}
			ZEPHIR_INIT_NVAR(&_25$$11);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "fields"), &fields, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "records"), &records, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "empty"), &emptyResult, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Through-relations in two steps rather than a join.
 *
 * Step one fetches (parentKey, referencedKey) pairs from the intermediate
 * model; step two fetches the referenced rows for the keys those pairs
 * collected. The pairs then attribute referenced rows back to parents
 * without a synthetic column in the select list, and without the row
 * multiplication an inner join would cause.
 *
 * @phpstan-param mvc_eager_parents $parents
 * @phpstan-param mvc_eager_node    $node
 * @phpstan-return mvc_eager_map_node
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, buildThroughNode)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[65];
	zephir_foreach_cursor _27, _31$$6, _45$$13, _49$$15;
	HashPosition _24, _29$$6, _42$$13, _47$$15;
	zend_bool isMany = 0, _37, _38, _32$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, position = 0;
	zval parents, node, childModels, index, pairMap, records, _5$$3, _9$$3, _10$$3, _12$$3, _14$$4, _16$$4, _17$$4;
	zend_string *alias = NULL;
	zval *relation, relation_sub, alias_zv, *parents_param = NULL, *node_param = NULL, childMap, emptyResult, fields, intermediateField, intermediateFields, intermediateModel, intermediateReferencedField, intermediateReferencedFields, keyValue, keys, pair, pairs, parentKey, positions, record, referenced, referencedFields, referencedKey, referencedKeys, slice, sub, tuple, _0, _1, _2, _3, _4, _18, _19, _20, _22, _23, *_25, _26, _6$$3, _7$$3, _8$$3, _11$$3, _13$$3, _15$$4, _21$$5, _28$$6, *_30$$6, _33$$8, _34$$10, _35$$11, _36$$11, _39$$12, _40$$12, _41$$13, *_43$$13, _44$$13, _46$$15, *_48$$15;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&relation_sub);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&childMap);
	ZVAL_UNDEF(&emptyResult);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&intermediateField);
	ZVAL_UNDEF(&intermediateFields);
	ZVAL_UNDEF(&intermediateModel);
	ZVAL_UNDEF(&intermediateReferencedField);
	ZVAL_UNDEF(&intermediateReferencedFields);
	ZVAL_UNDEF(&keyValue);
	ZVAL_UNDEF(&keys);
	ZVAL_UNDEF(&pair);
	ZVAL_UNDEF(&pairs);
	ZVAL_UNDEF(&parentKey);
	ZVAL_UNDEF(&positions);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&referenced);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&referencedKey);
	ZVAL_UNDEF(&referencedKeys);
	ZVAL_UNDEF(&slice);
	ZVAL_UNDEF(&sub);
	ZVAL_UNDEF(&tuple);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_15$$4);
	ZVAL_UNDEF(&_21$$5);
	ZVAL_UNDEF(&_28$$6);
	ZVAL_UNDEF(&_33$$8);
	ZVAL_UNDEF(&_34$$10);
	ZVAL_UNDEF(&_35$$11);
	ZVAL_UNDEF(&_36$$11);
	ZVAL_UNDEF(&_39$$12);
	ZVAL_UNDEF(&_40$$12);
	ZVAL_UNDEF(&_41$$13);
	ZVAL_UNDEF(&_44$$13);
	ZVAL_UNDEF(&_46$$15);
	ZVAL_UNDEF(&parents);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&childModels);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&pairMap);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_16$$4);
	ZVAL_UNDEF(&_17$$4);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_method_cache _zephir_call_cache[34];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(relation, phalcon_mvc_model_relationinterface_ce)
		Z_PARAM_STR(alias)
		ZEPHIR_Z_PARAM_ARRAY(parents, parents_param)
		ZEPHIR_Z_PARAM_ARRAY(node, node_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 65, __func__);
	relation = ZEND_CALL_ARG(execute_data, 1);
	parents_param = ZEND_CALL_ARG(execute_data, 3);
	node_param = ZEND_CALL_ARG(execute_data, 4);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	zephir_get_arrval(&parents, parents_param);
	zephir_get_arrval(&node, node_param);
	ZEPHIR_CALL_METHOD_CACHED(&_0, relation, "getFields", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&fields, this_ptr, "normalizeFields", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, relation, "getIntermediateFields", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateFields, this_ptr, "normalizeFields", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_2, relation, "getReferencedFields", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedFields, this_ptr, "normalizeFields", &_zephir_call_cache[5], &_2);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, relation, "getIntermediateReferencedFields", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateReferencedFields, this_ptr, "normalizeFields", &_zephir_call_cache[7], &_3);
	zephir_check_call_status();
	zephir_memory_observe(&intermediateField);
	zephir_array_fetch_long(&intermediateField, &intermediateFields, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 338);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&intermediateReferencedField);
	zephir_array_fetch_long(&intermediateReferencedField, &intermediateReferencedFields, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 339);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&intermediateModel, relation, "getIntermediateModel", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_4, relation, "getType", &_zephir_call_cache[9]);
	zephir_check_call_status();
	isMany = ZEPHIR_IS_LONG_IDENTICAL(&_4, 4);
	ZEPHIR_CALL_METHOD_CACHED(&keys, this_ptr, "collectKeys", &_zephir_call_cache[10], &parents, &fields, &alias_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&pairMap);
	array_init(&pairMap);
	ZEPHIR_INIT_VAR(&referencedKeys);
	array_init(&referencedKeys);
	if (!(ZEPHIR_IS_EMPTY(&keys))) {
		ZEPHIR_INIT_VAR(&_5$$3);
		zephir_create_array(&_5$$3, 2, 0);
		zephir_read_property_cached(&_6$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1042, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &_6$$3, "load", &_zephir_call_cache[11], &intermediateModel);
		zephir_check_call_status();
		zephir_array_fast_append(&_5$$3, &_7$$3);
		ZEPHIR_INIT_VAR(&_8$$3);
		ZVAL_STRING(&_8$$3, "find");
		zephir_array_fast_append(&_5$$3, &_8$$3);
		ZEPHIR_INIT_VAR(&_9$$3);
		zephir_create_array(&_9$$3, 1, 0);
		ZEPHIR_INIT_VAR(&_10$$3);
		zephir_create_array(&_10$$3, 3, 0);
		ZEPHIR_INIT_VAR(&_11$$3);
		ZEPHIR_CONCAT_SVS(&_11$$3, "[", &intermediateField, "] IN ({phEagerKeys:array})");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_fast_append(&_10$$3, &_11$$3);
		ZEPHIR_INIT_NVAR(&_11$$3);
		ZEPHIR_CONCAT_VSV(&_11$$3, &intermediateField, ", ", &intermediateReferencedField);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[1], "columns"), &_11$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_12$$3);
		zephir_create_array(&_12$$3, 1, 0);
		ZVAL_LONG(&_13$$3, 0);
		ZEPHIR_CALL_FUNCTION(&_7$$3, "array_column", NULL, 105, &keys, &_13$$3);
		zephir_check_call_status();
		zephir_array_update_key(&_12$$3, ZEPHIR_INTERNED(_zephir_interned[2], "phEagerKeys"), &_7$$3, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[3], "bind"), &_12$$3, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_9$$3, &_10$$3);
		ZEPHIR_INIT_VAR(&pairs);
		ZEPHIR_CALL_USER_FUNC_ARRAY(&pairs, &_5$$3, &_9$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &pairs, "rewind", &_zephir_call_cache[12]);
		zephir_check_call_status();
		while (1) {
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &pairs, "valid", &_zephir_call_cache[13]);
			zephir_check_call_status();
			if (!(zephir_is_true(&_7$$3))) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&pair, &pairs, "current", &_zephir_call_cache[14]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_14$$4);
			zephir_create_array(&_14$$4, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_15$$4, &pair, "readAttribute", &_zephir_call_cache[15], &intermediateField);
			zephir_check_call_status();
			zephir_array_fast_append(&_14$$4, &_15$$4);
			ZEPHIR_CALL_SELF_CACHED(&parentKey, "buildKey", &_zephir_call_cache[16], &_14$$4);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_16$$4);
			zephir_create_array(&_16$$4, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_15$$4, &pair, "readAttribute", &_zephir_call_cache[17], &intermediateReferencedField);
			zephir_check_call_status();
			zephir_array_fast_append(&_16$$4, &_15$$4);
			ZEPHIR_CALL_SELF_CACHED(&referencedKey, "buildKey", &_zephir_call_cache[18], &_16$$4);
			zephir_check_call_status();
			zephir_array_update_multi(&pairMap, &referencedKey, SL("za"), 2, &parentKey);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_17$$4);
			zephir_create_array(&_17$$4, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_15$$4, &pair, "readAttribute", &_zephir_call_cache[19], &intermediateReferencedField);
			zephir_check_call_status();
			zephir_array_fast_append(&_17$$4, &_15$$4);
			zephir_array_update_zval(&referencedKeys, &referencedKey, &_17$$4, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &pairs, "next", &_zephir_call_cache[20]);
			zephir_check_call_status();
		}
	}
	ZEPHIR_CALL_FUNCTION(&_18, "array_values", NULL, 17, &referencedKeys);
	zephir_check_call_status();
	zephir_memory_observe(&_19);
	zephir_array_fetch_key(&_19, &node, ZEPHIR_INTERNED(_zephir_interned[4], "options"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 396);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&referenced, this_ptr, "fetchReferenced", &_zephir_call_cache[21], relation, &alias_zv, &_18, &_19);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&childModels);
	array_init(&childModels);
	ZEPHIR_INIT_VAR(&index);
	array_init(&index);
	position = 0;
	ZEPHIR_CALL_METHOD_CACHED(NULL, &referenced, "rewind", &_zephir_call_cache[22]);
	zephir_check_call_status();
	while (1) {
		ZEPHIR_CALL_METHOD_CACHED(&_20, &referenced, "valid", &_zephir_call_cache[23]);
		zephir_check_call_status();
		if (!(zephir_is_true(&_20))) {
			break;
		}
		ZEPHIR_CALL_METHOD_CACHED(&record, &referenced, "current", &_zephir_call_cache[24]);
		zephir_check_call_status();
		zephir_array_append(&childModels, &record, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 407);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&keyValue, this_ptr, "recordKey", &_zephir_call_cache[25], &record, &referencedFields);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_21$$5);
		ZVAL_LONG(&_21$$5, position);
		zephir_array_update_multi(&index, &_21$$5, SL("za"), 2, &keyValue);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		position++;
		ZEPHIR_CALL_METHOD_CACHED(NULL, &referenced, "next", &_zephir_call_cache[26]);
		zephir_check_call_status();
	}
	if (isMany) {
		ZEPHIR_INIT_VAR(&_22);
		array_init(&_22);
		ZEPHIR_CALL_METHOD_CACHED(&emptyResult, &referenced, "sliceRows", &_zephir_call_cache[27], &_22);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&emptyResult);
		ZVAL_NULL(&emptyResult);
	}
	ZEPHIR_INIT_VAR(&records);
	array_init(&records);
	ZEPHIR_INIT_NVAR(&_23);
	_24 = zephir_foreach_init(&_23, &pairMap, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_27 = zephir_foreach_cursor_at(&_23, _24, 0);
	while (1) {
		_25 = zephir_foreach_next(&_23, &_27, 0, &_26);
		if (!_25) {
			break;
		}
		ZEPHIR_INIT_NVAR(&positions);
		ZVAL_COPY_DEREF(&positions, _25);
		ZEPHIR_INIT_NVAR(&parentKey);
		ZVAL_COPY_VALUE(&parentKey, &_26);
			ZEPHIR_INIT_NVAR(&tuple);
			array_init(&tuple);
			ZEPHIR_INIT_NVAR(&_28$$6);
			_29$$6 = zephir_foreach_init(&_28$$6, &positions, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_31$$6 = zephir_foreach_cursor_at(&_28$$6, _29$$6, 0);
			while (1) {
				_30$$6 = zephir_foreach_next(&_28$$6, &_31$$6, 0, NULL);
				if (!_30$$6) {
					break;
				}
				ZEPHIR_INIT_NVAR(&referencedKey);
				ZVAL_COPY_DEREF(&referencedKey, _30$$6);
					ZEPHIR_OBS_NVAR(&sub);
					_32$$7 = zephir_array_isset_fetch(&sub, &index, &referencedKey, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_32$$7) {
						ZEPHIR_INIT_NVAR(&_33$$8);
						zephir_fast_array_merge(&_33$$8, &tuple, &sub);
						ZEPHIR_CPY_WRT(&tuple, &_33$$8);
					}
			}
			ZEPHIR_INIT_NVAR(&_28$$6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_EMPTY(&tuple)) {
				continue;
			}
			if (isMany) {
				ZEPHIR_CALL_METHOD_CACHED(&_34$$10, &referenced, "sliceRows", &_zephir_call_cache[28], &tuple);
				zephir_check_call_status();
				zephir_array_update_zval(&records, &parentKey, &_34$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&_35$$11);
				ZEPHIR_OBS_NVAR(&_36$$11);
				zephir_array_fetch_long(&_36$$11, &tuple, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 438);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_fetch(&_35$$11, &childModels, &_36$$11, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 438);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&records, &parentKey, &_35$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_23);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_37 = zephir_isempty_dim_key(&node, ZEPHIR_INTERNED(_zephir_interned[5], "children"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_38 = !(_37);
	if (_38) {
		_38 = !(ZEPHIR_IS_EMPTY(&childModels));
	}
	if (_38) {
		ZEPHIR_CALL_METHOD_CACHED(&_39$$12, relation, "getReferencedModel", &_zephir_call_cache[29]);
		zephir_check_call_status();
		zephir_memory_observe(&_40$$12);
		zephir_array_fetch_key(&_40$$12, &node, ZEPHIR_INTERNED(_zephir_interned[5], "children"), PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 447);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&childMap, this_ptr, "buildMap", &_zephir_call_cache[30], &childModels, &_39$$12, &_40$$12);
		zephir_check_call_status();
		if (isMany) {
			ZEPHIR_INIT_NVAR(&_41$$13);
			_42$$13 = zephir_foreach_init(&_41$$13, &records, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_45$$13 = zephir_foreach_cursor_at(&_41$$13, _42$$13, 0);
			while (1) {
				_43$$13 = zephir_foreach_next(&_41$$13, &_45$$13, 0, &_44$$13);
				if (!_43$$13) {
					break;
				}
				ZEPHIR_INIT_NVAR(&sub);
				ZVAL_COPY_DEREF(&sub, _43$$13);
				ZEPHIR_INIT_NVAR(&keyValue);
				ZVAL_COPY_VALUE(&keyValue, &_44$$13);
					ZEPHIR_CPY_WRT(&slice, &sub);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &slice, "setEagerMap", &_zephir_call_cache[31], &childMap);
					zephir_check_call_status();
			}
			ZEPHIR_INIT_NVAR(&_41$$13);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &emptyResult, "setEagerMap", &_zephir_call_cache[32], &childMap);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&_46$$15);
			_47$$15 = zephir_foreach_init(&_46$$15, &childModels, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_49$$15 = zephir_foreach_cursor_at(&_46$$15, _47$$15, 0);
			while (1) {
				_48$$15 = zephir_foreach_next(&_46$$15, &_49$$15, 0, NULL);
				if (!_48$$15) {
					break;
				}
				ZEPHIR_INIT_NVAR(&record);
				ZVAL_COPY_DEREF(&record, _48$$15);
					ZEPHIR_CALL_SELF_CACHED(NULL, "apply", &_zephir_call_cache[33], &record, &childMap);
					zephir_check_call_status();
			}
			ZEPHIR_INIT_NVAR(&_46$$15);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "fields"), &fields, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "records"), &records, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "empty"), &emptyResult, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Distinct, non-null local key tuples across the parent set.
 *
 * @phpstan-param mvc_eager_parents         $parents
 * @phpstan-param array<array-key, string>  $fields
 * @phpstan-return list<array<array-key, mixed>>
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, collectKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zend_bool _8$$6;
	zephir_foreach_cursor _3, _7$$3;
	HashPosition _1, _5$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_11 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *alias = NULL;
	zval *parents_param = NULL, *fields_param = NULL, alias_zv, __$null, __$true, field, parent, value, _0, *_2, _4$$3, *_6$$3, _10$$3, _12$$3, _9$$7;
	zval parents, fields, seen, values;

	ZVAL_UNDEF(&parents);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&seen);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_NULL(&__$null);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&parent);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_9$$7);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(parents, parents_param)
		ZEPHIR_Z_PARAM_ARRAY(fields, fields_param)
		Z_PARAM_STR(alias)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	parents_param = ZEND_CALL_ARG(execute_data, 1);
	fields_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&parents, parents_param);
	zephir_get_arrval(&fields, fields_param);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	ZEPHIR_INIT_VAR(&seen);
	array_init(&seen);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &parents, 0);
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
		ZEPHIR_INIT_NVAR(&parent);
		ZVAL_COPY_DEREF(&parent, _2);
			ZEPHIR_INIT_NVAR(&values);
			array_init(&values);
			ZEPHIR_INIT_NVAR(&_4$$3);
			_5$$3 = zephir_foreach_init(&_4$$3, &fields, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$3 = zephir_foreach_cursor_at(&_4$$3, _5$$3, 0);
			while (1) {
				_6$$3 = zephir_foreach_next(&_4$$3, &_7$$3, 0, NULL);
				if (!_6$$3) {
					break;
				}
				ZEPHIR_INIT_NVAR(&field);
				ZVAL_COPY_DEREF(&field, _6$$3);
					if (Z_TYPE_P(&parent) == IS_OBJECT) {
						ZEPHIR_CALL_METHOD_CACHED(&value, &parent, "readAttribute", &_zephir_call_cache[0], &field);
						zephir_check_call_status();
					} else {
						_8$$6 = zephir_array_key_exists(&parent, &field);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (UNEXPECTED(!(_8$$6))) {
							ZEPHIR_INIT_NVAR(&_9$$7);
							object_init_ex(&_9$$7, phalcon_mvc_model_exceptions_missingeagerkeycolumn_ce);
							zephir_constructor_start(&_9$$7);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$7, "__construct", &_zephir_call_cache[1], &alias_zv, &field);
							zephir_check_call_status();
							zephir_constructor_finish(&_9$$7);
							zephir_throw_exception_debug(&_9$$7, "phalcon/Mvc/Model/Eager/Loader.zep", 496);
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_OBS_NVAR(&value);
						zephir_array_fetch(&value, &parent, &field, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 499);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 502);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_4$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_FUNCTION(&_10$$3, "in_array", &_11, 35, &__$null, &values, &__$true);
			zephir_check_call_status();
			if (zephir_is_true(&_10$$3)) {
				continue;
			}
			ZEPHIR_CALL_SELF_CACHED(&_12$$3, "buildKey", &_zephir_call_cache[2], &values);
			zephir_check_call_status();
			zephir_array_update_zval(&seen, &_12$$3, &values, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_RETURN_CALL_FUNCTION("array_values", NULL, 17, &seen);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * One query per relation node. An empty key set issues none at all -
 * WHERE IN () is a syntax error and there is nothing to attribute.
 *
 * @phpstan-param array<array-key, array<array-key, mixed>> $keys
 * @phpstan-param mvc_model_parameters                      $options
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, fetchReferenced)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[52];
	zval _27$$12;
	zephir_foreach_cursor _11$$5, _16$$6, _33$$10;
	HashPosition _9$$5, _13$$6, _31$$10;
	zend_bool _26;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, keyIndex = 0;
	zval keys, options, findParams, _36, _38, _5$$4;
	zend_string *alias = NULL;
	zval *relation, relation_sub, alias_zv, *keys_param = NULL, *options_param = NULL, binds, columnList, columns, extraParameters, fieldIndex, groups, modelInstance, parts, placeholder, referencedField, referencedFields, referencedModel, resultset, tuple, _0, _3, _37, _39, _1$$3, _2$$3, _4$$4, _6$$4, _7$$4, _8$$5, *_10$$5, _22$$5, _23$$5, _12$$6, *_14$$6, _15$$6, _20$$6, _21$$6, _17$$7, _18$$7, _19$$7, _24$$8, _25$$9, _28$$10, _29$$10, _30$$10, *_32$$10, _34$$13, _35$$14, _40$$15, _41$$15, _42$$15;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&relation_sub);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&binds);
	ZVAL_UNDEF(&columnList);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&extraParameters);
	ZVAL_UNDEF(&fieldIndex);
	ZVAL_UNDEF(&groups);
	ZVAL_UNDEF(&modelInstance);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&placeholder);
	ZVAL_UNDEF(&referencedField);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&referencedModel);
	ZVAL_UNDEF(&resultset);
	ZVAL_UNDEF(&tuple);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_37);
	ZVAL_UNDEF(&_39);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_22$$5);
	ZVAL_UNDEF(&_23$$5);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&_20$$6);
	ZVAL_UNDEF(&_21$$6);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_24$$8);
	ZVAL_UNDEF(&_25$$9);
	ZVAL_UNDEF(&_28$$10);
	ZVAL_UNDEF(&_29$$10);
	ZVAL_UNDEF(&_30$$10);
	ZVAL_UNDEF(&_34$$13);
	ZVAL_UNDEF(&_35$$14);
	ZVAL_UNDEF(&_40$$15);
	ZVAL_UNDEF(&_41$$15);
	ZVAL_UNDEF(&_42$$15);
	ZVAL_UNDEF(&keys);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&findParams);
	ZVAL_UNDEF(&_36);
	ZVAL_UNDEF(&_38);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_27$$12);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[13];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(relation, phalcon_mvc_model_relationinterface_ce)
		Z_PARAM_STR(alias)
		ZEPHIR_Z_PARAM_ARRAY(keys, keys_param)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 52, __func__);
	relation = ZEND_CALL_ARG(execute_data, 1);
	keys_param = ZEND_CALL_ARG(execute_data, 3);
	options_param = ZEND_CALL_ARG(execute_data, 4);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	zephir_get_arrval(&keys, keys_param);
	zephir_get_arrval(&options, options_param);
	ZEPHIR_CALL_METHOD_CACHED(&referencedModel, relation, "getReferencedModel", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1042, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&modelInstance, &_0, "load", &_zephir_call_cache[1], &referencedModel);
	zephir_check_call_status();
	if (ZEPHIR_IS_EMPTY(&keys)) {
		object_init_ex(return_value, phalcon_mvc_model_resultset_simple_ce);
		zephir_constructor_start(return_value);
		ZVAL_NULL(&_1$$3);
		ZVAL_BOOL(&_2$$3, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[2], &_1$$3, &modelInstance, &_2$$3);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, relation, "getReferencedFields", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedFields, this_ptr, "normalizeFields", &_zephir_call_cache[4], &_3);
	zephir_check_call_status();
	if (zephir_fast_count_int(&referencedFields) == 1) {
		zephir_memory_observe(&referencedField);
		zephir_array_fetch_long(&referencedField, &referencedFields, 0, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 545);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&findParams);
		zephir_create_array(&findParams, 2, 0);
		ZEPHIR_INIT_VAR(&_4$$4);
		ZEPHIR_CONCAT_SVS(&_4$$4, "[", &referencedField, "] IN ({phEagerKeys:array})");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_fast_append(&findParams, &_4$$4);
		ZEPHIR_INIT_VAR(&_5$$4);
		zephir_create_array(&_5$$4, 1, 0);
		ZVAL_LONG(&_6$$4, 0);
		ZEPHIR_CALL_FUNCTION(&_7$$4, "array_column", NULL, 105, &keys, &_6$$4);
		zephir_check_call_status();
		zephir_array_update_key(&_5$$4, ZEPHIR_INTERNED(_zephir_interned[1], "phEagerKeys"), &_7$$4, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&findParams, ZEPHIR_INTERNED(_zephir_interned[2], "bind"), &_5$$4, PH_COPY | PH_SEPARATE);
	} else {
		ZEPHIR_INIT_VAR(&binds);
		array_init(&binds);
		ZEPHIR_INIT_VAR(&groups);
		array_init(&groups);
		keyIndex = 0;
		ZEPHIR_INIT_NVAR(&_8$$5);
		_9$$5 = zephir_foreach_init(&_8$$5, &keys, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_11$$5 = zephir_foreach_cursor_at(&_8$$5, _9$$5, 0);
		while (1) {
			_10$$5 = zephir_foreach_next(&_8$$5, &_11$$5, 0, NULL);
			if (!_10$$5) {
				break;
			}
			ZEPHIR_INIT_NVAR(&tuple);
			ZVAL_COPY_DEREF(&tuple, _10$$5);
				ZEPHIR_INIT_NVAR(&parts);
				array_init(&parts);
				ZEPHIR_INIT_NVAR(&_12$$6);
				_13$$6 = zephir_foreach_init(&_12$$6, &referencedFields, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_16$$6 = zephir_foreach_cursor_at(&_12$$6, _13$$6, 0);
				while (1) {
					_14$$6 = zephir_foreach_next(&_12$$6, &_16$$6, 0, &_15$$6);
					if (!_14$$6) {
						break;
					}
					ZEPHIR_INIT_NVAR(&referencedField);
					ZVAL_COPY_DEREF(&referencedField, _14$$6);
					ZEPHIR_INIT_NVAR(&fieldIndex);
					ZVAL_COPY_VALUE(&fieldIndex, &_15$$6);
						ZEPHIR_INIT_NVAR(&_17$$7);
						ZVAL_LONG(&_17$$7, keyIndex);
						ZEPHIR_INIT_NVAR(&placeholder);
						ZEPHIR_CONCAT_SVSV(&placeholder, "phEagerKey", &_17$$7, "_", &fieldIndex);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_18$$7);
						ZEPHIR_CONCAT_SVSVS(&_18$$7, "[", &referencedField, "] = :", &placeholder, ":");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&parts, &_18$$7, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 568);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_OBS_NVAR(&_19$$7);
						zephir_array_fetch(&_19$$7, &tuple, &fieldIndex, PH_NOISY, "phalcon/Mvc/Model/Eager/Loader.zep", 570);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&binds, &placeholder, &_19$$7, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_12$$6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_20$$6);
				zephir_fast_join_str(&_20$$6, SL(" AND "), &parts);
				ZEPHIR_INIT_NVAR(&_21$$6);
				ZEPHIR_CONCAT_SVS(&_21$$6, "(", &_20$$6, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&groups, &_21$$6, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 573);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				keyIndex++;
		}
		ZEPHIR_INIT_NVAR(&_8$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_22$$5);
		zephir_create_array(&_22$$5, 2, 0);
		ZEPHIR_INIT_VAR(&_23$$5);
		zephir_fast_join_str(&_23$$5, SL(" OR "), &groups);
		zephir_array_fast_append(&_22$$5, &_23$$5);
		zephir_array_update_key(&_22$$5, ZEPHIR_INTERNED(_zephir_interned[2], "bind"), &binds, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&findParams, &_22$$5);
	}
	ZEPHIR_CALL_METHOD_CACHED(&extraParameters, relation, "getParams", &_zephir_call_cache[5]);
	zephir_check_call_status();
	if (Z_TYPE_P(&extraParameters) == IS_ARRAY) {
		ZEPHIR_CALL_CE_STATIC_CACHED(&_24$$8, phalcon_mvc_model_manager_ce, "mergeFindParameters", &_zephir_call_cache[6], &extraParameters, &findParams);
		zephir_check_call_status();
		if (UNEXPECTED(Z_TYPE_P(&_24$$8) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_24$$8, "findParams", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&findParams, &_24$$8);
	}
	if (!(ZEPHIR_IS_EMPTY(&options))) {
		ZEPHIR_CALL_CE_STATIC_CACHED(&_25$$9, phalcon_mvc_model_manager_ce, "mergeFindParameters", &_zephir_call_cache[7], &options, &findParams);
		zephir_check_call_status();
		if (UNEXPECTED(Z_TYPE_P(&_25$$9) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&_25$$9, "findParams", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&findParams, &_25$$9);
	}
	zephir_memory_observe(&columns);
	_26 = zephir_array_isset_key_fetch(&columns, &findParams, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_26) {
		if (Z_TYPE_P(&columns) == IS_ARRAY) {
			ZEPHIR_INIT_VAR(&columnList);
			zephir_fast_join_str(&columnList, SL(","), &columns);
		} else {
			zephir_cast_to_string(&_27$$12, &columns);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&columnList, &_27$$12);
		}
		ZEPHIR_INIT_VAR(&_28$$10);
		ZEPHIR_INIT_VAR(&_29$$10);
		ZVAL_STRING(&_29$$10, " ");
		ZEPHIR_INIT_VAR(&_30$$10);
		ZVAL_STRING(&_30$$10, "");
		zephir_fast_str_replace(&_28$$10, &_29$$10, &_30$$10, &columnList);
		ZEPHIR_CPY_WRT(&columnList, &_28$$10);
		ZEPHIR_INIT_NVAR(&_28$$10);
		_31$$10 = zephir_foreach_init(&_28$$10, &referencedFields, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_33$$10 = zephir_foreach_cursor_at(&_28$$10, _31$$10, 0);
		while (1) {
			_32$$10 = zephir_foreach_next(&_28$$10, &_33$$10, 0, NULL);
			if (!_32$$10) {
				break;
			}
			ZEPHIR_INIT_NVAR(&referencedField);
			ZVAL_COPY_DEREF(&referencedField, _32$$10);
				ZEPHIR_INIT_NVAR(&_34$$13);
				zephir_fast_strpos(&_34$$13, &columnList, &referencedField, 0 );
				if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&_34$$13))) {
					ZEPHIR_INIT_NVAR(&_35$$14);
					object_init_ex(&_35$$14, phalcon_mvc_model_exceptions_missingeagerkeycolumn_ce);
					zephir_constructor_start(&_35$$14);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_35$$14, "__construct", &_zephir_call_cache[8], &alias_zv, &referencedField);
					zephir_check_call_status();
					zephir_constructor_finish(&_35$$14);
					zephir_throw_exception_debug(&_35$$14, "phalcon/Mvc/Model/Eager/Loader.zep", 624);
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_28$$10);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_36);
	zephir_create_array(&_36, 2, 0);
	zephir_array_fast_append(&_36, &modelInstance);
	ZEPHIR_INIT_VAR(&_37);
	ZVAL_STRING(&_37, "find");
	zephir_array_fast_append(&_36, &_37);
	ZEPHIR_INIT_VAR(&_38);
	zephir_create_array(&_38, 1, 0);
	zephir_array_fast_append(&_38, &findParams);
	ZEPHIR_INIT_VAR(&resultset);
	ZEPHIR_CALL_USER_FUNC_ARRAY(&resultset, &_36, &_38);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &resultset, "materialize", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_39, &resultset, "count", &_zephir_call_cache[10]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_GT_LONG(&_39, 100000))) {
		ZEPHIR_INIT_VAR(&_40$$15);
		object_init_ex(&_40$$15, phalcon_mvc_model_exceptions_eagerrowlimitexceeded_ce);
		zephir_constructor_start(&_40$$15);
		ZEPHIR_CALL_METHOD_CACHED(&_41$$15, &resultset, "count", &_zephir_call_cache[11]);
		zephir_check_call_status();
		ZVAL_LONG(&_42$$15, 100000);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_40$$15, "__construct", &_zephir_call_cache[12], &referencedModel, &_41$$15, &_42$$15);
		zephir_check_call_status();
		zephir_constructor_finish(&_40$$15);
		zephir_throw_exception_debug(&_40$$15, "phalcon/Mvc/Model/Eager/Loader.zep", 641);
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&resultset);
}

/**
 * Relation fields are declared as a string for a single column and an
 * array for a composite key. Normalizing removes that fork everywhere
 * downstream.
 *
 * @phpstan-param mvc_relation_fields $fields
 * @phpstan-return array<array-key, string>
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, normalizeFields)
{
	zval *fields, fields_sub;

	ZVAL_UNDEF(&fields_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(fields)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &fields);
	if (Z_TYPE_P(fields) == IS_ARRAY) {
		RETVAL_ZVAL(fields, 1, 0);
		return;
	}
	zephir_create_array(return_value, 1, 0);
	zephir_array_fast_append(return_value, fields);
	return;
}

/**
 * Lookup key for an already-hydrated record.
 *
 * @phpstan-param array<array-key, string> $fields
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_Loader, recordKey)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval fields, values;
	zval *record, record_sub, *fields_param = NULL, field, _0, *_2, _4$$3;

	ZVAL_UNDEF(&record_sub);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&values);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(record)
		ZEPHIR_Z_PARAM_ARRAY(fields, fields_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 2, 0, &record, &fields_param);
	zephir_get_arrval(&fields, fields_param);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &fields, 0);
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
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _2);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, record, "readAttribute", &_zephir_call_cache[0], &field);
			zephir_check_call_status();
			zephir_array_append(&values, &_4$$3, PH_SEPARATE, "phalcon/Mvc/Model/Eager/Loader.zep", 677);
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
	ZEPHIR_RETURN_CALL_SELF_CACHED("buildKey", &_zephir_call_cache[1], &values);
	zephir_check_call_status();
	RETURN_MM();
}

