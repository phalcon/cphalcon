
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/iterator.h"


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
 * Turns a thrown exception into a response through the responder chain.
 *
 * The full diagnostic (class, message, file:line and the exception itself) goes
 * to the log with a correlation reference; the client receives only a generic
 * message plus that same reference, unless debug mode is on. Exceptions are
 * mapped to statuses deterministically: an exact class match first, then the
 * ancestor chain, so map ordering never matters.
 *
 * @phpstan-import-type adr_error_details from ADRTypes
 * @phpstan-import-type adr_exception_map from ADRTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_ErrorResponder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR, ErrorResponder, phalcon, adr_errorresponder, phalcon_adr_errorresponder_method_entry, ZEND_ACC_FINAL_CLASS);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_errorresponder_ce, SL("chain"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Contracts\\ADR\\Responder\\Responder"));
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_adr_errorresponder_ce, SL("debug"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @phpstan-var adr_exception_map
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_errorresponder_ce, SL("exceptionMap"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_errorresponder_ce, SL("logger"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Contracts\\Logger\\Logger"));
	}

	return SUCCESS;
}

/**
 * @phpstan-param adr_exception_map $exceptionMap
 */
PHP_METHOD(Phalcon_ADR_ErrorResponder, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval exceptionMap;
	zend_bool debug = 0;
	zval *chain, chain_sub, *logger, logger_sub, *debug_param = NULL, *exceptionMap_param = NULL, __$true, __$false, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&chain_sub);
	ZVAL_UNDEF(&logger_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&exceptionMap);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_OBJECT_OF_CLASS(chain, phalcon_contracts_adr_responder_responder_ce)
		Z_PARAM_OBJECT_OF_CLASS(logger, phalcon_contracts_logger_logger_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(debug)
		ZEPHIR_Z_PARAM_ARRAY(exceptionMap, exceptionMap_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 2, 2, &chain, &logger, &debug_param, &exceptionMap_param);
	if (!exceptionMap_param) {
		ZEPHIR_INIT_VAR(&exceptionMap);
		array_init(&exceptionMap);
	} else {
		zephir_get_arrval(&exceptionMap, exceptionMap_param);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "chain"), 361, chain);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "logger"), 362, logger);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (debug) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "debug"), 363, &__$true);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "debug"), 363, &__$false);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "defaultMap", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &exceptionMap, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "exceptionMap"), 364, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

PHP_METHOD(Phalcon_ADR_ErrorResponder, handle)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zval _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *request, request_sub, *response, response_sub, *exception, exception_sub, status, ref, payload, _0, _1, _2, _3, _4, _5, _6, _8, _9, _10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&request_sub);
	ZVAL_UNDEF(&response_sub);
	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&status);
	ZVAL_UNDEF(&ref);
	ZVAL_UNDEF(&payload);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[11];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request, phalcon_http_requestinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(response, phalcon_http_responseinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	zephir_fetch_params(1, 3, 0, &request, &response, &exception);
	ZEPHIR_CALL_METHOD_CACHED(&ref, this_ptr, "correlationId", &_zephir_call_cache[0], request);
	zephir_check_call_status();
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "logger"), 362, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "error", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	zephir_get_class(&_1, exception, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, exception, "getMessage", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, exception, "getFile", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_4, exception, "getLine", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "%s: %s in %s:%d");
	ZEPHIR_CALL_FUNCTION(&_6, "sprintf", NULL, 38, &_5, &_1, &_2, &_3, &_4);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_7);
	zephir_create_array(&_7, 2, 0);
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[1], "exception"), exception, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[2], "ref"), &ref, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "error", &_zephir_call_cache[1], &_6, &_7);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&status, this_ptr, "resolveStatus", &_zephir_call_cache[5], exception);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_5);
	object_init_ex(&_5, phalcon_adr_payload_payload_ce);
	if (zephir_has_constructor(&_5)) {
		zephir_constructor_start(&_5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5, "__construct", &_zephir_call_cache[6]);
		zephir_check_call_status();
		zephir_constructor_finish(&_5);
	}

	ZEPHIR_CALL_METHOD_CACHED(&_8, &_5, "withStatus", &_zephir_call_cache[7], &status);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&_8, "withResult", &_zephir_call_cache[8]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "details", &_zephir_call_cache[9], exception, &ref, &status);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&payload, &_8, "withResult", &_zephir_call_cache[8], &_9);
	zephir_check_call_status();
	zephir_read_property_cached(&_10, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "chain"), 361, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_10, "__invoke", &_zephir_call_cache[10], request, response, &payload);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_ADR_ErrorResponder, correlationId)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *request, request_sub, id, _0, _1$$3, _2$$3;

	ZVAL_UNDEF(&request_sub);
	ZVAL_UNDEF(&id);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(request, phalcon_http_requestinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &request);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "X-Request-Id");
	ZEPHIR_CALL_METHOD_CACHED(&id, request, "getHeader", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	if (ZEPHIR_IS_EMPTY(&id)) {
		ZVAL_LONG(&_1$$3, 8);
		ZEPHIR_CALL_FUNCTION(&_2$$3, "random_bytes", NULL, 70, &_1$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_FUNCTION(&id, "bin2hex", NULL, 71, &_2$$3);
		zephir_check_call_status();
	}
	zephir_cast_to_string(&_3, &id);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_3);
}

/**
 * @phpstan-return adr_exception_map
 */
PHP_METHOD(Phalcon_ADR_ErrorResponder, defaultMap)
{

	ZEND_TLS zend_string *_zephir_interned[2];
	zephir_create_array(return_value, 2, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "Phalcon\\ADR\\Exceptions\\RouteNotFound"), SL("NOT_FOUND"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "Phalcon\\ADR\\Exceptions\\MethodNotAllowed"), SL("METHOD_NOT_ALLOWED"));
	return;
}

/**
 * @phpstan-return adr_error_details
 */
PHP_METHOD(Phalcon_ADR_ErrorResponder, details)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval status;
	zend_string *ref = NULL;
	zval *exception, exception_sub, ref_zv, *status_param = NULL, _0, _2, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&ref_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&status);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
		Z_PARAM_STR(ref)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL(status_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	exception = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		status_param = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&ref_zv);
	ZVAL_STR_COPY(&ref_zv, ref);
	if (!status_param) {
		ZEPHIR_INIT_VAR(&status);
		ZVAL_STRING(&status, "ERROR");
	} else {
		zephir_get_strval(&status, status_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "debug"), 363, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		zephir_create_array(return_value, 3, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, exception, "getMessage", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "message"), &_1$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, exception, "getTraceAsString", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "trace"), &_1$$3, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "ref"), &ref_zv, PH_COPY | PH_SEPARATE);
		RETURN_MM();
	}
	zephir_create_array(return_value, 2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "reason", &_zephir_call_cache[2], &status);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "message"), &_2, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "ref"), &ref_zv, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * The message that goes with the status. Reporting `Internal Server Error`
 * next to a `404` tells the client the opposite of what happened.
 */
PHP_METHOD(Phalcon_ADR_ErrorResponder, reason)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zval reasons;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval status_zv, _0;
	zend_string *status = NULL;

	ZVAL_UNDEF(&status_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&reasons);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(status)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&status_zv);
	ZVAL_STR_COPY(&status_zv, status);
	ZEPHIR_INIT_VAR(&reasons);
	zephir_create_array(&reasons, 10, 0);
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[0], "FAILURE"), SL("Bad Request"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[1], "METHOD_NOT_ALLOWED"), SL("Method Not Allowed"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[2], "NOT_ACCEPTED"), SL("Not Acceptable"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[3], "NOT_AUTHENTICATED"), SL("Unauthorized"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[4], "NOT_AUTHORIZED"), SL("Forbidden"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[5], "NOT_CREATED"), SL("Unprocessable Entity"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[6], "NOT_DELETED"), SL("Unprocessable Entity"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[7], "NOT_FOUND"), SL("Not Found"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[8], "NOT_UPDATED"), SL("Unprocessable Entity"));
	zephir_array_add_key_stringl(&reasons, ZEPHIR_INTERNED(_zephir_interned[9], "NOT_VALID"), SL("Unprocessable Entity"));
	ZEPHIR_INIT_VAR(&_0);
	_1 = zephir_array_isset_value(&reasons, &status_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch(&_0, &reasons, &status_zv, PH_NOISY, "phalcon/ADR/ErrorResponder.zep", 160);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_STRING(&_0, "Internal Server Error");
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Phalcon_ADR_ErrorResponder, resolveStatus)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[15];
	zephir_foreach_cursor _12;
	HashPosition _10;
	zend_bool _1, _14$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_6 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *exception, exception_sub, className, ancestor, ancestors, _0, _4, _5, _7, _8, _9, *_11, _2$$3, _3$$3, _13$$4, _15$$5, _16$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&ancestor);
	ZVAL_UNDEF(&ancestors);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 15, __func__);
	zephir_fetch_params(1, 1, 0, &exception);
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, exception, 0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exceptionMap"), 364, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&_0, &className);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exceptionMap"), 364, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch(&_3$$3, &_2$$3, &className, PH_NOISY, "phalcon/ADR/ErrorResponder.zep", 170);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_3$$3);
	}
	ZEPHIR_CALL_FUNCTION(&_4, "class_parents", NULL, 100, exception);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_5, "array_values", &_6, 18, &_4);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_7, "class_implements", NULL, 101, exception);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_8, "array_values", &_6, 18, &_7);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&ancestors);
	zephir_fast_array_merge(&ancestors, &_5, &_8);
	ZEPHIR_INIT_NVAR(&_9);
	_10 = zephir_foreach_init(&_9, &ancestors, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_9, _10, 0);
	while (1) {
		_11 = zephir_foreach_next(&_9, &_12, 0, NULL);
		if (!_11) {
			break;
		}
		ZEPHIR_INIT_NVAR(&ancestor);
		ZVAL_COPY_DEREF(&ancestor, _11);
			zephir_read_property_cached(&_13$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exceptionMap"), 364, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_14$$4 = zephir_array_isset_value(&_13$$4, &ancestor);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_14$$4) {
				zephir_read_property_cached(&_15$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "exceptionMap"), 364, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&_16$$5);
				zephir_array_fetch(&_16$$5, &_15$$5, &ancestor, PH_NOISY, "phalcon/ADR/ErrorResponder.zep", 180);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_CCTOR(&_16$$5);
			}
	}
	ZEPHIR_INIT_NVAR(&_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_STRING("ERROR");
}

