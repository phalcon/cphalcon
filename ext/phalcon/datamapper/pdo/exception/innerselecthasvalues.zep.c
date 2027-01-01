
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by AtlasPHP
 *
 * @link    https://github.com/atlasphp/Atlas.Pdo
 * @license https://github.com/atlasphp/Atlas.Pdo/blob/1.x/LICENSE.md
 */
/**
 * A `Select` with its own values is in a condition of a different query. The
 * placeholders of the two queries can have the same names.
 */
ZEPHIR_INIT_CLASS(Phalcon_DataMapper_Pdo_Exception_InnerSelectHasValues)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\DataMapper\\Pdo\\Exception, InnerSelectHasValues, phalcon, datamapper_pdo_exception_innerselecthasvalues, phalcon_datamapper_pdo_exception_exception_ce, phalcon_datamapper_pdo_exception_innerselecthasvalues_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Phalcon_DataMapper_Pdo_Exception_InnerSelectHasValues, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "The inner select has its own values. Make it with subSelect() of the outer query");
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_datamapper_pdo_exception_innerselecthasvalues_ce, getThis(), "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

