
#ifdef HAVE_CONFIG_H
#include "../../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../../php_ext.h"
#include "../../../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/file.h"
#include "kernel/string.h"
#include "kernel/iterator.h"
#include "phalcon/mvc/view/engine/volt/scanner.h"
#include "phalcon/mvc/view/engine/volt/volt.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * This class reads and compiles Volt templates into PHP plain code
 *
 *```php
 * $compiler = new \Phalcon\Mvc\View\Engine\Volt\Compiler();
 *
 * $compiler->compile("views/partials/header.volt");
 *
 * require $compiler->getCompiledTemplatePath();
 *```
 *
 * @phpstan-import-type mvc_volt_node from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_View_Engine_Volt_Compiler)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\View\\Engine\\Volt, Compiler, phalcon, mvc_view_engine_volt_compiler, phalcon_mvc_view_engine_volt_compiler_method_entry, 0);

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("autoescape"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("blockLevel"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @var array|null
	 *
	 * TODO: Make array only?
	 *
	 * @phpstan-var array<array-key, mixed>|null
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("blocks"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("container"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Di\\DiInterface"));
	}

	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("compiledTemplatePath"), ZEND_ACC_PROTECTED);
	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("currentBlock"), ZEND_ACC_PROTECTED);
	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("currentPath"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("exprLevel"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("extended"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @var array|bool
	 *
	 * TODO: Make it always array
	 *
	 * @phpstan-var array<array-key, mixed>|bool|string
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("extendedBlocks"), ZEND_ACC_PROTECTED);
	/**
	 * @phpstan-var list<object>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("extensions"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("filters"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("foreachLevel"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @phpstan-var array<int, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("forElsePointers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("functions"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("level"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @phpstan-var array<int, int>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("loopPointers"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("macros"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("options"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @var string
	 *
	 * @phpstan-var Closure|string
	 */
	zend_declare_property_string(phalcon_mvc_view_engine_volt_compiler_ce, SL("prefix"), "", ZEND_ACC_PROTECTED);
	/**
	 * @var ViewBaseInterface|null
	 */
	zend_declare_property_null(phalcon_mvc_view_engine_volt_compiler_ce, SL("view"), ZEND_ACC_PROTECTED);
	/**
	 * The virtual path of each template path (see compile())
	 *
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_view_engine_volt_compiler_ce, SL("virtualPaths"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_mvc_view_engine_volt_compiler_ce, 1, phalcon_di_injectionawareinterface_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\View\Engine\Volt\Compiler
 *
 * @param ViewBaseInterface|null view
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, __construct)
{
	zval *view = NULL, view_sub, __$null;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&view_sub);
	ZVAL_NULL(&__$null);
	ZEND_TLS zend_string *_zephir_interned[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(view, phalcon_mvc_viewbaseinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &view);
	if (!view) {
		view = &view_sub;
		view = &__$null;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "view"), 1218, view);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Registers a Volt's extension
 *
 * @var mixed extension
 *
 * @return static
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, addExtension)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *extension, extension_sub, _0$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&extension_sub);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(extension)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &extension);
	if (UNEXPECTED(Z_TYPE_P(extension) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_view_engine_volt_exceptions_invalidextension_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 181);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if ((zephir_method_exists_ex(extension, ZEND_STRL("initialize")) == SUCCESS)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, extension, "initialize", &_zephir_call_cache[1], this_ptr);
		zephir_check_call_status();
	}
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extensions"), 1219, extension);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Register a new filter in the compiler
 *
 * @param string name
 * @param mixed definition
 *
 * @return static
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, addFilter)
{
	zval name_zv, *definition, definition_sub;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(definition)
	ZEND_PARSE_PARAMETERS_END();
	definition = ZEND_CALL_ARG(execute_data, 2);
	ZVAL_STR(&name_zv, name);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "filters"), 1220, &name_zv, definition);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Register a new function in the compiler
 *
 * @param string name
 * @param mixed definition
 *
 * @return static
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, addFunction)
{
	zval name_zv, *definition, definition_sub;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_ZVAL(definition)
	ZEND_PARSE_PARAMETERS_END();
	definition = ZEND_CALL_ARG(execute_data, 2);
	ZVAL_STR(&name_zv, name);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "functions"), 1221, &name_zv, definition);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Resolves attribute reading
 *
 * @param array expr
 *
 * @return string
 *
 * @phpstan-param mvc_volt_node $expr
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, attributeReader)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zend_bool _1$$3, _5$$5, _10$$8;
	zval exprCode;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *expr_param = NULL, left, leftType, variable, level, leftCode, right, _0, _11, _2$$4, _3$$4, _4$$5, _6$$5, _7$$5, _8$$6, _9$$7, _12$$11, _13$$12;
	zval expr;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&leftType);
	ZVAL_UNDEF(&variable);
	ZVAL_UNDEF(&level);
	ZVAL_UNDEF(&leftCode);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_12$$11);
	ZVAL_UNDEF(&_13$$12);
	ZVAL_UNDEF(&exprCode);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	zephir_fetch_params(1, 1, 0, &expr_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&exprCode);
	ZVAL_STRING(&exprCode, "");
	zephir_memory_observe(&left);
	zephir_array_fetch_key(&left, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "left"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 242);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &left, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 244);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_0, 265)) {
		zephir_memory_observe(&variable);
		zephir_array_fetch_key(&variable, &left, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 245);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1$$3 = ZEPHIR_IS_STRING(&variable, "loop");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			zephir_memory_observe(&level);
			zephir_read_property_cached(&level, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "foreachLevel"), 1222, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_2$$4, this_ptr, "getUniquePrefix", &_zephir_call_cache[0]);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_3$$4);
			ZEPHIR_CONCAT_SVVS(&_3$$4, "$", &_2$$4, &level, "loop");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&exprCode, &_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "loopPointers"), 1223, &level, &level);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_read_property_cached(&_4$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "container"), 1224, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_5$$5 = Z_TYPE_P(&_4$$5) != IS_NULL;
			if (_5$$5) {
				zephir_read_property_cached(&_6$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "container"), 1224, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_7$$5, &_6$$5, "has", &_zephir_call_cache[1], &variable);
				zephir_check_call_status();
				_5$$5 = zephir_is_true(&_7$$5);
			}
			if (_5$$5) {
				ZEPHIR_INIT_VAR(&_8$$6);
				ZEPHIR_CONCAT_SV(&_8$$6, "$this->", &variable);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&exprCode, &_8$$6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_VAR(&_9$$7);
				ZEPHIR_CONCAT_SV(&_9$$7, "$", &variable);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&exprCode, &_9$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&leftCode, this_ptr, "expression", &_zephir_call_cache[2], &left);
		zephir_check_call_status();
		zephir_memory_observe(&leftType);
		zephir_array_fetch_key(&leftType, &left, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 267);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_10$$8 = !ZEPHIR_IS_CHAR(&leftType, '.');
		if (_10$$8) {
			_10$$8 = !ZEPHIR_IS_LONG(&leftType, 350);
		}
		if (_10$$8) {
			zephir_concat_self(&exprCode, &leftCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_concat_self(&exprCode, &leftCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_concat_self_str(&exprCode, "->", sizeof("->") - 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&right);
	zephir_array_fetch_key(&right, &expr, ZEPHIR_INTERNED(_zephir_interned[6], "right"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 278);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_11);
	zephir_array_fetch_key(&_11, &right, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 280);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_11, 265)) {
		zephir_memory_observe(&_12$$11);
		zephir_array_fetch_key(&_12$$11, &right, ZEPHIR_INTERNED(_zephir_interned[2], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 281);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&exprCode, &_12$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&_13$$12, this_ptr, "expression", &_zephir_call_cache[3], &right);
		zephir_check_call_status();
		zephir_concat_self(&exprCode, &_13$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&exprCode);
}

/**
 * Compiles a template into a file applying the compiler options
 * This method does not return the compiled path if the template was not compiled
 *
 *```php
 * $compiler->compile("views/layouts/main.volt");
 *
 * require $compiler->getCompiledTemplatePath();
 *```
 *
 * @param string templatePath
 * @param bool extendsMode
 *
 * @throws \Phalcon\Mvc\View\Engine\Volt\Exception
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compile)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zval _35$$28, _46$$37;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_5 = NULL;
	zend_bool extendsMode = 0, _1, _9, _13, _17, _24, _31, _32, _40, _2$$3, _14$$9, _18$$12, _25$$16, _34$$22, _42$$32;
	zval templatePath_zv, *extendsMode_param = NULL, __$false, blocksCode, compilation, compileAlways, compiledExtension, compiledPath, compiledSeparator, options, prefix, realTemplatePath, stat, templateSepPath, compiledTemplatePath, _0, _39, _3$$4, _4$$4, _6$$6, _7$$6, _8$$6, _10$$8, _11$$8, _12$$8, _15$$10, _16$$10, _19$$13, _20$$13, _21$$15, _22$$15, _23$$15, _26$$17, _27$$17, _28$$19, _29$$19, _30$$19, _33$$22, _36$$28, _37$$29, _38$$30, _41$$31, _43$$32, _44$$33, _45$$36, _47$$38;
	zend_string *templatePath = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&templatePath_zv);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&blocksCode);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&compileAlways);
	ZVAL_UNDEF(&compiledExtension);
	ZVAL_UNDEF(&compiledPath);
	ZVAL_UNDEF(&compiledSeparator);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&prefix);
	ZVAL_UNDEF(&realTemplatePath);
	ZVAL_UNDEF(&stat);
	ZVAL_UNDEF(&templateSepPath);
	ZVAL_UNDEF(&compiledTemplatePath);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_39);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_15$$10);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_21$$15);
	ZVAL_UNDEF(&_22$$15);
	ZVAL_UNDEF(&_23$$15);
	ZVAL_UNDEF(&_26$$17);
	ZVAL_UNDEF(&_27$$17);
	ZVAL_UNDEF(&_28$$19);
	ZVAL_UNDEF(&_29$$19);
	ZVAL_UNDEF(&_30$$19);
	ZVAL_UNDEF(&_33$$22);
	ZVAL_UNDEF(&_36$$28);
	ZVAL_UNDEF(&_37$$29);
	ZVAL_UNDEF(&_38$$30);
	ZVAL_UNDEF(&_41$$31);
	ZVAL_UNDEF(&_43$$32);
	ZVAL_UNDEF(&_44$$33);
	ZVAL_UNDEF(&_45$$36);
	ZVAL_UNDEF(&_47$$38);
	ZVAL_UNDEF(&_35$$28);
	ZVAL_UNDEF(&_46$$37);
	ZEND_TLS zend_string *_zephir_interned[14];
	ZEND_TLS zephir_method_cache _zephir_call_cache[12];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(templatePath)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		extendsMode_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&templatePath_zv);
	ZVAL_STR_COPY(&templatePath_zv, templatePath);
	ZEPHIR_INIT_VAR(&compiledTemplatePath);
	ZVAL_STRING(&compiledTemplatePath, "");
	ZEPHIR_INIT_VAR(&compilation);
	ZVAL_NULL(&compilation);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "options"), 1225, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&options, &_0);
	zephir_memory_observe(&compileAlways);
	_1 = zephir_array_isset_key_fetch(&compileAlways, &options, ZEPHIR_INTERNED(_zephir_interned[1], "always"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_OBS_NVAR(&compileAlways);
		_2$$3 = zephir_array_isset_key_fetch(&compileAlways, &options, ZEPHIR_INTERNED(_zephir_interned[2], "compileAlways"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$3) {
			ZEPHIR_INIT_VAR(&_3$$4);
			ZVAL_STRING(&_3$$4, "The 'compileAlways' option is deprecated. Use 'always' instead.");
			ZVAL_LONG(&_4$$4, 16384);
			ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", &_5, 7, &_3$$4, &_4$$4);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&compileAlways);
			ZVAL_BOOL(&compileAlways, 0);
		}
	}
	if (UNEXPECTED(((Z_TYPE_P(&compileAlways) == IS_TRUE || Z_TYPE_P(&compileAlways) == IS_FALSE) != 1))) {
		ZEPHIR_INIT_VAR(&_6$$6);
		object_init_ex(&_6$$6, phalcon_mvc_view_engine_volt_exceptions_invalidoptiontype_ce);
		zephir_constructor_start(&_6$$6);
		ZEPHIR_INIT_VAR(&_7$$6);
		ZVAL_STRING(&_7$$6, "always");
		ZEPHIR_INIT_VAR(&_8$$6);
		ZVAL_STRING(&_8$$6, "bool value");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$6, "__construct", &_zephir_call_cache[0], &_7$$6, &_8$$6);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$6);
		zephir_throw_exception_debug(&_6$$6, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 330);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&prefix);
	_9 = zephir_array_isset_key_fetch(&prefix, &options, ZEPHIR_INTERNED(_zephir_interned[3], "prefix"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_9)) {
		ZEPHIR_INIT_NVAR(&prefix);
		ZVAL_STRING(&prefix, "");
	}
	if (UNEXPECTED(Z_TYPE_P(&prefix) != IS_STRING)) {
		ZEPHIR_INIT_VAR(&_10$$8);
		object_init_ex(&_10$$8, phalcon_mvc_view_engine_volt_exceptions_invalidoptiontype_ce);
		zephir_constructor_start(&_10$$8);
		ZEPHIR_INIT_VAR(&_11$$8);
		ZVAL_STRING(&_11$$8, "prefix");
		ZEPHIR_INIT_VAR(&_12$$8);
		ZVAL_STRING(&_12$$8, "string");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_10$$8, "__construct", &_zephir_call_cache[1], &_11$$8, &_12$$8);
		zephir_check_call_status();
		zephir_constructor_finish(&_10$$8);
		zephir_throw_exception_debug(&_10$$8, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 341);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&compiledPath);
	_13 = zephir_array_isset_key_fetch(&compiledPath, &options, ZEPHIR_INTERNED(_zephir_interned[4], "path"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_13)) {
		ZEPHIR_OBS_NVAR(&compiledPath);
		_14$$9 = zephir_array_isset_key_fetch(&compiledPath, &options, ZEPHIR_INTERNED(_zephir_interned[5], "compiledPath"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_14$$9) {
			ZEPHIR_INIT_VAR(&_15$$10);
			ZVAL_STRING(&_15$$10, "The 'compiledPath' option is deprecated. Use 'path' instead.");
			ZVAL_LONG(&_16$$10, 16384);
			ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", &_5, 7, &_15$$10, &_16$$10);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&compiledPath);
			ZVAL_STRING(&compiledPath, "");
		}
	}
	zephir_memory_observe(&compiledSeparator);
	_17 = zephir_array_isset_key_fetch(&compiledSeparator, &options, ZEPHIR_INTERNED(_zephir_interned[6], "separator"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_17)) {
		ZEPHIR_OBS_NVAR(&compiledSeparator);
		_18$$12 = zephir_array_isset_key_fetch(&compiledSeparator, &options, ZEPHIR_INTERNED(_zephir_interned[7], "compiledSeparator"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_18$$12) {
			ZEPHIR_INIT_VAR(&_19$$13);
			ZVAL_STRING(&_19$$13, "The 'compiledSeparator' option is deprecated. Use 'separator' instead.");
			ZVAL_LONG(&_20$$13, 16384);
			ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", &_5, 7, &_19$$13, &_20$$13);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&compiledSeparator);
			ZVAL_STRING(&compiledSeparator, "%%");
		}
	}
	if (UNEXPECTED(Z_TYPE_P(&compiledSeparator) != IS_STRING)) {
		ZEPHIR_INIT_VAR(&_21$$15);
		object_init_ex(&_21$$15, phalcon_mvc_view_engine_volt_exceptions_invalidoptiontype_ce);
		zephir_constructor_start(&_21$$15);
		ZEPHIR_INIT_VAR(&_22$$15);
		ZVAL_STRING(&_22$$15, "separator");
		ZEPHIR_INIT_VAR(&_23$$15);
		ZVAL_STRING(&_23$$15, "string");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$15, "__construct", &_zephir_call_cache[2], &_22$$15, &_23$$15);
		zephir_check_call_status();
		zephir_constructor_finish(&_21$$15);
		zephir_throw_exception_debug(&_21$$15, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 374);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&compiledExtension);
	_24 = zephir_array_isset_key_fetch(&compiledExtension, &options, ZEPHIR_INTERNED(_zephir_interned[8], "extension"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_24)) {
		ZEPHIR_OBS_NVAR(&compiledExtension);
		_25$$16 = zephir_array_isset_key_fetch(&compiledExtension, &options, ZEPHIR_INTERNED(_zephir_interned[9], "compiledExtension"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_25$$16) {
			ZEPHIR_INIT_VAR(&_26$$17);
			ZVAL_STRING(&_26$$17, "The 'compiledExtension' option is deprecated. Use 'extension' instead.");
			ZVAL_LONG(&_27$$17, 16384);
			ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", &_5, 7, &_26$$17, &_27$$17);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&compiledExtension);
			ZVAL_STRING(&compiledExtension, ".php");
		}
	}
	if (UNEXPECTED(Z_TYPE_P(&compiledExtension) != IS_STRING)) {
		ZEPHIR_INIT_VAR(&_28$$19);
		object_init_ex(&_28$$19, phalcon_mvc_view_engine_volt_exceptions_invalidoptiontype_ce);
		zephir_constructor_start(&_28$$19);
		ZEPHIR_INIT_VAR(&_29$$19);
		ZVAL_STRING(&_29$$19, "extension");
		ZEPHIR_INIT_VAR(&_30$$19);
		ZVAL_STRING(&_30$$19, "string");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_28$$19, "__construct", &_zephir_call_cache[3], &_29$$19, &_30$$19);
		zephir_check_call_status();
		zephir_constructor_finish(&_28$$19);
		zephir_throw_exception_debug(&_28$$19, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 392);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&stat);
	_31 = zephir_array_isset_key_fetch(&stat, &options, ZEPHIR_INTERNED(_zephir_interned[10], "stat"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_31)) {
		ZEPHIR_INIT_NVAR(&stat);
		ZVAL_BOOL(&stat, 1);
	}
	if (Z_TYPE_P(&compiledPath) == IS_STRING) {
		if (!(ZEPHIR_IS_EMPTY(&compiledPath))) {
			zephir_memory_observe(&templateSepPath);
			zephir_read_property_cached(&_33$$22, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "virtualPaths"), 1226, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_34$$22 = zephir_array_isset_fetch(&templateSepPath, &_33$$22, &templatePath_zv, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_34$$22)) {
				ZEPHIR_CALL_FUNCTION(&realTemplatePath, "realpath", NULL, 41, &templatePath_zv);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&templateSepPath);
				zephir_prepare_virtual_path(&templateSepPath, &realTemplatePath, &compiledSeparator);
				if (Z_TYPE_P(&realTemplatePath) == IS_STRING) {
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "virtualPaths"), 1226, &templatePath_zv, &templateSepPath);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
		} else {
			ZEPHIR_CPY_WRT(&templateSepPath, &templatePath_zv);
		}
		ZEPHIR_INIT_NVAR(&compiledTemplatePath);
		if (extendsMode) {
			ZEPHIR_CONCAT_VVVVSVV(&compiledTemplatePath, &compiledPath, &prefix, &templateSepPath, &compiledSeparator, "e", &compiledSeparator, &compiledExtension);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_CONCAT_VVVV(&compiledTemplatePath, &compiledPath, &prefix, &templateSepPath, &compiledExtension);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		_32 = Z_TYPE_P(&compiledPath) == IS_OBJECT;
		if (_32) {
			_32 = zephir_is_instance_of(&compiledPath, SL("Closure"));
		}
		if (_32) {
			ZEPHIR_INIT_VAR(&_35$$28);
			zephir_create_array(&_35$$28, 3, 0);
			zephir_array_fast_append(&_35$$28, &templatePath_zv);
			zephir_array_fast_append(&_35$$28, &options);
			ZEPHIR_INIT_VAR(&_36$$28);
			ZVAL_BOOL(&_36$$28, extendsMode);
			zephir_array_fast_append(&_35$$28, &_36$$28);
			ZEPHIR_INIT_NVAR(&compiledTemplatePath);
			ZEPHIR_CALL_USER_FUNC_ARRAY(&compiledTemplatePath, &compiledPath, &_35$$28);
			zephir_check_call_status();
			if (UNEXPECTED(Z_TYPE_P(&compiledTemplatePath) != IS_STRING)) {
				ZEPHIR_INIT_VAR(&_37$$29);
				object_init_ex(&_37$$29, phalcon_mvc_view_engine_volt_exceptions_invalidpathclosurereturn_ce);
				zephir_constructor_start(&_37$$29);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_37$$29, "__construct", &_zephir_call_cache[4]);
				zephir_check_call_status();
				zephir_constructor_finish(&_37$$29);
				zephir_throw_exception_debug(&_37$$29, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 451);
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_VAR(&_38$$30);
			object_init_ex(&_38$$30, phalcon_mvc_view_engine_volt_exceptions_invalidpathtype_ce);
			zephir_constructor_start(&_38$$30);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_38$$30, "__construct", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_constructor_finish(&_38$$30);
			zephir_throw_exception_debug(&_38$$30, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 454);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_39, this_ptr, "phpFileExists", &_zephir_call_cache[6], &compiledTemplatePath);
	zephir_check_call_status();
	_40 = !zephir_is_true(&_39);
	if (!(_40)) {
		_40 = zephir_is_true(&compileAlways);
	}
	if (_40) {
		if (extendsMode) {
			ZVAL_BOOL(&_41$$31, 1);
		} else {
			ZVAL_BOOL(&_41$$31, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "compileFile", &_zephir_call_cache[7], &templatePath_zv, &compiledTemplatePath, &_41$$31);
		zephir_check_call_status();
	} else {
		_42$$32 = ZEPHIR_IS_TRUE_IDENTICAL(&stat);
		if (_42$$32) {
			ZEPHIR_INIT_VAR(&_43$$32);
			_42$$32 = zephir_compare_mtime(&templatePath_zv, &compiledTemplatePath);
		}
		if (_42$$32) {
			if (extendsMode) {
				ZVAL_BOOL(&_44$$33, 1);
			} else {
				ZVAL_BOOL(&_44$$33, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "compileFile", &_zephir_call_cache[8], &templatePath_zv, &compiledTemplatePath, &_44$$33);
			zephir_check_call_status();
		} else {
			if (extendsMode) {
				ZEPHIR_CALL_METHOD_CACHED(&blocksCode, this_ptr, "phpFileGetContents", &_zephir_call_cache[9], &compiledTemplatePath);
				zephir_check_call_status();
				if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&blocksCode))) {
					ZEPHIR_INIT_VAR(&_45$$36);
					object_init_ex(&_45$$36, phalcon_mvc_view_engine_volt_exceptions_cannotopencompiledfile_ce);
					zephir_constructor_start(&_45$$36);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_45$$36, "__construct", &_zephir_call_cache[10], &compiledTemplatePath);
					zephir_check_call_status();
					zephir_constructor_finish(&_45$$36);
					zephir_throw_exception_debug(&_45$$36, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 490);
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (zephir_is_true(&blocksCode)) {
					ZEPHIR_INIT_VAR(&_46$$37);
					zephir_create_array(&_46$$37, 1, 0);
					zephir_array_update_key(&_46$$37, ZEPHIR_INTERNED(_zephir_interned[12], "allowed_classes"), &__$false, PH_COPY | PH_SEPARATE);
					ZEPHIR_CALL_FUNCTION(&compilation, "unserialize", NULL, 16, &blocksCode, &_46$$37);
					zephir_check_call_status();
					if (Z_TYPE_P(&compilation) != IS_ARRAY) {
						if (extendsMode) {
							ZVAL_BOOL(&_47$$38, 1);
						} else {
							ZVAL_BOOL(&_47$$38, 0);
						}
						ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "compileFile", &_zephir_call_cache[11], &templatePath_zv, &compiledTemplatePath, &_47$$38);
						zephir_check_call_status();
					}
				} else {
					ZEPHIR_INIT_NVAR(&compilation);
					array_init(&compilation);
				}
			}
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "compiledTemplatePath"), 1227, &compiledTemplatePath);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&compilation);
}

/**
 * Compiles a "autoescape" statement returning PHP code
 *
 * @param array statement
 * @param bool extendsMode
 *
 * @return string
 *
 * @phpstan-param mvc_volt_node $statement
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileAutoEscape)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode, _0;
	zval *statement_param = NULL, *extendsMode_param = NULL, autoescape, oldAutoescape, compilation, _2, _3, _1$$3;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&autoescape);
	ZVAL_UNDEF(&oldAutoescape);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 2, 0, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&autoescape);
	_0 = zephir_array_isset_key_fetch(&autoescape, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "enable"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 540);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&oldAutoescape);
	zephir_read_property_cached(&oldAutoescape, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "autoescape"), 1228, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "autoescape"), 1228, &autoescape);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &statement, ZEPHIR_INTERNED(_zephir_interned[2], "block_statements"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 550);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (extendsMode) {
		ZVAL_BOOL(&_3, 1);
	} else {
		ZVAL_BOOL(&_3, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "statementList", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "autoescape"), 1228, &oldAutoescape);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&compilation);
}

/**
 * Compiles calls to macros
 *
 * @param array statement
 * @param bool extendsMode
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileCall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode;
	zval *statement_param = NULL, *extendsMode_param = NULL, _0, _1, _3, _4;
	zval statement;

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 2, 0, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_mvc_view_engine_volt_exceptions_callnotsupported_ce);
	zephir_constructor_start(&_0);
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 572);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_cast_to_string(&_2, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_3);
	zephir_array_fetch_key(&_3, &statement, ZEPHIR_INTERNED(_zephir_interned[1], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 574);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_4, zephir_get_intval(&_3));
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &_2, &_4);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 574);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Compiles a "case"/"default" clause returning PHP code
 *
 * @param array statement
 * @param bool caseClause
 *
 * @return string
 *
 * @phpstan-param mvc_volt_node $statement
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileCase)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool caseClause = 1, _0;
	zval *statement_param = NULL, *caseClause_param = NULL, expr, _2, _1$$4;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(caseClause)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 1, &statement_param, &caseClause_param);
	zephir_get_arrval(&statement, statement_param);
	if (UNEXPECTED(caseClause == 0)) {
		RETURN_MM_STRING("<?php default: ?>");
	}
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$4);
		object_init_ex(&_1$$4, phalcon_mvc_view_engine_volt_exceptions_corruptedstatementwithdata_ce);
		zephir_constructor_start(&_1$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[0], &statement);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$4);
		zephir_throw_exception_debug(&_1$$4, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 602);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVS(return_value, "<?php case ", &_2, ": ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a "do" statement returning PHP code
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileDo)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, expr, _2, _1$$3;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 626);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVS(return_value, "<?php ", &_2, "; ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a `{{` `}}` statement returning PHP code
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileEcho)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zend_bool _0, _7$$6, _12$$9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, escapers, expr, exprCode, filter, name, prefix, _2, _8, _1$$3, _3$$4, _5$$4, _4$$5, _6$$6, _9$$8, _10$$9, _11$$10;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&escapers);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&exprCode);
	ZVAL_UNDEF(&filter);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&prefix);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_11$$10);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatementwithdata_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &statement);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 650);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &expr, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 658);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_2, 350)) {
		ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "isTagFactory", &_zephir_call_cache[2], &expr);
		zephir_check_call_status();
		if (ZEPHIR_IS_TRUE_IDENTICAL(&_3$$4)) {
			ZVAL_BOOL(&_4$$5, 1);
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "expression", &_zephir_call_cache[3], &expr, &_4$$5);
			zephir_check_call_status();
		}
		zephir_memory_observe(&name);
		zephir_array_fetch_key(&name, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 663);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_5$$4);
		zephir_array_fetch_key(&_5$$4, &name, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 664);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_LONG(&_5$$4, 265)) {
			zephir_memory_observe(&_6$$6);
			zephir_array_fetch_key(&_6$$6, &name, ZEPHIR_INTERNED(_zephir_interned[3], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 669);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$6 = ZEPHIR_IS_STRING(&_6$$6, "super");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_7$$6) {
				RETURN_CCTOR(&exprCode);
			}
		}
	}
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "autoescape"), 1228, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_8)) {
		zephir_memory_observe(&_9$$8);
		zephir_array_fetch_key(&_9$$8, &expr, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 684);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_LONG(&_9$$8, 124)) {
			zephir_memory_observe(&filter);
			zephir_array_fetch_key(&filter, &expr, ZEPHIR_INTERNED(_zephir_interned[5], "right"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 685);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_10$$9);
			zephir_array_fetch_key(&_10$$9, &filter, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 687);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_10$$9, 350)) {
				zephir_memory_observe(&_11$$10);
				zephir_array_fetch_key(&_11$$10, &filter, ZEPHIR_INTERNED(_zephir_interned[2], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 688);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&name);
				zephir_array_fetch_key(&name, &_11$$10, ZEPHIR_INTERNED(_zephir_interned[3], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 688);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&name);
				zephir_array_fetch_key(&name, &filter, ZEPHIR_INTERNED(_zephir_interned[3], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 690);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_VAR(&escapers);
			zephir_create_array(&escapers, 6, 0);
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[6], "e"), SL("$this->escaper->html("));
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[7], "escape"), SL("$this->escaper->html("));
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[8], "escape_attr"), SL("$this->escaper->attributes("));
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[9], "escape_css"), SL("$this->escaper->css("));
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[10], "escape_js"), SL("$this->escaper->js("));
			zephir_array_add_key_stringl(&escapers, ZEPHIR_INTERNED(_zephir_interned[11], "url_encode"), SL("urlencode("));
			zephir_memory_observe(&prefix);
			_12$$9 = zephir_array_isset_fetch(&prefix, &escapers, &name, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_12$$9) {
				if (zephir_start_with(&exprCode, &prefix, NULL)) {
					ZEPHIR_CONCAT_SVS(return_value, "<?= ", &exprCode, " ?>");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					RETURN_MM();
				}
			}
		}
		ZEPHIR_CONCAT_SVS(return_value, "<?= $this->escaper->html(", &exprCode, ") ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_CONCAT_SVS(return_value, "<?= ", &exprCode, " ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a "elseif" statement returning PHP code
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileElseIf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, expr, _2, _1$$3;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatementwithdata_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &statement);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 730);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVS(return_value, "<?php } elseif (", &_2, ") { ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a template into a file forcing the destination path
 *
 *```php
 * $compiler->compileFile(
 *     "views/layouts/main.volt",
 *     "views/layouts/main.volt.php"
 * );
 *```
 *
 * @param string path
 * @param string compiledPath
 * @param bool extendsMode
 *
 * @throws \Phalcon\Mvc\View\Engine\Volt\Exception
 * @return string|array
 *
 * @phpstan-return array<array-key, mixed>|string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileFile)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0, _0;
	zval path_zv, compiledPath_zv, *extendsMode_param = NULL, __$true, viewCode, compilation, finalCompilation, tmpPath, _2, _5, _6, _7, _8, _10, _1$$3, _3$$4, _4$$5, _9$$8, _11$$9;
	zend_string *path = NULL, *compiledPath = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&compiledPath_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&viewCode);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&finalCompilation);
	ZVAL_UNDEF(&tmpPath);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_11$$9);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_STR(path)
		Z_PARAM_STR(compiledPath)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		extendsMode_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	zephir_memory_observe(&compiledPath_zv);
	ZVAL_STR_COPY(&compiledPath_zv, compiledPath);
	_0 = ZEPHIR_IS_EQUAL(&path_zv, &compiledPath_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_0)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_templatepathcollision_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 763);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "phpFileExists", &_zephir_call_cache[1], &path_zv);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_2))) {
		ZEPHIR_INIT_VAR(&_3$$4);
		object_init_ex(&_3$$4, phalcon_mvc_view_engine_volt_exceptions_templatefilenotfound_ce);
		zephir_constructor_start(&_3$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[2], &path_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$4);
		zephir_throw_exception_debug(&_3$$4, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 770);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&viewCode, this_ptr, "phpFileGetContents", &_zephir_call_cache[3], &path_zv);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&viewCode))) {
		ZEPHIR_INIT_VAR(&_4$$5);
		object_init_ex(&_4$$5, phalcon_mvc_view_engine_volt_exceptions_templatefilenotopenable_ce);
		zephir_constructor_start(&_4$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$5, "__construct", &_zephir_call_cache[4], &path_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$5);
		zephir_throw_exception_debug(&_4$$5, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 780);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "currentPath"), 1229, &path_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (extendsMode) {
		ZVAL_BOOL(&_5, 1);
	} else {
		ZVAL_BOOL(&_5, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "compileSource", &_zephir_call_cache[5], &viewCode, &_5);
	zephir_check_call_status();
	if (Z_TYPE_P(&compilation) == IS_ARRAY) {
		ZEPHIR_CALL_FUNCTION(&finalCompilation, "serialize", NULL, 12, &compilation);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&finalCompilation, &compilation);
	}
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "");
	ZEPHIR_CALL_FUNCTION(&_7, "uniqid", NULL, 33, &_6, &__$true);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&tmpPath);
	ZEPHIR_CONCAT_VSV(&tmpPath, &compiledPath_zv, ".tmp.", &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_8, this_ptr, "phpFilePutContents", &_zephir_call_cache[6], &tmpPath, &finalCompilation);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&_8))) {
		ZEPHIR_INIT_VAR(&_9$$8);
		object_init_ex(&_9$$8, phalcon_mvc_view_engine_volt_exceptions_voltdirectorynotwritable_ce);
		zephir_constructor_start(&_9$$8);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$8, "__construct", &_zephir_call_cache[7]);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$8);
		zephir_throw_exception_debug(&_9$$8, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 806);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(&_10, "rename", NULL, 81, &tmpPath, &compiledPath_zv);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_10))) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "phpUnlink", &_zephir_call_cache[8], &tmpPath);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_11$$9);
		object_init_ex(&_11$$9, phalcon_mvc_view_engine_volt_exceptions_voltdirectorynotwritable_ce);
		zephir_constructor_start(&_11$$9);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$9, "__construct", &_zephir_call_cache[9]);
		zephir_check_call_status();
		zephir_constructor_finish(&_11$$9);
		zephir_throw_exception_debug(&_11$$9, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 812);
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&compilation);
}

/**
 * Compiles a "foreach" intermediate code representation into plain PHP code
 *
 * @param array statement
 * @param bool extendsMode
 *
 * @return string
 *
 * @phpstan-param mvc_volt_node $statement
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileForeach)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[42];
	zephir_foreach_cursor _5$$4;
	HashPosition _3$$4;
	zval compilation;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0, _0, _9, _19, _22, _25, _33, _6$$5, _34$$18;
	zval *statement_param = NULL, *extendsMode_param = NULL, prefix, level, prefixLevel, expr, exprCode, bstatement, type, blockStatements, forElse, code, loopContext, iterator, key, ifExpr, variable, _8, _1$$3, _2$$4, *_4$$4, _7$$7, _10$$8, _11$$8, _12$$8, _13$$8, _14$$8, _15$$8, _16$$8, _17$$8, _18$$8, _20$$10, _21$$11, _23$$12, _24$$12, _26$$14, _27$$14, _28$$14, _29$$14, _30$$14, _31$$14, _32$$15, _35$$19;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&prefix);
	ZVAL_UNDEF(&level);
	ZVAL_UNDEF(&prefixLevel);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&exprCode);
	ZVAL_UNDEF(&bstatement);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&blockStatements);
	ZVAL_UNDEF(&forElse);
	ZVAL_UNDEF(&code);
	ZVAL_UNDEF(&loopContext);
	ZVAL_UNDEF(&iterator);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&ifExpr);
	ZVAL_UNDEF(&variable);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$8);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_17$$8);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_20$$10);
	ZVAL_UNDEF(&_21$$11);
	ZVAL_UNDEF(&_23$$12);
	ZVAL_UNDEF(&_24$$12);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_28$$14);
	ZVAL_UNDEF(&_29$$14);
	ZVAL_UNDEF(&_30$$14);
	ZVAL_UNDEF(&_31$$14);
	ZVAL_UNDEF(&_32$$15);
	ZVAL_UNDEF(&_35$$19);
	ZVAL_UNDEF(&compilation);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 42, __func__);
	zephir_fetch_params(1, 1, 1, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	_0 = zephir_array_isset_value_key(&statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 839);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&compilation);
	ZVAL_STRING(&compilation, "");
	ZEPHIR_INIT_VAR(&forElse);
	ZVAL_NULL(&forElse);
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "foreachLevel"), 1222, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&prefix, this_ptr, "getUniquePrefix", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_memory_observe(&level);
	zephir_read_property_cached(&level, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "foreachLevel"), 1222, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&prefixLevel);
	ZEPHIR_CONCAT_VV(&prefixLevel, &prefix, &level);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&expr);
	zephir_array_fetch_key(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 857);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "expression", &_zephir_call_cache[2], &expr);
	zephir_check_call_status();
	zephir_memory_observe(&blockStatements);
	zephir_array_fetch_key(&blockStatements, &statement, ZEPHIR_INTERNED(_zephir_interned[2], "block_statements"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 863);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&forElse);
	ZVAL_BOOL(&forElse, 0);
	if (Z_TYPE_P(&blockStatements) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&_2$$4);
		_3$$4 = zephir_foreach_init(&_2$$4, &blockStatements, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5$$4 = zephir_foreach_cursor_at(&_2$$4, _3$$4, 0);
		while (1) {
			_4$$4 = zephir_foreach_next(&_2$$4, &_5$$4, 0, NULL);
			if (!_4$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&bstatement);
			ZVAL_COPY_DEREF(&bstatement, _4$$4);
				ZEPHIR_OBS_NVAR(&type);
				_6$$5 = zephir_array_isset_key_fetch(&type, &bstatement, ZEPHIR_INTERNED(_zephir_interned[3], "type"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_6$$5)) {
					break;
				}
				if (ZEPHIR_IS_LONG(&type, 321)) {
					ZEPHIR_INIT_NVAR(&_7$$7);
					ZEPHIR_CONCAT_SVS(&_7$$7, "<?php $", &prefixLevel, "iterated = false; ?>");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&compilation, &_7$$7);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&forElse, &prefixLevel);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "forElsePointers"), 1230, &level, &forElse);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					break;
				}
		}
		ZEPHIR_INIT_NVAR(&_2$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (extendsMode) {
		ZVAL_BOOL(&_8, 1);
	} else {
		ZVAL_BOOL(&_8, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&code, this_ptr, "statementList", &_zephir_call_cache[3], &blockStatements, &_8);
	zephir_check_call_status();
	zephir_memory_observe(&loopContext);
	zephir_read_property_cached(&loopContext, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "loopPointers"), 1223, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_array_isset_value(&loopContext, &level);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) {
		ZEPHIR_INIT_VAR(&_10$$8);
		ZEPHIR_CONCAT_SVSVS(&_10$$8, "<?php $", &prefixLevel, "iterator = ", &exprCode, "; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_10$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_11$$8);
		ZEPHIR_CONCAT_SVS(&_11$$8, "$", &prefixLevel, "incr = 0; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_11$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_12$$8);
		ZEPHIR_CONCAT_SVS(&_12$$8, "$", &prefixLevel, "loop = new stdClass(); ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_12$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_13$$8);
		ZEPHIR_CONCAT_SVSVS(&_13$$8, "$", &prefixLevel, "loop->self = &$", &prefixLevel, "loop; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_13$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_14$$8);
		ZEPHIR_CONCAT_SVSVS(&_14$$8, "$", &prefixLevel, "loop->length = count($", &prefixLevel, "iterator); ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_14$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_15$$8);
		ZEPHIR_CONCAT_SVS(&_15$$8, "$", &prefixLevel, "loop->index = 1; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_15$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_16$$8);
		ZEPHIR_CONCAT_SVS(&_16$$8, "$", &prefixLevel, "loop->index0 = 1; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_16$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_17$$8);
		ZEPHIR_CONCAT_SVSVS(&_17$$8, "$", &prefixLevel, "loop->revindex = $", &prefixLevel, "loop->length; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_17$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_18$$8);
		ZEPHIR_CONCAT_SVSVS(&_18$$8, "$", &prefixLevel, "loop->revindex0 = $", &prefixLevel, "loop->length - 1; ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_18$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&iterator);
		ZEPHIR_CONCAT_SVS(&iterator, "$", &prefixLevel, "iterator");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CPY_WRT(&iterator, &exprCode);
	}
	zephir_memory_observe(&variable);
	zephir_array_fetch_key(&variable, &statement, ZEPHIR_INTERNED(_zephir_interned[6], "variable"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 913);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&key);
	_19 = zephir_array_isset_key_fetch(&key, &statement, ZEPHIR_INTERNED(_zephir_interned[7], "key"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_19) {
		ZEPHIR_INIT_VAR(&_20$$10);
		ZEPHIR_CONCAT_SVSVSVS(&_20$$10, "<?php foreach (", &iterator, " as $", &key, " => $", &variable, ") { ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_20$$10);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_VAR(&_21$$11);
		ZEPHIR_CONCAT_SVSVS(&_21$$11, "<?php foreach (", &iterator, " as $", &variable, ") { ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_21$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&ifExpr);
	_22 = zephir_array_isset_key_fetch(&ifExpr, &statement, ZEPHIR_INTERNED(_zephir_interned[8], "if_expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_22) {
		ZEPHIR_CALL_METHOD_CACHED(&_23$$12, this_ptr, "expression", &_zephir_call_cache[4], &ifExpr);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_24$$12);
		ZEPHIR_CONCAT_SVS(&_24$$12, "if (", &_23$$12, ") { ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_24$$12);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_concat_self_str(&compilation, "?>", sizeof("?>") - 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_25 = zephir_array_isset_value(&loopContext, &level);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_25) {
		ZEPHIR_INIT_VAR(&_26$$14);
		ZEPHIR_CONCAT_SVSVS(&_26$$14, "<?php $", &prefixLevel, "loop->first = ($", &prefixLevel, "incr == 0); ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_26$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_27$$14);
		ZEPHIR_CONCAT_SVSVS(&_27$$14, "$", &prefixLevel, "loop->index = $", &prefixLevel, "incr + 1; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_27$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_28$$14);
		ZEPHIR_CONCAT_SVSVS(&_28$$14, "$", &prefixLevel, "loop->index0 = $", &prefixLevel, "incr; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_28$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_29$$14);
		ZEPHIR_CONCAT_SVSVSVS(&_29$$14, "$", &prefixLevel, "loop->revindex = $", &prefixLevel, "loop->length - $", &prefixLevel, "incr; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_29$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_30$$14);
		ZEPHIR_CONCAT_SVSVSVS(&_30$$14, "$", &prefixLevel, "loop->revindex0 = $", &prefixLevel, "loop->length - ($", &prefixLevel, "incr + 1); ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_30$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_31$$14);
		ZEPHIR_CONCAT_SVSVSVS(&_31$$14, "$", &prefixLevel, "loop->last = ($", &prefixLevel, "incr == ($", &prefixLevel, "loop->length - 1)); ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_31$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(&forElse) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_32$$15);
		ZEPHIR_CONCAT_SVS(&_32$$15, "<?php $", &forElse, "iterated = true; ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_32$$15);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_concat_self(&compilation, &code);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_33 = zephir_array_isset_value_key(&statement, ZEPHIR_INTERNED(_zephir_interned[8], "if_expr"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_33) {
		zephir_concat_self_str(&compilation, "<?php } ?>", sizeof("<?php } ?>") - 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(&forElse) == IS_STRING) {
		zephir_concat_self_str(&compilation, "<?php } ?>", sizeof("<?php } ?>") - 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		_34$$18 = zephir_array_isset_value(&loopContext, &level);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_34$$18) {
			ZEPHIR_INIT_VAR(&_35$$19);
			ZEPHIR_CONCAT_SVS(&_35$$19, "<?php $", &prefixLevel, "incr++; } ?>");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_concat_self(&compilation, &_35$$19);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_concat_self_str(&compilation, "<?php } ?>", sizeof("<?php } ?>") - 1);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "foreachLevel"), 1222, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&compilation);
}

/**
 * Generates a 'forelse' PHP code
 *
 * @return string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileForElse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1, _3;
	zval level, prefix, _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&level);
	ZVAL_UNDEF(&prefix);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	zephir_memory_observe(&level);
	zephir_read_property_cached(&level, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "foreachLevel"), 1222, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&prefix);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "forElsePointers"), 1230, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&prefix, &_0, &level, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		RETURN_MM_STRING("");
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "loopPointers"), 1223, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value(&_2, &level);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		ZEPHIR_CONCAT_SVSVS(return_value, "<?php $", &prefix, "incr++; } if (!$", &prefix, "iterated) { ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_CONCAT_SVS(return_value, "<?php } if (!$", &prefix, "iterated) { ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a 'if' statement returning PHP code
 *
 * @param array statement
 * @param bool extendsMode
 *
 * @throws \Phalcon\Mvc\View\Engine\Volt\Exception
 * @return string
 *
 * @phpstan-param mvc_volt_node $statement
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileIf)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval compilation;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0, _0, _7;
	zval *statement_param = NULL, *extendsMode_param = NULL, blockStatements, expr, _2, _3, _4, _5, _6, _1$$3, _8$$4, _9$$4, _10$$4;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&blockStatements);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&compilation);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 1, 1, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatementwithdata_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &statement);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1018);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &statement, ZEPHIR_INTERNED(_zephir_interned[1], "true_statements"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1024);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (extendsMode) {
		ZVAL_BOOL(&_5, 1);
	} else {
		ZVAL_BOOL(&_5, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "statementList", &_zephir_call_cache[2], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	ZEPHIR_CONCAT_SVSV(&_6, "<?php if (", &_2, ") { ?>", &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_strval(&compilation, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&blockStatements);
	_7 = zephir_array_isset_key_fetch(&blockStatements, &statement, ZEPHIR_INTERNED(_zephir_interned[2], "false_statements"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) {
		if (extendsMode) {
			ZVAL_BOOL(&_9$$4, 1);
		} else {
			ZVAL_BOOL(&_9$$4, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&_8$$4, this_ptr, "statementList", &_zephir_call_cache[3], &blockStatements, &_9$$4);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_10$$4);
		ZEPHIR_CONCAT_SV(&_10$$4, "<?php } else { ?>", &_8$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&compilation, &_10$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_concat_self_str(&compilation, "<?php } ?>", sizeof("<?php } ?>") - 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&compilation);
}

/**
 * Compiles a 'include' statement returning PHP code
 *
 * @param array statement
 *
 * @throws \Phalcon\Mvc\View\Engine\Volt\Exception
 * @return string
 *
 * @phpstan-param mvc_volt_node $statement
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileInclude)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _0, _6, _3$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, pathExpr, path, subCompiler, finalPath, compilation, params, _2, _7, _1$$3, _4$$5, _5$$6;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&pathExpr);
	ZVAL_UNDEF(&path);
	ZVAL_UNDEF(&subCompiler);
	ZVAL_UNDEF(&finalPath);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$6);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&pathExpr);
	_0 = zephir_array_isset_key_fetch(&pathExpr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "path"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1060);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_2);
	zephir_array_fetch_key(&_2, &pathExpr, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1067);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_2, 260)) {
		_3$$4 = zephir_array_isset_value_key(&statement, ZEPHIR_INTERNED(_zephir_interned[2], "params"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_3$$4)) {
			zephir_memory_observe(&path);
			zephir_array_fetch_key(&path, &pathExpr, ZEPHIR_INTERNED(_zephir_interned[3], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1076);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&finalPath, this_ptr, "getFinalPath", &_zephir_call_cache[1], &path);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&subCompiler);
			if (zephir_clone(&subCompiler, this_ptr) == FAILURE) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_BOOL(&_4$$5, 0);
			ZEPHIR_CALL_METHOD_CACHED(&compilation, &subCompiler, "compile", &_zephir_call_cache[2], &finalPath, &_4$$5);
			zephir_check_call_status();
			if (Z_TYPE_P(&compilation) == IS_NULL) {
				ZEPHIR_CALL_METHOD_CACHED(&_5$$6, &subCompiler, "getCompiledTemplatePath", &_zephir_call_cache[3]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "phpFileGetContents", &_zephir_call_cache[4], &_5$$6);
				zephir_check_call_status();
			}
			RETURN_CCTOR(&compilation);
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&path, this_ptr, "expression", &_zephir_call_cache[5], &pathExpr);
	zephir_check_call_status();
	zephir_memory_observe(&params);
	_6 = zephir_array_isset_key_fetch(&params, &statement, ZEPHIR_INTERNED(_zephir_interned[2], "params"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_6)) {
		ZEPHIR_CONCAT_SVS(return_value, "<?php $this->partial(", &path, "); ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "expression", &_zephir_call_cache[6], &params);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVSVS(return_value, "<?php $this->partial(", &path, ", ", &_7, "); ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles macros
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileMacro)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[29];
	zephir_foreach_cursor _13$$6;
	HashPosition _10$$6;
	zval code, macroName, _26, _7$$5, _8$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode, _0, _3, _6, _22, _18$$7;
	zval *statement_param = NULL, *extendsMode_param = NULL, name, defaultValue, parameters, position, parameter, variableName, blockStatements, _2, _5, _1$$3, _4$$4, _9$$6, *_11$$6, _12$$6, _14$$7, _15$$7, _16$$7, _17$$7, _19$$8, _20$$8, _21$$9, _23$$10, _24$$10, _25$$10;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&defaultValue);
	ZVAL_UNDEF(&parameters);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&parameter);
	ZVAL_UNDEF(&variableName);
	ZVAL_UNDEF(&blockStatements);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_19$$8);
	ZVAL_UNDEF(&_20$$8);
	ZVAL_UNDEF(&_21$$9);
	ZVAL_UNDEF(&_23$$10);
	ZVAL_UNDEF(&_24$$10);
	ZVAL_UNDEF(&_25$$10);
	ZVAL_UNDEF(&code);
	ZVAL_UNDEF(&macroName);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$6);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 29, __func__);
	zephir_fetch_params(1, 2, 0, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&name);
	_0 = zephir_array_isset_key_fetch(&name, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1134);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "macros"), 1231, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value(&_2, &name);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_3)) {
		ZEPHIR_INIT_VAR(&_4$$4);
		object_init_ex(&_4$$4, phalcon_mvc_view_engine_volt_exceptions_macroalreadydefined_ce);
		zephir_constructor_start(&_4$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[1], &name);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$4);
		zephir_throw_exception_debug(&_4$$4, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1141);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "macros"), 1231, &name, &name);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZEPHIR_CONCAT_SVS(&_5, "$this->macros['", &name, "']");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_strval(&macroName, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&code);
	ZVAL_STRING(&code, "<?php ");
	zephir_memory_observe(&parameters);
	_6 = zephir_array_isset_key_fetch(&parameters, &statement, ZEPHIR_INTERNED(_zephir_interned[2], "parameters"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_6)) {
		ZEPHIR_INIT_VAR(&_7$$5);
		ZEPHIR_CONCAT_VS(&_7$$5, &macroName, " = function() { ?>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&code, &_7$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_VAR(&_8$$6);
		ZEPHIR_CONCAT_VS(&_8$$6, &macroName, " = function($__p = null) { ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&code, &_8$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_9$$6);
		_10$$6 = zephir_foreach_init(&_9$$6, &parameters, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_13$$6 = zephir_foreach_cursor_at(&_9$$6, _10$$6, 0);
		while (1) {
			_11$$6 = zephir_foreach_next(&_9$$6, &_13$$6, 0, &_12$$6);
			if (!_11$$6) {
				break;
			}
			ZEPHIR_INIT_NVAR(&parameter);
			ZVAL_COPY_DEREF(&parameter, _11$$6);
			ZEPHIR_INIT_NVAR(&position);
			ZVAL_COPY_VALUE(&position, &_12$$6);
				ZEPHIR_OBS_NVAR(&variableName);
				zephir_array_fetch_key(&variableName, &parameter, ZEPHIR_INTERNED(_zephir_interned[3], "variable"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1160);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_14$$7);
				ZEPHIR_CONCAT_SVS(&_14$$7, "if (isset($__p[", &position, "])) { ");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&code, &_14$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_15$$7);
				ZEPHIR_CONCAT_SVSVS(&_15$$7, "$", &variableName, " = $__p[", &position, "];");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&code, &_15$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self_str(&code, " } else { ", sizeof(" } else { ") - 1);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_16$$7);
				ZEPHIR_CONCAT_SVS(&_16$$7, "if (array_key_exists(\"", &variableName, "\", $__p)) { ");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&code, &_16$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_17$$7);
				ZEPHIR_CONCAT_SVSVS(&_17$$7, "$", &variableName, " = $__p[\"", &variableName, "\"];");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&code, &_17$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self_str(&code, " } else { ", sizeof(" } else { ") - 1);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&defaultValue);
				_18$$7 = zephir_array_isset_key_fetch(&defaultValue, &parameter, ZEPHIR_INTERNED(_zephir_interned[4], "default"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (EXPECTED(_18$$7)) {
					ZEPHIR_CALL_METHOD_CACHED(&_19$$8, this_ptr, "expression", &_zephir_call_cache[2], &defaultValue);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_20$$8);
					ZEPHIR_CONCAT_SVSVS(&_20$$8, "$", &variableName, " = ", &_19$$8, ";");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&code, &_20$$8);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_21$$9);
					ZEPHIR_CONCAT_SVSVS(&_21$$9, " throw new \\Phalcon\\Mvc\\View\\Exception(\"Macro '", &name, "' was called without parameter: ", &variableName, "\"); ");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&code, &_21$$9);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_concat_self_str(&code, " } } ", sizeof(" } } ") - 1);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_9$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self_str(&code, " ?>", sizeof(" ?>") - 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&blockStatements);
	_22 = zephir_array_isset_key_fetch(&blockStatements, &statement, ZEPHIR_INTERNED(_zephir_interned[5], "block_statements"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_22) {
		if (extendsMode) {
			ZVAL_BOOL(&_24$$10, 1);
		} else {
			ZVAL_BOOL(&_24$$10, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&_23$$10, this_ptr, "statementList", &_zephir_call_cache[3], &blockStatements, &_24$$10);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_25$$10);
		ZEPHIR_CONCAT_VS(&_25$$10, &_23$$10, "<?php }; ");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&code, &_25$$10);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_concat_self_str(&code, "<?php }; ", sizeof("<?php }; ") - 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_26);
	ZEPHIR_CONCAT_VSVS(&_26, &macroName, " = \\Closure::bind(", &macroName, ", $this); ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_concat_self(&code, &_26);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&code);
}

/**
 * Compiles a "return" statement returning PHP code
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileReturn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, expr, _2, _1$$3;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1216);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	ZEPHIR_CONCAT_SVS(return_value, "<?php return ", &_2, "; ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Compiles a "set" statement returning PHP code. The method accepts an
 * array produced by the Volt parser and creates the `set` statement in PHP.
 * This method is not particularly useful in development, since it requires
 * advanced knowledge of the Volt parser.
 *
 * ```php
 * <?php
 *
 * use Phalcon\Mvc\View\Engine\Volt\Compiler;
 *
 * $compiler = new Compiler();
 *
 * // {% set a = ['first': 1] %}
 * $source = [
 *     "type" => 306,
 *     "assignments" => [
 *         [
 *             "variable" => [
 *                 "type" => 265,
 *                 "value" => "a",
 *                 "file" => "eval code",
 *                 "line" => 1
 *             ],
 *             "op" => 61,
 *             "expr" => [
 *                 "type" => 360,
 *                 "left" => [
 *                     [
 *                         "expr" => [
 *                             "type" => 258,
 *                             "value" => "1",
 *                             "file" => "eval code",
 *                             "line" => 1
 *                         ],
 *                         "name" => "first",
 *                         "file" => "eval code",
 *                         "line" => 1
 *                     ]
 *                 ],
 *                 "file" => "eval code",
 *                 "line" => 1
 *             ],
 *             "file" => "eval code",
 *             "line" => 1
 *         ]
 *     ]
 * ];
 *
 * echo $compiler->compileSet($source);
 * // <?php $a = ['first' => 1]; ?>";
 * ```
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileSet)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zephir_foreach_cursor _5;
	HashPosition _3;
	zend_bool _0;
	zval compilation;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statement_param = NULL, assignments, assignment, exprCode, target, _2, *_4, _1$$3, _6$$4, _7$$4, _8$$4, _9$$5, _10$$6, _11$$7, _12$$8, _13$$9;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&assignments);
	ZVAL_UNDEF(&assignment);
	ZVAL_UNDEF(&exprCode);
	ZVAL_UNDEF(&target);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&compilation);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 0, &statement_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&assignments);
	_0 = zephir_array_isset_key_fetch(&assignments, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "assignments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1291);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&compilation);
	ZVAL_STRING(&compilation, "<?php");
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &assignments, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_5, 0, NULL);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&assignment);
		ZVAL_COPY_DEREF(&assignment, _4);
			ZEPHIR_OBS_NVAR(&_6$$4);
			zephir_array_fetch_key(&_6$$4, &assignment, ZEPHIR_INTERNED(_zephir_interned[1], "expr"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1302);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "expression", &_zephir_call_cache[1], &_6$$4);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_7$$4);
			zephir_array_fetch_key(&_7$$4, &assignment, ZEPHIR_INTERNED(_zephir_interned[2], "variable"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1309);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&target, this_ptr, "expression", &_zephir_call_cache[2], &_7$$4);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_8$$4);
			zephir_array_fetch_key(&_8$$4, &assignment, ZEPHIR_INTERNED(_zephir_interned[3], "op"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1315);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_8$$4, 281)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&_8$$4, 282)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&_8$$4, 283)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&_8$$4, 284)) { goto zephir_switch_0_clause_3; }
			goto zephir_switch_0_clause_4;
			zephir_switch_0_clause_0: ;
				ZEPHIR_INIT_NVAR(&_9$$5);
				ZEPHIR_CONCAT_SVSVS(&_9$$5, " ", &target, " += ", &exprCode, ";");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&compilation, &_9$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				ZEPHIR_INIT_NVAR(&_10$$6);
				ZEPHIR_CONCAT_SVSVS(&_10$$6, " ", &target, " -= ", &exprCode, ";");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&compilation, &_10$$6);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_INIT_NVAR(&_11$$7);
				ZEPHIR_CONCAT_SVSVS(&_11$$7, " ", &target, " *= ", &exprCode, ";");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&compilation, &_11$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&_12$$8);
				ZEPHIR_CONCAT_SVSVS(&_12$$8, " ", &target, " /= ", &exprCode, ";");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&compilation, &_12$$8);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_INIT_NVAR(&_13$$9);
				ZEPHIR_CONCAT_SVSVS(&_13$$9, " ", &target, " = ", &exprCode, ";");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&compilation, &_13$$9);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_end: ;

	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_concat_self_str(&compilation, " ?>", sizeof(" ?>") - 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&compilation);
}

/**
 * Compiles a template into a string
 *
 *```php
 * echo $compiler->compileString('{{ "hello world" }}');
 *```
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0;
	zval viewCode_zv, *extendsMode_param = NULL, _0, _1;
	zend_string *viewCode = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&viewCode_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(viewCode)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		extendsMode_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&viewCode_zv);
	ZVAL_STR_COPY(&viewCode_zv, viewCode);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "eval code");
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "currentPath"), 1229, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (extendsMode) {
		ZVAL_BOOL(&_1, 1);
	} else {
		ZVAL_BOOL(&_1, 0);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "compileSource", &_zephir_call_cache[0], &viewCode_zv, &_1);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Compiles a 'switch' statement returning PHP code
 *
 * @phpstan-param mvc_volt_node $statement
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileSwitch)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0, _0, _3;
	zval *statement_param = NULL, *extendsMode_param = NULL, compilation, caseClauses, expr, lines, _2, _1$$3, _4$$4, _5$$5, _6$$5, _7$$5;
	zval statement;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&caseClauses);
	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&lines);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(statement, statement_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 1, 1, &statement_param, &extendsMode_param);
	zephir_get_arrval(&statement, statement_param);
	zephir_memory_observe(&expr);
	_0 = zephir_array_isset_key_fetch(&expr, &statement, ZEPHIR_INTERNED(_zephir_interned[0], "expr"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_view_engine_volt_exceptions_corruptedstatementwithdata_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &statement);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1376);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "expression", &_zephir_call_cache[1], &expr);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&compilation);
	ZEPHIR_CONCAT_SVS(&compilation, "<?php switch (", &_2, "): ?>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&caseClauses);
	_3 = zephir_array_isset_key_fetch(&caseClauses, &statement, ZEPHIR_INTERNED(_zephir_interned[1], "case_clauses"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		if (extendsMode) {
			ZVAL_BOOL(&_4$$4, 1);
		} else {
			ZVAL_BOOL(&_4$$4, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&lines, this_ptr, "statementList", &_zephir_call_cache[2], &caseClauses, &_4$$4);
		zephir_check_call_status();
		if (zephir_fast_strlen_ev(&lines) != 0) {
			ZEPHIR_INIT_VAR(&_5$$5);
			ZVAL_STRING(&_5$$5, "/(*ANYCRLF)^\\h+|\\h+$|(\\h){2,}/mu");
			ZEPHIR_INIT_VAR(&_6$$5);
			ZVAL_STRING(&_6$$5, "");
			ZEPHIR_CALL_FUNCTION(&_7$$5, "preg_replace", NULL, 2, &_5$$5, &_6$$5, &lines);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&lines, &_7$$5);
		}
		zephir_concat_self(&compilation, &lines);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_concat_self_str(&compilation, SL("<?php endswitch ?>"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&compilation);
}

/**
 * Resolves an expression node in an AST volt tree
 *
 * @phpstan-param mvc_volt_node $expr
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, expression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[51];
	zval _43$$75;
	zephir_foreach_cursor _7$$6;
	HashPosition _5$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_14 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _41$$75;
	zend_bool doubleQuotes = 0, _3$$3, _16$$3, _20$$3, _10$$7, _22$$26, _33$$50, _35$$50;
	zval *expr_param = NULL, *doubleQuotes_param = NULL, end, endCode, extensions, items, left, name, right, singleExpr, singleExprCode, start, startCode, type, exprCode, leftCode, rightCode, _0, _2$$4, _4$$6, *_6$$6, _8$$7, _9$$7, _11$$8, _12$$8, _13$$8, _15$$8, _17$$11, _18$$12, _19$$13, _21$$14, _23$$32, _24$$32, _25$$32, _26$$32, _27$$33, _28$$33, _29$$33, _30$$33, _31$$37, _32$$47, _34$$51, _36$$53, _37$$71, _38$$71, _39$$71, _40$$75, _42$$75, _44$$75, _45$$75, _46$$75;
	zval expr, _1$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&end);
	ZVAL_UNDEF(&endCode);
	ZVAL_UNDEF(&extensions);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&singleExpr);
	ZVAL_UNDEF(&singleExprCode);
	ZVAL_UNDEF(&start);
	ZVAL_UNDEF(&startCode);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&exprCode);
	ZVAL_UNDEF(&leftCode);
	ZVAL_UNDEF(&rightCode);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_17$$11);
	ZVAL_UNDEF(&_18$$12);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_21$$14);
	ZVAL_UNDEF(&_23$$32);
	ZVAL_UNDEF(&_24$$32);
	ZVAL_UNDEF(&_25$$32);
	ZVAL_UNDEF(&_26$$32);
	ZVAL_UNDEF(&_27$$33);
	ZVAL_UNDEF(&_28$$33);
	ZVAL_UNDEF(&_29$$33);
	ZVAL_UNDEF(&_30$$33);
	ZVAL_UNDEF(&_31$$37);
	ZVAL_UNDEF(&_32$$47);
	ZVAL_UNDEF(&_34$$51);
	ZVAL_UNDEF(&_36$$53);
	ZVAL_UNDEF(&_37$$71);
	ZVAL_UNDEF(&_38$$71);
	ZVAL_UNDEF(&_39$$71);
	ZVAL_UNDEF(&_40$$75);
	ZVAL_UNDEF(&_42$$75);
	ZVAL_UNDEF(&_44$$75);
	ZVAL_UNDEF(&_45$$75);
	ZVAL_UNDEF(&_46$$75);
	ZVAL_UNDEF(&_43$$75);
	ZEND_TLS zend_string *_zephir_interned[13];
	ZEND_TLS zephir_method_cache _zephir_call_cache[12];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(doubleQuotes)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 51, __func__);
	zephir_fetch_params(1, 1, 1, &expr_param, &doubleQuotes_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&exprCode);
	ZVAL_NULL(&exprCode);
	ZEPHIR_INIT_VAR(&leftCode);
	ZVAL_STRING(&leftCode, "");
	ZEPHIR_INIT_VAR(&rightCode);
	ZVAL_STRING(&rightCode, "");
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exprLevel"), 1232, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "extensions"), 1219, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&extensions, &_0);
	while (1) {
		if (!(ZEPHIR_IS_EMPTY(&extensions))) {
			ZEPHIR_INIT_NVAR(&_1$$4);
			zephir_create_array(&_1$$4, 1, 0);
			zephir_array_fast_append(&_1$$4, &expr);
			ZEPHIR_INIT_NVAR(&_2$$4);
			ZVAL_STRING(&_2$$4, "resolveExpression");
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "fireExtensionEvent", &_zephir_call_cache[0], &_2$$4, &_1$$4);
			zephir_check_call_status();
			if (Z_TYPE_P(&exprCode) == IS_STRING) {
				break;
			}
		}
		ZEPHIR_OBS_NVAR(&type);
		_3$$3 = zephir_array_isset_key_fetch(&type, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "type"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_3$$3)) {
			ZEPHIR_INIT_NVAR(&items);
			array_init(&items);
			ZEPHIR_INIT_NVAR(&_4$$6);
			_5$$6 = zephir_foreach_init(&_4$$6, &expr, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$6 = zephir_foreach_cursor_at(&_4$$6, _5$$6, 0);
			while (1) {
				_6$$6 = zephir_foreach_next(&_4$$6, &_7$$6, 0, NULL);
				if (!_6$$6) {
					break;
				}
				ZEPHIR_INIT_NVAR(&singleExpr);
				ZVAL_COPY_DEREF(&singleExpr, _6$$6);
					ZEPHIR_OBS_NVAR(&_8$$7);
					zephir_array_fetch_key(&_8$$7, &singleExpr, ZEPHIR_INTERNED(_zephir_interned[3], "expr"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1466);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (doubleQuotes) {
						ZVAL_BOOL(&_9$$7, 1);
					} else {
						ZVAL_BOOL(&_9$$7, 0);
					}
					ZEPHIR_CALL_METHOD_CACHED(&singleExprCode, this_ptr, "expression", &_zephir_call_cache[1], &_8$$7, &_9$$7);
					zephir_check_call_status();
					ZEPHIR_OBS_NVAR(&name);
					_10$$7 = zephir_array_isset_key_fetch(&name, &singleExpr, ZEPHIR_INTERNED(_zephir_interned[4], "name"), 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_10$$7) {
						ZEPHIR_INIT_NVAR(&_11$$8);
						ZEPHIR_INIT_NVAR(&_11$$8);
						zephir_create_closure_ex(&_11$$8, NULL, phalcon_93__closure_ce, SL("__invoke"));
						ZEPHIR_INIT_NVAR(&_12$$8);
						ZVAL_STRING(&_12$$8, "/\\\\.|'/s");
						ZEPHIR_CALL_FUNCTION(&_13$$8, "preg_replace_callback", &_14, 228, &_12$$8, &_11$$8, &name);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_15$$8);
						ZEPHIR_CONCAT_SVSV(&_15$$8, "'", &_13$$8, "' => ", &singleExprCode);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&items, &_15$$8, PH_SEPARATE, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1486);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_array_append(&items, &singleExprCode, PH_SEPARATE, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1488);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_4$$6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&exprCode);
			zephir_fast_join_str(&exprCode, SL(", "), &items);
			break;
		}
		if (ZEPHIR_IS_CHAR(&type, '.')) {
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "attributeReader", &_zephir_call_cache[2], &expr);
			zephir_check_call_status();
			break;
		}
		ZEPHIR_OBS_NVAR(&left);
		_16$$3 = zephir_array_isset_key_fetch(&left, &expr, ZEPHIR_INTERNED(_zephir_interned[5], "left"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_16$$3) {
			if (doubleQuotes) {
				ZVAL_BOOL(&_17$$11, 1);
			} else {
				ZVAL_BOOL(&_17$$11, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&leftCode, this_ptr, "expression", &_zephir_call_cache[3], &left, &_17$$11);
			zephir_check_call_status();
		}
		if (ZEPHIR_IS_LONG(&type, 311)) {
			ZEPHIR_OBS_NVAR(&_18$$12);
			zephir_array_fetch_key(&_18$$12, &expr, ZEPHIR_INTERNED(_zephir_interned[6], "right"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1518);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "resolveTest", &_zephir_call_cache[4], &_18$$12, &leftCode);
			zephir_check_call_status();
			break;
		}
		if (ZEPHIR_IS_LONG(&type, 124)) {
			ZEPHIR_OBS_NVAR(&_19$$13);
			zephir_array_fetch_key(&_19$$13, &expr, ZEPHIR_INTERNED(_zephir_interned[6], "right"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1530);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "resolveFilter", &_zephir_call_cache[5], &_19$$13, &leftCode);
			zephir_check_call_status();
			break;
		}
		ZEPHIR_OBS_NVAR(&right);
		_20$$3 = zephir_array_isset_key_fetch(&right, &expr, ZEPHIR_INTERNED(_zephir_interned[6], "right"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_20$$3) {
			if (doubleQuotes) {
				ZVAL_BOOL(&_21$$14, 1);
			} else {
				ZVAL_BOOL(&_21$$14, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&rightCode, this_ptr, "expression", &_zephir_call_cache[6], &right, &_21$$14);
			zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&exprCode);
		ZVAL_NULL(&exprCode);
		if (ZEPHIR_IS_CHAR(&type, '!')) { goto zephir_switch_0_clause_0; }
		if (ZEPHIR_IS_CHAR(&type, '*')) { goto zephir_switch_0_clause_1; }
		if (ZEPHIR_IS_CHAR(&type, '+')) { goto zephir_switch_0_clause_2; }
		if (ZEPHIR_IS_CHAR(&type, '-')) { goto zephir_switch_0_clause_3; }
		if (ZEPHIR_IS_CHAR(&type, '/')) { goto zephir_switch_0_clause_4; }
		if (ZEPHIR_IS_LONG(&type, 37)) { goto zephir_switch_0_clause_5; }
		if (ZEPHIR_IS_CHAR(&type, '<')) { goto zephir_switch_0_clause_6; }
		if (ZEPHIR_IS_LONG(&type, 61)) { goto zephir_switch_0_clause_7; }
		if (ZEPHIR_IS_LONG(&type, 62)) { goto zephir_switch_0_clause_8; }
		if (ZEPHIR_IS_LONG(&type, 126)) { goto zephir_switch_0_clause_9; }
		if (ZEPHIR_IS_LONG(&type, 278)) { goto zephir_switch_0_clause_10; }
		if (ZEPHIR_IS_LONG(&type, 360)) { goto zephir_switch_0_clause_11; }
		if (ZEPHIR_IS_LONG(&type, 258)) { goto zephir_switch_0_clause_12; }
		if (ZEPHIR_IS_LONG(&type, 259)) { goto zephir_switch_0_clause_13; }
		if (ZEPHIR_IS_LONG(&type, 260)) { goto zephir_switch_0_clause_14; }
		if (ZEPHIR_IS_LONG(&type, 261)) { goto zephir_switch_0_clause_15; }
		if (ZEPHIR_IS_LONG(&type, 262)) { goto zephir_switch_0_clause_16; }
		if (ZEPHIR_IS_LONG(&type, 263)) { goto zephir_switch_0_clause_17; }
		if (ZEPHIR_IS_LONG(&type, 265)) { goto zephir_switch_0_clause_18; }
		if (ZEPHIR_IS_LONG(&type, 266)) { goto zephir_switch_0_clause_19; }
		if (ZEPHIR_IS_LONG(&type, 267)) { goto zephir_switch_0_clause_20; }
		if (ZEPHIR_IS_LONG(&type, 270)) { goto zephir_switch_0_clause_21; }
		if (ZEPHIR_IS_LONG(&type, 271)) { goto zephir_switch_0_clause_22; }
		if (ZEPHIR_IS_LONG(&type, 272)) { goto zephir_switch_0_clause_23; }
		if (ZEPHIR_IS_LONG(&type, 273)) { goto zephir_switch_0_clause_24; }
		if (ZEPHIR_IS_LONG(&type, 274)) { goto zephir_switch_0_clause_25; }
		if (ZEPHIR_IS_LONG(&type, 275)) { goto zephir_switch_0_clause_26; }
		if (ZEPHIR_IS_LONG(&type, 276)) { goto zephir_switch_0_clause_27; }
		if (ZEPHIR_IS_LONG(&type, 350)) { goto zephir_switch_0_clause_28; }
		if (ZEPHIR_IS_LONG(&type, 356)) { goto zephir_switch_0_clause_29; }
		if (ZEPHIR_IS_LONG(&type, 361)) { goto zephir_switch_0_clause_30; }
		if (ZEPHIR_IS_LONG(&type, 365)) { goto zephir_switch_0_clause_31; }
		if (ZEPHIR_IS_LONG(&type, 362)) { goto zephir_switch_0_clause_32; }
		if (ZEPHIR_IS_LONG(&type, 363)) { goto zephir_switch_0_clause_33; }
		if (ZEPHIR_IS_LONG(&type, 392)) { goto zephir_switch_0_clause_34; }
		if (ZEPHIR_IS_LONG(&type, 386)) { goto zephir_switch_0_clause_35; }
		if (ZEPHIR_IS_LONG(&type, 393)) { goto zephir_switch_0_clause_36; }
		if (ZEPHIR_IS_LONG(&type, 387)) { goto zephir_switch_0_clause_37; }
		if (ZEPHIR_IS_LONG(&type, 394)) { goto zephir_switch_0_clause_38; }
		if (ZEPHIR_IS_LONG(&type, 388)) { goto zephir_switch_0_clause_39; }
		if (ZEPHIR_IS_LONG(&type, 395)) { goto zephir_switch_0_clause_40; }
		if (ZEPHIR_IS_LONG(&type, 389)) { goto zephir_switch_0_clause_41; }
		if (ZEPHIR_IS_LONG(&type, 396)) { goto zephir_switch_0_clause_42; }
		if (ZEPHIR_IS_LONG(&type, 390)) { goto zephir_switch_0_clause_43; }
		if (ZEPHIR_IS_LONG(&type, 397)) { goto zephir_switch_0_clause_44; }
		if (ZEPHIR_IS_LONG(&type, 391)) { goto zephir_switch_0_clause_45; }
		if (ZEPHIR_IS_LONG(&type, 309)) { goto zephir_switch_0_clause_46; }
		if (ZEPHIR_IS_LONG(&type, 367)) { goto zephir_switch_0_clause_47; }
		if (ZEPHIR_IS_LONG(&type, 366)) { goto zephir_switch_0_clause_48; }
		if (ZEPHIR_IS_LONG(&type, 368)) { goto zephir_switch_0_clause_49; }
		if (ZEPHIR_IS_LONG(&type, 369)) { goto zephir_switch_0_clause_50; }
		if (ZEPHIR_IS_LONG(&type, 364)) { goto zephir_switch_0_clause_51; }
		goto zephir_switch_0_clause_52;
		zephir_switch_0_clause_0: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SV(&exprCode, "!", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_1: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " * ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_2: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " + ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_3: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " - ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_4: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " / ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_5: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " % ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_6: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " < ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_7: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " > ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_8: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " > ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_9: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " . ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_10: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "pow(", &leftCode, ", ", &rightCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_11: ;
			_22$$26 = zephir_array_isset_value_key(&expr, ZEPHIR_INTERNED(_zephir_interned[5], "left"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&exprCode);
			if (_22$$26) {
				ZEPHIR_CONCAT_SVS(&exprCode, "[", &leftCode, "]");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZVAL_STRING(&exprCode, "[]");
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_12: ;
			ZEPHIR_OBS_NVAR(&exprCode);
			zephir_array_fetch_key(&exprCode, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1601);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_13: ;
			ZEPHIR_OBS_NVAR(&exprCode);
			zephir_array_fetch_key(&exprCode, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1605);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_14: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			if (EXPECTED(doubleQuotes == 0)) {
				ZEPHIR_INIT_NVAR(&_23$$32);
				ZEPHIR_INIT_NVAR(&_23$$32);
				zephir_create_closure_ex(&_23$$32, NULL, phalcon_94__closure_ce, SL("__invoke"));
				ZEPHIR_OBS_NVAR(&_24$$32);
				zephir_array_fetch_key(&_24$$32, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1624);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_25$$32);
				ZVAL_STRING(&_25$$32, "/\\\\.|'/s");
				ZEPHIR_CALL_FUNCTION(&_26$$32, "preg_replace_callback", &_14, 228, &_25$$32, &_23$$32, &_24$$32);
				zephir_check_call_status();
				ZEPHIR_CONCAT_SVS(&exprCode, "'", &_26$$32, "'");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_27$$33);
				ZEPHIR_INIT_NVAR(&_27$$33);
				zephir_create_closure_ex(&_27$$33, NULL, phalcon_95__closure_ce, SL("__invoke"));
				ZEPHIR_OBS_NVAR(&_28$$33);
				zephir_array_fetch_key(&_28$$33, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1644);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_29$$33);
				ZVAL_STRING(&_29$$33, "/\\\\.|[\"$]/s");
				ZEPHIR_CALL_FUNCTION(&_30$$33, "preg_replace_callback", &_14, 228, &_29$$33, &_27$$33, &_28$$33);
				zephir_check_call_status();
				ZEPHIR_CONCAT_SVS(&exprCode, "\"", &_30$$33, "\"");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_15: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZVAL_STRING(&exprCode, "null");
			goto zephir_switch_0_end;
		zephir_switch_0_clause_16: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZVAL_STRING(&exprCode, "false");
			goto zephir_switch_0_end;
		zephir_switch_0_clause_17: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZVAL_STRING(&exprCode, "true");
			goto zephir_switch_0_end;
		zephir_switch_0_clause_18: ;
			ZEPHIR_OBS_NVAR(&_31$$37);
			zephir_array_fetch_key(&_31$$37, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1662);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SV(&exprCode, "$", &_31$$37);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_19: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " && ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_20: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " || ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_21: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " <= ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_22: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " >= ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_23: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " == ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_24: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " != ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_25: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " === ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_26: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSV(&exprCode, &leftCode, " !== ", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_27: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "range(", &leftCode, ", ", &rightCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_28: ;
			if (doubleQuotes) {
				ZVAL_BOOL(&_32$$47, 1);
			} else {
				ZVAL_BOOL(&_32$$47, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&exprCode, this_ptr, "functionCall", &_zephir_call_cache[7], &expr, &_32$$47);
			zephir_check_call_status();
			goto zephir_switch_0_end;
		zephir_switch_0_clause_29: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_30: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_VSVS(&exprCode, &leftCode, "[", &rightCode, "]");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_31: ;
			ZEPHIR_OBS_NVAR(&start);
			_33$$50 = zephir_array_isset_key_fetch(&start, &expr, ZEPHIR_INTERNED(_zephir_interned[8], "start"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_33$$50) {
				if (doubleQuotes) {
					ZVAL_BOOL(&_34$$51, 1);
				} else {
					ZVAL_BOOL(&_34$$51, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&startCode, this_ptr, "expression", &_zephir_call_cache[8], &start, &_34$$51);
				zephir_check_call_status();
			} else {
				ZEPHIR_INIT_NVAR(&startCode);
				ZVAL_STRING(&startCode, "null");
			}
			ZEPHIR_OBS_NVAR(&end);
			_35$$50 = zephir_array_isset_key_fetch(&end, &expr, ZEPHIR_INTERNED(_zephir_interned[9], "end"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_35$$50) {
				if (doubleQuotes) {
					ZVAL_BOOL(&_36$$53, 1);
				} else {
					ZVAL_BOOL(&_36$$53, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&endCode, this_ptr, "expression", &_zephir_call_cache[9], &end, &_36$$53);
				zephir_check_call_status();
			} else {
				ZEPHIR_INIT_NVAR(&endCode);
				ZVAL_STRING(&endCode, "null");
			}
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVSVS(&exprCode, "$this->slice(", &leftCode, ", ", &startCode, ", ", &endCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_32: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!isset(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_33: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "isset(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_34: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!empty(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_35: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "empty(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_36: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!(((", &leftCode, ") % 2) == 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_37: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "(((", &leftCode, ") % 2) == 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_38: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!(((", &leftCode, ") % 2) != 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_39: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "(((", &leftCode, ") % 2) != 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_40: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!is_numeric(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_41: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "is_numeric(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_42: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "!is_scalar(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_43: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVS(&exprCode, "is_scalar(", &leftCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_44: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "!(is_array(", &leftCode, ") || (", &leftCode, ") instanceof Traversable)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_45: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "(is_array(", &leftCode, ") || (", &leftCode, ") instanceof Traversable)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_46: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "$this->isIncluded(", &leftCode, ", ", &rightCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_47: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVS(&exprCode, "!$this->isIncluded(", &leftCode, ", ", &rightCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_48: ;
			ZEPHIR_OBS_NVAR(&_38$$71);
			zephir_array_fetch_key(&_38$$71, &expr, ZEPHIR_INTERNED(_zephir_interned[10], "ternary"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1801);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (doubleQuotes) {
				ZVAL_BOOL(&_39$$71, 1);
			} else {
				ZVAL_BOOL(&_39$$71, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&_37$$71, this_ptr, "expression", &_zephir_call_cache[10], &_38$$71, &_39$$71);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SVSVSVS(&exprCode, "(", &_37$$71, " ? ", &leftCode, " : ", &rightCode, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_49: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SV(&exprCode, "-", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_50: ;
			ZEPHIR_INIT_NVAR(&exprCode);
			ZEPHIR_CONCAT_SV(&exprCode, "+", &rightCode);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_51: ;
			ZEPHIR_OBS_NVAR(&exprCode);
			zephir_array_fetch_key(&exprCode, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1813);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_52: ;
			ZEPHIR_INIT_NVAR(&_40$$75);
			object_init_ex(&_40$$75, phalcon_mvc_view_engine_volt_exceptions_unknownvoltexpression_ce);
			zephir_constructor_start(&_40$$75);
			_41$$75 = zephir_get_intval(&type);
			ZEPHIR_OBS_NVAR(&_42$$75);
			zephir_array_fetch_key(&_42$$75, &expr, ZEPHIR_INTERNED(_zephir_interned[11], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1817);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_cast_to_string(&_43$$75, &_42$$75);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_44$$75);
			zephir_array_fetch_key(&_44$$75, &expr, ZEPHIR_INTERNED(_zephir_interned[12], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1817);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_45$$75, _41$$75);
			ZVAL_LONG(&_46$$75, zephir_get_intval(&_44$$75));
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_40$$75, "__construct", &_zephir_call_cache[11], &_45$$75, &_43$$75, &_46$$75);
			zephir_check_call_status();
			zephir_constructor_finish(&_40$$75);
			zephir_throw_exception_debug(&_40$$75, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1817);
			ZEPHIR_MM_RESTORE();
			return;
		zephir_switch_0_end: ;

		break;
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exprLevel"), 1232, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&exprCode);
}

/**
 * Fires an event to registered extensions
 *
 * @phpstan-param array<array-key, mixed> $arguments
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, fireExtensionEvent)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments, _5$$5, _6$$6;
	zval name_zv, *arguments_param = NULL, extensions, extension, status, _0, _1, *_3;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&extensions);
	ZVAL_UNDEF(&extension);
	ZVAL_UNDEF(&status);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(name)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		arguments_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	if (!arguments_param) {
		ZEPHIR_INIT_VAR(&arguments);
		array_init(&arguments);
	} else {
		zephir_get_arrval(&arguments, arguments_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extensions"), 1219, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&extensions, &_0);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &extensions, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&extension);
		ZVAL_COPY_DEREF(&extension, _3);
			if ((zephir_method_exists(&extension, &name_zv)  == SUCCESS)) {
				if (!(ZEPHIR_IS_EMPTY(&arguments))) {
					ZEPHIR_INIT_NVAR(&_5$$5);
					zephir_create_array(&_5$$5, 2, 0);
					zephir_array_fast_append(&_5$$5, &extension);
					zephir_array_fast_append(&_5$$5, &name_zv);
					ZEPHIR_INIT_NVAR(&status);
					ZEPHIR_CALL_USER_FUNC_ARRAY(&status, &_5$$5, &arguments);
					zephir_check_call_status();
				} else {
					ZEPHIR_INIT_NVAR(&_6$$6);
					zephir_create_array(&_6$$6, 2, 0);
					zephir_array_fast_append(&_6$$6, &extension);
					zephir_array_fast_append(&_6$$6, &name_zv);
					ZEPHIR_INIT_NVAR(&status);
					ZEPHIR_CALL_USER_FUNC(&status, &_6$$6);
					zephir_check_call_status();
				}
				if (Z_TYPE_P(&status) == IS_STRING) {
					RETURN_CCTOR(&status);
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Resolves function intermediate code into PHP function calls
 *
 * @phpstan-param mvc_volt_node $expr
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, functionCall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[43];
	zval _8$$9, _10$$9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool doubleQuotes = 0, _0, _13$$5, _14$$5, _15$$5, _16$$5, _17$$5, _26$$5, _35$$5, _36$$5, _37$$5, _38$$5, _39$$5, _40$$5, _41$$5, _42$$5, _5$$8, _20$$16, _21$$16, _25$$26, _33$$29;
	zval *expr_param = NULL, *doubleQuotes_param = NULL, __$true, arguments, arrayHelpers, block, currentBlock, definition, escapedCode, exprLevel, extendedBlocks, extensions, functions, method, name, nameExpr, nameType, tagService, code, funcArguments, _43, _44, _1$$3, _2$$5, _23$$5, _24$$5, _27$$5, _28$$5, _29$$5, _4$$6, _7$$9, _9$$9, _11$$9, _12$$9, _18$$15, _19$$16, _22$$17, _30$$28, _31$$28, _32$$28, _34$$30;
	zval expr, _3$$6, _6$$12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_3$$6);
	ZVAL_UNDEF(&_6$$12);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&arrayHelpers);
	ZVAL_UNDEF(&block);
	ZVAL_UNDEF(&currentBlock);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&escapedCode);
	ZVAL_UNDEF(&exprLevel);
	ZVAL_UNDEF(&extendedBlocks);
	ZVAL_UNDEF(&extensions);
	ZVAL_UNDEF(&functions);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&nameExpr);
	ZVAL_UNDEF(&nameType);
	ZVAL_UNDEF(&tagService);
	ZVAL_UNDEF(&code);
	ZVAL_UNDEF(&funcArguments);
	ZVAL_UNDEF(&_43);
	ZVAL_UNDEF(&_44);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_23$$5);
	ZVAL_UNDEF(&_24$$5);
	ZVAL_UNDEF(&_27$$5);
	ZVAL_UNDEF(&_28$$5);
	ZVAL_UNDEF(&_29$$5);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_9$$9);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_18$$15);
	ZVAL_UNDEF(&_19$$16);
	ZVAL_UNDEF(&_22$$17);
	ZVAL_UNDEF(&_30$$28);
	ZVAL_UNDEF(&_31$$28);
	ZVAL_UNDEF(&_32$$28);
	ZVAL_UNDEF(&_34$$30);
	ZVAL_UNDEF(&_8$$9);
	ZVAL_UNDEF(&_10$$9);
	ZEND_TLS zend_string *_zephir_interned[28];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(doubleQuotes)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 43, __func__);
	zephir_fetch_params(1, 1, 1, &expr_param, &doubleQuotes_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&code);
	ZVAL_NULL(&code);
	ZEPHIR_INIT_VAR(&funcArguments);
	ZVAL_NULL(&funcArguments);
	zephir_memory_observe(&nameExpr);
	zephir_array_fetch_key(&nameExpr, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1880);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&nameType);
	zephir_array_fetch_key(&nameType, &nameExpr, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1881);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&funcArguments);
	_0 = zephir_array_isset_key_fetch(&funcArguments, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		if (doubleQuotes) {
			ZVAL_BOOL(&_1$$3, 1);
		} else {
			ZVAL_BOOL(&_1$$3, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&arguments, this_ptr, "expression", &_zephir_call_cache[0], &funcArguments, &_1$$3);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&arguments);
		ZVAL_STRING(&arguments, "");
	}
	if (ZEPHIR_IS_LONG(&nameType, 265)) {
		zephir_memory_observe(&name);
		zephir_array_fetch_key(&name, &nameExpr, ZEPHIR_INTERNED(_zephir_interned[3], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1898);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_2$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "extensions"), 1219, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&extensions, &_2$$5);
		if (!(ZEPHIR_IS_EMPTY(&extensions))) {
			ZEPHIR_INIT_VAR(&_3$$6);
			zephir_create_array(&_3$$6, 3, 0);
			zephir_array_fast_append(&_3$$6, &name);
			zephir_array_fast_append(&_3$$6, &arguments);
			zephir_array_fast_append(&_3$$6, &funcArguments);
			ZEPHIR_INIT_VAR(&_4$$6);
			ZVAL_STRING(&_4$$6, "compileFunction");
			ZEPHIR_CALL_METHOD_CACHED(&code, this_ptr, "fireExtensionEvent", &_zephir_call_cache[1], &_4$$6, &_3$$6);
			zephir_check_call_status();
			if (Z_TYPE_P(&code) == IS_STRING) {
				RETURN_CCTOR(&code);
			}
		}
		zephir_read_property_cached(&_2$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "functions"), 1221, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&functions, &_2$$5);
		if (Z_TYPE_P(&functions) == IS_ARRAY) {
			zephir_memory_observe(&definition);
			_5$$8 = zephir_array_isset_fetch(&definition, &functions, &name, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_5$$8) {
				if (Z_TYPE_P(&definition) == IS_STRING) {
					ZEPHIR_CONCAT_VSVS(return_value, &definition, "(", &arguments, ")");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					RETURN_MM();
				}
				if (Z_TYPE_P(&definition) == IS_OBJECT) {
					if (zephir_is_instance_of(&definition, SL("Closure"))) {
						ZEPHIR_INIT_VAR(&_6$$12);
						zephir_create_array(&_6$$12, 2, 0);
						zephir_array_fast_append(&_6$$12, &arguments);
						zephir_array_fast_append(&_6$$12, &funcArguments);
						ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &definition, &_6$$12);
						zephir_check_call_status();
						RETURN_MM();
					}
				}
				ZEPHIR_INIT_VAR(&_7$$9);
				object_init_ex(&_7$$9, phalcon_mvc_view_engine_volt_exceptions_invaliduserfunctiondefinition_ce);
				zephir_constructor_start(&_7$$9);
				zephir_cast_to_string(&_8$$9, &name);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&_9$$9);
				zephir_array_fetch_key(&_9$$9, &expr, ZEPHIR_INTERNED(_zephir_interned[6], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1947);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_10$$9, &_9$$9);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&_11$$9);
				zephir_array_fetch_key(&_11$$9, &expr, ZEPHIR_INTERNED(_zephir_interned[7], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1947);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZVAL_LONG(&_12$$9, zephir_get_intval(&_11$$9));
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$9, "__construct", &_zephir_call_cache[2], &_8$$9, &_10$$9, &_12$$9);
				zephir_check_call_status();
				zephir_constructor_finish(&_7$$9);
				zephir_throw_exception_debug(&_7$$9, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 1947);
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		_13$$5 = ZEPHIR_IS_STRING(&name, "get_content");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_14$$5 = _13$$5;
		if (!(_14$$5)) {
			_15$$5 = ZEPHIR_IS_STRING(&name, "content");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_14$$5 = _15$$5;
		}
		if (_14$$5) {
			RETURN_MM_STRING("$this->getContent()");
		}
		_16$$5 = ZEPHIR_IS_STRING(&name, "partial");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_16$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->partial(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		_17$$5 = ZEPHIR_IS_STRING(&name, "super");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_17$$5) {
			zephir_read_property_cached(&_18$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "extendedBlocks"), 1233, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&extendedBlocks, &_18$$15);
			if (Z_TYPE_P(&extendedBlocks) == IS_ARRAY) {
				zephir_read_property_cached(&_19$$16, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "currentBlock"), 1234, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&currentBlock, &_19$$16);
				_20$$16 = Z_TYPE_P(&currentBlock) != IS_NULL;
				if (_20$$16) {
					zephir_memory_observe(&block);
					_21$$16 = zephir_array_isset_fetch(&block, &extendedBlocks, &currentBlock, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_20$$16 = _21$$16;
				}
				if (_20$$16) {
					zephir_read_property_cached(&_22$$17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "exprLevel"), 1232, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&exprLevel, &_22$$17);
					if (Z_TYPE_P(&block) == IS_ARRAY) {
						ZEPHIR_CALL_METHOD_CACHED(&code, this_ptr, "statementListOrExtends", &_zephir_call_cache[3], &block);
						zephir_check_call_status();
						if (ZEPHIR_IS_LONG(&exprLevel, 1)) {
							ZEPHIR_CPY_WRT(&escapedCode, &code);
						} else {
							ZEPHIR_INIT_NVAR(&escapedCode);
							zephir_addslashes(&escapedCode, &code);
						}
					} else {
						if (ZEPHIR_IS_LONG(&exprLevel, 1)) {
							ZEPHIR_CPY_WRT(&escapedCode, &block);
						} else {
							ZEPHIR_INIT_NVAR(&escapedCode);
							zephir_addslashes(&escapedCode, &block);
						}
					}
					if (ZEPHIR_IS_LONG(&exprLevel, 1)) {
						RETURN_CCTOR(&escapedCode);
					}
					ZEPHIR_CONCAT_SVS(return_value, "'", &escapedCode, "'");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					RETURN_MM();
				}
			}
			RETURN_MM_STRING("''");
		}
		if (ZEPHIR_IS_STRING_IDENTICAL(&name, "preload")) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->preload(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		ZEPHIR_INIT_VAR(&_23$$5);
		zephir_camelize(&_23$$5, &name, NULL );
		ZEPHIR_CALL_FUNCTION(&method, "lcfirst", NULL, 56, &_23$$5);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&arrayHelpers);
		zephir_create_array(&arrayHelpers, 16, 0);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[11], "link_to"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[12], "image"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[13], "form_legacy"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[14], "submit_button"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[15], "radio_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[16], "check_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[17], "file_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[18], "hidden_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[19], "password_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[20], "text_area"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[21], "text_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[22], "email_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[23], "date_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[24], "tel_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[25], "numeric_field"), &__$true, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&arrayHelpers, ZEPHIR_INTERNED(_zephir_interned[26], "image_input"), &__$true, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_24$$5);
		ZVAL_STRING(&_24$$5, "Phalcon\\Tag");
		if ((zephir_method_exists(&_24$$5, &method)  == SUCCESS)) {
			_25$$26 = zephir_array_isset_value(&arrayHelpers, &name);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_25$$26) {
				ZEPHIR_CONCAT_SVSVS(return_value, "\\Phalcon\\Tag::", &method, "([", &arguments, "])");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM();
			}
			ZEPHIR_CONCAT_SVSVS(return_value, "\\Phalcon\\Tag::", &method, "(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		zephir_read_property_cached(&_2$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[27], "container"), 1224, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_26$$5 = Z_TYPE_P(&_2$$5) != IS_NULL;
		if (_26$$5) {
			zephir_read_property_cached(&_27$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[27], "container"), 1224, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_29$$5);
			ZVAL_STRING(&_29$$5, "tag");
			ZEPHIR_CALL_METHOD_CACHED(&_28$$5, &_27$$5, "has", &_zephir_call_cache[4], &_29$$5);
			zephir_check_call_status();
			_26$$5 = ZEPHIR_IS_TRUE_IDENTICAL(&_28$$5);
		}
		if (_26$$5) {
			zephir_read_property_cached(&_30$$28, this_ptr, ZEPHIR_INTERNED(_zephir_interned[27], "container"), 1224, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_31$$28);
			ZVAL_STRING(&_31$$28, "tag");
			ZEPHIR_CALL_METHOD_CACHED(&tagService, &_30$$28, "get", &_zephir_call_cache[5], &_31$$28);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_32$$28, &tagService, "has", &_zephir_call_cache[6], &name);
			zephir_check_call_status();
			if (ZEPHIR_IS_TRUE_IDENTICAL(&_32$$28)) {
				ZEPHIR_INIT_NVAR(&funcArguments);
				ZVAL_NULL(&funcArguments);
				ZEPHIR_OBS_NVAR(&funcArguments);
				_33$$29 = zephir_array_isset_key_fetch(&funcArguments, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "arguments"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_33$$29) {
					ZVAL_BOOL(&_34$$30, 1);
					ZEPHIR_CALL_METHOD_CACHED(&arguments, this_ptr, "expression", &_zephir_call_cache[7], &funcArguments, &_34$$30);
					zephir_check_call_status();
				} else {
					ZEPHIR_INIT_NVAR(&arguments);
					ZVAL_STRING(&arguments, "");
				}
				ZEPHIR_CONCAT_SVSVS(return_value, "$this->tag->", &name, "(", &arguments, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM();
			}
		}
		_35$$5 = ZEPHIR_IS_STRING(&name, "url");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_35$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->url->get(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		_36$$5 = ZEPHIR_IS_STRING(&name, "static_url");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_36$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->url->getStatic(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		_37$$5 = ZEPHIR_IS_STRING(&name, "date");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_37$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "date(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		_38$$5 = ZEPHIR_IS_STRING(&name, "time");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_38$$5) {
			RETURN_MM_STRING("time()");
		}
		_39$$5 = ZEPHIR_IS_STRING(&name, "dump");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_39$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "var_dump(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		_40$$5 = ZEPHIR_IS_STRING(&name, "version");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_40$$5) {
			RETURN_MM_STRING("(new Phalcon\\Support\\Version)->get()");
		}
		_41$$5 = ZEPHIR_IS_STRING(&name, "version_id");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_41$$5) {
			RETURN_MM_STRING("(new Phalcon\\Support\\Version)->getId()");
		}
		_42$$5 = ZEPHIR_IS_STRING(&name, "constant");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_42$$5) {
			ZEPHIR_CONCAT_SVS(return_value, "constant(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		ZEPHIR_CONCAT_SVSVS(return_value, "$this->callMacro('", &name, "', [", &arguments, "])");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (doubleQuotes) {
		ZVAL_BOOL(&_44, 1);
	} else {
		ZVAL_BOOL(&_44, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_43, this_ptr, "expression", &_zephir_call_cache[8], &nameExpr, &_44);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSVS(return_value, &_43, "(", &arguments, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Returns the path to the last compiled template
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getCompiledTemplatePath)
{

	RETURN_MEMBER_TYPED(getThis(), "compiledTemplatePath", IS_STRING);
}

/**
 * Returns the internal dependency injector
 *
 * @return DiInterface
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getDI)
{

	RETURN_MEMBER(getThis(), "container");
}

/**
 * Returns the list of extensions registered in Volt
 *
 * @phpstan-return list<object>
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getExtensions)
{

	RETURN_MEMBER_TYPED(getThis(), "extensions", IS_ARRAY);
}

/**
 * Register the user registered filters
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getFilters)
{

	RETURN_MEMBER_TYPED(getThis(), "filters", IS_ARRAY);
}

/**
 * Register the user registered functions
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getFunctions)
{

	RETURN_MEMBER_TYPED(getThis(), "functions", IS_ARRAY);
}

/**
 * Returns a compiler's option
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getOption)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval option_zv, value, _0;
	zend_string *option = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&option_zv);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(option)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&option_zv);
	ZVAL_STR_COPY(&option_zv, option);
	zephir_memory_observe(&value);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "options"), 1225, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&value, &_0, &option_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		RETURN_MM_NULL();
	}
	RETURN_CCTOR(&value);
}

/**
 * Returns the compiler options
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getOptions)
{

	RETURN_MEMBER_TYPED(getThis(), "options", IS_ARRAY);
}

/**
 * Returns the path that is currently being compiled
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getTemplatePath)
{

	RETURN_MEMBER_TYPED(getThis(), "currentPath", IS_STRING);
}

/**
 * Return a unique prefix to be used as prefix for compiled variables and
 * contexts
 *
 * @return string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getUniquePrefix)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _7$$5;
	zval _0, _3, _8, _1$$3, _2$$3, _4$$4, _5$$5, _6$$5, _9$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "currentPath"), 1229, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_unique_path_key(&_1$$3, &_2$$3);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, &_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_3);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_3) == IS_OBJECT) {
		zephir_memory_observe(&_4$$4);
		zephir_read_property_cached(&_4$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (zephir_is_instance_of(&_4$$4, SL("Closure"))) {
			ZEPHIR_INIT_VAR(&_5$$5);
			zephir_memory_observe(&_6$$5);
			zephir_read_property_cached(&_6$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_7$$5);
			zephir_create_array(&_7$$5, 1, 0);
			zephir_array_fast_append(&_7$$5, this_ptr);
			ZEPHIR_CALL_USER_FUNC_ARRAY(&_5$$5, &_6$$5, &_7$$5);
			zephir_check_call_status();
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, &_5$$5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_memory_observe(&_8);
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(Z_TYPE_P(&_8) != IS_STRING)) {
		ZEPHIR_INIT_VAR(&_9$$6);
		object_init_ex(&_9$$6, phalcon_mvc_view_engine_volt_exceptions_invalidcompilationprefix_ce);
		zephir_constructor_start(&_9$$6);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$6, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$6);
		zephir_throw_exception_debug(&_9$$6, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2230);
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "prefix", IS_STRING);
}

/**
 * Parses a Volt template returning its intermediate representation
 *
 *```php
 * print_r(
 *     $compiler->parse("{{ 3 + 2 }}")
 * );
 *```
 *
 * @phpstan-return mvc_volt_node
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, parse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval viewCode_zv, currentPath;
	zend_string *viewCode = NULL;

	ZVAL_UNDEF(&viewCode_zv);
	ZVAL_UNDEF(&currentPath);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(viewCode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&viewCode_zv);
	ZVAL_STR_COPY(&viewCode_zv, viewCode);
	ZEPHIR_INIT_VAR(&currentPath);
	ZVAL_STRING(&currentPath, "eval code");
	ZEPHIR_LAST_CALL_STATUS = phvolt_parse_view(return_value, &viewCode_zv, &currentPath);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolves filter intermediate code into a valid PHP expression
 *
 * @phpstan-param mvc_volt_node $test
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, resolveTest)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _0$$3, _1$$3, _2$$3, _3$$3, _4$$3, _5$$3, _6$$10, _7$$11, _8$$11, _9$$11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *left = NULL;
	zval *test_param = NULL, left_zv, type, name, testName, _16, _10$$12, _11$$12, _12$$13, _13$$13, _14$$14, _15$$14;
	zval test;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&test);
	ZVAL_UNDEF(&left_zv);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&testName);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_10$$12);
	ZVAL_UNDEF(&_11$$12);
	ZVAL_UNDEF(&_12$$13);
	ZVAL_UNDEF(&_13$$13);
	ZVAL_UNDEF(&_14$$14);
	ZVAL_UNDEF(&_15$$14);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(test, test_param)
		Z_PARAM_STR(left)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	test_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&test, test_param);
	zephir_memory_observe(&left_zv);
	ZVAL_STR_COPY(&left_zv, left);
	zephir_memory_observe(&type);
	zephir_array_fetch_key(&type, &test, ZEPHIR_INTERNED(_zephir_interned[0], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2265);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&type, 265)) {
		zephir_memory_observe(&name);
		zephir_array_fetch_key(&name, &test, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2271);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0$$3 = ZEPHIR_IS_STRING(&name, "empty");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_0$$3) { goto zephir_switch_0_clause_0; }
		_1$$3 = ZEPHIR_IS_STRING(&name, "even");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) { goto zephir_switch_0_clause_1; }
		_2$$3 = ZEPHIR_IS_STRING(&name, "odd");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$3) { goto zephir_switch_0_clause_2; }
		_3$$3 = ZEPHIR_IS_STRING(&name, "numeric");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_3$$3) { goto zephir_switch_0_clause_3; }
		_4$$3 = ZEPHIR_IS_STRING(&name, "scalar");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_4$$3) { goto zephir_switch_0_clause_4; }
		_5$$3 = ZEPHIR_IS_STRING(&name, "iterable");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_5$$3) { goto zephir_switch_0_clause_5; }
		goto zephir_switch_0_end;
		zephir_switch_0_clause_0: ;
			ZEPHIR_CONCAT_SVS(return_value, "empty(", &left_zv, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_clause_1: ;
			ZEPHIR_CONCAT_SVS(return_value, "(((", &left_zv, ") % 2) == 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_clause_2: ;
			ZEPHIR_CONCAT_SVS(return_value, "(((", &left_zv, ") % 2) != 0)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_clause_3: ;
			ZEPHIR_CONCAT_SVS(return_value, "is_numeric(", &left_zv, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_clause_4: ;
			ZEPHIR_CONCAT_SVS(return_value, "is_scalar(", &left_zv, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_clause_5: ;
			ZEPHIR_CONCAT_SVSVS(return_value, "(is_array(", &left_zv, ") || (", &left_zv, ") instanceof Traversable)");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		zephir_switch_0_end: ;

	}
	if (ZEPHIR_IS_LONG(&type, 350)) {
		zephir_memory_observe(&testName);
		zephir_array_fetch_key(&testName, &test, ZEPHIR_INTERNED(_zephir_interned[2], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2294);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&name);
		_6$$10 = zephir_array_isset_key_fetch(&name, &testName, ZEPHIR_INTERNED(_zephir_interned[1], "value"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_6$$10) {
			_7$$11 = ZEPHIR_IS_STRING(&name, "divisibleby");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_7$$11) { goto zephir_switch_1_clause_0; }
			_8$$11 = ZEPHIR_IS_STRING(&name, "sameas");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_8$$11) { goto zephir_switch_1_clause_1; }
			_9$$11 = ZEPHIR_IS_STRING(&name, "type");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_9$$11) { goto zephir_switch_1_clause_2; }
			goto zephir_switch_1_end;
			zephir_switch_1_clause_0: ;
				zephir_memory_observe(&_11$$12);
				zephir_array_fetch_key(&_11$$12, &test, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2299);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_10$$12, this_ptr, "expression", &_zephir_call_cache[0], &_11$$12);
				zephir_check_call_status();
				ZEPHIR_CONCAT_SVSVS(return_value, "(((", &left_zv, ") % (", &_10$$12, ")) == 0)");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM();
			zephir_switch_1_clause_1: ;
				zephir_memory_observe(&_13$$13);
				zephir_array_fetch_key(&_13$$13, &test, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2301);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_12$$13, this_ptr, "expression", &_zephir_call_cache[1], &_13$$13);
				zephir_check_call_status();
				ZEPHIR_CONCAT_SVSVS(return_value, "(", &left_zv, ") === (", &_12$$13, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM();
			zephir_switch_1_clause_2: ;
				zephir_memory_observe(&_15$$14);
				zephir_array_fetch_key(&_15$$14, &test, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2303);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_14$$14, this_ptr, "expression", &_zephir_call_cache[2], &_15$$14);
				zephir_check_call_status();
				ZEPHIR_CONCAT_SVSVS(return_value, "gettype(", &left_zv, ") === (", &_14$$14, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM();
			zephir_switch_1_end: ;

		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_16, this_ptr, "expression", &_zephir_call_cache[3], &test);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSV(return_value, &left_zv, " == ", &_16);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Sets the dependency injector
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, setDI)
{
	zval *container, container_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1224, container);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Sets a single compiler option
 *
 * @param mixed value
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, setOption)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval option_zv, *value, value_sub, _0;
	zend_string *option = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&option_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(option)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&option_zv);
	ZVAL_STR_COPY(&option_zv, option);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "options"), 1225, &option_zv, value);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "virtualPaths"), 1226, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Sets the compiler options
 *
 * @phpstan-param array<string, mixed> $options
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, setOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *options_param = NULL, _0;
	zval options;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "options"), 1225, &options);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "virtualPaths"), 1226, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Set a unique prefix to be used as prefix for compiled variables
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, setUniquePrefix)
{
	zval prefix_zv;
	zend_string *prefix = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&prefix_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(prefix)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&prefix_zv, prefix);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "prefix"), 1235, &prefix_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Compiles a Volt source code returning a PHP plain version
 *
 * @phpstan-return array<array-key, mixed>|string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, compileSource)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zephir_foreach_cursor _11$$7;
	HashPosition _9$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool extendsMode = 0, _1$$3, _12$$12;
	zval viewCode_zv, *extendsMode_param = NULL, __$true, __$false, __$null, currentPath, intermediate, extended, finalCompilation, blocks, extendedBlocks, name, block, blockCompilation, localBlock, compilation, options, autoescape, _0, _6, _2$$5, _3$$5, _4$$5, _5$$6, _7$$7, _8$$7, *_10$$7, _13$$23;
	zend_string *viewCode = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&viewCode_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&currentPath);
	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&extended);
	ZVAL_UNDEF(&finalCompilation);
	ZVAL_UNDEF(&blocks);
	ZVAL_UNDEF(&extendedBlocks);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&block);
	ZVAL_UNDEF(&blockCompilation);
	ZVAL_UNDEF(&localBlock);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&autoescape);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_13$$23);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(viewCode)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		extendsMode_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&viewCode_zv);
	ZVAL_STR_COPY(&viewCode_zv, viewCode);
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (0) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "extendedBlocks"), 1233, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "extendedBlocks"), 1233, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "blocks"), 1237, &__$null);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "level"), 1238, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "foreachLevel"), 1222, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "blockLevel"), 1239, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "exprLevel"), 1232, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "currentPath"), 1229, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&currentPath, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "options"), 1225, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&options, &_0);
	if (Z_TYPE_P(&options) == IS_ARRAY) {
		zephir_memory_observe(&autoescape);
		_1$$3 = zephir_array_isset_key_fetch(&autoescape, &options, ZEPHIR_INTERNED(_zephir_interned[9], "autoescape"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			if (UNEXPECTED(((Z_TYPE_P(&autoescape) == IS_TRUE || Z_TYPE_P(&autoescape) == IS_FALSE) != 1))) {
				ZEPHIR_INIT_VAR(&_2$$5);
				object_init_ex(&_2$$5, phalcon_mvc_view_engine_volt_exceptions_invalidoptiontype_ce);
				zephir_constructor_start(&_2$$5);
				ZEPHIR_INIT_VAR(&_3$$5);
				ZVAL_STRING(&_3$$5, "autoescape");
				ZEPHIR_INIT_VAR(&_4$$5);
				ZVAL_STRING(&_4$$5, "bool");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[0], &_3$$5, &_4$$5);
				zephir_check_call_status();
				zephir_constructor_finish(&_2$$5);
				zephir_throw_exception_debug(&_2$$5, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2402);
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "autoescape"), 1228, &autoescape);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_INIT_VAR(&intermediate);
	ZEPHIR_LAST_CALL_STATUS = phvolt_parse_view(&intermediate, &viewCode_zv, &currentPath);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&intermediate) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_5$$6);
		object_init_ex(&_5$$6, phalcon_mvc_view_engine_volt_exceptions_invalidintermediaterepresentation_ce);
		zephir_constructor_start(&_5$$6);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$6, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$6);
		zephir_throw_exception_debug(&_5$$6, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2415);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (extendsMode) {
		ZVAL_BOOL(&_0, 1);
	} else {
		ZVAL_BOOL(&_0, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&compilation, this_ptr, "statementList", &_zephir_call_cache[2], &intermediate, &_0);
	zephir_check_call_status();
	zephir_read_property_cached(&_6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&extended, &_6);
	if (ZEPHIR_IS_TRUE_IDENTICAL(&extended)) {
		ZEPHIR_INIT_VAR(&finalCompilation);
		if (extendsMode == 1) {
			array_init(&finalCompilation);
		} else {
			ZVAL_NULL(&finalCompilation);
		}
		zephir_read_property_cached(&_7$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "blocks"), 1237, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&blocks, &_7$$7);
		zephir_read_property_cached(&_7$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "extendedBlocks"), 1233, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&extendedBlocks, &_7$$7);
		if (Z_TYPE_P(&blocks) != IS_ARRAY) {
			ZEPHIR_INIT_NVAR(&blocks);
			array_init(&blocks);
		}
		ZEPHIR_INIT_NVAR(&_8$$7);
		_9$$7 = zephir_foreach_init(&_8$$7, &extendedBlocks, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_11$$7 = zephir_foreach_cursor_at(&_8$$7, _9$$7, 0);
		while (1) {
			_10$$7 = zephir_foreach_next(&_8$$7, &_11$$7, 0, &_7$$7);
			if (!_10$$7) {
				break;
			}
			ZEPHIR_INIT_NVAR(&block);
			ZVAL_COPY_DEREF(&block, _10$$7);
			ZEPHIR_INIT_NVAR(&name);
			ZVAL_COPY_VALUE(&name, &_7$$7);
				if (Z_TYPE_P(&name) == IS_STRING) {
					_12$$12 = zephir_array_key_exists(&blocks, &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_12$$12) {
						ZEPHIR_OBS_NVAR(&localBlock);
						zephir_array_fetch(&localBlock, &blocks, &name, PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2456);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "currentBlock"), 1234, &name);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (Z_TYPE_P(&localBlock) == IS_NULL) {
							ZEPHIR_INIT_NVAR(&localBlock);
							array_init(&localBlock);
						}
						ZEPHIR_CALL_METHOD_CACHED(&blockCompilation, this_ptr, "statementList", &_zephir_call_cache[3], &localBlock);
						zephir_check_call_status();
					} else {
						if (Z_TYPE_P(&block) == IS_ARRAY) {
							ZEPHIR_CALL_METHOD_CACHED(&blockCompilation, this_ptr, "statementList", &_zephir_call_cache[4], &block);
							zephir_check_call_status();
						} else {
							ZEPHIR_CPY_WRT(&blockCompilation, &block);
						}
					}
					if (extendsMode) {
						zephir_array_update_zval(&finalCompilation, &name, &blockCompilation, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_concat_self(&finalCompilation, &blockCompilation);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					if (extendsMode) {
						zephir_array_append(&finalCompilation, &block, PH_SEPARATE, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2489);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						zephir_concat_self(&finalCompilation, &block);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_8$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&finalCompilation);
	}
	if (extendsMode) {
		zephir_read_property_cached(&_13$$23, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "blocks"), 1237, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&blocks, &_13$$23);
		if (Z_TYPE_P(&blocks) != IS_ARRAY) {
			ZEPHIR_INIT_NVAR(&blocks);
			array_init(&blocks);
		}
		RETURN_CCTOR(&blocks);
	}
	RETURN_CCTOR(&compilation);
}

/**
 * Gets the final path with VIEW
 *
 * @return string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, getFinalPath)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _8$$6;
	HashPosition _6$$6;
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval path_zv, view, viewsDirs, viewsDir, _0, _4, _2$$4, _3$$4, _5$$6, *_7$$6, _9$$7, _10$$7;
	zend_string *path = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&view);
	ZVAL_UNDEF(&viewsDirs);
	ZVAL_UNDEF(&viewsDir);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_10$$7);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	ZEPHIR_INIT_VAR(&viewsDir);
	ZVAL_STRING(&viewsDir, "");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "isAbsolutePath", &_zephir_call_cache[0], &path_zv);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		RETURN_MM_STR(zend_string_copy(path));
	}
	_1 = zephir_start_with_str(&path_zv, SL("./"));
	if (!(_1)) {
		_1 = zephir_start_with_str(&path_zv, SL("../"));
	}
	if (_1) {
		zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "currentPath"), 1229, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(&_3$$4, "dirname", NULL, 239, &_2$$4);
		zephir_check_call_status();
		ZEPHIR_CONCAT_VSV(return_value, &_3$$4, "/", &path_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "view"), 1218, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&view, &_4);
	if (Z_TYPE_P(&view) == IS_OBJECT) {
		ZEPHIR_CALL_METHOD_CACHED(&viewsDirs, &view, "getViewsDir", &_zephir_call_cache[1]);
		zephir_check_call_status();
		if (Z_TYPE_P(&viewsDirs) == IS_ARRAY) {
			ZEPHIR_INIT_NVAR(&_5$$6);
			_6$$6 = zephir_foreach_init(&_5$$6, &viewsDirs, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$6 = zephir_foreach_cursor_at(&_5$$6, _6$$6, 0);
			while (1) {
				_7$$6 = zephir_foreach_next(&_5$$6, &_8$$6, 0, NULL);
				if (!_7$$6) {
					break;
				}
				ZEPHIR_INIT_NVAR(&viewsDir);
				ZVAL_COPY_DEREF(&viewsDir, _7$$6);
					ZEPHIR_INIT_NVAR(&_10$$7);
					ZEPHIR_CONCAT_VV(&_10$$7, &viewsDir, &path_zv);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_9$$7, this_ptr, "phpFileExists", &_zephir_call_cache[2], &_10$$7);
					zephir_check_call_status();
					if (zephir_is_true(&_9$$7)) {
						ZEPHIR_CONCAT_VV(return_value, &viewsDir, &path_zv);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						RETURN_MM();
					}
			}
			ZEPHIR_INIT_NVAR(&_5$$6);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CONCAT_VV(return_value, &viewsDir, &path_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		} else {
			ZEPHIR_CONCAT_VV(return_value, &viewsDirs, &path_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
	}
	RETURN_MM_STR(zend_string_copy(path));
}

/**
 * Resolves filter intermediate code into PHP function calls
 *
 * @phpstan-param mvc_volt_node $filter
 *
 * @throws Exception
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, resolveFilter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[49];
	zval _66, _68, _2$$5, _15$$11, _17$$11;
	zend_bool _5, _12, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, _33, _34, _35, _36, _37, _38, _39, _40, _41, _42, _43, _44, _45, _46, _47, _48, _6$$6, _56$$30, _61$$41;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *left = NULL;
	zval *filter_param = NULL, left_zv, code, type, functionName, name, file, line, extensions, filters, funcArguments, arguments, definition, _9, _65, _67, _69, _0$$5, _1$$5, _3$$5, _4$$5, _11$$9, _14$$11, _16$$11, _18$$11, _19$$11, _49$$24, _50$$24, _51$$24, _52$$24, _53$$24, _54$$24, _55$$30, _57$$30, _58$$30, _59$$30, _60$$41, _62$$41, _63$$41, _64$$41;
	zval filter, _7$$7, _8$$7, _10$$9, _13$$14;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&filter);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_13$$14);
	ZVAL_UNDEF(&left_zv);
	ZVAL_UNDEF(&code);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&functionName);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&file);
	ZVAL_UNDEF(&line);
	ZVAL_UNDEF(&extensions);
	ZVAL_UNDEF(&filters);
	ZVAL_UNDEF(&funcArguments);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_65);
	ZVAL_UNDEF(&_67);
	ZVAL_UNDEF(&_69);
	ZVAL_UNDEF(&_0$$5);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_14$$11);
	ZVAL_UNDEF(&_16$$11);
	ZVAL_UNDEF(&_18$$11);
	ZVAL_UNDEF(&_19$$11);
	ZVAL_UNDEF(&_49$$24);
	ZVAL_UNDEF(&_50$$24);
	ZVAL_UNDEF(&_51$$24);
	ZVAL_UNDEF(&_52$$24);
	ZVAL_UNDEF(&_53$$24);
	ZVAL_UNDEF(&_54$$24);
	ZVAL_UNDEF(&_55$$30);
	ZVAL_UNDEF(&_57$$30);
	ZVAL_UNDEF(&_58$$30);
	ZVAL_UNDEF(&_59$$30);
	ZVAL_UNDEF(&_60$$41);
	ZVAL_UNDEF(&_62$$41);
	ZVAL_UNDEF(&_63$$41);
	ZVAL_UNDEF(&_64$$41);
	ZVAL_UNDEF(&_66);
	ZVAL_UNDEF(&_68);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_17$$11);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(filter, filter_param)
		Z_PARAM_STR(left)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 49, __func__);
	filter_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&filter, filter_param);
	zephir_memory_observe(&left_zv);
	ZVAL_STR_COPY(&left_zv, left);
	ZEPHIR_INIT_VAR(&code);
	ZVAL_NULL(&code);
	zephir_memory_observe(&type);
	zephir_array_fetch_key(&type, &filter, ZEPHIR_INTERNED(_zephir_interned[0], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2577);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&type, 265)) {
		zephir_memory_observe(&name);
		zephir_array_fetch_key(&name, &filter, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2583);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		if (UNEXPECTED(!ZEPHIR_IS_LONG(&type, 350))) {
			ZEPHIR_INIT_VAR(&_0$$5);
			object_init_ex(&_0$$5, phalcon_mvc_view_engine_volt_exceptions_unknownvoltfiltertype_ce);
			zephir_constructor_start(&_0$$5);
			zephir_memory_observe(&_1$$5);
			zephir_array_fetch_key(&_1$$5, &filter, ZEPHIR_INTERNED(_zephir_interned[2], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2589);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_cast_to_string(&_2$$5, &_1$$5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_3$$5);
			zephir_array_fetch_key(&_3$$5, &filter, ZEPHIR_INTERNED(_zephir_interned[3], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2589);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_4$$5, zephir_get_intval(&_3$$5));
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$5, "__construct", &_zephir_call_cache[0], &_2$$5, &_4$$5);
			zephir_check_call_status();
			zephir_constructor_finish(&_0$$5);
			zephir_throw_exception_debug(&_0$$5, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2589);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&functionName);
		zephir_array_fetch_key(&functionName, &filter, ZEPHIR_INTERNED(_zephir_interned[4], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2592);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&name);
		zephir_array_fetch_key(&name, &functionName, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2593);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&funcArguments);
	ZVAL_NULL(&funcArguments);
	ZEPHIR_INIT_VAR(&arguments);
	ZVAL_NULL(&arguments);
	ZEPHIR_OBS_NVAR(&funcArguments);
	_5 = zephir_array_isset_key_fetch(&funcArguments, &filter, ZEPHIR_INTERNED(_zephir_interned[5], "arguments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		_6$$6 = !ZEPHIR_IS_STRING(&name, "default");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_6$$6) {
			zephir_memory_observe(&file);
			zephir_array_fetch_key(&file, &filter, ZEPHIR_INTERNED(_zephir_interned[2], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2607);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&line);
			zephir_array_fetch_key(&line, &filter, ZEPHIR_INTERNED(_zephir_interned[3], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2608);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_7$$7);
			zephir_create_array(&_7$$7, 3, 0);
			ZEPHIR_INIT_VAR(&_8$$7);
			zephir_create_array(&_8$$7, 4, 0);
			zephir_array_add_key_long(&_8$$7, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 364);
			zephir_array_update_key(&_8$$7, ZEPHIR_INTERNED(_zephir_interned[1], "value"), &left_zv, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_8$$7, ZEPHIR_INTERNED(_zephir_interned[2], "file"), &file, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_8$$7, ZEPHIR_INTERNED(_zephir_interned[3], "line"), &line, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_7$$7, ZEPHIR_INTERNED(_zephir_interned[6], "expr"), &_8$$7, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_7$$7, ZEPHIR_INTERNED(_zephir_interned[2], "file"), &file, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_7$$7, ZEPHIR_INTERNED(_zephir_interned[3], "line"), &line, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBSERVE_IF_UNDEF(&funcArguments);
			ZEPHIR_MAKE_REF(&funcArguments);
			ZEPHIR_CALL_FUNCTION(NULL, "array_unshift", NULL, 149, &funcArguments, &_7$$7);
			ZEPHIR_UNREF(&funcArguments);
			zephir_check_call_status();
		}
		ZEPHIR_CALL_METHOD_CACHED(&arguments, this_ptr, "expression", &_zephir_call_cache[1], &funcArguments);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&arguments, &left_zv);
	}
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "extensions"), 1219, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&extensions, &_9);
	if (!(ZEPHIR_IS_EMPTY(&extensions))) {
		ZEPHIR_INIT_VAR(&_10$$9);
		zephir_create_array(&_10$$9, 3, 0);
		zephir_array_fast_append(&_10$$9, &name);
		zephir_array_fast_append(&_10$$9, &arguments);
		zephir_array_fast_append(&_10$$9, &funcArguments);
		ZEPHIR_INIT_VAR(&_11$$9);
		ZVAL_STRING(&_11$$9, "compileFilter");
		ZEPHIR_CALL_METHOD_CACHED(&code, this_ptr, "fireExtensionEvent", &_zephir_call_cache[2], &_11$$9, &_10$$9);
		zephir_check_call_status();
		if (Z_TYPE_P(&code) == IS_STRING) {
			RETURN_CCTOR(&code);
		}
	}
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "filters"), 1220, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&filters, &_9);
	zephir_memory_observe(&definition);
	_12 = zephir_array_isset_fetch(&definition, &filters, &name, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_12) {
		if (Z_TYPE_P(&definition) == IS_STRING) {
			ZEPHIR_CONCAT_VSVS(return_value, &definition, "(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
		if (Z_TYPE_P(&definition) == IS_OBJECT) {
			if (zephir_is_instance_of(&definition, SL("Closure"))) {
				ZEPHIR_INIT_VAR(&_13$$14);
				zephir_create_array(&_13$$14, 2, 0);
				zephir_array_fast_append(&_13$$14, &arguments);
				zephir_array_fast_append(&_13$$14, &funcArguments);
				ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &definition, &_13$$14);
				zephir_check_call_status();
				RETURN_MM();
			}
		}
		ZEPHIR_INIT_VAR(&_14$$11);
		object_init_ex(&_14$$11, phalcon_mvc_view_engine_volt_exceptions_invaliduserfilterdefinition_ce);
		zephir_constructor_start(&_14$$11);
		zephir_cast_to_string(&_15$$11, &name);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_16$$11);
		zephir_array_fetch_key(&_16$$11, &filter, ZEPHIR_INTERNED(_zephir_interned[2], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2681);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_cast_to_string(&_17$$11, &_16$$11);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_18$$11);
		zephir_array_fetch_key(&_18$$11, &filter, ZEPHIR_INTERNED(_zephir_interned[3], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2681);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_LONG(&_19$$11, zephir_get_intval(&_18$$11));
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$11, "__construct", &_zephir_call_cache[3], &_15$$11, &_17$$11, &_19$$11);
		zephir_check_call_status();
		zephir_constructor_finish(&_14$$11);
		zephir_throw_exception_debug(&_14$$11, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2681);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_20 = ZEPHIR_IS_STRING(&name, "abs");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_20) { goto zephir_switch_0_clause_0; }
	_21 = ZEPHIR_IS_STRING(&name, "capitalize");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_21) { goto zephir_switch_0_clause_1; }
	_22 = ZEPHIR_IS_STRING(&name, "convert_encoding");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_22) { goto zephir_switch_0_clause_2; }
	_23 = ZEPHIR_IS_STRING(&name, "default");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_23) { goto zephir_switch_0_clause_3; }
	_24 = ZEPHIR_IS_STRING(&name, "e");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_24) { goto zephir_switch_0_clause_4; }
	_25 = ZEPHIR_IS_STRING(&name, "escape");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_25) { goto zephir_switch_0_clause_5; }
	_26 = ZEPHIR_IS_STRING(&name, "escape_attr");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_26) { goto zephir_switch_0_clause_6; }
	_27 = ZEPHIR_IS_STRING(&name, "escape_css");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_27) { goto zephir_switch_0_clause_7; }
	_28 = ZEPHIR_IS_STRING(&name, "escape_js");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_28) { goto zephir_switch_0_clause_8; }
	_29 = ZEPHIR_IS_STRING(&name, "format");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_29) { goto zephir_switch_0_clause_9; }
	_30 = ZEPHIR_IS_STRING(&name, "join");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_30) { goto zephir_switch_0_clause_10; }
	_31 = ZEPHIR_IS_STRING(&name, "json_encode");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_31) { goto zephir_switch_0_clause_11; }
	_32 = ZEPHIR_IS_STRING(&name, "json_decode");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_32) { goto zephir_switch_0_clause_12; }
	_33 = ZEPHIR_IS_STRING(&name, "keys");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_33) { goto zephir_switch_0_clause_13; }
	_34 = ZEPHIR_IS_STRING(&name, "left_trim");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_34) { goto zephir_switch_0_clause_14; }
	_35 = ZEPHIR_IS_STRING(&name, "length");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_35) { goto zephir_switch_0_clause_15; }
	_36 = ZEPHIR_IS_STRING(&name, "lower");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_36) { goto zephir_switch_0_clause_16; }
	_37 = ZEPHIR_IS_STRING(&name, "lowercase");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_37) { goto zephir_switch_0_clause_17; }
	_38 = ZEPHIR_IS_STRING(&name, "right_trim");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_38) { goto zephir_switch_0_clause_18; }
	_39 = ZEPHIR_IS_STRING(&name, "nl2br");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_39) { goto zephir_switch_0_clause_19; }
	_40 = ZEPHIR_IS_STRING(&name, "slashes");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_40) { goto zephir_switch_0_clause_20; }
	_41 = ZEPHIR_IS_STRING(&name, "slice");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_41) { goto zephir_switch_0_clause_21; }
	_42 = ZEPHIR_IS_STRING(&name, "sort");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_42) { goto zephir_switch_0_clause_22; }
	_43 = ZEPHIR_IS_STRING(&name, "stripslashes");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_43) { goto zephir_switch_0_clause_23; }
	_44 = ZEPHIR_IS_STRING(&name, "striptags");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_44) { goto zephir_switch_0_clause_24; }
	_45 = ZEPHIR_IS_STRING(&name, "trim");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_45) { goto zephir_switch_0_clause_25; }
	_46 = ZEPHIR_IS_STRING(&name, "upper");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_46) { goto zephir_switch_0_clause_26; }
	_47 = ZEPHIR_IS_STRING(&name, "uppercase");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_47) { goto zephir_switch_0_clause_27; }
	_48 = ZEPHIR_IS_STRING(&name, "url_encode");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_48) { goto zephir_switch_0_clause_28; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		ZEPHIR_CONCAT_SVS(return_value, "abs(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		ZEPHIR_CONCAT_SVS(return_value, "ucwords(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_2: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->convertEncoding(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_3: ;
		ZEPHIR_CONCAT_SVSVSVS(return_value, "(empty(", &left_zv, ") ? (", &arguments, ") : (", &left_zv, "))");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_4: ;
	zephir_switch_0_clause_5: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->escaper->html(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_6: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->escaper->attributes(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_7: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->escaper->css(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_8: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->escaper->js(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_9: ;
		ZEPHIR_CONCAT_SVS(return_value, "sprintf(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_10: ;
		zephir_memory_observe(&_50$$24);
		zephir_array_fetch_long(&_50$$24, &funcArguments, 1, PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2707);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_51$$24);
		zephir_array_fetch_key(&_51$$24, &_50$$24, ZEPHIR_INTERNED(_zephir_interned[6], "expr"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2707);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_49$$24, this_ptr, "expression", &_zephir_call_cache[4], &_51$$24);
		zephir_check_call_status();
		zephir_memory_observe(&_53$$24);
		zephir_array_fetch_long(&_53$$24, &funcArguments, 0, PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2708);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_54$$24);
		zephir_array_fetch_key(&_54$$24, &_53$$24, ZEPHIR_INTERNED(_zephir_interned[6], "expr"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2708);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_52$$24, this_ptr, "expression", &_zephir_call_cache[5], &_54$$24);
		zephir_check_call_status();
		ZEPHIR_CONCAT_SVSVS(return_value, "join(", &_49$$24, ", ", &_52$$24, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_11: ;
		ZEPHIR_CONCAT_SVS(return_value, "json_encode(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_12: ;
		ZEPHIR_CONCAT_SVS(return_value, "json_decode(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_13: ;
		ZEPHIR_CONCAT_SVS(return_value, "array_keys(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_14: ;
		ZEPHIR_CONCAT_SVS(return_value, "ltrim(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_15: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->length(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_16: ;
	zephir_switch_0_clause_17: ;
		zephir_read_property_cached(&_55$$30, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "container"), 1224, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_56$$30 = Z_TYPE_P(&_55$$30) != IS_NULL;
		if (_56$$30) {
			zephir_read_property_cached(&_57$$30, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "container"), 1224, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_59$$30);
			ZVAL_STRING(&_59$$30, "helper");
			ZEPHIR_CALL_METHOD_CACHED(&_58$$30, &_57$$30, "has", &_zephir_call_cache[6], &_59$$30);
			zephir_check_call_status();
			_56$$30 = ZEPHIR_IS_TRUE_IDENTICAL(&_58$$30);
		}
		if (_56$$30) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->helper->lower(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		} else {
			ZEPHIR_CONCAT_SVS(return_value, "strtolower(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
	zephir_switch_0_clause_18: ;
		ZEPHIR_CONCAT_SVS(return_value, "rtrim(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_19: ;
		ZEPHIR_CONCAT_SVS(return_value, "nl2br(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_20: ;
		ZEPHIR_CONCAT_SVS(return_value, "addslashes(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_21: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->slice(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_22: ;
		ZEPHIR_CONCAT_SVS(return_value, "$this->sort(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_23: ;
		ZEPHIR_CONCAT_SVS(return_value, "stripslashes(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_24: ;
		ZEPHIR_CONCAT_SVS(return_value, "strip_tags(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_25: ;
		ZEPHIR_CONCAT_SVS(return_value, "trim(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_clause_26: ;
	zephir_switch_0_clause_27: ;
		zephir_read_property_cached(&_60$$41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "container"), 1224, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_61$$41 = Z_TYPE_P(&_60$$41) != IS_NULL;
		if (_61$$41) {
			zephir_read_property_cached(&_62$$41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "container"), 1224, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_64$$41);
			ZVAL_STRING(&_64$$41, "helper");
			ZEPHIR_CALL_METHOD_CACHED(&_63$$41, &_62$$41, "has", &_zephir_call_cache[7], &_64$$41);
			zephir_check_call_status();
			_61$$41 = ZEPHIR_IS_TRUE_IDENTICAL(&_63$$41);
		}
		if (_61$$41) {
			ZEPHIR_CONCAT_SVS(return_value, "$this->helper->upper(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		} else {
			ZEPHIR_CONCAT_SVS(return_value, "strtoupper(", &arguments, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
	zephir_switch_0_clause_28: ;
		ZEPHIR_CONCAT_SVS(return_value, "urlencode(", &arguments, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	zephir_switch_0_end: ;

	ZEPHIR_INIT_VAR(&_65);
	object_init_ex(&_65, phalcon_mvc_view_engine_volt_exceptions_unknownvoltfilter_ce);
	zephir_constructor_start(&_65);
	zephir_cast_to_string(&_66, &name);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_67);
	zephir_array_fetch_key(&_67, &filter, ZEPHIR_INTERNED(_zephir_interned[2], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2753);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_cast_to_string(&_68, &_67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_69);
	zephir_array_fetch_key(&_69, &filter, ZEPHIR_INTERNED(_zephir_interned[3], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2753);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_9, zephir_get_intval(&_69));
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_65, "__construct", &_zephir_call_cache[8], &_66, &_68, &_9);
	zephir_check_call_status();
	zephir_constructor_finish(&_65);
	zephir_throw_exception_debug(&_65, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2753);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Traverses a statement list compiling each of its nodes
 *
 * @phpstan-param mvc_volt_node $statements
 * @phpstan-return string
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, statementList)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[61];
	zval _53, _10$$7, _49$$39;
	zephir_foreach_cursor _5;
	HashPosition _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _47$$39;
	zend_bool extendsMode = 0, _1, _7$$5, _16$$10, _30$$20, _34$$26;
	zval *statements_param = NULL, *extendsMode_param = NULL, __$true, __$false, extended, blockMode, compilation, extensions, statement, tempCompilation, type, blockName, blockStatements, blocks, path, pathValue, finalPath, subCompiler, level, _0, _2, *_4, _6$$6, _13$$5, _8$$7, _9$$7, _11$$7, _12$$7, _15$$8, _17$$11, _18$$12, _19$$12, _20$$13, _21$$14, _22$$14, _23$$15, _24$$16, _25$$16, _26$$17, _27$$17, _28$$18, _29$$19, _31$$20, _32$$25, _33$$25, _35$$28, _36$$29, _37$$30, _38$$31, _39$$32, _40$$32, _41$$35, _42$$36, _43$$36, _44$$37, _45$$37, _46$$39, _48$$39, _50$$39, _51$$39, _52$$39;
	zval statements, _14$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statements);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&extended);
	ZVAL_UNDEF(&blockMode);
	ZVAL_UNDEF(&compilation);
	ZVAL_UNDEF(&extensions);
	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&tempCompilation);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&blockName);
	ZVAL_UNDEF(&blockStatements);
	ZVAL_UNDEF(&blocks);
	ZVAL_UNDEF(&path);
	ZVAL_UNDEF(&pathValue);
	ZVAL_UNDEF(&finalPath);
	ZVAL_UNDEF(&subCompiler);
	ZVAL_UNDEF(&level);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_17$$11);
	ZVAL_UNDEF(&_18$$12);
	ZVAL_UNDEF(&_19$$12);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_21$$14);
	ZVAL_UNDEF(&_22$$14);
	ZVAL_UNDEF(&_23$$15);
	ZVAL_UNDEF(&_24$$16);
	ZVAL_UNDEF(&_25$$16);
	ZVAL_UNDEF(&_26$$17);
	ZVAL_UNDEF(&_27$$17);
	ZVAL_UNDEF(&_28$$18);
	ZVAL_UNDEF(&_29$$19);
	ZVAL_UNDEF(&_31$$20);
	ZVAL_UNDEF(&_32$$25);
	ZVAL_UNDEF(&_33$$25);
	ZVAL_UNDEF(&_35$$28);
	ZVAL_UNDEF(&_36$$29);
	ZVAL_UNDEF(&_37$$30);
	ZVAL_UNDEF(&_38$$31);
	ZVAL_UNDEF(&_39$$32);
	ZVAL_UNDEF(&_40$$32);
	ZVAL_UNDEF(&_41$$35);
	ZVAL_UNDEF(&_42$$36);
	ZVAL_UNDEF(&_43$$36);
	ZVAL_UNDEF(&_44$$37);
	ZVAL_UNDEF(&_45$$37);
	ZVAL_UNDEF(&_46$$39);
	ZVAL_UNDEF(&_48$$39);
	ZVAL_UNDEF(&_50$$39);
	ZVAL_UNDEF(&_51$$39);
	ZVAL_UNDEF(&_52$$39);
	ZVAL_UNDEF(&_53);
	ZVAL_UNDEF(&_10$$7);
	ZVAL_UNDEF(&_49$$39);
	ZEND_TLS zend_string *_zephir_interned[13];
	ZEND_TLS zephir_method_cache _zephir_call_cache[24];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(statements, statements_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(extendsMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 61, __func__);
	zephir_fetch_params(1, 1, 1, &statements_param, &extendsMode_param);
	zephir_get_arrval(&statements, statements_param);
	if (ZEPHIR_IS_EMPTY(&statements)) {
		RETURN_MM_STRING("");
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&extended, &_0);
	_1 = zephir_is_true(&extended);
	if (!(_1)) {
		_1 = extendsMode;
	}
	ZEPHIR_INIT_VAR(&blockMode);
	ZVAL_BOOL(&blockMode, _1);
	if (ZEPHIR_IS_TRUE_IDENTICAL(&blockMode)) {
		zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "blockLevel"), 1239, 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "level"), 1238, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&compilation);
	ZVAL_NULL(&compilation);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &statements, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_5, 0, NULL);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&statement);
		ZVAL_COPY_DEREF(&statement, _4);
			if (UNEXPECTED(Z_TYPE_P(&statement) != IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_6$$6);
				object_init_ex(&_6$$6, phalcon_mvc_view_engine_volt_exceptions_corruptedstatement_ce);
				zephir_constructor_start(&_6$$6);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$6, "__construct", &_zephir_call_cache[0]);
				zephir_check_call_status();
				zephir_constructor_finish(&_6$$6);
				zephir_throw_exception_debug(&_6$$6, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2794);
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7$$5 = zephir_array_isset_value_key(&statement, ZEPHIR_INTERNED(_zephir_interned[3], "type"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_7$$5))) {
				ZEPHIR_INIT_NVAR(&_8$$7);
				object_init_ex(&_8$$7, phalcon_mvc_view_engine_volt_exceptions_invalidstatement_ce);
				zephir_constructor_start(&_8$$7);
				ZEPHIR_OBS_NVAR(&_9$$7);
				zephir_array_fetch_key(&_9$$7, &statement, ZEPHIR_INTERNED(_zephir_interned[4], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2801);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_10$$7, &_9$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_11$$7);
				zephir_array_fetch_key(&_11$$7, &statement, ZEPHIR_INTERNED(_zephir_interned[5], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2801);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZVAL_LONG(&_12$$7, zephir_get_intval(&_11$$7));
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$7, "__construct", &_zephir_call_cache[1], &_10$$7, &_12$$7, &statement);
				zephir_check_call_status();
				zephir_constructor_finish(&_8$$7);
				zephir_throw_exception_debug(&_8$$7, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2801);
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_read_property_cached(&_13$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "extensions"), 1219, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&extensions, &_13$$5);
			if (!(ZEPHIR_IS_EMPTY(&extensions))) {
				ZEPHIR_INIT_NVAR(&_14$$8);
				zephir_create_array(&_14$$8, 1, 0);
				zephir_array_fast_append(&_14$$8, &statement);
				ZEPHIR_INIT_NVAR(&_15$$8);
				ZVAL_STRING(&_15$$8, "compileStatement");
				ZEPHIR_CALL_METHOD_CACHED(&tempCompilation, this_ptr, "fireExtensionEvent", &_zephir_call_cache[2], &_15$$8, &_14$$8);
				zephir_check_call_status();
				if (Z_TYPE_P(&tempCompilation) == IS_STRING) {
					zephir_concat_self(&compilation, &tempCompilation);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
			}
			ZEPHIR_OBS_NVAR(&type);
			zephir_array_fetch_key(&type, &statement, ZEPHIR_INTERNED(_zephir_interned[3], "type"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2830);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&type, 357)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&type, 300)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&type, 302)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&type, 411)) { goto zephir_switch_0_clause_3; }
			if (ZEPHIR_IS_LONG(&type, 412)) { goto zephir_switch_0_clause_4; }
			if (ZEPHIR_IS_LONG(&type, 413)) { goto zephir_switch_0_clause_5; }
			if (ZEPHIR_IS_LONG(&type, 304)) { goto zephir_switch_0_clause_6; }
			if (ZEPHIR_IS_LONG(&type, 306)) { goto zephir_switch_0_clause_7; }
			if (ZEPHIR_IS_LONG(&type, 359)) { goto zephir_switch_0_clause_8; }
			if (ZEPHIR_IS_LONG(&type, 307)) { goto zephir_switch_0_clause_9; }
			if (ZEPHIR_IS_LONG(&type, 310)) { goto zephir_switch_0_clause_10; }
			if (ZEPHIR_IS_LONG(&type, 313)) { goto zephir_switch_0_clause_11; }
			if (ZEPHIR_IS_LONG(&type, 316)) { goto zephir_switch_0_clause_12; }
			if (ZEPHIR_IS_LONG(&type, 327)) { goto zephir_switch_0_clause_13; }
			if (ZEPHIR_IS_LONG(&type, 317)) { goto zephir_switch_0_clause_14; }
			if (ZEPHIR_IS_LONG(&type, 319)) { goto zephir_switch_0_clause_15; }
			if (ZEPHIR_IS_LONG(&type, 320)) { goto zephir_switch_0_clause_16; }
			if (ZEPHIR_IS_LONG(&type, 321)) { goto zephir_switch_0_clause_17; }
			if (ZEPHIR_IS_LONG(&type, 322)) { goto zephir_switch_0_clause_18; }
			if (ZEPHIR_IS_LONG(&type, 325)) { goto zephir_switch_0_clause_19; }
			if (ZEPHIR_IS_LONG(&type, 358)) { goto zephir_switch_0_clause_20; }
			goto zephir_switch_0_clause_21;
			zephir_switch_0_clause_0: ;
				_16$$10 = zephir_array_isset_value_key(&statement, ZEPHIR_INTERNED(_zephir_interned[7], "value"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_16$$10) {
					ZEPHIR_OBS_NVAR(&_17$$11);
					zephir_array_fetch_key(&_17$$11, &statement, ZEPHIR_INTERNED(_zephir_interned[7], "value"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2839);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_concat_self(&compilation, &_17$$11);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				if (extendsMode) {
					ZVAL_BOOL(&_19$$12, 1);
				} else {
					ZVAL_BOOL(&_19$$12, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_18$$12, this_ptr, "compileIf", &_zephir_call_cache[3], &statement, &_19$$12);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_18$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_CALL_METHOD_CACHED(&_20$$13, this_ptr, "compileElseIf", &_zephir_call_cache[4], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_20$$13);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				if (extendsMode) {
					ZVAL_BOOL(&_22$$14, 1);
				} else {
					ZVAL_BOOL(&_22$$14, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_21$$14, this_ptr, "compileSwitch", &_zephir_call_cache[5], &statement, &_22$$14);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_21$$14);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_CALL_METHOD_CACHED(&_23$$15, this_ptr, "compileCase", &_zephir_call_cache[6], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_23$$15);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_5: ;
				ZVAL_BOOL(&_25$$16, 0);
				ZEPHIR_CALL_METHOD_CACHED(&_24$$16, this_ptr, "compileCase", &_zephir_call_cache[7], &statement, &_25$$16);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_24$$16);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_6: ;
				if (extendsMode) {
					ZVAL_BOOL(&_27$$17, 1);
				} else {
					ZVAL_BOOL(&_27$$17, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_26$$17, this_ptr, "compileForeach", &_zephir_call_cache[8], &statement, &_27$$17);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_26$$17);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_CALL_METHOD_CACHED(&_28$$18, this_ptr, "compileSet", &_zephir_call_cache[9], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_28$$18);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_8: ;
				ZEPHIR_CALL_METHOD_CACHED(&_29$$19, this_ptr, "compileEcho", &_zephir_call_cache[10], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_29$$19);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_9: ;
				ZEPHIR_OBS_NVAR(&blockName);
				zephir_array_fetch_key(&blockName, &statement, ZEPHIR_INTERNED(_zephir_interned[8], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2888);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&blockStatements);
				_30$$20 = zephir_array_isset_key_fetch(&blockStatements, &statement, ZEPHIR_INTERNED(_zephir_interned[9], "block_statements"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_read_property_cached(&_31$$20, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "blocks"), 1237, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&blocks, &_31$$20);
				if (zephir_is_true(&blockMode)) {
					if (Z_TYPE_P(&blocks) != IS_ARRAY) {
						ZEPHIR_INIT_NVAR(&blocks);
						array_init(&blocks);
					}
					if (Z_TYPE_P(&compilation) != IS_NULL) {
						zephir_array_append(&blocks, &compilation, PH_SEPARATE, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2903);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&compilation);
						ZVAL_NULL(&compilation);
					}
					zephir_array_update_zval(&blocks, &blockName, &blockStatements, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "blocks"), 1237, &blocks);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					if (Z_TYPE_P(&blockStatements) == IS_ARRAY) {
						if (extendsMode) {
							ZVAL_BOOL(&_33$$25, 1);
						} else {
							ZVAL_BOOL(&_33$$25, 0);
						}
						ZEPHIR_CALL_METHOD_CACHED(&_32$$25, this_ptr, "statementList", &_zephir_call_cache[11], &blockStatements, &_33$$25);
						zephir_check_call_status();
						zephir_concat_self(&compilation, &_32$$25);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_10: ;
				ZEPHIR_OBS_NVAR(&path);
				zephir_array_fetch_key(&path, &statement, ZEPHIR_INTERNED(_zephir_interned[11], "path"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 2928);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&pathValue);
				_34$$26 = zephir_array_isset_key_fetch(&pathValue, &path, ZEPHIR_INTERNED(_zephir_interned[7], "value"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_34$$26)) {
					ZEPHIR_INIT_NVAR(&pathValue);
					ZVAL_STRING(&pathValue, "");
				}
				ZEPHIR_CALL_METHOD_CACHED(&finalPath, this_ptr, "getFinalPath", &_zephir_call_cache[12], &pathValue);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&extended);
				ZVAL_BOOL(&extended, 1);
				ZEPHIR_INIT_NVAR(&subCompiler);
				if (zephir_clone(&subCompiler, this_ptr) == FAILURE) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&tempCompilation, &subCompiler, "compile", &_zephir_call_cache[13], &finalPath, &extended);
				zephir_check_call_status();
				if (Z_TYPE_P(&tempCompilation) == IS_NULL) {
					ZEPHIR_CALL_METHOD_CACHED(&_35$$28, &subCompiler, "getCompiledTemplatePath", &_zephir_call_cache[14]);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&tempCompilation, this_ptr, "phpFileGetContents", &_zephir_call_cache[15], &_35$$28);
					zephir_check_call_status();
				}
				if (1) {
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, &__$true);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "extended"), 1236, &__$false);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "extendedBlocks"), 1233, &tempCompilation);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&blockMode, &extended);
				goto zephir_switch_0_end;
			zephir_switch_0_clause_11: ;
				ZEPHIR_CALL_METHOD_CACHED(&_36$$29, this_ptr, "compileInclude", &_zephir_call_cache[16], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_36$$29);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_12: ;
				ZEPHIR_CALL_METHOD_CACHED(&_37$$30, this_ptr, "compileDo", &_zephir_call_cache[17], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_37$$30);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_13: ;
				ZEPHIR_CALL_METHOD_CACHED(&_38$$31, this_ptr, "compileReturn", &_zephir_call_cache[18], &statement);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_38$$31);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_14: ;
				if (extendsMode) {
					ZVAL_BOOL(&_40$$32, 1);
				} else {
					ZVAL_BOOL(&_40$$32, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_39$$32, this_ptr, "compileAutoEscape", &_zephir_call_cache[19], &statement, &_40$$32);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_39$$32);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_15: ;
				zephir_concat_self_str(&compilation, SL("<?php continue; ?>"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_16: ;
				zephir_concat_self_str(&compilation, SL("<?php break; ?>"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_17: ;
				ZEPHIR_CALL_METHOD_CACHED(&_41$$35, this_ptr, "compileForElse", &_zephir_call_cache[20]);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_41$$35);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_18: ;
				if (extendsMode) {
					ZVAL_BOOL(&_43$$36, 1);
				} else {
					ZVAL_BOOL(&_43$$36, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_42$$36, this_ptr, "compileMacro", &_zephir_call_cache[21], &statement, &_43$$36);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_42$$36);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_19: ;
				if (extendsMode) {
					ZVAL_BOOL(&_45$$37, 1);
				} else {
					ZVAL_BOOL(&_45$$37, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_44$$37, this_ptr, "compileCall", &_zephir_call_cache[22], &statement, &_45$$37);
				zephir_check_call_status();
				zephir_concat_self(&compilation, &_44$$37);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_20: ;
				goto zephir_switch_0_end;
			zephir_switch_0_clause_21: ;
				ZEPHIR_INIT_NVAR(&_46$$39);
				object_init_ex(&_46$$39, phalcon_mvc_view_engine_volt_exceptions_unknownvoltstatement_ce);
				zephir_constructor_start(&_46$$39);
				_47$$39 = zephir_get_intval(&type);
				ZEPHIR_OBS_NVAR(&_48$$39);
				zephir_array_fetch_key(&_48$$39, &statement, ZEPHIR_INTERNED(_zephir_interned[4], "file"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 3038);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_cast_to_string(&_49$$39, &_48$$39);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_50$$39);
				zephir_array_fetch_key(&_50$$39, &statement, ZEPHIR_INTERNED(_zephir_interned[5], "line"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 3038);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZVAL_LONG(&_51$$39, _47$$39);
				ZVAL_LONG(&_52$$39, zephir_get_intval(&_50$$39));
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_46$$39, "__construct", &_zephir_call_cache[23], &_51$$39, &_49$$39, &_52$$39);
				zephir_check_call_status();
				zephir_constructor_finish(&_46$$39);
				zephir_throw_exception_debug(&_46$$39, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 3038);
				ZEPHIR_MM_RESTORE();
				return;
			zephir_switch_0_end: ;

	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_TRUE_IDENTICAL(&blockMode)) {
		zephir_memory_observe(&level);
		zephir_read_property_cached(&level, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "blockLevel"), 1239, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_LONG(&level, 1)) {
			if (Z_TYPE_P(&compilation) != IS_NULL) {
				zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "blocks"), 1237, &compilation);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
		zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "blockLevel"), 1239, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "level"), 1238, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_cast_to_string(&_53, &compilation);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_53);
}

/**
 * Compiles a block of statements
 *
 * @param array statements
 * @return string|array
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, statementListOrExtends)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_foreach_cursor _4$$4;
	HashPosition _2$$4;
	zend_bool isStatementList = 0, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *statements, statements_sub, statement, _1$$4, *_3$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&statements_sub);
	ZVAL_UNDEF(&statement);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(statements)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &statements);
	if (Z_TYPE_P(statements) != IS_ARRAY) {
		RETVAL_ZVAL(statements, 1, 0);
		RETURN_MM();
	}
	isStatementList = 1;
	_0 = zephir_array_isset_value_key(statements, ZEPHIR_INTERNED(_zephir_interned[0], "type"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_INIT_NVAR(&_1$$4);
		_2$$4 = zephir_foreach_init(&_1$$4, statements, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$4 = zephir_foreach_cursor_at(&_1$$4, _2$$4, 0);
		while (1) {
			_3$$4 = zephir_foreach_next(&_1$$4, &_4$$4, 0, NULL);
			if (!_3$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&statement);
			ZVAL_COPY_DEREF(&statement, _3$$4);
				if (Z_TYPE_P(&statement) != IS_ARRAY) {
					isStatementList = 0;
					break;
				}
		}
		ZEPHIR_INIT_NVAR(&_1$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (isStatementList) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "statementList", &_zephir_call_cache[0], statements);
		zephir_check_call_status();
		RETURN_MM();
	}
	RETVAL_ZVAL(statements, 1, 0);
	RETURN_MM();
}

/**
 * Checks whether a path is absolute (Unix root, Windows UNC or drive)
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, isAbsolutePath)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0, _1, _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval path_zv, _2, _3, _5;
	zend_string *path = NULL;

	ZVAL_UNDEF(&path_zv);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(path)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&path_zv);
	ZVAL_STR_COPY(&path_zv, path);
	_0 = zephir_start_with_str(&path_zv, SL("/"));
	if (!(_0)) {
		_0 = zephir_start_with_str(&path_zv, SL("\\"));
	}
	if (_0) {
		RETURN_MM_BOOL(1);
	}
	_1 = zephir_fast_strlen_ev(&path_zv) >= 2;
	if (_1) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_substr(&_2, &path_zv, 0 , 1 , 0);
		ZEPHIR_CALL_FUNCTION(&_3, "ctype_alpha", NULL, 240, &_2);
		zephir_check_call_status();
		_1 = zephir_is_true(&_3);
	}
	_4 = _1;
	if (_4) {
		ZEPHIR_INIT_VAR(&_5);
		zephir_substr(&_5, &path_zv, 1 , 1 , 0);
		_4 = ZEPHIR_IS_STRING_IDENTICAL(&_5, ":");
	}
	if (_4) {
		RETURN_MM_BOOL(1);
	}
	RETURN_MM_BOOL(0);
}

/**
 * @phpstan-param mvc_volt_node $expression
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, isTagFactory)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0, _1$$3, _2$$4, _3$$6, _4$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *expression_param = NULL, left, leftValue, name, _5$$6;
	zval expression;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&leftValue);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_5$$6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &expression_param);
	zephir_get_arrval(&expression, expression_param);
	zephir_memory_observe(&name);
	_0 = zephir_array_isset_key_fetch(&name, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_memory_observe(&left);
		_1$$3 = zephir_array_isset_key_fetch(&left, &name, ZEPHIR_INTERNED(_zephir_interned[1], "left"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			zephir_memory_observe(&leftValue);
			_2$$4 = zephir_array_isset_key_fetch(&leftValue, &left, ZEPHIR_INTERNED(_zephir_interned[2], "value"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_2$$4) {
				RETURN_MM_BOOL(ZEPHIR_IS_STRING_IDENTICAL(&leftValue, "tag"));
			} else {
				_3$$6 = zephir_array_isset_value_key(&left, ZEPHIR_INTERNED(_zephir_interned[0], "name"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_4$$6 = _3$$6;
				if (_4$$6) {
					zephir_memory_observe(&_5$$6);
					zephir_array_fetch_key(&_5$$6, &left, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/View/Engine/Volt/Compiler.zep", 3157);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_4$$6 = Z_TYPE_P(&_5$$6) == IS_ARRAY;
				}
				if (_4$$6) {
					ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "isTagFactory", &_zephir_call_cache[0], &left);
					zephir_check_call_status();
					RETURN_MM();
				}
			}
		}
	}
	RETURN_MM_BOOL(0);
}

/**
 * Closes an open file pointer
 *
 * @link https://php.net/manual/en/function.fclose.php
 *
 * @param resource $handle
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFclose)
{
	zval *handle, handle_sub;

	ZVAL_UNDEF(&handle_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(handle)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &handle);
	RETURN_BOOL(zephir_fclose(handle));
}

/**
 * Gets line from file pointer and parse for CSV fields
 *
 * @param resource $stream
 * @param int      $length
 * @param string   $separator
 * @param string   $enclosure
 * @param string   $escape
 *
 * @return array<array-key, mixed>|false
 *
 * @link https://php.net/manual/en/function.fgetcsv.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFgetCsv)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *separator = NULL;
	zend_long length = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *stream, stream_sub, *length_param = NULL, separator_zv, *enclosure = NULL, enclosure_sub, *escape = NULL, escape_sub, __$null, _0;

	ZVAL_UNDEF(&stream_sub);
	ZVAL_UNDEF(&separator_zv);
	ZVAL_UNDEF(&enclosure_sub);
	ZVAL_UNDEF(&escape_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 5)
		Z_PARAM_ZVAL(stream)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(length)
		Z_PARAM_STR(separator)
		Z_PARAM_ZVAL_OR_NULL(enclosure)
		Z_PARAM_ZVAL_OR_NULL(escape)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	stream = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 1) {
		length_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 3) {
		enclosure = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		escape = ZEND_CALL_ARG(execute_data, 5);
	}
	if (!separator) {
		separator = ZEPHIR_INTERNED(_zephir_interned[0], ",");
		ZVAL_STR(&separator_zv, separator);
	} else {
		zephir_memory_observe(&separator_zv);
	ZVAL_STR_COPY(&separator_zv, separator);
	}
	if (!enclosure) {
		enclosure = &enclosure_sub;
		ZEPHIR_CPY_WRT(enclosure, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(enclosure);
	}
	if (!escape) {
		escape = &escape_sub;
		ZEPHIR_CPY_WRT(escape, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(escape);
	}
	if (Z_TYPE_P(enclosure) == IS_NULL) {
		ZEPHIR_INIT_NVAR(enclosure);
		ZVAL_STRING(enclosure, "\"");
	}
	if (Z_TYPE_P(escape) == IS_NULL) {
		ZEPHIR_INIT_NVAR(escape);
		ZVAL_STRING(escape, "\\");
	}
	ZVAL_LONG(&_0, length);
	ZEPHIR_RETURN_CALL_FUNCTION("fgetcsv", NULL, 43, stream, &_0, &separator_zv, enclosure, escape);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.file-exists.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFileExists)
{
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&filename_zv, filename);
	RETURN_BOOL((zephir_file_exists(&filename_zv) == SUCCESS));
}

/**
 * @param string        $filename
 * @param bool          $useIncludePath
 * @param resource|null $context
 * @param int           $offset
 * @param int|null      $length
 *
 * @return false|string
 *
 * @link https://php.net/manual/en/function.file-get-contents.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFileGetContents)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_2 = NULL;
	zend_long offset = 0, length = 0, ZEPHIR_LAST_CALL_STATUS;
	zend_bool useIncludePath = 0;
	zval filename_zv, *useIncludePath_param = NULL, *context = NULL, context_sub, *offset_param = NULL, *length_param = NULL, __$null, _0$$3, _1$$3, _3, _4, _5;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 5)
		Z_PARAM_STR(filename)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(useIncludePath)
		Z_PARAM_ZVAL_OR_NULL(context)
		Z_PARAM_LONG(offset)
		Z_PARAM_LONG_OR_NULL(length, is_null_true)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		useIncludePath_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		context = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		offset_param = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		length_param = ZEND_CALL_ARG(execute_data, 5);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	if (0 == (length != 0)) {
		ZVAL_BOOL(&_0$$3, (useIncludePath ? 1 : 0));
		ZVAL_LONG(&_1$$3, offset);
		ZEPHIR_RETURN_CALL_FUNCTION("file_get_contents", &_2, 44, &filename_zv, &_0$$3, context, &_1$$3);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZVAL_BOOL(&_3, (useIncludePath ? 1 : 0));
	ZVAL_LONG(&_4, offset);
	ZVAL_LONG(&_5, length);
	ZEPHIR_RETURN_CALL_FUNCTION("file_get_contents", &_2, 44, &filename_zv, &_3, context, &_4, &_5);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string   $filename
 * @param mixed    $data
 * @param int      $flags
 * @param resource $context
 *
 * @return false|int
 *
 * @link https://php.net/manual/en/function.file-put-contents.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFilePutContents)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long flags = 0, ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv, *data, data_sub, *flags_param = NULL, *context = NULL, context_sub, __$null, _0;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&data_sub);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_STR(filename)
		Z_PARAM_ZVAL(data)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(flags)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	data = ZEND_CALL_ARG(execute_data, 2);
	if (ZEND_NUM_ARGS() > 2) {
		flags_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_LONG(&_0, flags);
	ZEPHIR_RETURN_CALL_FUNCTION("file_put_contents", NULL, 45, &filename_zv, data, &_0, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string        $filename
 * @param string        $mode
 * @param bool          $useIncludePath
 * @param resource|null $context
 *
 * @return resource|false
 *
 * @link https://php.net/manual/en/function.fopen.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFopen)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool useIncludePath = 0;
	zval filename_zv, mode_zv, *useIncludePath_param = NULL, *context = NULL, context_sub, __$null, _0;
	zend_string *filename = NULL, *mode = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&mode_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_STR(filename)
		Z_PARAM_STR(mode)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(useIncludePath)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		useIncludePath_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	zephir_memory_observe(&mode_zv);
	ZVAL_STR_COPY(&mode_zv, mode);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_BOOL(&_0, (useIncludePath ? 1 : 0));
	ZEPHIR_RETURN_CALL_FUNCTION("fopen", NULL, 46, &filename_zv, &mode_zv, &_0, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Binary-safe file write
 *
 * @link https://php.net/manual/en/function.fwrite.php
 *
 * @param resource $handle
 * @param string   $data
 * @param int|null $length
 *
 * @return false|int
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpFwrite)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_1 = NULL;
	zend_long length = 0, ZEPHIR_LAST_CALL_STATUS;
	zend_string *data = NULL;
	zval *handle, handle_sub, data_zv, *length_param = NULL, _0;

	ZVAL_UNDEF(&handle_sub);
	ZVAL_UNDEF(&data_zv);
	ZVAL_UNDEF(&_0);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_ZVAL(handle)
		Z_PARAM_STR(data)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(length, is_null_true)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	handle = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		length_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&data_zv);
	ZVAL_STR_COPY(&data_zv, data);
	if (0 == (length != 0)) {
		zephir_fwrite(return_value, handle, &data_zv);
		RETURN_MM();
	}
	ZVAL_LONG(&_0, length);
	ZEPHIR_RETURN_CALL_FUNCTION("fwrite", &_1, 47, handle, &data_zv, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Tells whether the filename is a directory
 *
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.is-dir.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpIsDir)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	ZEPHIR_RETURN_CALL_FUNCTION("is_dir", NULL, 48, &filename_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Tells whether the filename is writable
 *
 * @param string $filename
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.is-writable.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpIsWritable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(filename)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	ZEPHIR_RETURN_CALL_FUNCTION("is_writable", NULL, 49, &filename_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Makes a directory
 *
 * @param string        $directory
 * @param int           $permissions
 * @param bool          $recursive
 * @param resource|null $context
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.mkdir.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpMkdir)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool recursive = 0;
	zend_long permissions = 0777, ZEPHIR_LAST_CALL_STATUS;
	zval directory_zv, *permissions_param = NULL, *recursive_param = NULL, *context = NULL, context_sub, __$null, _0, _1;
	zend_string *directory = NULL;

	ZVAL_UNDEF(&directory_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(directory)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(permissions)
		Z_PARAM_BOOL(recursive)
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		permissions_param = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		recursive_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		context = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&directory_zv);
	ZVAL_STR_COPY(&directory_zv, directory);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZVAL_LONG(&_0, permissions);
	ZVAL_BOOL(&_1, (recursive ? 1 : 0));
	ZEPHIR_RETURN_CALL_FUNCTION("mkdir", NULL, 50, &directory_zv, &_0, &_1, context);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @param string        $filename
 * @param resource|null $context
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.unlink.php
 */
PHP_METHOD(Phalcon_Mvc_View_Engine_Volt_Compiler, phpUnlink)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval filename_zv, *context = NULL, context_sub, __$null;
	zend_string *filename = NULL;

	ZVAL_UNDEF(&filename_zv);
	ZVAL_UNDEF(&context_sub);
	ZVAL_NULL(&__$null);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(filename)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		context = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&filename_zv);
	ZVAL_STR_COPY(&filename_zv, filename);
	if (!context) {
		context = &context_sub;
		context = &__$null;
	}
	ZEPHIR_RETURN_CALL_FUNCTION("unlink", NULL, 51, &filename_zv, context);
	zephir_check_call_status();
	RETURN_MM();
}

