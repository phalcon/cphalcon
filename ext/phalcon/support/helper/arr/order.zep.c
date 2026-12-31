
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
#include "kernel/fcall.h"
#include "kernel/main.h"
#include "kernel/array.h"
#include "kernel/operators.h"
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
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zephir_foreach_cursor _4, _13;
	HashPosition _1, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long order = 1, flags = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *collection_param = NULL, *attribute, attribute_sub, *order_param = NULL, *flags_param = NULL, index, item, _0, *_2, _3, _9, _10, *_12, _5$$3, _6$$3, _7$$4, _8$$5, _14$$6;
	zval collection, sorted, values;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&collection);
	ZVAL_UNDEF(&sorted);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&attribute_sub);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_14$$6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 4)
		ZEPHIR_Z_PARAM_ARRAY(collection, collection_param)
		Z_PARAM_ZVAL(attribute)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(order)
		Z_PARAM_LONG(flags)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_fetch_params(1, 2, 2, &collection_param, &attribute, &order_param, &flags_param);
	zephir_get_arrval(&collection, collection_param);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &collection, 0);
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
		ZEPHIR_INIT_NVAR(&item);
		ZVAL_COPY_DEREF(&item, _2);
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_VALUE(&index, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "checkObject", &_zephir_call_cache[0], &values, attribute, &item, &index);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&_5$$3) != IS_ARRAY)) {
				zephir_throw_variable_type_error(&_5$$3, "values", "array");
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&values, &_5$$3);
			ZEPHIR_CALL_METHOD_CACHED(&_6$$3, this_ptr, "checkNonObject", &_zephir_call_cache[1], &values, attribute, &item, &index);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&_6$$3) != IS_ARRAY)) {
				zephir_throw_variable_type_error(&_6$$3, "values", "array");
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&values, &_6$$3);
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 == order) {
		ZVAL_LONG(&_7$$4, flags);
		ZEPHIR_OBSERVE_IF_UNDEF(&values);
		ZEPHIR_MAKE_REF(&values);
		ZEPHIR_CALL_FUNCTION(NULL, "asort", NULL, 15, &values, &_7$$4);
		ZEPHIR_UNREF(&values);
		zephir_check_call_status();
	} else {
		ZVAL_LONG(&_8$$5, flags);
		ZEPHIR_OBSERVE_IF_UNDEF(&values);
		ZEPHIR_MAKE_REF(&values);
		ZEPHIR_CALL_FUNCTION(NULL, "arsort", NULL, 14, &values, &_8$$5);
		ZEPHIR_UNREF(&values);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&sorted);
	array_init(&sorted);
	ZEPHIR_INIT_VAR(&_9);
	zephir_array_keys(&_9, &values);
	ZEPHIR_INIT_NVAR(&_10);
	_11 = zephir_foreach_init(&_10, &_9, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_13 = zephir_foreach_cursor_at(&_10, _11, 0);
	while (1) {
		_12 = zephir_foreach_next(&_10, &_13, 0, NULL);
		if (!_12) {
			break;
		}
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_DEREF(&index, _12);
			ZEPHIR_OBS_NVAR(&_14$$6);
			zephir_array_fetch(&_14$$6, &collection, &index, PH_NOISY, "phalcon/Support/Helper/Arr/Order.zep", 58);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&sorted, &_14$$6, PH_SEPARATE, "phalcon/Support/Helper/Arr/Order.zep", 58);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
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
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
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
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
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
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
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
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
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

