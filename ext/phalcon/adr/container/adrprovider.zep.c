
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
 * Based on the Action Domain Responder pattern
 * @link    https://pmjones.io/adr/
 */
/**
 * Registers the ADR seams in the container; concretes autowire.
 *
 * Used instead of `Phalcon\Container\Provider\Web` for ADR applications. It
 * shares the short aliases (`request`/`response`/`router`/`eventsManager`) but
 * binds the ADR contracts behind them.
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Container_AdrProvider)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR\\Container, AdrProvider, phalcon, adr_container_adrprovider, phalcon_adr_container_adrprovider_method_entry, 0);

	zend_class_implements(phalcon_adr_container_adrprovider_ce, 1, phalcon_contracts_container_service_provider_ce);
	return SUCCESS;
}

/**
 * @param Collection $services
 *
 * @return void
 */
PHP_METHOD(Phalcon_ADR_Container_AdrProvider, provide)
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
	ZEND_TLS zephir_method_cache _zephir_call_cache[36];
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
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Events\\Manager");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Events\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[4], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Events\\Manager");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "eventsManager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[5], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Events\\Manager");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Events\\Manager");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[6], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Http\\AttributeRequest");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Http\\Request");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[7], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Http\\AttributeRequest");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "request");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[8], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Http\\AttributeRequest");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Http\\Request");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[9], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\ResponseInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Http\\Response");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[10], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[11]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\ResponseInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "response");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[11], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Http\\ResponseInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Http\\Response");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[12], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[13]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\Escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[13], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[14], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Html\\Escaper\\EscaperInterface");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\Escaper");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[15], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\TagLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[16], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[17]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "tag");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[17], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[18]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "Phalcon\\Contracts\\Html\\TagLocator");
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Html\\TagLocator");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[18], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[19]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_INIT_NVAR(&_2);
	zephir_create_closure_ex(&_2, NULL, phalcon_3__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Logger\\Logger");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[19], &_3, &_2);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[20]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\Logger\\Logger");
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Logger\\Logger");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[20], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[21]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\ADR\\Responder\\Responder");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\ADR\\Responder\\JsonResponder");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[21], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[22]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\ADR\\Responder\\Responder");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "responder");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[22], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[23]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "Phalcon\\Contracts\\ADR\\Responder\\Responder");
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\ADR\\Responder\\JsonResponder");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[23], &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "set", &_zephir_call_cache[24]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_INIT_NVAR(&_3);
	zephir_create_closure_ex(&_3, NULL, phalcon_4__closure_ce, SL("__invoke"));
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "set", &_zephir_call_cache[24], &_4, &_3);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[25]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Dispatcher");
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[25], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[26]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Dispatcher");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Dispatcher");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[26], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[27]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\AttributeFilter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Router\\AttributeFilter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[27], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[28]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\AttributeFilter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "attributeFilter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[28], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[29]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\AttributeFilter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Router\\AttributeFilter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[29], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[30]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\Router");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Router\\Router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[30], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[31]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\Router");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[31], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[32]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Router\\Router");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Router\\Router");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[32], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "bind", &_zephir_call_cache[33]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Emitter\\Emitter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Emitter\\SapiEmitter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "bind", &_zephir_call_cache[33], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[34]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Emitter\\Emitter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "emitter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[34], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(services, "setAlias", &_zephir_call_cache[35]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_4);
	ZVAL_STRING(&_4, "Phalcon\\Contracts\\ADR\\Emitter\\Emitter");
	ZEPHIR_INIT_NVAR(&_5);
	ZVAL_STRING(&_5, "Phalcon\\ADR\\Emitter\\SapiEmitter");
	ZEPHIR_CALL_METHOD_CACHED(NULL, services, "setAlias", &_zephir_call_cache[35], &_4, &_5);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

