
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
 */
/**
 * @phpstan-import-type storage_services from StorageTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Storage_SerializerFactory)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Storage, SerializerFactory, phalcon, storage_serializerfactory, phalcon_factory_abstractfactory_ce, phalcon_storage_serializerfactory_method_entry, 0);

	return SUCCESS;
}

/**
 * SerializerFactory constructor.
 *
 * @param array<string, string> $services
 */
PHP_METHOD(Phalcon_Storage_SerializerFactory, __construct)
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
 * @param string name
 *
 * @return SerializerInterface
 * @throws BaseException
 */
PHP_METHOD(Phalcon_Storage_SerializerFactory, newInstance)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, definition;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&definition);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_CALL_METHOD_CACHED(&definition, this_ptr, "getService", &_zephir_call_cache[0], &name_zv);
	zephir_check_call_status();
	ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(return_value, &definition);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @return class-string<\Exception>
 */
PHP_METHOD(Phalcon_Storage_SerializerFactory, getExceptionClass)
{

	RETURN_STRING("Phalcon\\Storage\\Exception");
}

/**
 * Returns the available adapters
 *
 * @return string[]
 *
 * @phpstan-return storage_services
 */
PHP_METHOD(Phalcon_Storage_SerializerFactory, getServices)
{

	ZEND_TLS zend_string *_zephir_interned[14];
	zephir_create_array(return_value, 14, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "base64"), SL("Phalcon\\Storage\\Serializer\\Base64"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "igbinary"), SL("Phalcon\\Storage\\Serializer\\Igbinary"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "json"), SL("Phalcon\\Storage\\Serializer\\Json"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "memcached_igbinary"), SL("Phalcon\\Storage\\Serializer\\MemcachedIgbinary"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "memcached_json"), SL("Phalcon\\Storage\\Serializer\\MemcachedJson"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "memcached_php"), SL("Phalcon\\Storage\\Serializer\\MemcachedPhp"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "msgpack"), SL("Phalcon\\Storage\\Serializer\\Msgpack"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "none"), SL("Phalcon\\Storage\\Serializer\\None"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "php"), SL("Phalcon\\Storage\\Serializer\\Php"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[9], "redis_igbinary"), SL("Phalcon\\Storage\\Serializer\\RedisIgbinary"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[10], "redis_json"), SL("Phalcon\\Storage\\Serializer\\RedisJson"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[11], "redis_msgpack"), SL("Phalcon\\Storage\\Serializer\\RedisMsgpack"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[12], "redis_none"), SL("Phalcon\\Storage\\Serializer\\RedisNone"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[13], "redis_php"), SL("Phalcon\\Storage\\Serializer\\RedisPhp"));
	return;
}

