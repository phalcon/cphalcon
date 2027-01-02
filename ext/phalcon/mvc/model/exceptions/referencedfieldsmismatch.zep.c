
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
#include "kernel/concat.h"
#include "kernel/memory.h"
#include "kernel/object.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Exceptions_ReferencedFieldsMismatch)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc\\Model\\Exceptions, ReferencedFieldsMismatch, phalcon, mvc_model_exceptions_referencedfieldsmismatch, phalcon_mvc_model_exception_ce, phalcon_mvc_model_exceptions_referencedfieldsmismatch_method_entry, 0);

	return SUCCESS;
}

PHP_METHOD(Phalcon_Mvc_Model_Exceptions_ReferencedFieldsMismatch, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval relationType_zv, entityName_zv, referencedEntity_zv;
	zend_string *relationType = NULL, *entityName = NULL, *referencedEntity = NULL;

	ZVAL_UNDEF(&relationType_zv);
	ZVAL_UNDEF(&entityName_zv);
	ZVAL_UNDEF(&referencedEntity_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(relationType)
		Z_PARAM_STR(entityName)
		Z_PARAM_STR(referencedEntity)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&relationType_zv);
	ZVAL_STR_COPY(&relationType_zv, relationType);
	zephir_memory_observe(&entityName_zv);
	ZVAL_STR_COPY(&entityName_zv, entityName);
	zephir_memory_observe(&referencedEntity_zv);
	ZVAL_STR_COPY(&referencedEntity_zv, referencedEntity);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SVSVSVS(&_0, "Number of referenced fields are not the same in the ", &relationType_zv, " relation of model '", &entityName_zv, "' with Reference Model '", &referencedEntity_zv, "'");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_mvc_model_exceptions_referencedfieldsmismatch_ce, getThis(), "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

