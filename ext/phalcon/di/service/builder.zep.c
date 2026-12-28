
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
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
 * Phalcon\Di\Service\Builder
 *
 * This class builds instances based on complex definitions
 *
 * @phpstan-import-type di_parameters from DiTypes
 * @phpstan-import-type di_service_argument from DiTypes
 * @phpstan-import-type di_service_definition from DiTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Di_Service_Builder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Di\\Service, Builder, phalcon, di_service_builder, phalcon_di_service_builder_method_entry, 0);

	return SUCCESS;
}

/**
 * Builds a service using a complex service definition
 *
 * @phpstan-param di_service_definition $definition
 * @phpstan-param di_parameters|null    $parameters
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Di_Service_Builder, build)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[36];
	zephir_foreach_cursor _11$$10, _28$$19;
	HashPosition _8$$10, _25$$19;
	zend_bool _0, _4, _21, _2$$7, _13$$13, _15$$13, _30$$22, _32$$22;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval definition;
	zval *container, container_sub, *definition_param = NULL, *parameters = NULL, parameters_sub, __$null, className, arguments, paramCalls, methodPosition, method, methodName, methodCall, instance, propertyPosition, property, propertyName, propertyValue, _1$$3, _3$$8, _5$$11, _6$$12, _7$$10, *_9$$10, _10$$10, _12$$14, _20$$13, _14$$15, _16$$17, _17$$17, _18$$18, _19$$18, _22$$20, _23$$21, _24$$19, *_26$$19, _27$$19, _29$$23, _34$$22, _31$$24, _33$$25;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&paramCalls);
	ZVAL_UNDEF(&methodPosition);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&methodName);
	ZVAL_UNDEF(&methodCall);
	ZVAL_UNDEF(&instance);
	ZVAL_UNDEF(&propertyPosition);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&propertyName);
	ZVAL_UNDEF(&propertyValue);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$8);
	ZVAL_UNDEF(&_5$$11);
	ZVAL_UNDEF(&_6$$12);
	ZVAL_UNDEF(&_7$$10);
	ZVAL_UNDEF(&_10$$10);
	ZVAL_UNDEF(&_12$$14);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_14$$15);
	ZVAL_UNDEF(&_16$$17);
	ZVAL_UNDEF(&_17$$17);
	ZVAL_UNDEF(&_18$$18);
	ZVAL_UNDEF(&_19$$18);
	ZVAL_UNDEF(&_22$$20);
	ZVAL_UNDEF(&_23$$21);
	ZVAL_UNDEF(&_24$$19);
	ZVAL_UNDEF(&_27$$19);
	ZVAL_UNDEF(&_29$$23);
	ZVAL_UNDEF(&_34$$22);
	ZVAL_UNDEF(&_31$$24);
	ZVAL_UNDEF(&_33$$25);
	ZVAL_UNDEF(&definition);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[14];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(definition, definition_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 36, __func__);
	zephir_fetch_params(1, 2, 1, &container, &definition_param, &parameters);
	zephir_get_arrval(&definition, definition_param);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	zephir_memory_observe(&className);
	_0 = zephir_array_isset_key_fetch(&className, &definition, ZEPHIR_INTERNED(_zephir_interned[0], "className"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_di_exceptions_missingclassnameparameter_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Di/Service/Builder.zep", 59);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(parameters) == IS_ARRAY) {
		if (!(ZEPHIR_IS_EMPTY(parameters))) {
			ZEPHIR_INIT_VAR(&instance);
			ZEPHIR_LAST_CALL_STATUS = zephir_create_instance_params(&instance, &className, parameters);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&instance);
			ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&instance, &className);
			zephir_check_call_status();
		}
	} else {
		zephir_memory_observe(&arguments);
		_2$$7 = zephir_array_isset_key_fetch(&arguments, &definition, ZEPHIR_INTERNED(_zephir_interned[1], "arguments"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$7) {
			ZEPHIR_CALL_METHOD_CACHED(&_3$$8, this_ptr, "buildParameters", &_zephir_call_cache[1], container, &arguments);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&instance);
			ZEPHIR_LAST_CALL_STATUS = zephir_create_instance_params(&instance, &className, &_3$$8);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&instance);
			ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&instance, &className);
			zephir_check_call_status();
		}
	}
	zephir_memory_observe(&paramCalls);
	_4 = zephir_array_isset_key_fetch(&paramCalls, &definition, ZEPHIR_INTERNED(_zephir_interned[2], "calls"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		if (UNEXPECTED(Z_TYPE_P(&instance) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_5$$11);
			object_init_ex(&_5$$11, phalcon_di_exceptions_setterinjectionrequiresinstance_ce);
			zephir_constructor_start(&_5$$11);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$11, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_5$$11);
			zephir_throw_exception_debug(&_5$$11, "phalcon/Di/Service/Builder.zep", 94);
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(Z_TYPE_P(&paramCalls) != IS_ARRAY)) {
			ZEPHIR_INIT_VAR(&_6$$12);
			object_init_ex(&_6$$12, phalcon_di_exceptions_setterparametersmustbearray_ce);
			zephir_constructor_start(&_6$$12);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$12, "__construct", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_constructor_finish(&_6$$12);
			zephir_throw_exception_debug(&_6$$12, "phalcon/Di/Service/Builder.zep", 98);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_7$$10);
		_8$$10 = zephir_foreach_init(&_7$$10, &paramCalls, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_11$$10 = zephir_foreach_cursor_at(&_7$$10, _8$$10, 0);
		while (1) {
			_9$$10 = zephir_foreach_next(&_7$$10, &_11$$10, 0, &_10$$10);
			if (!_9$$10) {
				break;
			}
			ZEPHIR_INIT_NVAR(&method);
			ZVAL_COPY_DEREF(&method, _9$$10);
			ZEPHIR_INIT_NVAR(&methodPosition);
			ZVAL_COPY_VALUE(&methodPosition, &_10$$10);
				if (UNEXPECTED(Z_TYPE_P(&method) != IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_12$$14);
					object_init_ex(&_12$$14, phalcon_di_exceptions_methodcallmustbearray_ce);
					zephir_constructor_start(&_12$$14);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$14, "__construct", &_zephir_call_cache[4], &methodPosition);
					zephir_check_call_status();
					zephir_constructor_finish(&_12$$14);
					zephir_throw_exception_debug(&_12$$14, "phalcon/Di/Service/Builder.zep", 109);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&methodName);
				_13$$13 = zephir_array_isset_key_fetch(&methodName, &method, ZEPHIR_INTERNED(_zephir_interned[3], "method"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_13$$13))) {
					ZEPHIR_INIT_NVAR(&_14$$15);
					object_init_ex(&_14$$15, phalcon_di_exceptions_methodnamerequired_ce);
					zephir_constructor_start(&_14$$15);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$15, "__construct", &_zephir_call_cache[5], &methodPosition);
					zephir_check_call_status();
					zephir_constructor_finish(&_14$$15);
					zephir_throw_exception_debug(&_14$$15, "phalcon/Di/Service/Builder.zep", 116);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&methodCall);
				zephir_create_array(&methodCall, 2, 0);
				zephir_array_fast_append(&methodCall, &instance);
				zephir_array_fast_append(&methodCall, &methodName);
				ZEPHIR_OBS_NVAR(&arguments);
				_15$$13 = zephir_array_isset_key_fetch(&arguments, &method, ZEPHIR_INTERNED(_zephir_interned[1], "arguments"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_15$$13) {
					if (UNEXPECTED(Z_TYPE_P(&arguments) != IS_ARRAY)) {
						ZEPHIR_INIT_NVAR(&_16$$17);
						object_init_ex(&_16$$17, phalcon_di_exceptions_callargumentsmustbearray_ce);
						zephir_constructor_start(&_16$$17);
						ZVAL_LONG(&_17$$17, zephir_get_intval(&methodPosition));
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_16$$17, "__construct", &_zephir_call_cache[6], &_17$$17);
						zephir_check_call_status();
						zephir_constructor_finish(&_16$$17);
						zephir_throw_exception_debug(&_16$$17, "phalcon/Di/Service/Builder.zep", 126);
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(ZEPHIR_IS_EMPTY(&arguments))) {
						ZEPHIR_INIT_NVAR(&_18$$18);
						ZEPHIR_CALL_METHOD_CACHED(&_19$$18, this_ptr, "buildParameters", &_zephir_call_cache[7], container, &arguments);
						zephir_check_call_status();
						ZEPHIR_CALL_USER_FUNC_ARRAY(&_18$$18, &methodCall, &_19$$18);
						zephir_check_call_status();
						continue;
					}
				}
				ZEPHIR_INIT_NVAR(&_20$$13);
				ZEPHIR_CALL_USER_FUNC(&_20$$13, &methodCall);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_7$$10);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_OBS_NVAR(&paramCalls);
	_21 = zephir_array_isset_key_fetch(&paramCalls, &definition, ZEPHIR_INTERNED(_zephir_interned[4], "properties"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_21) {
		if (UNEXPECTED(Z_TYPE_P(&instance) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_22$$20);
			object_init_ex(&_22$$20, phalcon_di_exceptions_propertyinjectionrequiresinstance_ce);
			zephir_constructor_start(&_22$$20);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_22$$20, "__construct", &_zephir_call_cache[8]);
			zephir_check_call_status();
			zephir_constructor_finish(&_22$$20);
			zephir_throw_exception_debug(&_22$$20, "phalcon/Di/Service/Builder.zep", 157);
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(Z_TYPE_P(&paramCalls) != IS_ARRAY)) {
			ZEPHIR_INIT_VAR(&_23$$21);
			object_init_ex(&_23$$21, phalcon_di_exceptions_setterparametersmustbearray_ce);
			zephir_constructor_start(&_23$$21);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$21, "__construct", &_zephir_call_cache[9]);
			zephir_check_call_status();
			zephir_constructor_finish(&_23$$21);
			zephir_throw_exception_debug(&_23$$21, "phalcon/Di/Service/Builder.zep", 161);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_24$$19);
		_25$$19 = zephir_foreach_init(&_24$$19, &paramCalls, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_28$$19 = zephir_foreach_cursor_at(&_24$$19, _25$$19, 0);
		while (1) {
			_26$$19 = zephir_foreach_next(&_24$$19, &_28$$19, 0, &_27$$19);
			if (!_26$$19) {
				break;
			}
			ZEPHIR_INIT_NVAR(&property);
			ZVAL_COPY_DEREF(&property, _26$$19);
			ZEPHIR_INIT_NVAR(&propertyPosition);
			ZVAL_COPY_VALUE(&propertyPosition, &_27$$19);
				if (UNEXPECTED(Z_TYPE_P(&property) != IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_29$$23);
					object_init_ex(&_29$$23, phalcon_di_exceptions_propertymustbearray_ce);
					zephir_constructor_start(&_29$$23);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_29$$23, "__construct", &_zephir_call_cache[10], &propertyPosition);
					zephir_check_call_status();
					zephir_constructor_finish(&_29$$23);
					zephir_throw_exception_debug(&_29$$23, "phalcon/Di/Service/Builder.zep", 172);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&propertyName);
				_30$$22 = zephir_array_isset_key_fetch(&propertyName, &property, ZEPHIR_INTERNED(_zephir_interned[5], "name"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_30$$22))) {
					ZEPHIR_INIT_NVAR(&_31$$24);
					object_init_ex(&_31$$24, phalcon_di_exceptions_propertynamerequired_ce);
					zephir_constructor_start(&_31$$24);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_31$$24, "__construct", &_zephir_call_cache[11], &propertyPosition);
					zephir_check_call_status();
					zephir_constructor_finish(&_31$$24);
					zephir_throw_exception_debug(&_31$$24, "phalcon/Di/Service/Builder.zep", 179);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&propertyValue);
				_32$$22 = zephir_array_isset_key_fetch(&propertyValue, &property, ZEPHIR_INTERNED(_zephir_interned[6], "value"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_32$$22))) {
					ZEPHIR_INIT_NVAR(&_33$$25);
					object_init_ex(&_33$$25, phalcon_di_exceptions_propertyvaluerequired_ce);
					zephir_constructor_start(&_33$$25);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_33$$25, "__construct", &_zephir_call_cache[12], &propertyPosition);
					zephir_check_call_status();
					zephir_constructor_finish(&_33$$25);
					zephir_throw_exception_debug(&_33$$25, "phalcon/Di/Service/Builder.zep", 186);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_34$$22, this_ptr, "buildParameter", &_zephir_call_cache[13], container, &propertyPosition, &propertyValue);
				zephir_check_call_status();
				zephir_update_property_zval_zval(&instance, &propertyName, &_34$$22);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_24$$19);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&instance);
}

/**
 * Resolves a constructor/call parameter
 *
 * @phpstan-param di_service_argument $argument
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Di_Service_Builder, buildParameter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zend_bool _0, _3, _4, _5, _6$$4, _10$$6, _14$$8, _18$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval argument;
	zend_long position, ZEPHIR_LAST_CALL_STATUS;
	zval *container, container_sub, *position_param = NULL, *argument_param = NULL, type, name, value, instanceArguments, _1$$3, _2$$3, _7$$5, _8$$5, _9$$5, _11$$7, _12$$7, _13$$7, _15$$9, _16$$9, _17$$9, _19$$11, _20$$11;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&instanceArguments);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_17$$9);
	ZVAL_UNDEF(&_19$$11);
	ZVAL_UNDEF(&_20$$11);
	ZVAL_UNDEF(&argument);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
		Z_PARAM_LONG(position)
		ZEPHIR_Z_PARAM_ARRAY(argument, argument_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	zephir_fetch_params(1, 3, 0, &container, &position_param, &argument_param);
	zephir_get_arrval(&argument, argument_param);
	zephir_memory_observe(&type);
	_0 = zephir_array_isset_key_fetch(&type, &argument, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_di_exceptions_argumenttyperequired_ce);
		zephir_constructor_start(&_1$$3);
		ZVAL_LONG(&_2$$3, position);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &_2$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Di/Service/Builder.zep", 218);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = ZEPHIR_IS_STRING(&type, "service");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) { goto zephir_switch_0_clause_0; }
	_4 = ZEPHIR_IS_STRING(&type, "parameter");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) { goto zephir_switch_0_clause_1; }
	_5 = ZEPHIR_IS_STRING(&type, "instance");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) { goto zephir_switch_0_clause_2; }
	goto zephir_switch_0_clause_3;
	zephir_switch_0_clause_0: ;
		zephir_memory_observe(&name);
		_6$$4 = zephir_array_isset_key_fetch(&name, &argument, ZEPHIR_INTERNED(_zephir_interned[1], "name"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_6$$4))) {
			ZEPHIR_INIT_VAR(&_7$$5);
			object_init_ex(&_7$$5, phalcon_di_exceptions_missingparameterkey_ce);
			zephir_constructor_start(&_7$$5);
			ZEPHIR_INIT_VAR(&_8$$5);
			ZVAL_STRING(&_8$$5, "name");
			ZVAL_LONG(&_9$$5, position);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$5, "__construct", &_zephir_call_cache[1], &_8$$5, &_9$$5);
			zephir_check_call_status();
			zephir_constructor_finish(&_7$$5);
			zephir_throw_exception_debug(&_7$$5, "phalcon/Di/Service/Builder.zep", 228);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "get", &_zephir_call_cache[2], &name);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_1: ;
		zephir_memory_observe(&value);
		_10$$6 = zephir_array_isset_key_fetch(&value, &argument, ZEPHIR_INTERNED(_zephir_interned[2], "value"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_10$$6))) {
			ZEPHIR_INIT_VAR(&_11$$7);
			object_init_ex(&_11$$7, phalcon_di_exceptions_missingparameterkey_ce);
			zephir_constructor_start(&_11$$7);
			ZEPHIR_INIT_VAR(&_12$$7);
			ZVAL_STRING(&_12$$7, "value");
			ZVAL_LONG(&_13$$7, position);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$7, "__construct", &_zephir_call_cache[3], &_12$$7, &_13$$7);
			zephir_check_call_status();
			zephir_constructor_finish(&_11$$7);
			zephir_throw_exception_debug(&_11$$7, "phalcon/Di/Service/Builder.zep", 238);
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&value);
	zephir_switch_0_clause_2: ;
		ZEPHIR_OBS_NVAR(&name);
		_14$$8 = zephir_array_isset_key_fetch(&name, &argument, ZEPHIR_INTERNED(_zephir_interned[3], "className"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_14$$8))) {
			ZEPHIR_INIT_VAR(&_15$$9);
			object_init_ex(&_15$$9, phalcon_di_exceptions_missingparameterkey_ce);
			zephir_constructor_start(&_15$$9);
			ZEPHIR_INIT_VAR(&_16$$9);
			ZVAL_STRING(&_16$$9, "className");
			ZVAL_LONG(&_17$$9, position);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$9, "__construct", &_zephir_call_cache[4], &_16$$9, &_17$$9);
			zephir_check_call_status();
			zephir_constructor_finish(&_15$$9);
			zephir_throw_exception_debug(&_15$$9, "phalcon/Di/Service/Builder.zep", 248);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&instanceArguments);
		_18$$8 = zephir_array_isset_key_fetch(&instanceArguments, &argument, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_18$$8) {
			ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "get", &_zephir_call_cache[5], &name, &instanceArguments);
			zephir_check_call_status();
			RETURN_MM();
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "get", &_zephir_call_cache[6], &name);
		zephir_check_call_status();
		RETURN_MM();
	zephir_switch_0_clause_3: ;
		ZEPHIR_INIT_VAR(&_19$$11);
		object_init_ex(&_19$$11, phalcon_di_exceptions_unknownservicetype_ce);
		zephir_constructor_start(&_19$$11);
		ZVAL_LONG(&_20$$11, position);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_19$$11, "__construct", &_zephir_call_cache[7], &_20$$11);
		zephir_check_call_status();
		zephir_constructor_finish(&_19$$11);
		zephir_throw_exception_debug(&_19$$11, "phalcon/Di/Service/Builder.zep", 268);
		ZEPHIR_MM_RESTORE();
		return;

}

/**
 * Resolves an array of parameters
 *
 * @phpstan-param array<int, di_service_argument> $arguments
 *
 * @phpstan-return list<mixed>
 */
PHP_METHOD(Phalcon_Di_Service_Builder, buildParameters)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments, buildArguments;
	zval *container, container_sub, *arguments_param = NULL, position, argument, _0, *_2, _3, _5$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&buildArguments);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 2, 0, &container, &arguments_param);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_INIT_VAR(&buildArguments);
	array_init(&buildArguments);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &arguments, 0);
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
		ZEPHIR_INIT_NVAR(&argument);
		ZVAL_COPY_DEREF(&argument, _2);
		ZEPHIR_INIT_NVAR(&position);
		ZVAL_COPY_VALUE(&position, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "buildParameter", &_zephir_call_cache[0], container, &position, &argument);
			zephir_check_call_status();
			zephir_array_append(&buildArguments, &_5$$3, PH_SEPARATE, "phalcon/Di/Service/Builder.zep", 291);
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
	RETURN_CTOR(&buildArguments);
}

