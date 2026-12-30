
#ifdef HAVE_CONFIG_H
#include "../../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../../php_ext.h"
#include "../../../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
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
 * Converts strings to non camelized style
 */
ZEPHIR_INIT_CLASS(Phalcon_Traits_Support_Helper_Str_UncamelizeTrait)
{
	ZEPHIR_REGISTER_TRAIT(Phalcon\\Traits\\Support\\Helper\\Str, UncamelizeTrait, phalcon, traits_support_helper_str_uncamelizetrait, phalcon_traits_support_helper_str_uncamelizetrait_method_entry);

	return SUCCESS;
}

/**
 * @param string $text
 * @param string $delimiter
 *
 * @return string
 */
PHP_METHOD(Phalcon_Traits_Support_Helper_Str_UncamelizeTrait, toUncamelize)
{
	zval text_zv, delimiter_zv;
	zend_string *text = NULL, *delimiter = NULL;

	ZVAL_UNDEF(&text_zv);
	ZVAL_UNDEF(&delimiter_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(text)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(delimiter)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&text_zv, text);
	if (!delimiter) {
		delimiter = ZEPHIR_INTERNED(_zephir_interned[0], "_");
		ZVAL_STR(&delimiter_zv, delimiter);
	} else {
		ZVAL_STR(&delimiter_zv, delimiter);
	}
	zephir_uncamelize(return_value, &text_zv, &delimiter_zv);
	return;
}

