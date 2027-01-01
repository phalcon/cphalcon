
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
#include "kernel/array.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * This is a variant of the standard Phalcon\Di\Di. By default it automatically
 * registers all the services provided by the framework. Thanks to this, the
 * developer does not need to register each service individually providing a
 * full stack framework
 */
ZEPHIR_INIT_CLASS(Phalcon_Di_FactoryDefault)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Di, FactoryDefault, phalcon, di_factorydefault, phalcon_di_di_ce, phalcon_di_factorydefault_method_entry, 0);

	return SUCCESS;
}

/**
 * Phalcon\Di\FactoryDefault constructor
 */
PHP_METHOD(Phalcon_Di_FactoryDefault, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _1, _2, _3, _8;
	zval _0, _4, _5, _6, _7, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZEND_TLS zend_string *_zephir_interned[28];
	ZEND_TLS zephir_method_cache _zephir_call_cache[24];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_di_factorydefault_ce, getThis(), "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 22, 0);
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Annotations\\Adapter\\Memory");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[1], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "annotations"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 2, 0);
	zephir_array_add_key_stringl(&_4, ZEPHIR_INTERNED(_zephir_interned[1], "className"), SL("Phalcon\\Assets\\Manager"));
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 1, 0);
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "type"), SL("service"));
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[3], "name"), SL("tag"));
	zephir_array_fast_append(&_5, &_6);
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), &_5, PH_COPY | PH_SEPARATE);
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[2], &_4, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[5], "assets"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Encryption\\Crypt");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[3], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[6], "crypt"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\Response\\Cookies");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[4], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[7], "cookies"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Dispatcher");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[5], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[8], "dispatcher"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[6], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[9], "escaper"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Events\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[7], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[10], "eventsManager"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Flash\\Direct");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[8], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[11], "flash"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Flash\\Session");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[9], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[12], "flashSession"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_5);
	zephir_create_array(&_5, 2, 0);
	zephir_array_add_key_stringl(&_5, ZEPHIR_INTERNED(_zephir_interned[1], "className"), SL("Phalcon\\Filter\\Filter"));
	ZEPHIR_INIT_NVAR(&_6);
	zephir_create_array(&_6, 1, 0);
	ZEPHIR_INIT_VAR(&_7);
	zephir_create_array(&_7, 2, 0);
	zephir_array_add_key_stringl(&_7, ZEPHIR_INTERNED(_zephir_interned[2], "type"), SL("parameter"));
	ZEPHIR_CALL_CE_STATIC_CACHED(&_8, phalcon_filter_filter_ce, "getDefaultMapper", &_zephir_call_cache[10]);
	zephir_check_call_status();
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[13], "value"), &_8, PH_COPY | PH_SEPARATE);
	zephir_array_fast_append(&_6, &_7);
	zephir_array_update_key(&_5, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), &_6, PH_COPY | PH_SEPARATE);
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[11], &_5, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[14], "filter"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Support\\HelperLocator");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[12], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[15], "helper"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Support\\Settings");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[13], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[16], "settings"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[14], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[17], "modelsManager"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\MetaData\\Memory");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[15], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[18], "modelsMetadata"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Queue\\QueueFactory");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[16], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[19], "queueFactory"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\Request");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[17], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[20], "request"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\Response");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[18], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[21], "response"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Router");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[19], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[22], "router"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Encryption\\Security");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[20], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[23], "security"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "className"), SL("Phalcon\\Html\\TagLocator"));
	ZEPHIR_INIT_NVAR(&_7);
	zephir_create_array(&_7, 1, 0);
	ZEPHIR_INIT_VAR(&_9);
	zephir_create_array(&_9, 2, 0);
	zephir_array_add_key_stringl(&_9, ZEPHIR_INTERNED(_zephir_interned[2], "type"), SL("service"));
	zephir_array_add_key_stringl(&_9, ZEPHIR_INTERNED(_zephir_interned[3], "name"), SL("escaper"));
	zephir_array_fast_append(&_7, &_9);
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[4], "arguments"), &_7, PH_COPY | PH_SEPARATE);
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[21], &_6, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[24], "tag"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\Transaction\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[22], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[25], "transactionManager"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Url");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[23], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[26], "url"), &_1, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[27], "services"), 280, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

