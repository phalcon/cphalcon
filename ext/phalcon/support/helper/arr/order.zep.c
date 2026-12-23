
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
#include "kernel/fcall.h"
#include "kernel/main.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/string.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Sorts a collection of arrays or objects by an attribute of the object. It
 * supports ascending/descending sorts but also flags that are identical to
 * the ones used by `asort` and `arsort`. Items with an equal attribute stay in
 * the order of the collection. A null attribute is sorted as an empty string
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Helper_Arr_Order)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support\\Helper\\Arr, Order, phalcon, support_helper_arr_order, phalcon_support_helper_arr_order_method_entry, 0);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_support_helper_arr_order_ce, SL("ORDER_ASC"), 1);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_support_helper_arr_order_ce, SL("ORDER_DESC"), 2);

	return SUCCESS;
}

/**
 * @param array<array-key, mixed> $collection
 *
 * @return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Support_Helper_Arr_Order, __invoke)
{
	zend_bool _6;
	zend_string *_2;
	zend_ulong _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long order = 1, flags = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *collection_param = NULL, *attribute, attribute_sub, *order_param = NULL, *flags_param = NULL, index, item, *_0, _5, _11, *_12, _13, *_14, _3$$3, _4$$3, _7$$4, _8$$4, _9$$5, _10$$6, _15$$7;
	zval collection, sorted, values;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&collection);
	ZVAL_UNDEF(&sorted);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&attribute_sub);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_15$$7);
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(2, 4)
		ZEPHIR_Z_PARAM_ARRAY(collection, collection_param)
		Z_PARAM_ZVAL(attribute)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(order)
		Z_PARAM_LONG(flags)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 2, 2, &collection_param, &attribute, &order_param, &flags_param);
	zephir_get_arrval(&collection, collection_param);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	zephir_is_iterable(&collection, 0, "phalcon/Support/Helper/Arr/Order.zep", 50);
	if (Z_TYPE_P(&collection) == IS_ARRAY) {
		ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(&collection), _1, _2, _0)
		{
			ZEPHIR_INIT_NVAR(&index);
			if (_2 != NULL) { 
				ZVAL_STR_COPY(&index, _2);
			} else {
				ZVAL_LONG(&index, _1);
			}
			ZEPHIR_INIT_NVAR(&item);
			ZVAL_COPY(&item, _0);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$3, this_ptr, "checkObject", &_zephir_call_cache[0], &values, attribute, &item, &index);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&_3$$3) != IS_ARRAY)) {
				zephir_throw_variable_type_error(&_3$$3, "values", "array");
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&values, &_3$$3);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "checkNonObject", &_zephir_call_cache[1], &values, attribute, &item, &index);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&_4$$3) != IS_ARRAY)) {
				zephir_throw_variable_type_error(&_4$$3, "values", "array");
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&values, &_4$$3);
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &collection, "rewind", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_6 = 1;
		while (1) {
			if (_6) {
				_6 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &collection, "next", &_zephir_call_cache[3]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_5, &collection, "valid", &_zephir_call_cache[4]);
			zephir_check_call_status();
			if (!zend_is_true(&_5)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&index, &collection, "key", &_zephir_call_cache[5]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&item, &collection, "current", &_zephir_call_cache[6]);
			zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_7$$4, this_ptr, "checkObject", &_zephir_call_cache[7], &values, attribute, &item, &index);
				zephir_check_call_status();
				if (UNEXPECTED(Z_TYPE_P(&_7$$4) != IS_ARRAY)) {
					zephir_throw_variable_type_error(&_7$$4, "values", "array");
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&values, &_7$$4);
				ZEPHIR_CALL_METHOD_CACHED(&_8$$4, this_ptr, "checkNonObject", &_zephir_call_cache[8], &values, attribute, &item, &index);
				zephir_check_call_status();
				if (UNEXPECTED(Z_TYPE_P(&_8$$4) != IS_ARRAY)) {
					zephir_throw_variable_type_error(&_8$$4, "values", "array");
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&values, &_8$$4);
		}
	}
	if (1 == order) {
		ZVAL_LONG(&_9$$5, flags);
		ZEPHIR_OBSERVE_IF_UNDEF(&values);
		ZEPHIR_MAKE_REF(&values);
		ZEPHIR_CALL_FUNCTION(NULL, "asort", NULL, 16, &values, &_9$$5);
		ZEPHIR_UNREF(&values);
		zephir_check_call_status();
	} else {
		ZVAL_LONG(&_10$$6, flags);
		ZEPHIR_OBSERVE_IF_UNDEF(&values);
		ZEPHIR_MAKE_REF(&values);
		ZEPHIR_CALL_FUNCTION(NULL, "arsort", NULL, 15, &values, &_10$$6);
		ZEPHIR_UNREF(&values);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&sorted);
	array_init(&sorted);
	ZEPHIR_INIT_VAR(&_11);
	zephir_array_keys(&_11, &values);
	if (Z_TYPE_P(&_11) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_13);
		zephir_string_to_char_array(&_13, &_11);
		_12 = &_13;
	} else {
		_12 = &_11;
	}
	zephir_is_iterable(_12, 0, "phalcon/Support/Helper/Arr/Order.zep", 61);
	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_12), _14)
	{
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY(&index, _14);
		zephir_array_fetch(&_15$$7, &collection, &index, PH_NOISY | PH_READONLY, "phalcon/Support/Helper/Arr/Order.zep", 58);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_append(&sorted, &_15$$7, PH_SEPARATE, "phalcon/Support/Helper/Arr/Order.zep", 58);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} ZEND_HASH_FOREACH_END();
	RETURN_CTOR(&sorted);
}

/**
 * @param array<array-key, mixed> $values
 * @param string                  $attribute
 * @param mixed                   $item
 * @param int|string              $index
 *
 * @return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Support_Helper_Arr_Order, checkNonObject)
{
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *attribute = NULL;
	zval *values_param = NULL, attribute_zv, *item, item_sub, *index, index_sub, value, _0$$3;
	zval values;

	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&attribute_zv);
	ZVAL_UNDEF(&item_sub);
	ZVAL_UNDEF(&index_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0$$3);
	ZEND_PARSE_PARAMETERS_START(4, 4)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
		Z_PARAM_STR(attribute)
		Z_PARAM_ZVAL(item)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	values_param = ZEND_CALL_ARG(execute_data, 1);
	item = ZEND_CALL_ARG(execute_data, 3);
	index = ZEND_CALL_ARG(execute_data, 4);
	zephir_get_arrval(&values, values_param);
	zephir_memory_observe(&attribute_zv);
	ZVAL_STR_COPY(&attribute_zv, attribute);
	if (Z_TYPE_P(item) != IS_OBJECT) {
		zephir_memory_observe(&value);
		zephir_array_fetch(&value, item, &attribute_zv, PH_NOISY, "phalcon/Support/Helper/Arr/Order.zep", 81);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_0$$3);
		if (Z_TYPE_P(&value) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_STRING(&_0$$3, "");
		} else {
			ZEPHIR_CPY_WRT(&_0$$3, &value);
		}
		zephir_array_update_zval(&values, index, &_0$$3, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&values);
}

/**
 * @param array<array-key, mixed> $values
 * @param string                  $attribute
 * @param mixed                   $item
 * @param int|string              $index
 *
 * @return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Support_Helper_Arr_Order, checkObject)
{
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *attribute = NULL;
	zval *values_param = NULL, attribute_zv, *item, item_sub, *index, index_sub, value, _0$$3;
	zval values;

	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&attribute_zv);
	ZVAL_UNDEF(&item_sub);
	ZVAL_UNDEF(&index_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0$$3);
	ZEND_PARSE_PARAMETERS_START(4, 4)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
		Z_PARAM_STR(attribute)
		Z_PARAM_ZVAL(item)
		Z_PARAM_ZVAL(index)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	values_param = ZEND_CALL_ARG(execute_data, 1);
	item = ZEND_CALL_ARG(execute_data, 3);
	index = ZEND_CALL_ARG(execute_data, 4);
	zephir_get_arrval(&values, values_param);
	zephir_memory_observe(&attribute_zv);
	ZVAL_STR_COPY(&attribute_zv, attribute);
	if (Z_TYPE_P(item) == IS_OBJECT) {
		zephir_memory_observe(&value);
		zephir_read_property_zval(&value, item, &attribute_zv, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_0$$3);
		if (Z_TYPE_P(&value) == IS_NULL) {
			ZEPHIR_INIT_NVAR(&_0$$3);
			ZVAL_STRING(&_0$$3, "");
		} else {
			ZEPHIR_CPY_WRT(&_0$$3, &value);
		}
		zephir_array_update_zval(&values, index, &_0$$3, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&values);
}

