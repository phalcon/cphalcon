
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
#include "kernel/object.h"
#include "kernel/memory.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been heavily influenced by CapsulePHP.
 * Additionally, there are implementations from ioc-interop, which is a
 * Composer dependency, and from service-interop and resolver-interop. The
 * latter two are copied and re-implemented here: service-interop is not yet
 * published on Packagist, and resolver-interop requires PHP 8.4 (this project
 * targets PHP 8.3). Once both packages become available and compatible, the
 * copies will be replaced with the actual Composer dependencies.
 *
 * @link    https://github.com/capsulephp/di
 * @license https://github.com/capsulephp/di/blob/3.x/LICENSE.md
 *
 * @link    https://github.com/ioc-interop/interface
 * @license https://github.com/ioc-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/service-interop/interface
 * @license https://github.com/service-interop/interface/blob/1.x/LICENSE.md
 *
 * @link    https://github.com/resolver-interop/interface/tree/1.x
 * @license https://github.com/resolver-interop/interface/blob/1.x/LICENSE.md
 */
ZEPHIR_INIT_CLASS(Phalcon_Container_Resolver_Lazy_CallableNew)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Container\\Resolver\\Lazy, CallableNew, phalcon, container_resolver_lazy_callablenew, phalcon_container_resolver_lazy_lazy_ce, phalcon_container_resolver_lazy_callablenew_method_entry, 0);

	/**
	 * @var Lazy|string
	 */
	zend_declare_property_null(phalcon_container_resolver_lazy_callablenew_ce, SL("id"), ZEND_ACC_PROTECTED);
	return SUCCESS;
}

/**
 * @param Lazy|string $id
 */
PHP_METHOD(Phalcon_Container_Resolver_Lazy_CallableNew, __construct)
{
	zval *id, id_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&id_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(id)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &id);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "id"), 569, id);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Resolve to a closure on a new()
 */
PHP_METHOD(Phalcon_Container_Resolver_Lazy_CallableNew, resolve)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *ioc, ioc_sub, instance, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&ioc_sub);
	ZVAL_UNDEF(&instance);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT(ioc)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &ioc);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_16__closure_ce);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[0], "ioc"), 0, ioc);
	zephir_update_property_zval_cached(&_0, ZEPHIR_INTERNED(_zephir_interned[1], "__$zephir_this"), 0, this_ptr);
	ZEPHIR_INIT_VAR(&instance);
	zephir_create_closure_bound(&instance, &_0, this_ptr, phalcon_16__closure_ce, SL("__invoke"));
	RETURN_CCTOR(&instance);
}

