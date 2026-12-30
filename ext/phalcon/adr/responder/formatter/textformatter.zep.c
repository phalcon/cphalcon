
#ifdef HAVE_CONFIG_H
#include "../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../php_ext.h"
#include "../../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/memory.h"
#include "kernel/string.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/fcall.h"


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
 * Renders a payload as plain text.
 *
 * The payload is untyped, so anything that cannot be expressed as a string -
 * an object without `__toString()`, for instance - renders as an empty body.
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Responder_Formatter_TextFormatter)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR\\Responder\\Formatter, TextFormatter, phalcon, adr_responder_formatter_textformatter, phalcon_adr_responder_formatter_textformatter_method_entry, 0);

	zend_class_implements(phalcon_adr_responder_formatter_textformatter_ce, 1, phalcon_contracts_adr_responder_formatter_formatter_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_ADR_Responder_Formatter_TextFormatter, accepts)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval acceptHeader_zv, _0, _1;
	zend_string *acceptHeader = NULL;

	ZVAL_UNDEF(&acceptHeader_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(acceptHeader)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&acceptHeader_zv);
	ZVAL_STR_COPY(&acceptHeader_zv, acceptHeader);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "text/plain");
	ZEPHIR_INIT_VAR(&_1);
	zephir_fast_strpos(&_1, &acceptHeader_zv, &_0, 0 );
	RETURN_MM_BOOL(!ZEPHIR_IS_FALSE_IDENTICAL(&_1));
}

PHP_METHOD(Phalcon_ADR_Responder_Formatter_TextFormatter, contentType)
{

	RETURN_STRING("text/plain");
}

PHP_METHOD(Phalcon_ADR_Responder_Formatter_TextFormatter, format)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _3, _1$$4;
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *payload, payload_sub, content, _0$$4;

	ZVAL_UNDEF(&payload_sub);
	ZVAL_UNDEF(&content);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(payload, phalcon_contracts_adr_payload_payload_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &payload);
	ZEPHIR_CALL_METHOD_CACHED(&content, payload, "getResult", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(&content) == IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(&content, payload, "getMessages", &_zephir_call_cache[1]);
		zephir_check_call_status();
	}
	if (Z_TYPE_P(&content) == IS_ARRAY) {
		ZEPHIR_CALL_FUNCTION(&_0$$4, "json_encode", NULL, 103, &content);
		zephir_check_call_status();
		zephir_cast_to_string(&_1$$4, &_0$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&_1$$4);
	}
	_2 = !(zephir_is_scalar(&content));
	if (_2) {
		_2 = !((zephir_is_instance_of(&content, SL("Stringable"))));
	}
	if (_2) {
		RETURN_MM_STRING("");
	}
	zephir_cast_to_string(&_3, &content);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&_3);
}

