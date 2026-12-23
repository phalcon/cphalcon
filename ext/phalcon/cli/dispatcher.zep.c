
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
#include "kernel/object.h"
#include "kernel/string.h"
#include "kernel/array.h"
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
 * Dispatching is the process of taking the command-line arguments, extracting
 * the module name, task name, action name, and optional parameters contained in
 * it, and then instantiating a task and calling an action on it.
 *
 * ```php
 * use Phalcon\Di\Di;
 * use Phalcon\Cli\Dispatcher;
 *
 * $di = new Di();
 *
 * $dispatcher = new Dispatcher();
 *
 * $dispatcher->setDi($di);
 *
 * $dispatcher->setTaskName("posts");
 * $dispatcher->setActionName("index");
 * $dispatcher->setParams([]);
 *
 * $handle = $dispatcher->dispatch();
 * ```
 *
 * @phpstan-import-type cli_options from CliTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Cli_Dispatcher)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Cli, Dispatcher, phalcon, cli_dispatcher, phalcon_dispatcher_abstractdispatcher_ce, phalcon_cli_dispatcher_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "main", sizeof("main") - 1);
		zephir_declare_typed_property(phalcon_cli_dispatcher_ce, SL("defaultAction"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "main", sizeof("main") - 1);
		zephir_declare_typed_property(phalcon_cli_dispatcher_ce, SL("defaultHandler"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "Task", sizeof("Task") - 1);
		zephir_declare_typed_property(phalcon_cli_dispatcher_ce, SL("handlerSuffix"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * @phpstan-var cli_options
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_cli_dispatcher_ce, SL("options"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_cli_dispatcher_ce, 1, phalcon_cli_dispatcherinterface_ce);
	return SUCCESS;
}

/**
 * Calls the action method.
 *
 * The CLI options collected by the dispatcher are appended to the
 * positional `parameters` before the call, so a task action receives any
 * options as trailing arguments after its declared parameters.
 *
 * An option with an integer key goes after the parameters, by position.
 * An option with a name goes to the parameter with the same name. The
 * dispatcher removes each option that the action cannot accept by name.
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, callActionMethod)
{
	zend_ulong _4;
	zend_bool isVariadic, _7, _8, _18$$9, _27$$14;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval params, _29;
	zend_string *actionMethod = NULL, *_5;
	zval *handler, handler_sub, actionMethod_zv, *params_param = NULL, accepted, isAccepted, localOptions, localParams, name, option, parameter, reflection, _0, *_1, _2, *_3, _6, _28, _9$$9, _10$$9, *_11$$9, *_12$$9, _17$$9, _23$$9, *_24$$9, _25$$9, *_26$$9, _13$$10, _14$$10, _15$$10, _16$$10, _19$$12, _20$$12, _21$$12, _22$$12;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&handler_sub);
	ZVAL_UNDEF(&actionMethod_zv);
	ZVAL_UNDEF(&accepted);
	ZVAL_UNDEF(&isAccepted);
	ZVAL_UNDEF(&localOptions);
	ZVAL_UNDEF(&localParams);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&option);
	ZVAL_UNDEF(&parameter);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_9$$9);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_17$$9);
	ZVAL_UNDEF(&_23$$9);
	ZVAL_UNDEF(&_25$$9);
	ZVAL_UNDEF(&_13$$10);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_15$$10);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_19$$12);
	ZVAL_UNDEF(&_20$$12);
	ZVAL_UNDEF(&_21$$12);
	ZVAL_UNDEF(&_22$$12);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&_29);
	ZEND_TLS zephir_method_cache _zephir_call_cache[17];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("options", 7, 1);
	}

	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_ZVAL(handler)
		Z_PARAM_STR(actionMethod)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(params, params_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	handler = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		params_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&actionMethod_zv);
	ZVAL_STR_COPY(&actionMethod_zv, actionMethod);
	if (!params_param) {
		ZEPHIR_INIT_VAR(&params);
		array_init(&params);
	} else {
		zephir_get_arrval(&params, params_param);
	}
	isVariadic = 0;
	ZEPHIR_INIT_VAR(&localOptions);
	array_init(&localOptions);
	ZEPHIR_CALL_FUNCTION(&localParams, "array_values", NULL, 18, &params);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_0, 513, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_STRING) {
		ZEPHIR_INIT_VAR(&_2);
		zephir_string_to_char_array(&_2, &_0);
		_1 = &_2;
	} else {
		_1 = &_0;
	}
	zephir_is_iterable(_1, 0, "phalcon/Cli/Dispatcher.zep", 95);
	if (Z_TYPE_P(_1) == IS_ARRAY) {
		ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(_1), _4, _5, _3)
		{
			ZEPHIR_INIT_NVAR(&name);
			if (_5 != NULL) { 
				ZVAL_STR_COPY(&name, _5);
			} else {
				ZVAL_LONG(&name, _4);
			}
			ZEPHIR_INIT_NVAR(&option);
			ZVAL_COPY(&option, _3);
			if (Z_TYPE_P(&name) == IS_STRING) {
				zephir_array_update_zval(&localOptions, &name, &option, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_append(&localParams, &option, PH_SEPARATE, "phalcon/Cli/Dispatcher.zep", 87);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} ZEND_HASH_FOREACH_END();
	} else {
		ZEPHIR_CALL_METHOD_CACHED(NULL, _1, "rewind", &_zephir_call_cache[0]);
		zephir_check_call_status();
		_7 = 1;
		while (1) {
			if (_7) {
				_7 = 0;
			} else {
				ZEPHIR_CALL_METHOD_CACHED(NULL, _1, "next", &_zephir_call_cache[1]);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&_6, _1, "valid", &_zephir_call_cache[2]);
			zephir_check_call_status();
			if (!zend_is_true(&_6)) {
				break;
			}
			ZEPHIR_CALL_METHOD_CACHED(&name, _1, "key", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&option, _1, "current", &_zephir_call_cache[4]);
			zephir_check_call_status();
				if (Z_TYPE_P(&name) == IS_STRING) {
					zephir_array_update_zval(&localOptions, &name, &option, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_append(&localParams, &option, PH_SEPARATE, "phalcon/Cli/Dispatcher.zep", 87);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
	}
	_8 = !(ZEPHIR_IS_EMPTY(&localOptions));
	if (_8) {
		_8 = (zephir_method_exists(handler, &actionMethod_zv)  == SUCCESS);
	}
	if (_8) {
		ZEPHIR_INIT_VAR(&accepted);
		array_init(&accepted);
		ZEPHIR_INIT_VAR(&_9$$9);
		object_init_ex(&_9$$9, zephir_get_internal_ce(SL("reflectionmethod")));
		zephir_constructor_start(&_9$$9);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$9, "__construct", &_zephir_call_cache[5], handler, &actionMethod_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$9);
		ZEPHIR_CPY_WRT(&reflection, &_9$$9);
		ZEPHIR_INIT_NVAR(&_9$$9);
		ZEPHIR_CALL_METHOD_CACHED(&_10$$9, &reflection, "getParameters", &_zephir_call_cache[6]);
		zephir_check_call_status();
		if (Z_TYPE_P(&_10$$9) == IS_STRING) {
			ZEPHIR_INIT_NVAR(&_9$$9);
			zephir_string_to_char_array(&_9$$9, &_10$$9);
			_11$$9 = &_9$$9;
		} else {
			_11$$9 = &_10$$9;
		}
		zephir_is_iterable(_11$$9, 0, "phalcon/Cli/Dispatcher.zep", 109);
		if (Z_TYPE_P(_11$$9) == IS_ARRAY) {
			ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_11$$9), _12$$9)
			{
				ZEPHIR_INIT_NVAR(&parameter);
				ZVAL_COPY(&parameter, _12$$9);
				ZEPHIR_CALL_METHOD_CACHED(&_13$$10, &parameter, "isVariadic", &_zephir_call_cache[7]);
				zephir_check_call_status();
				if (zephir_is_true(&_13$$10)) {
					isVariadic = 1;
					continue;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_14$$10, &parameter, "getName", &_zephir_call_cache[8]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_15$$10, &parameter, "getPosition", &_zephir_call_cache[9]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_16$$10);
				ZVAL_BOOL(&_16$$10, ZEPHIR_GE_LONG(&_15$$10, zephir_fast_count_int(&localParams)));
				zephir_array_update_zval(&accepted, &_14$$10, &_16$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} ZEND_HASH_FOREACH_END();
		} else {
			ZEPHIR_CALL_METHOD_CACHED(NULL, _11$$9, "rewind", &_zephir_call_cache[10]);
			zephir_check_call_status();
			_18$$9 = 1;
			while (1) {
				if (_18$$9) {
					_18$$9 = 0;
				} else {
					ZEPHIR_CALL_METHOD_CACHED(NULL, _11$$9, "next", &_zephir_call_cache[11]);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(&_17$$9, _11$$9, "valid", &_zephir_call_cache[12]);
				zephir_check_call_status();
				if (!zend_is_true(&_17$$9)) {
					break;
				}
				ZEPHIR_CALL_METHOD_CACHED(&parameter, _11$$9, "current", &_zephir_call_cache[13]);
				zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&_19$$12, &parameter, "isVariadic", &_zephir_call_cache[14]);
					zephir_check_call_status();
					if (zephir_is_true(&_19$$12)) {
						isVariadic = 1;
						continue;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_20$$12, &parameter, "getName", &_zephir_call_cache[15]);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&_21$$12, &parameter, "getPosition", &_zephir_call_cache[16]);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_22$$12);
					ZVAL_BOOL(&_22$$12, ZEPHIR_GE_LONG(&_21$$12, zephir_fast_count_int(&localParams)));
					zephir_array_update_zval(&accepted, &_20$$12, &_22$$12, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
		}
		ZEPHIR_INIT_VAR(&_23$$9);
		zephir_array_keys(&_23$$9, &localOptions);
		if (Z_TYPE_P(&_23$$9) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_25$$9);
			zephir_string_to_char_array(&_25$$9, &_23$$9);
			_24$$9 = &_25$$9;
		} else {
			_24$$9 = &_23$$9;
		}
		zephir_is_iterable(_24$$9, 0, "phalcon/Cli/Dispatcher.zep", 118);
		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(_24$$9), _26$$9)
		{
			ZEPHIR_INIT_NVAR(&name);
			ZVAL_COPY(&name, _26$$9);
			ZEPHIR_OBS_NVAR(&isAccepted);
			_27$$14 = zephir_array_isset_fetch(&isAccepted, &accepted, &name, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_27$$14)) {
				ZEPHIR_INIT_NVAR(&isAccepted);
				ZVAL_BOOL(&isAccepted, isVariadic);
			}
			if (!(zephir_is_true(&isAccepted))) {
				zephir_array_unset(&localOptions, &name, PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} ZEND_HASH_FOREACH_END();
	}
	ZEPHIR_INIT_VAR(&_28);
	zephir_fast_array_merge(&_28, &localParams, &localOptions);
	ZEPHIR_CPY_WRT(&localParams, &_28);
	ZEPHIR_INIT_VAR(&_29);
	zephir_create_array(&_29, 2, 0);
	zephir_array_fast_append(&_29, handler);
	zephir_array_fast_append(&_29, &actionMethod_zv);
	ZEPHIR_CALL_USER_FUNC_ARRAY(return_value, &_29, &localParams);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the active task in the dispatcher
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getActiveTask)
{

	RETURN_MEMBER(getThis(), "activeHandler");
}

/**
 * Returns the latest dispatched controller
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getLastTask)
{

	RETURN_MEMBER(getThis(), "lastHandler");
}

/**
 * Gets an option by its name or numeric index
 *
 * @param int|string   $option
 * @param array|string $filters
 * @param mixed        $defaultValue
 *
 * @phpstan-param array-key $option
 * @phpstan-param mixed     $filters
 * @phpstan-param mixed     $defaultValue
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getOption)
{
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *option, option_sub, *filters = NULL, filters_sub, *defaultValue = NULL, defaultValue_sub, __$null, options, filter, optionValue, container, _0, _4, _5, _2$$5, _3$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&option_sub);
	ZVAL_UNDEF(&filters_sub);
	ZVAL_UNDEF(&defaultValue_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&filter);
	ZVAL_UNDEF(&optionValue);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	static zend_string *_zephir_prop_0 = NULL;
	static zend_string *_zephir_prop_1 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("options", 7, 1);
	}
	if (UNEXPECTED(!_zephir_prop_1)) {
		_zephir_prop_1 = zend_string_init("container", 9, 1);
	}

	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_ZVAL(option)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(filters)
		Z_PARAM_ZVAL_OR_NULL(defaultValue)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 2, &option, &filters, &defaultValue);
	if (!filters) {
		filters = &filters_sub;
		filters = &__$null;
	}
	if (!defaultValue) {
		defaultValue = &defaultValue_sub;
		defaultValue = &__$null;
	}
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_0, 513, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&options, &_0);
	zephir_memory_observe(&optionValue);
	_1 = zephir_array_isset_fetch(&optionValue, &options, option, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		RETVAL_ZVAL(defaultValue, 1, 0);
		RETURN_MM();
	}
	if (Z_TYPE_P(filters) == IS_NULL) {
		RETURN_CCTOR(&optionValue);
	}
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_1, 514, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&container, &_0);
	if (Z_TYPE_P(&container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_2$$5);
		ZVAL_STRING(&_2$$5, "A dependency injection container is required to access the 'filter' service");
		ZVAL_LONG(&_3$$5, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "throwDispatchException", &_zephir_call_cache[0], &_2$$5, &_3$$5);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "filter");
	ZEPHIR_CALL_METHOD_CACHED(&_4, &container, "getShared", &_zephir_call_cache[1], &_5);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&filter, &_4);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&filter, "sanitize", &_zephir_call_cache[2], &optionValue, filters);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Get dispatched options
 *
 * @phpstan-return cli_options
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getOptions)
{

	RETURN_MEMBER_TYPED(getThis(), "options", IS_ARRAY);
}

/**
 * Gets last dispatched task name
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getTaskName)
{

	RETURN_MEMBER_TYPED(getThis(), "handlerName", IS_STRING);
}

/**
 * Gets the default task suffix
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, getTaskSuffix)
{

	RETURN_MEMBER_TYPED(getThis(), "handlerSuffix", IS_STRING);
}

/**
 * Check if an option exists
 *
 * @phpstan-param array-key $option
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, hasOption)
{
	zend_bool _1;
	zval *option, option_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&option_sub);
	ZVAL_UNDEF(&_0);
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("options", 7, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(option)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &option);
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_0, 513, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	_1 = zephir_array_isset_value(&_0, option);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(_1);
}

/**
 * Sets the default task name
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, setDefaultTask)
{
	zval taskName_zv;
	zend_string *taskName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&taskName_zv);
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("defaultHandler", 14, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(taskName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&taskName_zv, taskName);
	zephir_update_property_zval_cached(this_ptr, _zephir_prop_0, 515, &taskName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Set the options to be dispatched
 *
 * @phpstan-param cli_options $options
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, setOptions)
{
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *options_param = NULL;
	zval options;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("options", 7, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	zephir_update_property_zval_cached(this_ptr, _zephir_prop_0, 513, &options);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the task name to be dispatched
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, setTaskName)
{
	zval taskName_zv;
	zend_string *taskName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&taskName_zv);
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("handlerName", 11, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(taskName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&taskName_zv, taskName);
	zephir_update_property_zval_cached(this_ptr, _zephir_prop_0, 516, &taskName_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Sets the default task suffix
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, setTaskSuffix)
{
	zval taskSuffix_zv;
	zend_string *taskSuffix = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&taskSuffix_zv);
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("handlerSuffix", 13, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(taskSuffix)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&taskSuffix_zv, taskSuffix);
	zephir_update_property_zval_cached(this_ptr, _zephir_prop_0, 517, &taskSuffix_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Handles a user exception
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, handleException)
{
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *exception, exception_sub, eventsManager, _0, _1$$3, _2$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&eventsManager);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	static zend_string *_zephir_prop_0 = NULL;
	if (UNEXPECTED(!_zephir_prop_0)) {
		_zephir_prop_0 = zend_string_init("eventsManager", 13, 1);
	}

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_exception)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	zephir_read_property_cached(&_0, this_ptr, _zephir_prop_0, 518, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&eventsManager, &_0);
	if (Z_TYPE_P(&eventsManager) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "dispatch:beforeException");
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &eventsManager, "fire", &_zephir_call_cache[0], &_2$$3, this_ptr, exception);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_1$$3)) {
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Throws an internal exception
 */
PHP_METHOD(Phalcon_Cli_Dispatcher, throwDispatchException)
{
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long exceptionCode = 0, ZEPHIR_LAST_CALL_STATUS;
	zval message_zv, *exceptionCode_param = NULL, exception, _0, _1, _2;
	zend_string *message = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&message_zv);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(message)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(exceptionCode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = pecalloc(1, sizeof(zephir_method_globals), 0);
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		exceptionCode_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&message_zv);
	ZVAL_STR_COPY(&message_zv, message);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_cli_dispatcher_exception_ce);
	zephir_constructor_start(&_0);
	ZVAL_LONG(&_1, exceptionCode);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], &message_zv, &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&exception, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "handleException", &_zephir_call_cache[1], &exception);
	zephir_check_call_status();
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_2)) {
		RETURN_MM_BOOL(0);
	}
	zephir_throw_exception_debug(&exception, "phalcon/Cli/Dispatcher.zep", 285);
	ZEPHIR_MM_RESTORE();
	return;
}

