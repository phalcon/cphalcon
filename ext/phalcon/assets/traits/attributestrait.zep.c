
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
#include "kernel/object.h"
#include "kernel/operators.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Shared HTML-attributes state for asset objects (`Asset`, `Inline`,
 * `Collection`).
 *
 * @phpstan-import-type assets_attributes from AssetsTypes
 *
 * @todo set attributes to have a default array when introduced in zephir
 * @todo v7 - share setAttributes here too (blocked: Collection is not an AssetInterface, so the return type diverges)
 */
ZEPHIR_INIT_CLASS(Phalcon_Assets_Traits_AttributesTrait)
{
	ZEPHIR_REGISTER_TRAIT(Phalcon\\Assets\\Traits, AttributesTrait, phalcon, assets_traits_attributestrait, phalcon_assets_traits_attributestrait_method_entry);

	/**
	 * @var assets_attributes|null
	 */
	zend_declare_property_null(phalcon_assets_traits_attributestrait_ce, SL("attributes"), ZEND_ACC_PROTECTED);
	return SUCCESS;
}

/**
 * Gets extra HTML attributes.
 *
 * @return assets_attributes
 */
PHP_METHOD(Phalcon_Assets_Traits_AttributesTrait, getAttributes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"), 0, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_arrval(&_1, &_0);
	RETURN_CTOR(&_1);
}

