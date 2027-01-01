
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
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
 * Allows to manipulate the annotations reflection in an OO manner
 *
 *```php
 * use Phalcon\Annotations\Reader;
 * use Phalcon\Annotations\Reflection;
 *
 * // Parse the annotations in a class
 * $reader = new Reader();
 * $parsing = $reader->parse("MyComponent");
 *
 * // Create the reflection
 * $reflection = new Reflection($parsing);
 *
 * // Get the annotations in the class docblock
 * $classAnnotations = $reflection->getClassAnnotations();
 *```
 *
 * @phpstan-import-type annotations_collection_map from AnnotationsTypes
 * @phpstan-import-type annotations_reflection_data from AnnotationsTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Annotations_Reflection)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Annotations, Reflection, phalcon, annotations_reflection, phalcon_annotations_reflection_method_entry, 0);

	/**
	 * @var Collection|null
	 */
	zend_declare_property_null(phalcon_annotations_reflection_ce, SL("classAnnotations"), ZEND_ACC_PROTECTED);
	/**
	 * @var array
	 *
	 * @phpstan-var annotations_collection_map
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_reflection_ce, SL("constantAnnotations"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @var array
	 *
	 * @phpstan-var annotations_collection_map
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_reflection_ce, SL("propertyAnnotations"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @var array
	 *
	 * @phpstan-var annotations_collection_map
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_reflection_ce, SL("methodAnnotations"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @var array
	 *
	 * @phpstan-var annotations_reflection_data
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_reflection_ce, SL("reflectionData"), &_zc0, ZEND_ACC_PROTECTED);
	}

	return SUCCESS;
}

/**
 * @phpstan-param annotations_reflection_data $reflectionData
 */
PHP_METHOD(Phalcon_Annotations_Reflection, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *reflectionData_param = NULL;
	zval reflectionData;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionData);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(reflectionData, reflectionData_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &reflectionData_param);
	if (!reflectionData_param) {
		ZEPHIR_INIT_VAR(&reflectionData);
		array_init(&reflectionData);
	} else {
		zephir_get_arrval(&reflectionData, reflectionData_param);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reflectionData"), 427, &reflectionData);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns the annotations found in the class docblock
 *
 * @return Collection|null
 */
PHP_METHOD(Phalcon_Annotations_Reflection, getClassAnnotations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _2$$3;
	zval reflectionClass, _0, _1$$3, _3$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionClass);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "classAnnotations"), 428, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		zephir_memory_observe(&reflectionClass);
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "reflectionData"), 427, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2$$3 = zephir_array_isset_key_fetch(&reflectionClass, &_1$$3, ZEPHIR_INTERNED(_zephir_interned[2], "class"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$3) {
			ZEPHIR_INIT_VAR(&_3$$4);
			object_init_ex(&_3$$4, phalcon_annotations_collection_ce);
			zephir_constructor_start(&_3$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[0], &reflectionClass);
			zephir_check_call_status();
			zephir_constructor_finish(&_3$$4);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "classAnnotations"), 428, &_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_MM_MEMBER(getThis(), "classAnnotations");
}

/**
 * Returns the annotations found in the constants' docblocks
 *
 * @return Collection[]
 *
 * @phpstan-return annotations_collection_map
 */
PHP_METHOD(Phalcon_Annotations_Reflection, getConstantsAnnotations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _7$$4;
	HashPosition _4$$4;
	zend_bool _1, _2$$3;
	zval reflectionConstants, constant, reflectionConstant, _0, _3$$4, *_5$$4, _6$$4, _8$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionConstants);
	ZVAL_UNDEF(&constant);
	ZVAL_UNDEF(&reflectionConstant);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	zephir_memory_observe(&reflectionConstants);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reflectionData"), 427, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_key_fetch(&reflectionConstants, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "constants"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		_2$$3 = Z_TYPE_P(&reflectionConstants) == IS_ARRAY;
		if (_2$$3) {
			_2$$3 = !(ZEPHIR_IS_EMPTY(&reflectionConstants));
		}
		if (_2$$3) {
			ZEPHIR_INIT_NVAR(&_3$$4);
			_4$$4 = zephir_foreach_init(&_3$$4, &reflectionConstants, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$4 = zephir_foreach_cursor_at(&_3$$4, _4$$4, 0);
			while (1) {
				_5$$4 = zephir_foreach_next(&_3$$4, &_7$$4, 0, &_6$$4);
				if (!_5$$4) {
					break;
				}
				ZEPHIR_INIT_NVAR(&reflectionConstant);
				ZVAL_COPY_DEREF(&reflectionConstant, _5$$4);
				ZEPHIR_INIT_NVAR(&constant);
				ZVAL_COPY_VALUE(&constant, &_6$$4);
					ZEPHIR_INIT_NVAR(&_8$$5);
					object_init_ex(&_8$$5, phalcon_annotations_collection_ce);
					zephir_constructor_start(&_8$$5);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$5, "__construct", &_zephir_call_cache[0], &reflectionConstant);
					zephir_check_call_status();
					zephir_constructor_finish(&_8$$5);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "constantAnnotations"), 429, &constant, &_8$$5);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "constantAnnotations", IS_ARRAY);
}

/**
 * Returns the annotations found in the properties' docblocks
 *
 * @return Collection[]
 *
 * @phpstan-return annotations_collection_map
 */
PHP_METHOD(Phalcon_Annotations_Reflection, getPropertiesAnnotations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _7$$4;
	HashPosition _4$$4;
	zend_bool _1, _2$$3;
	zval reflectionProperties, property, reflectionProperty, _0, _3$$4, *_5$$4, _6$$4, _8$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionProperties);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&reflectionProperty);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	zephir_memory_observe(&reflectionProperties);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reflectionData"), 427, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_key_fetch(&reflectionProperties, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "properties"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		_2$$3 = Z_TYPE_P(&reflectionProperties) == IS_ARRAY;
		if (_2$$3) {
			_2$$3 = !(ZEPHIR_IS_EMPTY(&reflectionProperties));
		}
		if (_2$$3) {
			ZEPHIR_INIT_NVAR(&_3$$4);
			_4$$4 = zephir_foreach_init(&_3$$4, &reflectionProperties, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$4 = zephir_foreach_cursor_at(&_3$$4, _4$$4, 0);
			while (1) {
				_5$$4 = zephir_foreach_next(&_3$$4, &_7$$4, 0, &_6$$4);
				if (!_5$$4) {
					break;
				}
				ZEPHIR_INIT_NVAR(&reflectionProperty);
				ZVAL_COPY_DEREF(&reflectionProperty, _5$$4);
				ZEPHIR_INIT_NVAR(&property);
				ZVAL_COPY_VALUE(&property, &_6$$4);
					ZEPHIR_INIT_NVAR(&_8$$5);
					object_init_ex(&_8$$5, phalcon_annotations_collection_ce);
					zephir_constructor_start(&_8$$5);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$5, "__construct", &_zephir_call_cache[0], &reflectionProperty);
					zephir_check_call_status();
					zephir_constructor_finish(&_8$$5);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "propertyAnnotations"), 430, &property, &_8$$5);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "propertyAnnotations", IS_ARRAY);
}

/**
 * Returns the annotations found in the methods' docblocks
 *
 * @return Collection[]
 *
 * @phpstan-return annotations_collection_map
 */
PHP_METHOD(Phalcon_Annotations_Reflection, getMethodsAnnotations)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _7$$4;
	HashPosition _4$$4;
	zend_bool _1, _2$$3;
	zval reflectionMethods, methodName, reflectionMethod, _0, _3$$4, *_5$$4, _6$$4, _8$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionMethods);
	ZVAL_UNDEF(&methodName);
	ZVAL_UNDEF(&reflectionMethod);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	zephir_memory_observe(&reflectionMethods);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "reflectionData"), 427, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_key_fetch(&reflectionMethods, &_0, ZEPHIR_INTERNED(_zephir_interned[1], "methods"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		_2$$3 = Z_TYPE_P(&reflectionMethods) == IS_ARRAY;
		if (_2$$3) {
			_2$$3 = !(ZEPHIR_IS_EMPTY(&reflectionMethods));
		}
		if (_2$$3) {
			ZEPHIR_INIT_NVAR(&_3$$4);
			_4$$4 = zephir_foreach_init(&_3$$4, &reflectionMethods, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$4 = zephir_foreach_cursor_at(&_3$$4, _4$$4, 0);
			while (1) {
				_5$$4 = zephir_foreach_next(&_3$$4, &_7$$4, 0, &_6$$4);
				if (!_5$$4) {
					break;
				}
				ZEPHIR_INIT_NVAR(&reflectionMethod);
				ZVAL_COPY_DEREF(&reflectionMethod, _5$$4);
				ZEPHIR_INIT_NVAR(&methodName);
				ZVAL_COPY_VALUE(&methodName, &_6$$4);
					ZEPHIR_INIT_NVAR(&_8$$5);
					object_init_ex(&_8$$5, phalcon_annotations_collection_ce);
					zephir_constructor_start(&_8$$5);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$5, "__construct", &_zephir_call_cache[0], &reflectionMethod);
					zephir_check_call_status();
					zephir_constructor_finish(&_8$$5);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "methodAnnotations"), 431, &methodName, &_8$$5);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "methodAnnotations", IS_ARRAY);
}

/**
 * Returns the raw parsing intermediate definitions used to construct the
 * reflection
 *
 * @return array
 *
 * @phpstan-return annotations_reflection_data
 */
PHP_METHOD(Phalcon_Annotations_Reflection, getReflectionData)
{

	RETURN_MEMBER_TYPED(getThis(), "reflectionData", IS_ARRAY);
}

