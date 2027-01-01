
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
 * Canonical contract for the adapters of Phalcon\Translate\Adapter.
 *
 * @phpstan-import-type translate_placeholders from TranslateTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Contracts_Translate_Translator)
{
	ZEPHIR_REGISTER_INTERFACE(Phalcon\\Contracts\\Translate, Translator, phalcon, contracts_translate_translator, phalcon_contracts_translate_translator_method_entry);

	return SUCCESS;
}

/**
 * Returns the translation string of the given key (alias of method 't')
 *
 * @phpstan-param translate_placeholders $placeholders
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Translate_Translator, _);
/**
 * Checks if the translator has a translation for the key
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Translate_Translator, has);
/**
 * Returns the translation related to the given key
 *
 * A missing key gives the key, with the placeholders replaced. With strict
 * mode enabled (the `triggerError` option) a missing key throws
 * `KeyNotFound`.
 *
 * @phpstan-param translate_placeholders $placeholders
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Translate_Translator, query);
/**
 * Returns the translation string of the given key
 *
 * @phpstan-param translate_placeholders $placeholders
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Translate_Translator, t);
