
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
#include "kernel/iterator.h"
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
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _5$$3;
	HashPosition _3$$3;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval className_zv, cache, protectedProperties, reflection, reflectionProperties, reflectionProperty, _8, _1$$3, _2$$3, *_4$$3, _6$$4, _7$$4;
	zend_string *className = NULL;

	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&protectedProperties);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&reflectionProperties);
	ZVAL_UNDEF(&reflectionProperty);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(className)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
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
		ZEPHIR_RESOLVE_METHOD_CACHED(&reflection, "getProperties", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_1$$3);
		zephir_get_class_constant(&_1$$3, zephir_fetch_class_str_ex(SL("ReflectionProperty"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("IS_PROTECTED"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&reflectionProperties, &reflection, "getProperties", &_zephir_call_cache[1], &_1$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_2$$3);
		_3$$3 = zephir_foreach_init(&_2$$3, &reflectionProperties, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5$$3 = zephir_foreach_cursor_at(&_2$$3, _3$$3, 0);
		while (1) {
			_4$$3 = zephir_foreach_next(&_2$$3, &_5$$3, 0, NULL);
			if (!_4$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&reflectionProperty);
			ZVAL_COPY_DEREF(&reflectionProperty, _4$$3);
				ZEPHIR_CALL_METHOD_CACHED(&_6$$4, &reflectionProperty, "isStatic", &_zephir_call_cache[2]);
				zephir_check_call_status();
				if (zephir_is_true(&_6$$4)) {
					continue;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_7$$4, &reflectionProperty, "getName", &_zephir_call_cache[3]);
				zephir_check_call_status();
				zephir_array_update_zval(&protectedProperties, &_7$$4, &reflectionProperty, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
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
	zephir_memory_observe(&_8);
	zephir_array_fetch(&_8, &cache, &className_zv, PH_NOISY, "phalcon/Mvc/Model/Hydration/GetProtectedProperties.zep", 67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_8);
}

void zephir_init_static_properties_Phalcon_Mvc_Model_Hydration_GetProtectedProperties()
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
		ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(phalcon_mvc_model_hydration_getprotectedproperties_ce, phalcon_mvc_model_hydration_getprotectedproperties_ce, SL("protectedPropertiesCache"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

