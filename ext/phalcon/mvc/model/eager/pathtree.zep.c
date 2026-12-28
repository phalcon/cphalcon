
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
#include "kernel/memory.h"
#include "kernel/iterator.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/string.h"
#include "kernel/main.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Turns the `eager` find parameter into a tree.
 *
 * Elements are either a bare path string or `path => options`. A path implies
 * every one of its prefixes and prefixes are merged, so ["customer",
 * "customer.country"] and ["customer.country"] produce the same two-node tree.
 * The number of queries an eager load costs follows the number of nodes in
 * this tree, not the number of elements supplied.
 *
 * @phpstan-import-type mvc_eager_node from MvcTypes
 * @phpstan-import-type mvc_eager_tree from MvcTypes
 * @phpstan-import-type mvc_model_parameters from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Eager_PathTree)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model\\Eager, PathTree, phalcon, mvc_model_eager_pathtree, phalcon_mvc_model_eager_pathtree_method_entry, 0);

	/**
	 * Longest path accepted. Depth alone is not what makes an eager load
	 * expensive, but an unbounded path is never intentional.
	 *
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_eager_pathtree_ce, SL("MAX_DEPTH"), 5);

	return SUCCESS;
}

/**
 * @param array $spec the `eager` find parameter
 *
 * @phpstan-param array<array-key, mixed> $spec
 * @phpstan-return mvc_eager_tree
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_PathTree, parse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zval _7$$6;
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *spec_param = NULL, key, options, path, segments, value, _0, *_2, _3, _5$$6, _6$$6, _8$$7, _9$$8, _10$$3, _11$$3;
	zval spec, tree;

	ZVAL_UNDEF(&spec);
	ZVAL_UNDEF(&tree);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&path);
	ZVAL_UNDEF(&segments);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_7$$6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(spec, spec_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 0, &spec_param);
	zephir_get_arrval(&spec, spec_param);
	ZEPHIR_INIT_VAR(&tree);
	array_init(&tree);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &spec, 0);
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
			if (Z_TYPE_P(&key) == IS_STRING) {
				ZEPHIR_CPY_WRT(&path, &key);
				ZEPHIR_CPY_WRT(&options, &value);
			} else {
				ZEPHIR_CPY_WRT(&path, &value);
				ZEPHIR_INIT_NVAR(&options);
				array_init(&options);
			}
			if (UNEXPECTED(Z_TYPE_P(&path) != IS_STRING)) {
				ZEPHIR_INIT_NVAR(&_5$$6);
				object_init_ex(&_5$$6, phalcon_mvc_model_exceptions_invalideagerpath_ce);
				zephir_constructor_start(&_5$$6);
				ZEPHIR_INIT_NVAR(&_6$$6);
				if (Z_TYPE_P(&path) == IS_OBJECT) {
					ZEPHIR_INIT_NVAR(&_6$$6);
					zephir_get_class(&_6$$6, &path, 0);
				} else {
					zephir_cast_to_string(&_7$$6, &path);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&_6$$6, &_7$$6);
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$6, "__construct", &_zephir_call_cache[0], &_6$$6);
				zephir_check_call_status();
				zephir_constructor_finish(&_5$$6);
				zephir_throw_exception_debug(&_5$$6, "phalcon/Mvc/Model/Eager/PathTree.zep", 65);
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(Z_TYPE_P(&options) != IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_8$$7);
				object_init_ex(&_8$$7, phalcon_mvc_model_exceptions_invalideagerpath_ce);
				zephir_constructor_start(&_8$$7);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$7, "__construct", &_zephir_call_cache[1], &path);
				zephir_check_call_status();
				zephir_constructor_finish(&_8$$7);
				zephir_throw_exception_debug(&_8$$7, "phalcon/Mvc/Model/Eager/PathTree.zep", 69);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_SELF_CACHED(NULL, "assertOptions", &_zephir_call_cache[2], &options);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&segments);
			zephir_fast_explode_str(&segments, SL("."), &path, NULL);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(zephir_fast_count_int(&segments) > 5)) {
				ZEPHIR_INIT_NVAR(&_9$$8);
				object_init_ex(&_9$$8, phalcon_mvc_model_exceptions_invalideagerpath_ce);
				zephir_constructor_start(&_9$$8);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$8, "__construct", &_zephir_call_cache[3], &path);
				zephir_check_call_status();
				zephir_constructor_finish(&_9$$8);
				zephir_throw_exception_debug(&_9$$8, "phalcon/Mvc/Model/Eager/PathTree.zep", 77);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_11$$3, 0);
			ZEPHIR_CALL_SELF_CACHED(&_10$$3, "insert", &_zephir_call_cache[4], &tree, &path, &segments, &_11$$3, &options);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&_10$$3) != IS_ARRAY)) {
				zephir_throw_variable_type_error(&_10$$3, "tree", "array");
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&tree, &_10$$3);
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&tree);
}

/**
 * A per-parent limit requires ROW_NUMBER() OVER (PARTITION BY ...), which
 * PHQL has no syntax for. Applying `limit` to the batch query instead
 * would return N children in total rather than N per parent, which is
 * silently wrong.
 *
 * @phpstan-param mvc_model_parameters $options
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_PathTree, assertOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zend_bool _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *options_param = NULL;
	zval options;

	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	_0 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "limit"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_0)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_model_exceptions_unsupportedeageroption_ce, "limit", "phalcon/Mvc/Model/Eager/PathTree.zep", 97);
		return;
	}
	_1 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "offset"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_1)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_model_exceptions_unsupportedeageroption_ce, "offset", "phalcon/Mvc/Model/Eager/PathTree.zep", 101);
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * @param array  $tree     accumulated tree
 * @param string $path     the original path, for error messages
 * @param array  $segments exploded path
 * @param int    $index    segment currently being inserted
 * @param array  $options  attach to the last segment only
 *
 * @phpstan-param mvc_eager_tree            $tree
 * @phpstan-param array<array-key, string>  $segments
 * @phpstan-param mvc_model_parameters      $options
 * @phpstan-return mvc_eager_tree
 */
PHP_METHOD(Phalcon_Mvc_Model_Eager_PathTree, insert)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zend_bool isLast = 0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long index, ZEPHIR_LAST_CALL_STATUS;
	zend_string *path = NULL;
	zval *tree_param = NULL, path_zv, *segments_param = NULL, *index_param = NULL, *options_param = NULL, node, segment, _0, _1$$3, _3$$4, _4$$4, _5$$5, _6$$5, _7$$6, _8$$6, _9$$6;
	zval tree, segments, options;

	ZVAL_UNDEF(&tree);
	ZVAL_UNDEF(&segments);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&segment);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		ZEPHIR_Z_PARAM_ARRAY(tree, tree_param)
		Z_PARAM_STR(path)
		ZEPHIR_Z_PARAM_ARRAY(segments, segments_param)
		Z_PARAM_LONG(index)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	tree_param = ZEND_CALL_ARG(execute_data, 1);
	segments_param = ZEND_CALL_ARG(execute_data, 3);
	index_param = ZEND_CALL_ARG(execute_data, 4);
	options_param = ZEND_CALL_ARG(execute_data, 5);
	zephir_get_arrval(&tree, tree_param);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	zephir_get_arrval(&segments, segments_param);
	zephir_get_arrval(&options, options_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_long(&_0, &segments, index, PH_NOISY, "phalcon/Mvc/Model/Eager/PathTree.zep", 127);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&segment);
	zephir_fast_trim(&segment, &_0, NULL , ZEPHIR_TRIM_BOTH);
	if (UNEXPECTED(ZEPHIR_IS_STRING_IDENTICAL(&segment, ""))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_exceptions_invalideagerpath_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &path_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Eager/PathTree.zep", 130);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&node);
	_2 = zephir_array_isset_fetch(&node, &tree, &segment, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_2)) {
		ZEPHIR_INIT_VAR(&_3$$4);
		zephir_create_array(&_3$$4, 2, 0);
		ZEPHIR_INIT_VAR(&_4$$4);
		array_init(&_4$$4);
		zephir_array_update_key(&_3$$4, ZEPHIR_INTERNED(_zephir_interned[0], "options"), &_4$$4, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_4$$4);
		array_init(&_4$$4);
		zephir_array_update_key(&_3$$4, ZEPHIR_INTERNED(_zephir_interned[1], "children"), &_4$$4, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&node, &_3$$4);
	}
	isLast = (index + 1) >= zephir_fast_count_int(&segments);
	if (isLast) {
		ZEPHIR_INIT_VAR(&_5$$5);
		zephir_memory_observe(&_6$$5);
		zephir_array_fetch_key(&_6$$5, &node, ZEPHIR_INTERNED(_zephir_interned[0], "options"), PH_NOISY, "phalcon/Mvc/Model/Eager/PathTree.zep", 143);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_fast_array_merge(&_5$$5, &_6$$5, &options);
		zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[0], "options"), &_5$$5, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_memory_observe(&_8$$6);
		zephir_array_fetch_key(&_8$$6, &node, ZEPHIR_INTERNED(_zephir_interned[1], "children"), PH_NOISY, "phalcon/Mvc/Model/Eager/PathTree.zep", 146);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_9$$6, (index + 1));
		ZEPHIR_CALL_SELF_CACHED(&_7$$6, "insert", &_zephir_call_cache[1], &_8$$6, &path_zv, &segments, &_9$$6, &options);
		zephir_check_call_status();
		zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[1], "children"), &_7$$6, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_array_update_zval(&tree, &segment, &node, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&tree);
}

