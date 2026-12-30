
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
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
#include "kernel/object.h"
#include "kernel/string.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Parses PHP attributes returning an array with the found annotations
 *
 * The array has the same shape as the one of Phalcon\Annotations\Reader, so
 * the adapters, Reflection, Collection and Annotation do not know which
 * reader made it.
 *
 * PHP resolves the value of an attribute argument, so there is no parse tree
 * to walk. Each value goes in a node of the type Annotation::T_RESOLVED,
 * which Annotation::getExpression() gives back without a change.
 *
 * @phpstan-import-type annotations_arguments from AnnotationsTypes
 * @phpstan-import-type annotations_node_list from AnnotationsTypes
 * @phpstan-import-type annotations_reflection_data from AnnotationsTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Annotations_AttributesReader)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Annotations, AttributesReader, phalcon, annotations_attributesreader, phalcon_annotations_attributesreader_method_entry, 0);

	/**
	 * An attribute of this namespace gets the short name, so that `#[Column]`
	 * and `@Column` give the same name. Every other attribute keeps the full
	 * class name, so that an attribute of another library cannot take the
	 * place of a Phalcon one.
	 *
	 * @var string
	 */
	zephir_declare_class_constant_string(phalcon_annotations_attributesreader_ce, SL("PHALCON_NAMESPACE"), "Phalcon\\Annotations\\");

	zend_class_implements(phalcon_annotations_attributesreader_ce, 1, phalcon_annotations_readerinterface_ce);
	return SUCCESS;
}

/**
 * Reads attributes from the class, its constants, properties and methods
 *
 * @phpstan-param class-string $className
 *
 * @phpstan-return annotations_reflection_data
 */
PHP_METHOD(Phalcon_Annotations_AttributesReader, parse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[34];
	zephir_foreach_cursor _6, _13, _20;
	HashPosition _4, _11, _18;
	zval annotations;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, line = 0;
	zval className_zv, reflection, file, classAttributes, constant, constants, constantAttributes, annotationsConstants, property, properties, propertyAttributes, annotationsProperties, method, methods, methodAttributes, annotationsMethods, methodFile, _0, _1, _2, _3, *_5, _10, *_12, _17, *_19, _7$$5, _8$$5, _9$$6, _14$$8, _15$$8, _16$$9, _21$$11, _22$$11, _23$$11, _24$$13;
	zend_string *className = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&file);
	ZVAL_UNDEF(&classAttributes);
	ZVAL_UNDEF(&constant);
	ZVAL_UNDEF(&constants);
	ZVAL_UNDEF(&constantAttributes);
	ZVAL_UNDEF(&annotationsConstants);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&properties);
	ZVAL_UNDEF(&propertyAttributes);
	ZVAL_UNDEF(&annotationsProperties);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&methods);
	ZVAL_UNDEF(&methodAttributes);
	ZVAL_UNDEF(&annotationsMethods);
	ZVAL_UNDEF(&methodFile);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_21$$11);
	ZVAL_UNDEF(&_22$$11);
	ZVAL_UNDEF(&_23$$11);
	ZVAL_UNDEF(&_24$$13);
	ZVAL_UNDEF(&annotations);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[17];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(className)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 34, __func__);
	zephir_memory_observe(&className_zv);
	ZVAL_STR_COPY(&className_zv, className);
	ZEPHIR_INIT_VAR(&annotations);
	array_init(&annotations);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zephir_get_internal_ce(SL("reflectionclass")));
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &className_zv);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&reflection, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&file, &reflection, "getFileName", &_zephir_call_cache[1]);
	zephir_check_call_status();
	if (Z_TYPE_P(&file) != IS_STRING) {
		ZEPHIR_INIT_NVAR(&file);
		ZVAL_STRING(&file, "eval code");
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &reflection, "getStartLine", &_zephir_call_cache[2]);
	zephir_check_call_status();
	line = zephir_get_intval(&_1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &reflection, "getAttributes", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZVAL_LONG(&_3, line);
	ZEPHIR_CALL_METHOD_CACHED(&classAttributes, this_ptr, "buildNodes", &_zephir_call_cache[4], &_2, &file, &_3);
	zephir_check_call_status();
	if (!(ZEPHIR_IS_EMPTY(&classAttributes))) {
		zephir_array_update_key(&annotations, ZEPHIR_INTERNED(_zephir_interned[0], "class"), &classAttributes, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&constants, &reflection, "getReflectionConstants", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&annotationsConstants);
	array_init(&annotationsConstants);
	ZEPHIR_INIT_NVAR(&_0);
	_4 = zephir_foreach_init(&_0, &constants, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_0, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_0, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&constant);
		ZVAL_COPY_DEREF(&constant, _5);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$5, &constant, "getAttributes", &_zephir_call_cache[6]);
			zephir_check_call_status();
			ZVAL_LONG(&_8$$5, 1);
			ZEPHIR_CALL_METHOD_CACHED(&constantAttributes, this_ptr, "buildNodes", &_zephir_call_cache[7], &_7$$5, &file, &_8$$5);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&constantAttributes))) {
				ZEPHIR_CALL_METHOD_CACHED(&_9$$6, &constant, "getName", &_zephir_call_cache[8]);
				zephir_check_call_status();
				zephir_array_update_zval(&annotationsConstants, &_9$$6, &constantAttributes, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(ZEPHIR_IS_EMPTY(&annotationsConstants))) {
		zephir_array_update_key(&annotations, ZEPHIR_INTERNED(_zephir_interned[1], "constants"), &annotationsConstants, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&properties, &reflection, "getProperties", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&annotationsProperties);
	array_init(&annotationsProperties);
	ZEPHIR_INIT_NVAR(&_10);
	_11 = zephir_foreach_init(&_10, &properties, 0);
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
		ZEPHIR_INIT_NVAR(&property);
		ZVAL_COPY_DEREF(&property, _12);
			ZEPHIR_CALL_METHOD_CACHED(&_14$$8, &property, "getAttributes", &_zephir_call_cache[10]);
			zephir_check_call_status();
			ZVAL_LONG(&_15$$8, 1);
			ZEPHIR_CALL_METHOD_CACHED(&propertyAttributes, this_ptr, "buildNodes", &_zephir_call_cache[11], &_14$$8, &file, &_15$$8);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&propertyAttributes))) {
				ZEPHIR_OBS_NVAR(&_16$$9);
				zephir_read_property_cached(&_16$$9, &property, ZEPHIR_INTERNED(_zephir_interned[2], "name"), 0, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&annotationsProperties, &_16$$9, &propertyAttributes, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(ZEPHIR_IS_EMPTY(&annotationsProperties))) {
		zephir_array_update_key(&annotations, ZEPHIR_INTERNED(_zephir_interned[3], "properties"), &annotationsProperties, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&methods, &reflection, "getMethods", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&annotationsMethods);
	array_init(&annotationsMethods);
	ZEPHIR_INIT_NVAR(&_17);
	_18 = zephir_foreach_init(&_17, &methods, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_20 = zephir_foreach_cursor_at(&_17, _18, 0);
	while (1) {
		_19 = zephir_foreach_next(&_17, &_20, 0, NULL);
		if (!_19) {
			break;
		}
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_DEREF(&method, _19);
			ZEPHIR_CALL_METHOD_CACHED(&methodFile, &method, "getFileName", &_zephir_call_cache[13]);
			zephir_check_call_status();
			if (Z_TYPE_P(&methodFile) != IS_STRING) {
				ZEPHIR_INIT_NVAR(&methodFile);
				ZVAL_STRING(&methodFile, "eval code");
			}
			ZEPHIR_CALL_METHOD_CACHED(&_21$$11, &method, "getAttributes", &_zephir_call_cache[14]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_22$$11, &method, "getStartLine", &_zephir_call_cache[15]);
			zephir_check_call_status();
			ZVAL_LONG(&_23$$11, zephir_get_intval(&_22$$11));
			ZEPHIR_CALL_METHOD_CACHED(&methodAttributes, this_ptr, "buildNodes", &_zephir_call_cache[16], &_21$$11, &methodFile, &_23$$11);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&methodAttributes))) {
				ZEPHIR_OBS_NVAR(&_24$$13);
				zephir_read_property_cached(&_24$$13, &method, ZEPHIR_INTERNED(_zephir_interned[2], "name"), 0, PH_NOISY_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&annotationsMethods, &_24$$13, &methodAttributes, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(ZEPHIR_IS_EMPTY(&annotationsMethods))) {
		zephir_array_update_key(&annotations, ZEPHIR_INTERNED(_zephir_interned[4], "methods"), &annotationsMethods, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&annotations);
}

/**
 * Makes the argument list of one attribute. PHP resolved the values
 * already, so each one goes in a node that Annotation::getExpression()
 * gives back without a change. An integer key is a positional argument
 * and a string key is a named one.
 *
 * @phpstan-param array<array-key, mixed> $attributeArguments
 *
 * @phpstan-return annotations_arguments
 */
PHP_METHOD(Phalcon_Annotations_AttributesReader, buildArguments)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *attributeArguments_param = NULL, key, value, argument, _0, *_2, _3;
	zval attributeArguments, arguments, _5$$3;

	ZVAL_UNDEF(&attributeArguments);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributeArguments, attributeArguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 0, &attributeArguments_param);
	zephir_get_arrval(&attributeArguments, attributeArguments_param);
	ZEPHIR_INIT_VAR(&arguments);
	array_init(&arguments);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &attributeArguments, 0);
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
			ZEPHIR_INIT_NVAR(&argument);
			zephir_create_array(&argument, 1, 0);
			ZEPHIR_INIT_NVAR(&_5$$3);
			zephir_create_array(&_5$$3, 2, 0);
			zephir_array_add_key_long(&_5$$3, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 1000);
			zephir_array_update_key(&_5$$3, ZEPHIR_INTERNED(_zephir_interned[1], "value"), &value, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&argument, ZEPHIR_INTERNED(_zephir_interned[2], "expr"), &_5$$3, PH_COPY | PH_SEPARATE);
			if (Z_TYPE_P(&key) == IS_STRING) {
				zephir_array_update_key(&argument, ZEPHIR_INTERNED(_zephir_interned[3], "name"), &key, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&arguments, &argument, PH_SEPARATE, "phalcon/Annotations/AttributesReader.zep", 188);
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
	RETURN_CTOR(&arguments);
}

/**
 * Makes the node list of one target from its attributes
 *
 * @phpstan-param array<array-key, \ReflectionAttribute<object>> $attributes
 *
 * @phpstan-return annotations_node_list
 */
PHP_METHOD(Phalcon_Annotations_AttributesReader, buildNodes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long line, ZEPHIR_LAST_CALL_STATUS;
	zend_string *file = NULL;
	zval *attributes_param = NULL, file_zv, *line_param = NULL, attribute, name, attributeArguments, node, _0, *_2, _4$$3, _5$$3, _6$$4;
	zval attributes, nodes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&nodes);
	ZVAL_UNDEF(&file_zv);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&attributeArguments);
	ZVAL_UNDEF(&node);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$4);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
		Z_PARAM_STR(file)
		Z_PARAM_LONG(line)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	attributes_param = ZEND_CALL_ARG(execute_data, 1);
	line_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_get_arrval(&attributes, attributes_param);
	zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	ZEPHIR_INIT_VAR(&nodes);
	array_init(&nodes);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &attributes, 0);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _2);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, &attribute, "getName", &_zephir_call_cache[0]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&name, this_ptr, "resolveName", &_zephir_call_cache[1], &_4$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&node);
			zephir_create_array(&node, 4, 0);
			zephir_array_add_key_long(&node, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 300);
			zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[1], "name"), &name, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[2], "file"), &file_zv, PH_COPY | PH_SEPARATE);
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZVAL_LONG(&_5$$3, line);
			zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[3], "line"), &_5$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&attributeArguments, &attribute, "getArguments", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (!(ZEPHIR_IS_EMPTY(&attributeArguments))) {
				ZEPHIR_CALL_METHOD_CACHED(&_6$$4, this_ptr, "buildArguments", &_zephir_call_cache[3], &attributeArguments);
				zephir_check_call_status();
				zephir_array_update_key(&node, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), &_6$$4, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&nodes, &node, PH_SEPARATE, "phalcon/Annotations/AttributesReader.zep", 229);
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
	RETURN_CTOR(&nodes);
}

/**
 * Gives the name that the collection matches on.
 *
 * An attribute of the Phalcon\Annotations namespace gets the short name,
 * so that `#[Column]` and `@Column` give the same name. Every other
 * attribute keeps the full class name, so that an attribute of another
 * library cannot take the place of a Phalcon one.
 *
 * Extend this reader and override this method to give the same short
 * name to the attributes of your own namespace.
 */
PHP_METHOD(Phalcon_Annotations_AttributesReader, resolveName)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, _0;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Phalcon\\Annotations\\");
	if (zephir_start_with(&name_zv, &_0, NULL)) {
		zephir_get_class_ns(return_value, &name_zv, 0);
		RETURN_MM();
	}
	RETURN_MM_STR(zend_string_copy(name));
}

