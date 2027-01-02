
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
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/exception.h"
#include "kernel/object.h"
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
 * Instead of permanently delete a record it marks the record as deleted
 * changing the value of a flag column
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Behavior_SoftDelete)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc\\Model\\Behavior, SoftDelete, phalcon, mvc_model_behavior_softdelete, phalcon_mvc_model_behavior_ce, phalcon_mvc_model_behavior_softdelete_method_entry, 0);

	return SUCCESS;
}

/**
 * Listens for notifications from the models manager
 *
 * @phpstan-return mixed
 */
PHP_METHOD(Phalcon_Mvc_Model_Behavior_SoftDelete, notify)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zephir_foreach_cursor _9$$7;
	HashPosition _7$$7;
	zend_bool _0, _1, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval type_zv, *model, model_sub, options, value, field, updateModel, message, modelsManager, metaData, _2, _3, _4, _10, _12, _13, _5$$7, _6$$7, *_8$$7, _14$$9, _15$$9;
	zend_string *type = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&type_zv);
	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&updateModel);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&modelsManager);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_5$$7);
	ZVAL_UNDEF(&_6$$7);
	ZVAL_UNDEF(&_14$$9);
	ZVAL_UNDEF(&_15$$9);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(type)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	model = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&type_zv);
	ZVAL_STR_COPY(&type_zv, type);
	if (!ZEPHIR_IS_STRING_IDENTICAL(&type_zv, "beforeDelete")) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CALL_METHOD_CACHED(&options, this_ptr, "getOptions", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&value);
	_0 = zephir_array_isset_key_fetch(&value, &options, ZEPHIR_INTERNED(_zephir_interned[0], "value"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_model_behavior_exceptions_missingrequiredoption_ce, "value", "phalcon/Mvc/Model/Behavior/SoftDelete.zep", 44);
		return;
	}
	zephir_memory_observe(&field);
	_1 = zephir_array_isset_key_fetch(&field, &options, ZEPHIR_INTERNED(_zephir_interned[1], "field"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_mvc_model_behavior_exceptions_missingrequiredoption_ce, "field", "phalcon/Mvc/Model/Behavior/SoftDelete.zep", 51);
		return;
	}
	ZVAL_BOOL(&_2, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, model, "skipOperation", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, model, "readAttribute", &_zephir_call_cache[2], &field);
	zephir_check_call_status();
	if (ZEPHIR_IS_IDENTICAL(&_3, &value)) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CALL_METHOD_CACHED(&modelsManager, model, "getModelsManager", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&updateModel);
	if (zephir_clone(&updateModel, model) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &updateModel, "writeAttribute", &_zephir_call_cache[4], &field, &value);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_4, &updateModel, "save", &_zephir_call_cache[5]);
	zephir_check_call_status();
	if (!(zephir_is_true(&_4))) {
		ZEPHIR_CALL_METHOD_CACHED(&_5$$7, &updateModel, "getMessages", &_zephir_call_cache[6]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_6$$7);
		_7$$7 = zephir_foreach_init(&_6$$7, &_5$$7, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_9$$7 = zephir_foreach_cursor_at(&_6$$7, _7$$7, 0);
		while (1) {
			_8$$7 = zephir_foreach_next(&_6$$7, &_9$$7, 0, NULL);
			if (!_8$$7) {
				break;
			}
			ZEPHIR_INIT_NVAR(&message);
			ZVAL_COPY_DEREF(&message, _8$$7);
				ZEPHIR_CALL_METHOD_CACHED(NULL, model, "appendMessage", &_zephir_call_cache[7], &message);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_6$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, model, "writeAttribute", &_zephir_call_cache[8], &field, &value);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_10, &modelsManager, "isKeepingSnapshots", &_zephir_call_cache[9], model);
	zephir_check_call_status();
	_11 = zephir_is_true(&_10);
	if (_11) {
		ZEPHIR_INIT_VAR(&_13);
		ZVAL_STRING(&_13, "orm.update_snapshot_on_save");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_12, phalcon_support_settings_ce, "get", &_zephir_call_cache[10], &_13);
		zephir_check_call_status();
		_11 = zephir_is_true(&_12);
	}
	if (_11) {
		ZEPHIR_CALL_METHOD_CACHED(&metaData, model, "getModelsMetaData", &_zephir_call_cache[11]);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(model, "setSnapshotData", &_zephir_call_cache[12]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_14$$9, &updateModel, "getSnapshotData", &_zephir_call_cache[13]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, model, "setSnapshotData", &_zephir_call_cache[12], &_14$$9);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(model, "setOldSnapshotData", &_zephir_call_cache[14]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_15$$9, &updateModel, "getOldSnapshotData", &_zephir_call_cache[15]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, model, "setOldSnapshotData", &_zephir_call_cache[14], &_15$$9);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

