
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
#include "kernel/memory.h"
#include "kernel/object.h"


ZEPHIR_INIT_CLASS(phalcon_90__closure)
{
	ZEPHIR_REGISTER_CLASS(phalcon, 90__closure, phalcon, 90__closure, phalcon_90__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(phalcon_90__closure_ce, SL("rawValue"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(phalcon_90__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval rawValue, *matches, matches_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&rawValue);
	ZVAL_UNDEF(&matches_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(matches)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&rawValue);
	zephir_read_property_fast(&rawValue, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "rawValue"), PH_NOISY_CC);
	zephir_fetch_params(1, 1, 0, &matches);
	RETVAL_ZVAL(&rawValue, 1, 0);
	RETURN_MM();
}

