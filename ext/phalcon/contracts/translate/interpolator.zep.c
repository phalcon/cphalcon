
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
 * Canonical contract for the interpolators of Phalcon\Translate\Interpolator.
 *
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Contracts_Translate_Interpolator)
{
	ZEPHIR_REGISTER_INTERFACE(Phalcon\\Contracts\\Translate, Interpolator, phalcon, contracts_translate_interpolator, phalcon_contracts_translate_interpolator_method_entry);

	return SUCCESS;
}

/**
 * Replaces placeholders by the values passed
 *
 * @phpstan-param translate_placeholders $placeholders
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Translate_Interpolator, replacePlaceholders);
