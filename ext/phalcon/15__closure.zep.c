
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
#include "kernel/object.h"
#include "kernel/memory.h"


ZEPHIR_INIT_CLASS(phalcon_15__closure)
{
	ZEPHIR_REGISTER_CLASS(phalcon, 15__closure, phalcon, 15__closure, phalcon_15__closure_method_entry, ZEND_ACC_FINAL_CLASS);

	zend_declare_property_null(phalcon_15__closure_ce, SL("ioc"), ZEND_ACC_PUBLIC);
	zend_declare_property_null(phalcon_15__closure_ce, SL("__$zephir_this"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(phalcon_15__closure, __invoke)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval ioc, __$zephir_this, id, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&ioc);
	ZVAL_UNDEF(&__$zephir_this);
	ZVAL_UNDEF(&id);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_read_property_fast(&__$zephir_this, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "__$zephir_this"), PH_NOISY_CC | PH_READONLY);
	zephir_memory_observe(&ioc);
	zephir_read_property_fast(&ioc, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "ioc"), PH_NOISY_CC);
	this_ptr = &__$zephir_this;

	ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "resolveArgument", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "id"), 1413, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&id, this_ptr, "resolveArgument", &_zephir_call_cache[0], &ioc, &_0);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&ioc, "get", &_zephir_call_cache[1], &id);
	zephir_check_call_status();
	RETURN_MM();
}

