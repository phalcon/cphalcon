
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
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "ext/date/php_date.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been heavily influenced by CapsulePHP.
 * Additionally, there are implementations from ioc-interop, which is a
 * Composer dependency, and from service-interop and resolver-interop. The
 * latter two are copied and re-implemented here: service-interop is not yet
 * published on Packagist, and resolver-interop requires PHP 8.4 (this project
 * targets PHP 8.3). Once both packages become available and compatible, the
 * copies will be replaced with the actual Composer dependencies.
 *
 * @link    https://github.com/capsulephp/di
 * @license https://github.com/capsulephp/di/blob/3.x/LICENSE.md
 *
 * @link    https://github.com/ioc-interop/interface
 * @license https://github.com/ioc-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/service-interop/interface
 * @license https://github.com/service-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/resolver-interop/interface/tree/1.x
 * @license https://github.com/resolver-interop/interface/blob/1.x/LICENSE.md
 */
ZEPHIR_INIT_CLASS(Phalcon_Container_Provider_Cli)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Container\\Provider, Cli, phalcon, container_provider_cli, phalcon_container_provider_cli_method_entry, 0);

	zend_class_implements(phalcon_container_provider_cli_ce, 1, phalcon_contracts_container_service_provider_ce);
	return SUCCESS;
}

/**
 * Provider for commonly used CLI applications
 *
 * @param Collection $services
 *
 * @return void
 */
PHP_METHOD(Phalcon_Container_Provider_Cli, provide)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *services, services_sub, _0, _1, _2, _3, _4, _5;

	ZVAL_UNDEF(&services_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[43];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(services, phalcon_contracts_container_service_collection_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &services);
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "Phalcon\\Contracts\\Time\\Clock\\Clock");
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Time\\Clock\\SystemClock");
	ZEPHIR_CALL_METHOD_CACHED(&_0, services, "bind", &_zephir_call_cache[0], &_1, &_2);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "setArgument", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	object_init_ex(&_1, php_date_get_timezone_ce());
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "UTC");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "timezone");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setArgument", &_zephir_call_cache[1], &_2, &_1);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Time\\Clock\\Clock");
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Time\\Clock\\SystemClock");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[3], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Cli\\DispatcherInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Cli\\Dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[4], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Cli\\DispatcherInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[5], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Cli\\DispatcherInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Cli\\Dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[6], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\Escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[7], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[8], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\Escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[9], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Events\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Events\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[10], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[11]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Events\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "eventsManager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[11], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Events\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Events\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[12], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[13]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_create_closure_ex(&_2, NULL, phalcon_11__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Filter\\FilterInterface");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[13], &_3, &_2);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Filter\\FilterInterface");
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "filter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[14], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Filter\\FilterInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Filter\\Filter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[15], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[16], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[17]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[17], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[18]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[18], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[19]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\MetaDataInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\MetaData\\Memory");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[19], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[20]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\MetaDataInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "modelsMetadata");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[20], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[21]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\MetaDataInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\MetaData\\Memory");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[21], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[22]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Cli\\RouterInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Cli\\Router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[22], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[23]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Cli\\RouterInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[23], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[24]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Cli\\RouterInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Cli\\Router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[24], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[25]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Html\\TagLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[25], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[26]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "tag");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[26], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[27]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Html\\TagLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[27], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[28]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\Transaction\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\Transaction\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[28], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[29]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\Transaction\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "transactionManager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[29], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[30]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Mvc\\Model\\Transaction\\ManagerInterface");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Mvc\\Model\\Transaction\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[30], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[31]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_create_closure_ex(&_3, NULL, phalcon_12__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Auth\\Access\\AccessLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[31], &_4, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[32]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Annotations\\Adapter\\Memory");
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Annotations\\Adapter\\Memory");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[32], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[33]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Annotations\\Adapter\\Memory");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "annotationsMemory");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[33], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[34]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Support\\HelperLocator");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Support\\HelperLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[34], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[35]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Support\\HelperLocator");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "helper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[35], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[36]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\Encryption\\Security\\Security");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Encryption\\Security");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[36], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[37]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\Encryption\\Security\\Security");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "security");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[37], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[38]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\Encryption\\Security\\Security");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Encryption\\Security");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[38], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[39]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Storage\\SerializerFactory");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Storage\\SerializerFactory");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[39], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[40]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Storage\\SerializerFactory");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "storageSerializer");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[40], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[41]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Support\\Settings");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\Support\\Settings");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[41], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[42]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Support\\Settings");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "settings");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[42], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

