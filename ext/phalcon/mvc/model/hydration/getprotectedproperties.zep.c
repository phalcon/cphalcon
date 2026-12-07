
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
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/string.h"
#include "kernel/operators.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Hydration_GetProtectedProperties)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model\\Hydration, GetProtectedProperties, phalcon, mvc_model_hydration_getprotectedproperties, phalcon_mvc_model_hydration_getprotectedproperties_method_entry, 0);

	/**
	 * Per-process cache of declared protected model properties as
	 * [class name => [property name => ReflectionProperty]], used during
	 * hydration - see getProtectedProperties()
	 *
	 * @var array
	 *
	 * @phpstan-var array<class-string, array<string, \ReflectionProperty>>
	 */
	zend_declare_property_null(phalcon_mvc_model_hydration_getprotectedproperties_ce, SL("protectedPropertiesCache"), ZEND_ACC_PRIVATE|ZEND_ACC_STATIC);
	return SUCCESS;
}

/**
 * Returns the declared protected properties of a class (including
 * inherited ones) as [property name => ReflectionProperty], cached per
 * class.
 *
 * Hydration\CloneResult is not in the Model class hierarchy. A direct
 * write of a protected property from there falls back to __set(), which
 * invokes a possible setter - or throws for a property without one.
 * Writing through ReflectionProperty stores the raw value instead.
 *
 * @see https://github.com/phalcon/cphalcon/issues/17834
 *
 * @phpstan-param class-string $className
 */
PHP_METHOD(Phalcon_Mvc_Model_Hydration_GetProtectedProperties, getProtectedProperties)
{
	zend_bool _0, _8$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval className_zv, cache, protectedProperties, reflection, reflectionProperties, reflectionProperty, _11, _1$$3, *_2$$3, _3$$3, *_4$$3, _7$$3, _5$$4, _6$$4, _9$$6, _10$$6;
	zend_string *className = NULL;

	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&protectedProperties);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&reflectionProperties);
	ZVAL_UNDEF(&reflectionProperty);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_10$$6);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(className)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_memory_observe(&className_zv);
	ZVAL_STR_COPY(&className_zv, className);
	zephir_memory_observe(&cache);
	zephir_read_static_property_cached(&cache, phalcon_mvc_model_hydration_getprotectedproperties_ce, phalcon_mvc_model_hydration_getprotectedproperties_ce, SL("protectedPropertiesCache"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_array_isset_value(&cache, &className_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_INIT_VAR(&protectedProperties);
		array_init(&protectedProperties);
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, zephir_get_internal_ce(SL("reflectionclass")));
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &className_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		ZEPHIR_CPY_WRT(&reflection, &_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
		zephir_get_class_constant(&_1$$3, zephir_fetch_class_str_ex(SL("ReflectionProperty"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("IS_PROTECTED"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&reflectionProperties, &reflection, "getProperties", &_zephir_call_cache[1], &_1$$3);
		zephir_check_call_status();
		if (Z_TYPE_P(&reflectionProperties) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_3$$3);
			zephir_string_to_char_array(&_3$$3, &reflectionProperties);
			_2$$3 = &_3$$3;
		} else {
			_2$$3 = &reflectionProperties;
		}
		zephir_is_iterable(_2$$3, 0, "phalcon/Mvc/Model/Hydration/GetProtectedProperties.zep", 63);
		if (Z_TYPE_P(_2$$3) == IS_ARRAY) {
			ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_2$$3), _4$$3)
			{
				ZEPHIR_INIT_NVAR(&reflectionProperty);
				ZVAL_COPY(&reflectionProperty, _4$$3);
				ZEPHIR_CALL_METHOD_CACHED(&_5$$4, &reflectionProperty, "isStatic", &_zephir_call_cache[2]);
				zephir_check_call_status();
				if (zephir_is_true(&_5$$4)) {
					continue;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_6$$4, &reflectionProperty, "getName", &_zephir_call_cache[3]);
				zephir_check_call_status();
				zephir_array_update_zval(&protectedProperties, &_6$$4, &reflectionProperty, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} ZEND_HASH_FOREACH_END();
		} else {
			ZEPHIR_CALL_METHOD_CACHED(NULL, _2$$3, "rewind", &_zephir_call_cache[4]);
			zephir_check_call_status();
			_8$$3 = 1;
			while (1) {
				if (_8$$3) {
					_8$$3 = 0;
				} else {
					ZEPHIR_CALL_METHOD_CACHED(NULL, _2$$3, "next", &_zephir_call_cache[5]);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(&_7$$3, _2$$3, "valid", &_zephir_call_cache[6]);
				zephir_check_call_status();
				if (!zend_is_true(&_7$$3)) {
					break;
				}
				ZEPHIR_CALL_METHOD_CACHED(&reflectionProperty, _2$$3, "current", &_zephir_call_cache[7]);
				zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&_9$$6, &reflectionProperty, "isStatic", &_zephir_call_cache[8]);
					zephir_check_call_status();
					if (zephir_is_true(&_9$$6)) {
						continue;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_10$$6, &reflectionProperty, "getName", &_zephir_call_cache[9]);
					zephir_check_call_status();
					zephir_array_update_zval(&protectedProperties, &_10$$6, &reflectionProperty, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
		}
		zephir_array_update_zval(&cache, &className_zv, &protectedProperties, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_static_property_cached(phalcon_mvc_model_hydration_getprotectedproperties_ce, phalcon_mvc_model_hydration_getprotectedproperties_ce, SL("protectedPropertiesCache"), &_zephir_sprop_cache[1], &cache);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_11);
	zephir_array_fetch(&_11, &cache, &className_zv, PH_NOISY, "phalcon/Mvc/Model/Hydration/GetProtectedProperties.zep", 67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_11);
}

void zephir_init_static_properties_Phalcon_Mvc_Model_Hydration_GetProtectedProperties()
{
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(phalcon_mvc_model_hydration_getprotectedproperties_ce, phalcon_mvc_model_hydration_getprotectedproperties_ce, SL("protectedPropertiesCache"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

