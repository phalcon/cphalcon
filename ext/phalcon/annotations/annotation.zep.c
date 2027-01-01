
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/iterator.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/exception.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Represents a single annotation in an annotations collection
 *
 * @phpstan-import-type annotations_arguments from AnnotationsTypes
 * @phpstan-import-type annotations_expression from AnnotationsTypes
 * @phpstan-import-type annotations_node from AnnotationsTypes
 * @phpstan-import-type annotations_resolved_arguments from AnnotationsTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Annotations_Annotation)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Annotations, Annotation, phalcon, annotations_annotation, phalcon_annotations_annotation_method_entry, 0);

	/**
	 * Annotation Arguments
	 *
	 * @var array
	 *
	 * @phpstan-var annotations_resolved_arguments
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_annotation_ce, SL("arguments"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * Annotation ExprArguments
	 *
	 * @var array
	 *
	 * @phpstan-var annotations_arguments
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_annotations_annotation_ce, SL("exprArguments"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * Annotation Name
	 *
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_annotations_annotation_ce, SL("name"), ZEND_ACC_PROTECTED);
	/**
	 * Type of an expression node that holds a value that PHP resolved
	 * already. The attributes reader makes these nodes, because
	 * ReflectionAttribute::getArguments() gives the values and not a parse
	 * tree. The value goes to the caller without a change.
	 *
	 * The parser types stop at 309 (PHANNOT_T_ARBITRARY_TEXT). The value is
	 * 1000 and not 310, so that a token added to the grammar later cannot
	 * make two case labels with one value in getExpression().
	 *
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_annotations_annotation_ce, SL("T_RESOLVED"), 1000);

	return SUCCESS;
}

/**
 * Phalcon\Annotations\Annotation constructor
 *
 * @phpstan-param annotations_node $reflectionData
 */
PHP_METHOD(Phalcon_Annotations_Annotation, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _6$$4;
	HashPosition _4$$4;
	zend_bool _0, _2, _8$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *reflectionData_param = NULL, name, exprArguments, argument, resolvedArgument, _1$$3, _3$$4, *_5$$4, _7$$5;
	zval reflectionData, arguments;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&reflectionData);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&exprArguments);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&resolvedArgument);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(reflectionData, reflectionData_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 0, &reflectionData_param);
	zephir_get_arrval(&reflectionData, reflectionData_param);
	zephir_memory_observe(&name);
	_0 = zephir_array_isset_key_fetch(&name, &reflectionData, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_memory_observe(&_1$$3);
		zephir_array_fetch_key(&_1$$3, &reflectionData, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 76);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 409, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&exprArguments);
	_2 = zephir_array_isset_key_fetch(&exprArguments, &reflectionData, ZEPHIR_INTERNED(_zephir_interned[1], "arguments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_INIT_VAR(&arguments);
		array_init(&arguments);
		ZEPHIR_INIT_NVAR(&_3$$4);
		_4$$4 = zephir_foreach_init(&_3$$4, &exprArguments, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_6$$4 = zephir_foreach_cursor_at(&_3$$4, _4$$4, 0);
		while (1) {
			_5$$4 = zephir_foreach_next(&_3$$4, &_6$$4, 0, NULL);
			if (!_5$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&argument);
			ZVAL_COPY_DEREF(&argument, _5$$4);
				ZEPHIR_OBS_NVAR(&_7$$5);
				zephir_array_fetch_key(&_7$$5, &argument, ZEPHIR_INTERNED(_zephir_interned[2], "expr"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 88);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&resolvedArgument, this_ptr, "getExpression", &_zephir_call_cache[0], &_7$$5);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&name);
				_8$$5 = zephir_array_isset_key_fetch(&name, &argument, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_8$$5) {
					zephir_array_update_zval(&arguments, &name, &resolvedArgument, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_append(&arguments, &resolvedArgument, PH_SEPARATE, "phalcon/Annotations/Annotation.zep", 93);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "arguments"), 410, &arguments);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "exprArguments"), 411, &exprArguments);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns an argument in a specific position
 *
 * @phpstan-param int|string $position
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getArgument)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *position, position_sub, argument, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&position_sub);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(position)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &position);
	zephir_memory_observe(&argument);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 410, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&argument, &_0, position, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&argument);
	}
	RETURN_MM_NULL();
}

/**
 * Returns the expression arguments
 *
 * @phpstan-return annotations_resolved_arguments
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getArguments)
{

	RETURN_MEMBER_TYPED(getThis(), "arguments", IS_ARRAY);
}

/**
 * Returns the expression arguments without resolving
 *
 * @phpstan-return annotations_arguments
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getExprArguments)
{

	RETURN_MEMBER_TYPED(getThis(), "exprArguments", IS_ARRAY);
}

/**
 * Resolves an annotation expression
 *
 * @phpstan-param annotations_expression $expr
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _6$$9;
	zephir_foreach_cursor _4$$8;
	HashPosition _2$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *expr_param = NULL, item, resolvedItem, arrayValue, name, type, value, _0$$8, _1$$8, *_3$$8, _5$$9, _7$$13;
	zval expr;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&resolvedItem);
	ZVAL_UNDEF(&arrayValue);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0$$8);
	ZVAL_UNDEF(&_1$$8);
	ZVAL_UNDEF(&_5$$9);
	ZVAL_UNDEF(&_7$$13);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 1, 0, &expr_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	zephir_memory_observe(&type);
	zephir_array_fetch_key(&type, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 148);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&type, 301)) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_LONG(&type, 302)) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_LONG(&type, 303)) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_LONG(&type, 307)) { goto zephir_switch_0_clause_3; }
	if (ZEPHIR_IS_LONG(&type, 304)) { goto zephir_switch_0_clause_4; }
	if (ZEPHIR_IS_LONG(&type, 305)) { goto zephir_switch_0_clause_5; }
	if (ZEPHIR_IS_LONG(&type, 306)) { goto zephir_switch_0_clause_6; }
	if (ZEPHIR_IS_LONG(&type, 1000)) { goto zephir_switch_0_clause_7; }
	if (ZEPHIR_IS_LONG(&type, 308)) { goto zephir_switch_0_clause_8; }
	if (ZEPHIR_IS_LONG(&type, 300)) { goto zephir_switch_0_clause_9; }
	goto zephir_switch_0_clause_10;
	zephir_switch_0_clause_0: ;
	zephir_switch_0_clause_1: ;
	zephir_switch_0_clause_2: ;
	zephir_switch_0_clause_3: ;
		ZEPHIR_OBS_NVAR(&value);
		zephir_array_fetch_key(&value, &expr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 155);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_4: ;
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_NULL(&value);
		goto zephir_switch_0_end;
	zephir_switch_0_clause_5: ;
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_BOOL(&value, 0);
		goto zephir_switch_0_end;
	zephir_switch_0_clause_6: ;
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_BOOL(&value, 1);
		goto zephir_switch_0_end;
	zephir_switch_0_clause_7: ;
		ZEPHIR_OBS_NVAR(&value);
		zephir_array_fetch_key(&value, &expr, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 175);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		goto zephir_switch_0_end;
	zephir_switch_0_clause_8: ;
		ZEPHIR_INIT_VAR(&arrayValue);
		array_init(&arrayValue);
		zephir_memory_observe(&_0$$8);
		zephir_array_fetch_key(&_0$$8, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "items"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 181);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_1$$8);
		_2$$8 = zephir_foreach_init(&_1$$8, &_0$$8, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$8 = zephir_foreach_cursor_at(&_1$$8, _2$$8, 0);
		while (1) {
			_3$$8 = zephir_foreach_next(&_1$$8, &_4$$8, 0, NULL);
			if (!_3$$8) {
				break;
			}
			ZEPHIR_INIT_NVAR(&item);
			ZVAL_COPY_DEREF(&item, _3$$8);
				ZEPHIR_OBS_NVAR(&_5$$9);
				zephir_array_fetch_key(&_5$$9, &item, ZEPHIR_INTERNED(_zephir_interned[3], "expr"), PH_NOISY, "phalcon/Annotations/Annotation.zep", 184);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&resolvedItem, this_ptr, "getExpression", &_zephir_call_cache[0], &_5$$9);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&name);
				_6$$9 = zephir_array_isset_key_fetch(&name, &item, ZEPHIR_INTERNED(_zephir_interned[4], "name"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_6$$9) {
					zephir_array_update_zval(&arrayValue, &name, &resolvedItem, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_append(&arrayValue, &resolvedItem, PH_SEPARATE, "phalcon/Annotations/Annotation.zep", 189);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_1$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&arrayValue);
	zephir_switch_0_clause_9: ;
		object_init_ex(return_value, phalcon_annotations_annotation_ce);
		zephir_constructor_start(return_value);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[1], &expr);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
		RETURN_MM();
	zephir_switch_0_clause_10: ;
		ZEPHIR_INIT_VAR(&_7$$13);
		object_init_ex(&_7$$13, phalcon_annotations_exceptions_unknownannotationexpression_ce);
		zephir_constructor_start(&_7$$13);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$13, "__construct", &_zephir_call_cache[2], &type);
		zephir_check_call_status();
		zephir_constructor_finish(&_7$$13);
		zephir_throw_exception_debug(&_7$$13, "phalcon/Annotations/Annotation.zep", 199);
		ZEPHIR_MM_RESTORE();
		return;
	zephir_switch_0_end: ;

	RETURN_CCTOR(&value);
}

/**
 * Returns the annotation's name
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getName)
{

	RETURN_MEMBER(getThis(), "name");
}

/**
 * Returns a named argument
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getNamedArgument)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, argument, _0;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	zephir_memory_observe(&argument);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 410, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&argument, &_0, &name_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&argument);
	}
	RETURN_MM_NULL();
}

/**
 * Returns a named parameter
 */
PHP_METHOD(Phalcon_Annotations_Annotation, getNamedParameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getNamedArgument", &_zephir_call_cache[0], &name_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns an argument in a specific position
 *
 * @phpstan-param int|string $position
 */
PHP_METHOD(Phalcon_Annotations_Annotation, hasArgument)
{
	zend_bool _1;
	zval *position, position_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&position_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(position)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &position);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 410, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	_1 = zephir_array_isset_value(&_0, position);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_1);
}

/**
 * Returns the number of arguments that the annotation has
 */
PHP_METHOD(Phalcon_Annotations_Annotation, numberArguments)
{
	zval _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "arguments"), 410, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_LONG(zephir_fast_count_int(&_0));
}

