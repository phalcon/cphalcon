
#ifdef HAVE_CONFIG_H
#include "../ext_config.h"
#endif

#include <php.h>
#include "../php_ext.h"
#include "../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/memory.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(phalcon_20__closure)
{
	ZEPHIR_REGISTER_CLASS(phalcon, 20__closure, phalcon, 20__closure, phalcon_20__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	return SUCCESS;
}

PHP_METHOD(phalcon_20__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options, attributes;
	zval *name_param = NULL, *options_param = NULL, *attributes_param = NULL;
	zval name;

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&attributes);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_STR(name_param)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 3, 0, &name_param, &options_param, &attributes_param);
	zephir_get_strval(&name, name_param);
	zephir_get_arrval(&options, options_param);
	zephir_get_arrval(&attributes, attributes_param);
	object_init_ex(return_value, phalcon_forms_element_checkgroup_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[0], &name, &options, &attributes);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

