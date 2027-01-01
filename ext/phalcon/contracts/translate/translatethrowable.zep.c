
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
 * Canonical contract for the exceptions of Phalcon\Translate.
 */
ZEPHIR_INIT_CLASS(Phalcon_Contracts_Translate_TranslateThrowable)
{
	ZEPHIR_REGISTER_INTERFACE(Phalcon\\Contracts\\Translate, TranslateThrowable, phalcon, contracts_translate_translatethrowable, NULL);

	zend_class_implements(phalcon_contracts_translate_translatethrowable_ce, 1, zend_ce_throwable);
	return SUCCESS;
}

