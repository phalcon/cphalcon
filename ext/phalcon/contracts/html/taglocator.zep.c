
#ifdef HAVE_CONFIG_H
#include "../../../ext_config.h"
#endif

#include <php.h>
#include "../../../php_ext.h"
#include "../../../ext.h"

#include <Zend/zend_exceptions.h>

#include "kernel/main.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Canonical contract for the locator of the tag helpers.
 */
ZEPHIR_INIT_CLASS(Phalcon_Contracts_Html_TagLocator)
{
	ZEPHIR_REGISTER_INTERFACE(Phalcon\\Contracts\\Html, TagLocator, phalcon, contracts_html_taglocator, phalcon_contracts_html_taglocator_method_entry);

	return SUCCESS;
}

/**
 * Returns the helper for a name. The same name gives the same object.
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Html_TagLocator, getInstance);
/**
 * Checks if the locator has a helper for a name
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Html_TagLocator, has);
