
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
#include "kernel/exception.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/iterator.h"
#include "kernel/operators.h"
#include "kernel/concat.h"
#include "kernel/string.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Internal single source of truth for resolving services from either the
 * new Phalcon\Container\Container or the legacy Phalcon\Di\Di. Not part of
 * the public API.
 *
 * Intent is Container-first; the legacy Di is supported "with provisions":
 * definitions must be pre-registered (no autowiring), the one exception
 * being the fresh path, which lets Di build an unregistered but existing
 * class via its class builder.
 *
 * All legacy-Di failures are normalized to Phalcon\Container\Exceptions so
 * callers and userland catch a single exception family.
 */
ZEPHIR_INIT_CLASS(Phalcon_Auth_Internal_ContainerResolver)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Auth\\Internal, ContainerResolver, phalcon, auth_internal_containerresolver, phalcon_auth_internal_containerresolver_method_entry, ZEND_ACC_FINAL_CLASS);

	return SUCCESS;
}

/**
 * Validates that the value is a supported container.
 *
 * @phpstan-assert Collection|DiInterface $container
 *
 * @throws TypeError
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, ensureContainer)
{
	zend_bool _0;
	zval *container, container_sub;

	ZVAL_UNDEF(&container_sub);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(container)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &container);
	_0 = !((zephir_instance_of_ev(container, phalcon_contracts_container_service_collection_ce)));
	if (_0) {
		_0 = !((zephir_instance_of_ev(container, phalcon_di_diinterface_ce)));
	}
	if (_0) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(zend_ce_type_error, "The parameter must be an instance of Collection or DiInterface", "phalcon/Auth/Internal/ContainerResolver.zep", 48);
		return;
	}
}

/**
 * Resolves the first candidate service name that the container can
 * provide, as a shared instance. Used for framework services (request,
 * cookies, session) whose container key may vary between application
 * setups.
 *
 * @param list<string> $candidates
 *
 * @throws ContainerException
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, requireService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *context = NULL;
	zval candidates;
	zval *container, container_sub, *candidates_param = NULL, context_zv, name, _0, *_2, _5, _6, _7, _4$$3;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&context_zv);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&candidates);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(container)
		ZEPHIR_Z_PARAM_ARRAY(candidates, candidates_param)
		Z_PARAM_STR(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	candidates_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&candidates, candidates_param);
	zephir_memory_observe(&context_zv);
	ZVAL_STR_COPY(&context_zv, context);
	ZEPHIR_CALL_SELF_CACHED(NULL, "ensureContainer", &_zephir_call_cache[0], container);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &candidates, 0);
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
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_DEREF(&name, _2);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, container, "has", &_zephir_call_cache[1], &name);
			zephir_check_call_status();
			if (zephir_is_true(&_4$$3)) {
				ZEPHIR_RETURN_CALL_SELF_CACHED("resolveShared", &_zephir_call_cache[2], container, &name);
				zephir_check_call_status();
				RETURN_MM();
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	object_init_ex(&_5, phalcon_container_exceptions_exception_ce);
	zephir_constructor_start(&_5);
	ZEPHIR_INIT_VAR(&_6);
	zephir_fast_join_str(&_6, SL(", "), &candidates);
	ZEPHIR_INIT_VAR(&_7);
	ZEPHIR_CONCAT_SVSSV(&_7, "Auth ", &context_zv, " requires service. None of the following are ", "bound in the container: ", &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_5, "__construct", &_zephir_call_cache[3], &_7);
	zephir_check_call_status();
	zephir_constructor_finish(&_5);
	zephir_throw_exception_debug(&_5, "phalcon/Auth/Internal/ContainerResolver.zep", 77);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Convenience composition of serviceCandidates() + requireService():
 * resolves the first bound candidate for a framework service whose
 * container key may vary, using the options override or the
 * [interface FQN, conventional short name] fallback.
 *
 * @param array<string, mixed> $options
 *
 * @throws ContainerException
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, resolveCandidate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *key = NULL, *fqn = NULL, *shortName = NULL, *context = NULL;
	zval options;
	zval *container, container_sub, *options_param = NULL, key_zv, fqn_zv, shortName_zv, context_zv, _0;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&fqn_zv);
	ZVAL_UNDEF(&shortName_zv);
	ZVAL_UNDEF(&context_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_ZVAL(container)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
		Z_PARAM_STR(key)
		Z_PARAM_STR(fqn)
		Z_PARAM_STR(shortName)
		Z_PARAM_STR(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	options_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&options, options_param);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	zephir_memory_observe(&fqn_zv);
	ZVAL_STR_COPY(&fqn_zv, fqn);
	zephir_memory_observe(&shortName_zv);
	ZVAL_STR_COPY(&shortName_zv, shortName);
	zephir_memory_observe(&context_zv);
	ZVAL_STR_COPY(&context_zv, context);
	ZEPHIR_CALL_SELF_CACHED(&_0, "serviceCandidates", &_zephir_call_cache[0], &options, &key_zv, &fqn_zv, &shortName_zv);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_SELF_CACHED("requireService", &_zephir_call_cache[1], container, &_0, &context_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolves a fresh instance: new() on the Container (bypasses the
 * instance cache); on the legacy Di, get() for unregistered or
 * non-shared services, and a rebuild from the definition for shared
 * services (Di::get() would return the cached instance). On Di, an
 * unregistered but existing class is still built via the class builder.
 *
 * @throws ContainerException
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, resolveFresh)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zval _2$$4, _6$$5, _13$$8, _11$$9, _19$$11;
	zend_bool _4, _8$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *container, container_sub, name_zv, definition, e, fresh, service, _3, _17, _0$$3, _1$$4, _5$$5, _7$$6, _14$$7, _9$$8, _12$$8, _10$$9, _15$$10, _16$$10, _18$$11, _20$$11;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&fresh);
	ZVAL_UNDEF(&service);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_15$$10);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_18$$11);
	ZVAL_UNDEF(&_20$$11);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_13$$8);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_19$$11);
	ZEND_TLS zephir_method_cache _zephir_call_cache[17];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_CALL_SELF_CACHED(NULL, "ensureContainer", &_zephir_call_cache[0], container);
	zephir_check_call_status();
	if (zephir_instance_of_ev(container, phalcon_contracts_container_service_collection_ce)) {
		ZEPHIR_CALL_METHOD_CACHED(&_0$$3, container, "has", &_zephir_call_cache[1], &name_zv);
		zephir_check_call_status();
		if (!ZEPHIR_IS_TRUE_IDENTICAL(&_0$$3)) {
			ZEPHIR_INIT_VAR(&_1$$4);
			object_init_ex(&_1$$4, phalcon_container_exceptions_exception_ce);
			zephir_constructor_start(&_1$$4);
			ZEPHIR_INIT_VAR(&_2$$4);
			ZEPHIR_CONCAT_SVS(&_2$$4, "Cannot resolve a fresh '", &name_zv, "': it is not bound in the container");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[2], &_2$$4);
			zephir_check_call_status();
			zephir_constructor_finish(&_1$$4);
			zephir_throw_exception_debug(&_1$$4, "phalcon/Auth/Internal/ContainerResolver.zep", 125);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "new", &_zephir_call_cache[3], &name_zv);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, container, "has", &_zephir_call_cache[4], &name_zv);
	zephir_check_call_status();
	_4 = !ZEPHIR_IS_TRUE_IDENTICAL(&_3);
	if (_4) {
		_4 = !(zephir_class_exists(&name_zv, 1));
	}
	if (_4) {
		ZEPHIR_INIT_VAR(&_5$$5);
		object_init_ex(&_5$$5, phalcon_container_exceptions_exception_ce);
		zephir_constructor_start(&_5$$5);
		ZEPHIR_INIT_VAR(&_6$$5);
		ZEPHIR_CONCAT_SVS(&_6$$5, "Cannot resolve a fresh '", &name_zv, "': it is not registered in the Di and is not an existing class");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$5, "__construct", &_zephir_call_cache[5], &_6$$5);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$5);
		zephir_throw_exception_debug(&_5$$5, "phalcon/Auth/Internal/ContainerResolver.zep", 135);
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_CACHED(&_7$$6, container, "has", &_zephir_call_cache[6], &name_zv);
		zephir_check_call_status_or_jump(try_end_1);
		if (ZEPHIR_IS_TRUE_IDENTICAL(&_7$$6)) {
			ZEPHIR_CALL_METHOD_CACHED(&service, container, "getService", &_zephir_call_cache[7], &name_zv);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_CALL_METHOD_CACHED(&definition, &service, "getDefinition", &_zephir_call_cache[8]);
			zephir_check_call_status_or_jump(try_end_1);
			_8$$7 = Z_TYPE_P(&definition) == IS_OBJECT;
			if (_8$$7) {
				_8$$7 = !((zephir_is_instance_of(&definition, SL("Closure"))));
			}
			if (_8$$7) {
				ZEPHIR_CALL_METHOD_CACHED(&_9$$8, &service, "isShared", &_zephir_call_cache[9]);
				zephir_check_call_status_or_jump(try_end_1);
				if (ZEPHIR_IS_TRUE_IDENTICAL(&_9$$8)) {
					ZEPHIR_INIT_VAR(&_10$$9);
					object_init_ex(&_10$$9, phalcon_container_exceptions_exception_ce);
					zephir_constructor_start(&_10$$9);
					ZEPHIR_INIT_VAR(&_11$$9);
					ZEPHIR_CONCAT_SVS(&_11$$9, "Cannot resolve a fresh '", &name_zv, "': it is registered in the Di as a shared instance");
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_10$$9, "__construct", &_zephir_call_cache[10], &_11$$9);
					zephir_check_call_status_or_jump(try_end_1);
					zephir_constructor_finish(&_10$$9);
					zephir_throw_exception_debug(&_10$$9, "phalcon/Auth/Internal/ContainerResolver.zep", 153);
					goto try_end_1;

				}
				ZEPHIR_INIT_VAR(&_12$$8);
				object_init_ex(&_12$$8, phalcon_container_exceptions_exception_ce);
				zephir_constructor_start(&_12$$8);
				ZEPHIR_INIT_VAR(&_13$$8);
				ZEPHIR_CONCAT_SVS(&_13$$8, "Cannot resolve a fresh '", &name_zv, "': it is registered in the Di as an instance");
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$8, "__construct", &_zephir_call_cache[11], &_13$$8);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_12$$8);
				zephir_throw_exception_debug(&_12$$8, "phalcon/Auth/Internal/ContainerResolver.zep", 159);
				goto try_end_1;

			}
			ZEPHIR_CALL_METHOD_CACHED(&_14$$7, &service, "isShared", &_zephir_call_cache[12]);
			zephir_check_call_status_or_jump(try_end_1);
			if (ZEPHIR_IS_TRUE_IDENTICAL(&_14$$7)) {
				ZEPHIR_INIT_VAR(&_15$$10);
				object_init_ex(&_15$$10, phalcon_di_service_ce);
				zephir_constructor_start(&_15$$10);
				ZVAL_BOOL(&_16$$10, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$10, "__construct", &_zephir_call_cache[13], &definition, &_16$$10);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_15$$10);
				ZEPHIR_CPY_WRT(&fresh, &_15$$10);
				ZEPHIR_INIT_NVAR(&_15$$10);
				ZVAL_NULL(&_16$$10);
				ZEPHIR_RETURN_CALL_METHOD_CACHED(&fresh, "resolve", &_zephir_call_cache[14], &_16$$10, container);
				zephir_check_call_status_or_jump(try_end_1);
				RETURN_MM();
			}
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "get", &_zephir_call_cache[15], &name_zv);
		zephir_check_call_status_or_jump(try_end_1);
		RETURN_MM();

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_17);
		ZVAL_OBJ(&_17, EG(exception));
		Z_ADDREF_P(&_17);
		if (zephir_instance_of_ev(&_17, phalcon_di_exception_ce)) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_17);
			ZEPHIR_INIT_VAR(&_18$$11);
			object_init_ex(&_18$$11, phalcon_container_exceptions_exception_ce);
			zephir_constructor_start(&_18$$11);
			ZEPHIR_INIT_VAR(&_19$$11);
			ZEPHIR_CONCAT_SVS(&_19$$11, "Failed to resolve '", &name_zv, "' from the Di container");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_20$$11, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_18$$11, "__construct", &_zephir_call_cache[16], &_19$$11, &_20$$11, &e);
			zephir_check_call_status();
			zephir_constructor_finish(&_18$$11);
			zephir_throw_exception_debug(&_18$$11, "phalcon/Auth/Internal/ContainerResolver.zep", 180);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
}

/**
 * Resolves a service that the container does not have to provide, as a
 * shared instance: the service that options['services'][key] names, or
 * the interface FQN. Returns null when the options do not name a service
 * and the interface is not bound. A named service must be bound.
 *
 * @param array<string, mixed> $options
 *
 * @throws ContainerException
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, resolveOptional)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *key = NULL, *fqn = NULL, *context = NULL;
	zval options, _2;
	zval *container, container_sub, *options_param = NULL, key_zv, fqn_zv, context_zv, candidates, name, _1;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&fqn_zv);
	ZVAL_UNDEF(&context_zv);
	ZVAL_UNDEF(&candidates);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_ZVAL(container)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
		Z_PARAM_STR(key)
		Z_PARAM_STR(fqn)
		Z_PARAM_STR(context)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	options_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_get_arrval(&options, options_param);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	zephir_memory_observe(&fqn_zv);
	ZVAL_STR_COPY(&fqn_zv, fqn);
	zephir_memory_observe(&context_zv);
	ZVAL_STR_COPY(&context_zv, context);
	ZEPHIR_CALL_SELF_CACHED(NULL, "ensureContainer", &_zephir_call_cache[0], container);
	zephir_check_call_status();
	ZEPHIR_CALL_SELF_CACHED(&candidates, "serviceCandidates", &_zephir_call_cache[1], &options, &key_zv, &fqn_zv, &fqn_zv);
	zephir_check_call_status();
	zephir_memory_observe(&name);
	zephir_array_fetch_long(&name, &candidates, 0, PH_NOISY, "phalcon/Auth/Internal/ContainerResolver.zep", 206);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = ZEPHIR_IS_IDENTICAL(&name, &fqn_zv);
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1, container, "has", &_zephir_call_cache[2], &fqn_zv);
		zephir_check_call_status();
		_0 = !ZEPHIR_IS_TRUE_IDENTICAL(&_1);
	}
	if (_0) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 1, 0);
	zephir_array_fast_append(&_2, &name);
	ZEPHIR_RETURN_CALL_SELF_CACHED("requireService", &_zephir_call_cache[3], container, &_2, &context_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Builds the ordered candidate list for a framework service:
 * an explicit override from options['services'][key] if present,
 * otherwise the interface FQN followed by the conventional short name.
 *
 * @param array<string, mixed> $options
 *
 * @return list<string>
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, serviceCandidates)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0, _1$$3, _2$$3, _3$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_string *key = NULL, *fqn = NULL, *shortName = NULL;
	zval *options_param = NULL, key_zv, fqn_zv, shortName_zv, services, override;
	zval options;

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&fqn_zv);
	ZVAL_UNDEF(&shortName_zv);
	ZVAL_UNDEF(&services);
	ZVAL_UNDEF(&override);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
		Z_PARAM_STR(key)
		Z_PARAM_STR(fqn)
		Z_PARAM_STR(shortName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	options_param = ZEND_CALL_ARG(execute_data, 1);
	zephir_get_arrval(&options, options_param);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	zephir_memory_observe(&fqn_zv);
	ZVAL_STR_COPY(&fqn_zv, fqn);
	zephir_memory_observe(&shortName_zv);
	ZVAL_STR_COPY(&shortName_zv, shortName);
	zephir_memory_observe(&services);
	_0 = zephir_array_isset_key_fetch(&services, &options, ZEPHIR_INTERNED(_zephir_interned[0], "services"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		_1$$3 = Z_TYPE_P(&services) == IS_ARRAY;
		if (_1$$3) {
			zephir_memory_observe(&override);
			_2$$3 = zephir_array_isset_fetch(&override, &services, &key_zv, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_1$$3 = _2$$3;
		}
		if (_1$$3) {
			_3$$4 = Z_TYPE_P(&override) == IS_STRING;
			if (_3$$4) {
				_3$$4 = !ZEPHIR_IS_STRING_IDENTICAL(&override, "");
			}
			if (_3$$4) {
				zephir_create_array(return_value, 1, 0);
				zephir_array_fast_append(return_value, &override);
				RETURN_MM();
			}
		}
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &fqn_zv);
	zephir_array_fast_append(return_value, &shortName_zv);
	RETURN_MM();
}

/**
 * Resolves a shared instance: get() on the Container; getShared() on the
 * legacy Di. Legacy-Di failures are normalized to a Container exception
 * with the original chained as the cause.
 *
 * @throws ContainerException
 */
PHP_METHOD(Phalcon_Auth_Internal_ContainerResolver, resolveShared)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval _2$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *container, container_sub, name_zv, e, _0, _1$$5, _3$$5;

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_2$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(container)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	container = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	if (zephir_instance_of_ev(container, phalcon_contracts_container_service_collection_ce)) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "get", &_zephir_call_cache[0], &name_zv);
		zephir_check_call_status();
		RETURN_MM();
	}

	/* try_start_1: */

		ZEPHIR_RETURN_CALL_METHOD_CACHED(container, "getShared", &_zephir_call_cache[1], &name_zv);
		zephir_check_call_status_or_jump(try_end_1);
		RETURN_MM();

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_0);
		ZVAL_OBJ(&_0, EG(exception));
		Z_ADDREF_P(&_0);
		if (zephir_instance_of_ev(&_0, phalcon_di_exception_ce)) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_0);
			ZEPHIR_INIT_VAR(&_1$$5);
			object_init_ex(&_1$$5, phalcon_container_exceptions_exception_ce);
			zephir_constructor_start(&_1$$5);
			ZEPHIR_INIT_VAR(&_2$$5);
			ZEPHIR_CONCAT_SVS(&_2$$5, "Failed to resolve '", &name_zv, "' from the Di container");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_LONG(&_3$$5, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$5, "__construct", &_zephir_call_cache[2], &_2$$5, &_3$$5, &e);
			zephir_check_call_status();
			zephir_constructor_finish(&_1$$5);
			zephir_throw_exception_debug(&_1$$5, "phalcon/Auth/Internal/ContainerResolver.zep", 265);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
}

