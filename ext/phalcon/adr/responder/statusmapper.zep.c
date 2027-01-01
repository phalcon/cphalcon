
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
#include "kernel/array.h"
#include "kernel/operators.h"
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
 * Maps a domain `Status` to an HTTP status code.
 *
 * `Status` is the single source of truth: the default map covers every
 * `Status` constant. Any status that is not mapped resolves to 500, never a
 * silent 200. Every entry can be overridden through the constructor.
 *
 * @phpstan-import-type adr_status_map from ADRTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_ADR_Responder_StatusMapper)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\ADR\\Responder, StatusMapper, phalcon, adr_responder_statusmapper, phalcon_adr_responder_statusmapper_method_entry, ZEND_ACC_FINAL_CLASS);

	/**
	 * @phpstan-var adr_status_map
	 */
	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_adr_responder_statusmapper_ce, SL("map"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	return SUCCESS;
}

/**
 * @phpstan-param adr_status_map $overrides
 */
PHP_METHOD(Phalcon_ADR_Responder_StatusMapper, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *overrides_param = NULL, _1;
	zval overrides, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&overrides);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[22];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(overrides, overrides_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 1, &overrides_param);
	if (!overrides_param) {
		ZEPHIR_INIT_VAR(&overrides);
		array_init(&overrides);
	} else {
		zephir_get_arrval(&overrides, overrides_param);
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 21, 0);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "ACCEPTED"), 202);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "AUTHENTICATED"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[2], "AUTHORIZED"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[3], "CREATED"), 201);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[4], "DELETED"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[5], "ERROR"), 500);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[6], "FAILURE"), 400);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[7], "FOUND"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[8], "METHOD_NOT_ALLOWED"), 405);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[9], "NOT_ACCEPTED"), 406);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[10], "NOT_AUTHENTICATED"), 401);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[11], "NOT_AUTHORIZED"), 403);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[12], "NOT_CREATED"), 422);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[13], "NOT_DELETED"), 422);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[14], "NOT_FOUND"), 404);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[15], "NOT_UPDATED"), 422);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[16], "NOT_VALID"), 422);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[17], "PROCESSING"), 102);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[18], "SUCCESS"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[19], "UPDATED"), 200);
	zephir_array_add_key_long(&_0, ZEPHIR_INTERNED(_zephir_interned[20], "VALID"), 200);
	ZEPHIR_INIT_VAR(&_1);
	zephir_add_function(&_1, &overrides, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "map"), 380, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns the HTTP status code for the given domain status.
 *
 * An unmapped status resolves to 500 (server error), never a silent 200.
 */
PHP_METHOD(Phalcon_ADR_Responder_StatusMapper, toHttpCode)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval status_zv, _0, _1, _3;
	zend_string *status = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&status_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(status)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&status_zv);
	ZVAL_STR_COPY(&status_zv, status);
	ZEPHIR_INIT_VAR(&_0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "map"), 380, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_isset_value(&_1, &status_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "map"), 380, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch(&_0, &_3, &status_zv, PH_NOISY, "phalcon/ADR/Responder/StatusMapper.zep", 72);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&_0);
		ZVAL_LONG(&_0, 500);
	}
	RETURN_CCTOR(&_0);
}

