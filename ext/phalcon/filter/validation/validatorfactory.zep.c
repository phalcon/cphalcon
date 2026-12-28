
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
 * @phpstan-import-type filter_validator_services from FilterTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_ValidatorFactory)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation, ValidatorFactory, phalcon, filter_validation_validatorfactory, phalcon_factory_abstractfactory_ce, phalcon_filter_validation_validatorfactory_method_entry, 0);

	return SUCCESS;
}

/**
 * Constructor.
 *
 * @phpstan-param filter_validator_services $services
 */
PHP_METHOD(Phalcon_Filter_Validation_ValidatorFactory, __construct)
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
 * Creates a new instance
 */
PHP_METHOD(Phalcon_Filter_Validation_ValidatorFactory, newInstance)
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
PHP_METHOD(Phalcon_Filter_Validation_ValidatorFactory, getExceptionClass)
{

	RETURN_STRING("Phalcon\\Filter\\Validation\\Exception");
}

/**
 * Returns the available adapters
 *
 * @return array<string, string>
 */
PHP_METHOD(Phalcon_Filter_Validation_ValidatorFactory, getServices)
{

	ZEND_TLS zend_string *_zephir_interned[21];
	zephir_create_array(return_value, 21, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "alnum"), SL("Phalcon\\Filter\\Validation\\Validator\\Alnum"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "alpha"), SL("Phalcon\\Filter\\Validation\\Validator\\Alpha"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "between"), SL("Phalcon\\Filter\\Validation\\Validator\\Between"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "callback"), SL("Phalcon\\Filter\\Validation\\Validator\\Callback"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "confirmation"), SL("Phalcon\\Filter\\Validation\\Validator\\Confirmation"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "creditCard"), SL("Phalcon\\Filter\\Validation\\Validator\\CreditCard"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "date"), SL("Phalcon\\Filter\\Validation\\Validator\\Date"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "digit"), SL("Phalcon\\Filter\\Validation\\Validator\\Digit"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "email"), SL("Phalcon\\Filter\\Validation\\Validator\\Email"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[9], "exception"), SL("Phalcon\\Filter\\Validation\\Validator\\Exception"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[10], "exclusionIn"), SL("Phalcon\\Filter\\Validation\\Validator\\ExclusionIn"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[11], "file"), SL("Phalcon\\Filter\\Validation\\Validator\\File"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[12], "identical"), SL("Phalcon\\Filter\\Validation\\Validator\\Identical"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[13], "inclusionIn"), SL("Phalcon\\Filter\\Validation\\Validator\\InclusionIn"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[14], "ip"), SL("Phalcon\\Filter\\Validation\\Validator\\Ip"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[15], "numericality"), SL("Phalcon\\Filter\\Validation\\Validator\\Numericality"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[16], "presenceOf"), SL("Phalcon\\Filter\\Validation\\Validator\\PresenceOf"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[17], "regex"), SL("Phalcon\\Filter\\Validation\\Validator\\Regex"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[18], "stringLength"), SL("Phalcon\\Filter\\Validation\\Validator\\StringLength"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[19], "uniqueness"), SL("Phalcon\\Filter\\Validation\\Validator\\Uniqueness"));
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[20], "url"), SL("Phalcon\\Filter\\Validation\\Validator\\Url"));
	return;
}

