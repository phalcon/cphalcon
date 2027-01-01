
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
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/string.h"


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
 * Applies a `Redirect` value object carried on the payload result: sets the
 * status code and the `Location` header. A no-op when the result is not a
 * redirect.
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Responder_RedirectResponder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR\\Responder, RedirectResponder, phalcon, adr_responder_redirectresponder, phalcon_adr_responder_redirectresponder_method_entry, 0);

	zend_class_implements(phalcon_adr_responder_redirectresponder_ce, 1, phalcon_contracts_adr_responder_responder_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_ADR_Responder_RedirectResponder, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _0, _2$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *request, request_sub, *response, response_sub, *payload, payload_sub, result, url, _1$$3, _3$$3, _4$$3, _5$$3, _6$$3, _7$$3, _8$$3;

	ZVAL_UNDEF(&request_sub);
	ZVAL_UNDEF(&response_sub);
	ZVAL_UNDEF(&payload_sub);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&url);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request, phalcon_http_requestinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(response, phalcon_http_responseinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(payload, phalcon_contracts_adr_payload_payload_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 3, 0, &request, &response, &payload);
	ZEPHIR_CALL_METHOD_CACHED(&result, payload, "getResult", &_zephir_call_cache[0]);
	zephir_check_call_status();
	_0 = Z_TYPE_P(&result) == IS_OBJECT;
	if (_0) {
		_0 = zephir_instance_of_ev(&result, phalcon_adr_responder_redirect_ce);
	}
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&url, &result, "url", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &result, "external", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_2$$3 = !zephir_is_true(&_1$$3);
		if (_2$$3) {
			ZEPHIR_INIT_VAR(&_3$$3);
			ZEPHIR_INIT_VAR(&_4$$3);
			ZEPHIR_INIT_VAR(&_5$$3);
			ZVAL_INTERNED_STR(&_5$$3, ZEPHIR_INTERNED(_zephir_interned[0], "~^(?:[a-z][a-z0-9+.\\-]*:|//| |[^?#]*[\\\\\\x00-\\x1F\\x7F])~i"));
			zephir_preg_match(&_4$$3, &_5$$3, &url, &_3$$3, 0, NULL, NULL);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_2$$3 = zephir_is_true(&_4$$3);
		}
		if (_2$$3) {
			ZEPHIR_INIT_NVAR(&url);
			ZVAL_STRING(&url, "/");
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(response, "setStatusCode", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &result, "status", &_zephir_call_cache[4]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_6$$3, response, "setStatusCode", &_zephir_call_cache[3], &_7$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_8$$3);
		ZVAL_STRING(&_8$$3, "Location");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$3, "setHeader", &_zephir_call_cache[5], &_8$$3, &url);
		zephir_check_call_status();
	}
	RETVAL_ZVAL(response, 1, 0);
	RETURN_MM();
}

