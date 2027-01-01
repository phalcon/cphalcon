
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/string.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * This class defines component entity and its description
 */
ZEPHIR_INIT_CLASS(Phalcon_Acl_Component)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Acl, Component, phalcon, acl_component, phalcon_acl_abstractelement_ce, phalcon_acl_component_method_entry, 0);

	zend_class_implements(phalcon_acl_component_ce, 1, phalcon_acl_componentinterface_ce);
	return SUCCESS;
}

/**
 * Component constructor.
 */
PHP_METHOD(Phalcon_Acl_Component, __construct)
{
	zval name_zv, description_zv;
	zend_string *name = NULL, *description = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&description_zv);
	ZEND_TLS zend_string *_zephir_interned[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(name)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(description)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	if (!description) {
		ZVAL_NULL(&description_zv);
	} else {
		ZVAL_STR(&description_zv, description);
	}
	if (UNEXPECTED(ZEPHIR_IS_STRING_IDENTICAL(&name_zv, "*"))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(phalcon_acl_exceptions_forbiddenwildcard_ce, "component", "phalcon/Acl/Component.zep", 27);
		return;
	}
	if (UNEXPECTED(zephir_memnstr_str(&name_zv, SL("!"), "phalcon/Acl/Component.zep", 30))) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STRW(phalcon_acl_exceptions_forbiddendelimiter_ce, "component", "phalcon/Acl/Component.zep", 31);
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 405, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "description"), 406, &description_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

