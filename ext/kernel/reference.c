/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code. If you did not receive
 * a copy of the license it is available through the world-wide-web at the
 * following url: https://docs.zephir-lang.com/en/latest/license
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php_ext.h"

#include <Zend/zend_execute.h>

#include "kernel/main.h"
#include "kernel/reference.h"

void zephir_reference_assign(zval *var, zval *value)
{
	zval moved, garbage;
	zval *slot = Z_REFVAL_P(var);

	if (UNEXPECTED(Z_ISREF_P(value))) {
		ZVAL_COPY(&moved, Z_REFVAL_P(value));
		zval_ptr_dtor(value);
	} else if (UNEXPECTED(Z_TYPE_P(value) == IS_UNDEF)) {
		ZVAL_NULL(&moved);
	} else {
		ZVAL_COPY_VALUE(&moved, value);
	}
	ZVAL_NULL(value);

	if (UNEXPECTED(ZEND_REF_HAS_TYPE_SOURCES(Z_REF_P(var)))) {
		/* Consumes the value either way. Zephir code is never strict_types. */
		zend_try_assign_typed_ref_ex(Z_REF_P(var), &moved, 0);

		return;
	}

	/* The old value goes last, because its destructor may run userland code. */
	ZVAL_COPY_VALUE(&garbage, slot);
	ZVAL_COPY_VALUE(slot, &moved);
	zval_ptr_dtor(&garbage);
}

void zephir_reference_bind(zval *var, zval *source)
{
	zval garbage;

	if (Z_ISREF_P(source)) {
		ZVAL_COPY_VALUE(&garbage, var);
		ZVAL_COPY(var, source);
	} else {
		ZVAL_COPY_VALUE(&garbage, Z_REFVAL_P(var));
		ZVAL_COPY(Z_REFVAL_P(var), source);
	}
	zval_ptr_dtor(&garbage);
}

void zephir_reference_release(zval *reference)
{
	zval garbage;

	ZVAL_COPY_VALUE(&garbage, reference);
	ZVAL_NULL(reference);
	zval_ptr_dtor(&garbage);
}

void zephir_release_temporaries(int count, ...)
{
	va_list ap;

	va_start(ap, count);
	while (count-- > 0) {
		zval *temporary = va_arg(ap, zval *);

		/* The memory frame registers a temporary when it is first written. */
		if (Z_TYPE_P(temporary) != IS_UNDEF) {
			zephir_reference_release(temporary);
		}
	}
	va_end(ap);
}

void zephir_reference_unset(zval *var)
{
	zval garbage;

	ZVAL_COPY_VALUE(&garbage, var);
	ZVAL_NULL(var);
	ZVAL_MAKE_REF(var);
	zval_ptr_dtor(&garbage);
}

int zephir_reference_assign_result(zval *slot, zend_property_info *prop_info, zval *result)
{
	zval value;

	zend_error(E_NOTICE, "Only variables should be assigned by reference");
	if (UNEXPECTED(EG(exception))) {
		return FAILURE;
	}

	ZVAL_COPY(&value, result);
	if (prop_info != NULL
		&& ZEND_TYPE_IS_SET(prop_info->type)
		&& !Z_ISREF_P(slot)
		&& !zend_verify_property_type(prop_info, &value, 0)) {
		zval_ptr_dtor(&value);

		return FAILURE;
	}

	zend_assign_to_variable(slot, &value, IS_TMP_VAR, 0);

	return EG(exception) ? FAILURE : SUCCESS;
}

void zephir_reference_bind_result(zval *var, zval *result)
{
	if (EXPECTED(Z_ISREF_P(result))) {
		zephir_reference_bind(var, result);
	} else {
		zephir_reference_assign_result(var, NULL, result);
	}
}

void zephir_reference_pass_result(zval *result)
{
	if (UNEXPECTED(!Z_ISREF_P(result))) {
		zend_error(E_NOTICE, "Only variables should be passed by reference");
		ZVAL_NEW_REF(result, result);
	}
}

/**
 * PHP 8.6 leaves it to an internal function to give the value where the caller
 * does not take the reference.
 */
static void zephir_give_reference(zval *return_value)
{
#if PHP_VERSION_ID >= 80600
	zend_return_unwrap_ref(EG(current_execute_data), return_value);
#endif
}

void zephir_return_reference(zval *return_value, zval *value)
{
	if (value != NULL && EXPECTED(Z_ISREF_P(value))) {
		ZVAL_COPY(return_value, value);
		zephir_give_reference(return_value);

		return;
	}

	zend_error(E_NOTICE, "Only variable references should be returned by reference");
	if (UNEXPECTED(EG(exception))) {
		return;
	}

	if (value != NULL) {
		ZVAL_COPY(return_value, value);
	}
	ZVAL_NEW_REF(return_value, return_value);
	zephir_give_reference(return_value);
}

void zephir_return_this_reference(zval *return_value, zval *this_ptr)
{
	ZVAL_COPY(return_value, this_ptr);
	ZVAL_NEW_REF(return_value, return_value);
	zephir_give_reference(return_value);
}
