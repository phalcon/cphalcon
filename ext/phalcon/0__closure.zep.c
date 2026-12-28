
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
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/memory.h"


ZEPHIR_INIT_CLASS(phalcon_0__closure)
{
	ZEPHIR_REGISTER_CLASS(phalcon, 0__closure, phalcon, 0__closure, phalcon_0__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(phalcon_0__closure_ce, SL("serializer"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(phalcon_0__closure_ce, SL("defaultValue"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(phalcon_0__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval serializer, defaultValue, *element, element_sub, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&serializer);
	ZVAL_UNDEF(&defaultValue);
	ZVAL_UNDEF(&element_sub);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(element)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&defaultValue);
	zephir_read_property_fast(&defaultValue, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "defaultValue"), PH_NOISY_CC);
	zephir_memory_observe(&serializer);
	zephir_read_property_fast(&serializer, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "serializer"), PH_NOISY_CC);
	zephir_fetch_params(1, 1, 0, &element);
	if (ZEPHIR_IS_FALSE_IDENTICAL(element)) {
		RETVAL_ZVAL(&defaultValue, 1, 0);
		RETURN_MM();
	}
	if (Z_TYPE_P(&serializer) == IS_NULL) {
		RETVAL_ZVAL(element, 1, 0);
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &serializer, "unserialize", &_zephir_call_cache[0], element);
	zephir_check_call_status();
	_0 = 1 == (zephir_method_exists_ex(&serializer, ZEND_STRL("issuccess")) == SUCCESS);
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1, &serializer, "isSuccess", &_zephir_call_cache[1]);
		zephir_check_call_status();
		_0 = !ZEPHIR_IS_TRUE_IDENTICAL(&_1);
	}
	if (_0) {
		RETVAL_ZVAL(&defaultValue, 1, 0);
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&serializer, "getData", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

