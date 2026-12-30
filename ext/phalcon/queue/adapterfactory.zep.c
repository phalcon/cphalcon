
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this component has been inspired by the queue-interop and
 * enqueue projects.
 *
 * @link    https://github.com/queue-interop/queue-interop
 * @license https://github.com/queue-interop/queue-interop/blob/master/LICENSE
 *
 * @link    https://github.com/php-enqueue/enqueue-dev
 * @license https://github.com/php-enqueue/enqueue-dev/blob/master/LICENSE
 */
/**
 * Maps an adapter name to its ConnectionFactory. Mirrors
 * Phalcon\Storage\AdapterFactory.
 *
 * @phpstan-import-type queue_connection_options from QueueTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Queue_AdapterFactory)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Queue, AdapterFactory, phalcon, queue_adapterfactory, phalcon_factory_abstractfactory_ce, phalcon_queue_adapterfactory_method_entry, 0);

	return SUCCESS;
}

/**
 * AdapterFactory constructor.
 *
 * @phpstan-param array<string, class-string<ConnectionFactoryInterface>> $services
 */
PHP_METHOD(Phalcon_Queue_AdapterFactory, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *services_param = NULL;
	zval services;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&services);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(services, services_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &services_param);
	if (!services_param) {
		ZEPHIR_INIT_VAR(&services);
		array_init(&services);
	} else {
		zephir_get_arrval(&services, services_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "init", &_zephir_call_cache[0], &services);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Creates a new ConnectionFactory for the named adapter.
 *
 * @phpstan-param queue_connection_options $options
 */
PHP_METHOD(Phalcon_Queue_AdapterFactory, newInstance)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_class_entry *_0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zval name_zv, *options_param = NULL, definition;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition);
	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(name)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		options_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	ZEPHIR_CALL_METHOD_CACHED(&definition, this_ptr, "getService", &_zephir_call_cache[0], &name_zv);
	zephir_check_call_status();
	_0 = zephir_fetch_class(&definition);
	if (!_0) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	object_init_ex(return_value, _0);
	ZEPHIR_LAST_CALL_STATUS = zephir_check_constructor_access(return_value);
	zephir_check_call_status();
	if (zephir_has_constructor(return_value)) {
		zephir_constructor_start(return_value);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[1], &options);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
	}

	RETURN_MM();
}

/**
 * Returns the exception class for the factory
 *
 * @return class-string<\Exception>
 */
PHP_METHOD(Phalcon_Queue_AdapterFactory, getExceptionClass)
{

	RETURN_STRING("Phalcon\\Queue\\Exceptions\\Exception");
}

/**
 * Returns the available adapters.
 *
 * @return array<string, string>
 */
PHP_METHOD(Phalcon_Queue_AdapterFactory, getServices)
{

	ZEND_TLS zend_string *_zephir_interned[4];
	zephir_create_array(return_value, 4, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "beanstalk"), SL("Phalcon\\Queue\\Adapter\\Beanstalk\\BeanstalkConnectionFactory"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "memory"), SL("Phalcon\\Queue\\Adapter\\Memory\\MemoryConnectionFactory"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "redis"), SL("Phalcon\\Queue\\Adapter\\Redis\\RedisConnectionFactory"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "stream"), SL("Phalcon\\Queue\\Adapter\\Stream\\StreamConnectionFactory"));
	return;
}

