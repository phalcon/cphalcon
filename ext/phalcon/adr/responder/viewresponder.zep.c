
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
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/array.h"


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
 * Renders a template from the payload and returns it as an HTML response.
 *
 * The HTML sibling of `JsonResponder`: serialization is swapped for rendering,
 * the status mapping and the `Responder` contract stay the same. It depends on
 * the neutral `Renderer` contract only, so the ADR component never imports the
 * MVC view.
 *
 * @phpstan-import-type adr_view_data from ADRTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Responder_ViewResponder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR\\Responder, ViewResponder, phalcon, adr_responder_viewresponder, phalcon_adr_responder_viewresponder_method_entry, ZEND_ACC_FINAL_CLASS);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_responder_viewresponder_ce, SL("renderer"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Contracts\\View\\Renderer"));
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_responder_viewresponder_ce, SL("statusMapper"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\ADR\\Responder\\StatusMapper"));
	}

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_adr_responder_viewresponder_ce, SL("template"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	zend_class_implements(phalcon_adr_responder_viewresponder_ce, 1, phalcon_contracts_adr_responder_responder_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_ADR_Responder_ViewResponder, __construct)
{
	zend_string *template = NULL;
	zval *renderer, renderer_sub, *statusMapper, statusMapper_sub, template_zv;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&renderer_sub);
	ZVAL_UNDEF(&statusMapper_sub);
	ZVAL_UNDEF(&template_zv);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_OBJECT_OF_CLASS(renderer, phalcon_contracts_view_renderer_ce)
		Z_PARAM_OBJECT_OF_CLASS(statusMapper, phalcon_adr_responder_statusmapper_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(template)
	ZEND_PARSE_PARAMETERS_END();
	renderer = ZEND_CALL_ARG(execute_data, 1);
	statusMapper = ZEND_CALL_ARG(execute_data, 2);
	if (!template) {
		template = ZEPHIR_INTERNED(_zephir_interned[3], "");
		ZVAL_STR(&template_zv, template);
	} else {
		ZVAL_STR(&template_zv, template);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "renderer"), 379, renderer);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "statusMapper"), 380, statusMapper);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "template"), 381, &template_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

PHP_METHOD(Phalcon_ADR_Responder_ViewResponder, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zval _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *request, request_sub, *response, response_sub, *payload, payload_sub, html, _0, _1, _2, _3, _4, _5, _7, _8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&request_sub);
	ZVAL_UNDEF(&response_sub);
	ZVAL_UNDEF(&payload_sub);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(request, phalcon_http_requestinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(response, phalcon_http_responseinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(payload, phalcon_contracts_adr_payload_payload_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 3, 0, &request, &response, &payload);
	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "renderer"), 379, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "render", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "template"), 381, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "viewData", &_zephir_call_cache[1], payload);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&html, &_0, "render", &_zephir_call_cache[0], &_1, &_2);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(response, "setStatusCode", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_OBS_NVAR(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "statusMapper"), 380, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "toHttpCode", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_5, payload, "getStatus", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_cast_to_string(&_6, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_4, &_0, "toHttpCode", &_zephir_call_cache[3], &_6);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_3, response, "setStatusCode", &_zephir_call_cache[2], &_4);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "text/html");
	ZEPHIR_CALL_METHOD_CACHED(&_7, &_3, "setContentType", &_zephir_call_cache[5], &_8);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_7, "setContent", &_zephir_call_cache[6], &html);
	zephir_check_call_status();
	RETVAL_ZVAL(response, 1, 0);
	RETURN_MM();
}

/**
 * Returns a copy of the responder bound to the given template. The action
 * names the view; the payload stays free of presentation concerns.
 */
PHP_METHOD(Phalcon_ADR_Responder_ViewResponder, withTemplate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval template_zv, cloned;
	zend_string *template = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&template_zv);
	ZVAL_UNDEF(&cloned);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(template)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&template_zv);
	ZVAL_STR_COPY(&template_zv, template);
	ZEPHIR_INIT_VAR(&cloned);
	if (zephir_clone(&cloned, this_ptr) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(&cloned, ZEPHIR_INTERNED(_zephir_interned[0], "template"), 0, &template_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&cloned);
}

/**
 * Flattens the payload into the variables handed to the template. The
 * extras travel as they are, so an action can hand the view whatever the
 * result should not carry.
 *
 * @phpstan-return adr_view_data
 */
PHP_METHOD(Phalcon_ADR_Responder_ViewResponder, viewData)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *payload, payload_sub, _0;

	ZVAL_UNDEF(&payload_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(payload, phalcon_contracts_adr_payload_payload_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &payload);
	zephir_create_array(return_value, 4, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, payload, "getExtras", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "extras"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_0, payload, "getResult", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "result"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_0, payload, "getMessages", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "messages"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_0, payload, "getStatus", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "status"), &_0, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

