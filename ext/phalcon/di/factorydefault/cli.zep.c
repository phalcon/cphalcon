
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
 * Phalcon\Di\FactoryDefault\Cli
 *
 * This is a variant of the standard Phalcon\Di. By default it automatically
 * registers all the services provided by the framework.
 * Thanks to this, the developer does not need to register each service individually.
 * This class is specially suitable for CLI applications
 */
ZEPHIR_INIT_CLASS(Phalcon_Di_FactoryDefault_Cli)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Di\\FactoryDefault, Cli, phalcon, di_factorydefault_cli, phalcon_di_factorydefault_ce, phalcon_di_factorydefault_cli_method_entry, 0);

	return SUCCESS;
}

/**
 * Phalcon\Di\FactoryDefault\Cli constructor
 */
PHP_METHOD(Phalcon_Di_FactoryDefault_Cli, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _1, _2, _3, _7;
	zval _0, _4, _5, _6, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[20];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_di_factorydefault_cli_ce, getThis(), "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 14, 0);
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
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Cli\\Dispatcher");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[2], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "dispatcher"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[3], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[2], "escaper"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Events\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[4], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[3], "eventsManager"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 2, 0);
	zephir_array_add_key_stringl(&_4, ZEPHIR_INTERNED(_zephir_interned[4], "className"), SL("Phalcon\\Filter\\Filter"));
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 1, 0);
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[5], "type"), SL("parameter"));
	ZEPHIR_CALL_CE_STATIC_CACHED(&_7, phalcon_filter_filter_ce, "getDefaultMapper", &_zephir_call_cache[5]);
	zephir_check_call_status();
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[6], "value"), &_7, PH_COPY | PH_SEPARATE);
	zephir_array_fast_append(&_5, &_6);
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[7], "arguments"), &_5, PH_COPY | PH_SEPARATE);
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[6], &_4, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[8], "filter"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Support\\HelperLocator");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[7], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[9], "helper"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Support\\Settings");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[8], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[10], "settings"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[9], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[11], "modelsManager"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\MetaData\\Memory");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[10], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[12], "modelsMetadata"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Queue\\QueueFactory");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[11], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[13], "queueFactory"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Cli\\Router");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[12], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[14], "router"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Encryption\\Security");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[13], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[15], "security"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_5);
	zephir_create_array(&_5, 2, 0);
	zephir_array_add_key_stringl(&_5, ZEPHIR_INTERNED(_zephir_interned[4], "className"), SL("Phalcon\\Html\\TagLocator"));
	ZEPHIR_INIT_NVAR(&_6);
	zephir_create_array(&_6, 1, 0);
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 2, 0);
	zephir_array_add_key_stringl(&_8, ZEPHIR_INTERNED(_zephir_interned[5], "type"), SL("service"));
	zephir_array_add_key_stringl(&_8, ZEPHIR_INTERNED(_zephir_interned[16], "name"), SL("escaper"));
	zephir_array_fast_append(&_6, &_8);
	zephir_array_update_key(&_5, ZEPHIR_INTERNED(_zephir_interned[7], "arguments"), &_6, PH_COPY | PH_SEPARATE);
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[14], &_5, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[17], "tag"), &_1, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, phalcon_di_service_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Mvc\\Model\\Transaction\\Manager");
	ZVAL_BOOL(&_3, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[15], &_2, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_array_update_key(&_0, ZEPHIR_INTERNED(_zephir_interned[18], "transactionManager"), &_1, PH_COPY | PH_SEPARATE);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "services"), 697, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

