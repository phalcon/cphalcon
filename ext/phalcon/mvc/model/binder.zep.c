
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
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
 * This is a class for binding models into params for handler
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Binder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model, Binder, phalcon, mvc_model_binder, phalcon_mvc_model_binder_method_entry, 0);

	/**
	 * Array for storing active bound models
	 *
	 * @phpstan-var array<array-key, ModelInterface>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_binder_ce, SL("boundModels"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Cache object used for caching parameters for model binding
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_binder_ce, SL("cache"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Cache\\Adapter\\AdapterInterface"));
	}

	/**
	 * Internal cache for caching parameters for model binding during request
	 *
	 * @phpstan-var array<string, array<array-key, string>>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_binder_ce, SL("internalCache"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Array for original values
	 *
	 * @phpstan-var array<array-key, mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_binder_ce, SL("originalValues"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_mvc_model_binder_ce, 1, phalcon_mvc_model_binderinterface_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\Model\Binder constructor
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, __construct)
{
	zval *cache = NULL, cache_sub, __$null;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cache_sub);
	ZVAL_NULL(&__$null);
	ZEND_TLS zend_string *_zephir_interned[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(cache, phalcon_cache_adapter_adapterinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &cache);
	if (!cache) {
		cache = &cache_sub;
		cache = &__$null;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cache"), 1042, cache);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Bind models into params in proper handler
 *
 * @phpstan-param array<array-key, mixed> $params
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, bindToHandler)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zephir_foreach_cursor _8$$4;
	HashPosition _5$$4;
	zend_bool _1, _9$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *cacheKey = NULL, *methodName = NULL;
	zval params;
	zval *handler, handler_sub, *params_param = NULL, cacheKey_zv, methodName_zv, paramKey, className, boundModel, paramsCache, paramValue, _0, _3, _2$$3, _4$$4, *_6$$4, _7$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&cacheKey_zv);
	ZVAL_UNDEF(&methodName_zv);
	ZVAL_UNDEF(&paramKey);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&boundModel);
	ZVAL_UNDEF(&paramsCache);
	ZVAL_UNDEF(&paramValue);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&params);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_OBJECT(handler)
		ZEPHIR_Z_PARAM_ARRAY(params, params_param)
		Z_PARAM_STR(cacheKey)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(methodName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	handler = ZEND_CALL_ARG(execute_data, 1);
	params_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&params, params_param);
	zephir_memory_observe(&cacheKey_zv);
	ZVAL_STR_COPY(&cacheKey_zv, cacheKey);
	if (!methodName) {
		ZVAL_NULL(&methodName_zv);
	} else {
		zephir_memory_observe(&methodName_zv);
	ZVAL_STR_COPY(&methodName_zv, methodName);
	}
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "originalValues"), 1043, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = !((zephir_is_instance_of(handler, SL("Closure"))));
	if (_1) {
		_1 = Z_TYPE_P(&methodName_zv) == IS_NULL;
	}
	if (UNEXPECTED(_1)) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_model_exceptions_missingmethodname_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Mvc/Model/Binder.zep", 81);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	array_init(&_3);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "boundModels"), 1044, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&paramsCache, this_ptr, "getParamsFromCache", &_zephir_call_cache[1], &cacheKey_zv);
	zephir_check_call_status();
	if (Z_TYPE_P(&paramsCache) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&_4$$4);
		_5$$4 = zephir_foreach_init(&_4$$4, &paramsCache, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$4 = zephir_foreach_cursor_at(&_4$$4, _5$$4, 0);
		while (1) {
			_6$$4 = zephir_foreach_next(&_4$$4, &_8$$4, 0, &_7$$4);
			if (!_6$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&className);
			ZVAL_COPY_DEREF(&className, _6$$4);
			ZEPHIR_INIT_NVAR(&paramKey);
			ZVAL_COPY_VALUE(&paramKey, &_7$$4);
				_9$$5 = zephir_array_key_exists(&params, &paramKey);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_9$$5)) {
					continue;
				}
				ZEPHIR_OBS_NVAR(&paramValue);
				zephir_array_fetch(&paramValue, &params, &paramKey, PH_NOISY, "phalcon/Mvc/Model/Binder.zep", 93);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&boundModel, this_ptr, "findBoundModel", &_zephir_call_cache[2], &paramValue, &className);
				zephir_check_call_status();
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "originalValues"), 1043, &paramKey, &paramValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&params, &paramKey, &boundModel, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "boundModels"), 1044, &paramKey, &boundModel);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_4$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&params);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getParamsFromReflection", &_zephir_call_cache[3], handler, &params, &cacheKey_zv, &methodName_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Return the active bound models
 *
 * @return array
 *
 * @phpstan-return array<array-key, ModelInterface>
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, getBoundModels)
{

	RETURN_MEMBER_TYPED(getThis(), "boundModels", IS_ARRAY);
}

/**
 * Sets cache instance
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, getCache)
{

	RETURN_MEMBER(getThis(), "cache");
}

/**
 * Return the array for original values
 *
 * @return array
 *
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, getOriginalValues)
{

	RETURN_MEMBER_TYPED(getThis(), "originalValues", IS_ARRAY);
}

/**
 * Gets cache instance
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, setCache)
{
	zval *cache, cache_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cache_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(cache, phalcon_cache_adapter_adapterinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &cache);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cache"), 1042, cache);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Find the model by param value.
 *
 * A text is the value of the primary key. It can come from the URL, so it
 * is never a condition. To use a condition, the parameter must be an array
 * with the parameters of `findFirst()`.
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, findBoundModel)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zval _10, _12;
	zend_class_entry *_3, *_9, *_1$$4;
	zend_bool _0, _4, _6, _8$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *className = NULL;
	zval *paramValue, paramValue_sub, className_zv, columnMap, metaData, model, numericTypes, primaryKey, primaryKeys, renamedKey, _2, _7, _11, _5$$5;

	ZVAL_UNDEF(&paramValue_sub);
	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&numericTypes);
	ZVAL_UNDEF(&primaryKey);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&renamedKey);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_12);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(paramValue)
		Z_PARAM_STR(className)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	paramValue = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&className_zv);
	ZVAL_STR_COPY(&className_zv, className);
	if (Z_TYPE_P(paramValue) == IS_NULL) {
		RETURN_MM_NULL();
	}
	_0 = Z_TYPE_P(paramValue) != IS_STRING;
	if (!(_0)) {
		_0 = zephir_is_numeric(paramValue);
	}
	if (_0) {
		_1$$4 = zephir_fetch_class(&className_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_CE_STATIC_THIS_CACHED(_1$$4, getThis(), "findFirst", &_zephir_call_cache[0], paramValue);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_2);
	_3 = zephir_fetch_class(&className_zv);
	if (!_3) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	object_init_ex(&_2, _3);
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(&_2);
	zephir_check_call_status();
	if (zephir_has_constructor(&_2)) {
		zephir_constructor_start(&_2);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2);
	}

	ZEPHIR_CPY_WRT(&model, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_CALL_METHOD_CACHED(&metaData, &model, "getModelsMetaData", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&primaryKeys, &metaData, "getPrimaryKeyAttributes", &_zephir_call_cache[3], &model);
	zephir_check_call_status();
	zephir_memory_observe(&primaryKey);
	_4 = zephir_array_isset_long_fetch(&primaryKey, &primaryKeys, 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_4))) {
		ZEPHIR_INIT_VAR(&_5$$5);
		object_init_ex(&_5$$5, phalcon_mvc_model_query_exceptions_builder_noprimarykey_ce);
		zephir_constructor_start(&_5$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$5, "__construct", &_zephir_call_cache[4]);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$5);
		zephir_throw_exception_debug(&_5$$5, "phalcon/Mvc/Model/Binder.zep", 180);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&numericTypes, &metaData, "getDataTypesNumeric", &_zephir_call_cache[5], &model);
	zephir_check_call_status();
	_6 = zephir_array_isset_value(&numericTypes, &primaryKey);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_7, phalcon_support_settings_ce, "get", &_zephir_call_cache[6], &_2);
	zephir_check_call_status();
	if (zephir_is_true(&_7)) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[7], &model);
		zephir_check_call_status();
		if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
			zephir_memory_observe(&renamedKey);
			_8$$8 = zephir_array_isset_fetch(&renamedKey, &columnMap, &primaryKey, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_8$$8) {
				ZEPHIR_CPY_WRT(&primaryKey, &renamedKey);
			}
		}
	}
	_9 = zephir_fetch_class(&className_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_CE_STATIC_THIS_CACHED(_9, getThis(), "findFirst", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_10);
	zephir_create_array(&_10, 2, 0);
	ZEPHIR_INIT_VAR(&_11);
	ZEPHIR_CONCAT_SVS(&_11, "[", &primaryKey, "] = :APK0:");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), &_11, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_12);
	zephir_create_array(&_12, 1, 0);
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[1], "APK0"), paramValue, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_10, ZEPHIR_INTERNED(_zephir_interned[2], "bind"), &_12, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_CE_STATIC_THIS_CACHED(_9, getThis(), "findFirst", &_zephir_call_cache[8], &_10);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Get params classes from cache by key
 *
 * @phpstan-return array<array-key, string>|null
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, getParamsFromCache)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval cacheKey_zv, cache, internalParams, _0, _2, _4;
	zend_string *cacheKey = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cacheKey_zv);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&internalParams);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(cacheKey)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&cacheKey_zv);
	ZVAL_STR_COPY(&cacheKey_zv, cacheKey);
	zephir_memory_observe(&internalParams);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "internalCache"), 1045, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&internalParams, &_0, &cacheKey_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&internalParams);
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "cache"), 1042, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&cache, &_2);
	_3 = Z_TYPE_P(&cache) == IS_NULL;
	if (!(_3)) {
		ZEPHIR_CALL_METHOD_CACHED(&_4, &cache, "has", &_zephir_call_cache[0], &cacheKey_zv);
		zephir_check_call_status();
		_3 = !zephir_is_true(&_4);
	}
	if (_3) {
		RETURN_MM_NULL();
	}
	ZEPHIR_CALL_METHOD_CACHED(&internalParams, &cache, "get", &_zephir_call_cache[1], &cacheKey_zv);
	zephir_check_call_status();
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "internalCache"), 1045, &cacheKey_zv, &internalParams);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&internalParams);
}

/**
 * Get modified params for handler using reflection
 *
 * @phpstan-param array<array-key, mixed> $params
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Binder, getParamsFromReflection)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[27];
	zend_class_entry *_16$$12;
	zephir_foreach_cursor _6;
	HashPosition _4;
	zend_bool isBaseModel = 0, isComplete, _7$$5, _8$$5, _9$$5, _13$$5, _14$$8, _18$$15;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_12 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *cacheKey = NULL, *methodName = NULL;
	zval params, paramsCache;
	zval *handler, handler_sub, *params_param = NULL, cacheKey_zv, methodName_zv, methodParams, reflection, paramKey, methodParam, className, realClasses, boundModel, cache, handlerClass, reflectionClass, paramsKeys, paramValue, _2, _3, *_5, _0$$3, _1$$4, _10$$5, _11$$5, _15$$8, _17$$14, _19$$16, _20$$18;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&cacheKey_zv);
	ZVAL_UNDEF(&methodName_zv);
	ZVAL_UNDEF(&methodParams);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&paramKey);
	ZVAL_UNDEF(&methodParam);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&realClasses);
	ZVAL_UNDEF(&boundModel);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&handlerClass);
	ZVAL_UNDEF(&reflectionClass);
	ZVAL_UNDEF(&paramsKeys);
	ZVAL_UNDEF(&paramValue);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_17$$14);
	ZVAL_UNDEF(&_19$$16);
	ZVAL_UNDEF(&_20$$18);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&paramsCache);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[14];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT(handler)
		ZEPHIR_Z_PARAM_ARRAY(params, params_param)
		Z_PARAM_STR(cacheKey)
		Z_PARAM_STR(methodName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 27, __func__);
	handler = ZEND_CALL_ARG(execute_data, 1);
	params_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&params, params_param);
	zephir_memory_observe(&cacheKey_zv);
	ZVAL_STR_COPY(&cacheKey_zv, cacheKey);
	zephir_memory_observe(&methodName_zv);
	ZVAL_STR_COPY(&methodName_zv, methodName);
	ZEPHIR_INIT_VAR(&realClasses);
	ZVAL_NULL(&realClasses);
	ZEPHIR_INIT_VAR(&boundModel);
	ZVAL_NULL(&boundModel);
	isComplete = 1;
	ZEPHIR_INIT_VAR(&paramsCache);
	array_init(&paramsCache);
	ZEPHIR_INIT_VAR(&reflection);
	if (Z_TYPE_P(&methodName_zv) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, zephir_get_internal_ce(SL("reflectionmethod")));
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0], handler, &methodName_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		ZEPHIR_CPY_WRT(&reflection, &_0$$3);
		ZEPHIR_INIT_NVAR(&_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&_1$$4);
		object_init_ex(&_1$$4, zephir_get_internal_ce(SL("reflectionfunction")));
		zephir_constructor_start(&_1$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[1], handler);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$4);
		ZEPHIR_CPY_WRT(&reflection, &_1$$4);
		ZEPHIR_INIT_NVAR(&_1$$4);
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cache"), 1042, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&cache, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&methodParams, &reflection, "getParameters", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&paramsKeys);
	zephir_array_keys(&paramsKeys, &params);
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &methodParams, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, &_2);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&methodParam);
		ZVAL_COPY_DEREF(&methodParam, _5);
		ZEPHIR_INIT_NVAR(&paramKey);
		ZVAL_COPY_VALUE(&paramKey, &_2);
			ZEPHIR_CALL_METHOD_CACHED(&reflectionClass, &methodParam, "getType", &_zephir_call_cache[3]);
			zephir_check_call_status();
			_7$$5 = !zephir_is_true(&reflectionClass);
			if (!(_7$$5)) {
				_7$$5 = !((zephir_is_instance_of(&reflectionClass, SL("ReflectionNamedType"))));
			}
			if (_7$$5) {
				continue;
			}
			ZEPHIR_CALL_METHOD_CACHED(&className, &reflectionClass, "getName", &_zephir_call_cache[4]);
			zephir_check_call_status();
			_8$$5 = ZEPHIR_IS_STRING(&className, "Phalcon\\Mvc\\Model");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			isBaseModel = _8$$5;
			_9$$5 = !isBaseModel;
			if (_9$$5) {
				ZEPHIR_INIT_NVAR(&_10$$5);
				ZVAL_STRING(&_10$$5, "Phalcon\\Mvc\\Model");
				ZEPHIR_CALL_FUNCTION(&_11$$5, "is_subclass_of", &_12, 41, &className, &_10$$5);
				zephir_check_call_status();
				_9$$5 = !zephir_is_true(&_11$$5);
			}
			if (_9$$5) {
				continue;
			}
			_13$$5 = zephir_array_isset_value(&params, &paramKey);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_13$$5)) {
				_14$$8 = zephir_array_isset_value(&paramsKeys, &paramKey);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_14$$8)) {
					isComplete = 0;
					continue;
				}
				ZEPHIR_OBS_NVAR(&_15$$8);
				zephir_array_fetch(&_15$$8, &paramsKeys, &paramKey, PH_NOISY, "phalcon/Mvc/Model/Binder.zep", 292);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&paramKey, &_15$$8);
			}
			ZEPHIR_OBS_NVAR(&paramValue);
			zephir_array_fetch(&paramValue, &params, &paramKey, PH_NOISY, "phalcon/Mvc/Model/Binder.zep", 295);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (isBaseModel) {
				if (Z_TYPE_P(&realClasses) == IS_NULL) {
					if (zephir_instance_of_ev(handler, phalcon_mvc_controller_bindmodelinterface_ce)) {
						ZEPHIR_INIT_NVAR(&handlerClass);
						zephir_get_class(&handlerClass, handler, 0);
						_16$$12 = zephir_fetch_class(&handlerClass);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_CE_STATIC_THIS_CACHED(&realClasses, _16$$12, getThis(), "getModelName", &_zephir_call_cache[5]);
						zephir_check_call_status();
					} else if (zephir_instance_of_ev(handler, phalcon_mvc_model_binder_bindableinterface_ce)) {
						ZEPHIR_CALL_METHOD_CACHED(&realClasses, handler, "getModelName", &_zephir_call_cache[6]);
						zephir_check_call_status();
					} else {
						ZEPHIR_INIT_NVAR(&_17$$14);
						object_init_ex(&_17$$14, phalcon_mvc_model_exceptions_handlermustimplementbindable_ce);
						zephir_constructor_start(&_17$$14);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_17$$14, "__construct", &_zephir_call_cache[7]);
						zephir_check_call_status();
						zephir_constructor_finish(&_17$$14);
						zephir_throw_exception_debug(&_17$$14, "phalcon/Mvc/Model/Binder.zep", 305);
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				if (Z_TYPE_P(&realClasses) == IS_ARRAY) {
					ZEPHIR_OBS_NVAR(&className);
					_18$$15 = zephir_array_isset_fetch(&className, &realClasses, &paramKey, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(!(_18$$15))) {
						ZEPHIR_INIT_NVAR(&_19$$16);
						object_init_ex(&_19$$16, phalcon_mvc_model_exceptions_missingmodelclassname_ce);
						zephir_constructor_start(&_19$$16);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_19$$16, "__construct", &_zephir_call_cache[8], &paramKey);
						zephir_check_call_status();
						zephir_constructor_finish(&_19$$16);
						zephir_throw_exception_debug(&_19$$16, "phalcon/Mvc/Model/Binder.zep", 311);
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&boundModel, this_ptr, "findBoundModel", &_zephir_call_cache[9], &paramValue, &className);
					zephir_check_call_status();
				} else if (Z_TYPE_P(&realClasses) == IS_STRING) {
					ZEPHIR_CPY_WRT(&className, &realClasses);
					ZEPHIR_CALL_METHOD_CACHED(&boundModel, this_ptr, "findBoundModel", &_zephir_call_cache[10], &paramValue, &className);
					zephir_check_call_status();
				} else {
					ZEPHIR_INIT_NVAR(&_20$$18);
					object_init_ex(&_20$$18, phalcon_mvc_model_exceptions_invalidgetmodelnamereturn_ce);
					zephir_constructor_start(&_20$$18);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_20$$18, "__construct", &_zephir_call_cache[11]);
					zephir_check_call_status();
					zephir_constructor_finish(&_20$$18);
					zephir_throw_exception_debug(&_20$$18, "phalcon/Mvc/Model/Binder.zep", 319);
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&boundModel, this_ptr, "findBoundModel", &_zephir_call_cache[12], &paramValue, &className);
				zephir_check_call_status();
			}
			zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "originalValues"), 1043, &paramKey, &paramValue);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&params, &paramKey, &boundModel, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "boundModels"), 1044, &paramKey, &boundModel);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&paramsCache, &paramKey, &className, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (isComplete) {
		if (Z_TYPE_P(&cache) != IS_NULL) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &cache, "set", &_zephir_call_cache[13], &cacheKey_zv, &paramsCache);
			zephir_check_call_status();
		}
		zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "internalCache"), 1045, &cacheKey_zv, &paramsCache);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&params);
}

