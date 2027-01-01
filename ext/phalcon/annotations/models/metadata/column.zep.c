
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
 * Describes a model column. It is the attribute form of `@Column`.
 *
 * The parameter names are camelCase, because PSR-12 does not allow
 * snake_case. The metadata strategy reads the two spellings. The default
 * value is `defaultValue` and not `default`, because `default` is a Zephir
 * keyword.
 */
ZEPHIR_INIT_CLASS(Phalcon_Annotations_Models_MetaData_Column)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Annotations\\Models\\MetaData, Column, phalcon, annotations_models_metadata_column, phalcon_annotations_models_metadata_column_method_entry, 0);

	{
		zend_attribute *_za = zephir_add_class_attribute(phalcon_annotations_models_metadata_column_ce, SL("Attribute"), 1);
		zval _zc0;
		ZVAL_LONG(&_zc0, ZEND_ATTRIBUTE_TARGET_PROPERTY);
		zephir_attribute_set_arg(_za, 0, NULL, 0, &_zc0);
	}

	/**
	 * @var bool
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("allowEmptyString"), ZEND_ACC_PUBLIC);
	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("column"), ZEND_ACC_PUBLIC);
	/**
	 * @var mixed
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("defaultValue"), ZEND_ACC_PUBLIC);
	/**
	 * @var int|null
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("length"), ZEND_ACC_PUBLIC);
	/**
	 * @var bool
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("nullable"), ZEND_ACC_PUBLIC);
	/**
	 * @var bool
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("skipOnInsert"), ZEND_ACC_PUBLIC);
	/**
	 * @var bool
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("skipOnUpdate"), ZEND_ACC_PUBLIC);
	/**
	 * @var string
	 */
	zend_declare_property_null(phalcon_annotations_models_metadata_column_ce, SL("type"), ZEND_ACC_PUBLIC);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Annotations_Models_MetaData_Column, __construct)
{
	zend_bool nullable = 0, skipOnInsert = 0, skipOnUpdate = 0, allowEmptyString = 0;
	zend_long length = 0;
	zval column_zv, type_zv, *length_param = NULL, *nullable_param = NULL, *skipOnInsert_param = NULL, *skipOnUpdate_param = NULL, *allowEmptyString_param = NULL, *defaultValue = NULL, defaultValue_sub, __$true, __$false, __$null, _0;
	zend_string *column = NULL, *type = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&column_zv);
	ZVAL_UNDEF(&type_zv);
	ZVAL_UNDEF(&defaultValue_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[9];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 8)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(column)
		Z_PARAM_STR(type)
		Z_PARAM_LONG_OR_NULL(length, is_null_true)
		Z_PARAM_BOOL(nullable)
		Z_PARAM_BOOL(skipOnInsert)
		Z_PARAM_BOOL(skipOnUpdate)
		Z_PARAM_BOOL(allowEmptyString)
		Z_PARAM_ZVAL_OR_NULL(defaultValue)
	ZEND_PARSE_PARAMETERS_END();
	if (ZEND_NUM_ARGS() > 2) {
		length_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (ZEND_NUM_ARGS() > 3) {
		nullable_param = ZEND_CALL_ARG(execute_data, 4);
	}
	if (ZEND_NUM_ARGS() > 4) {
		skipOnInsert_param = ZEND_CALL_ARG(execute_data, 5);
	}
	if (ZEND_NUM_ARGS() > 5) {
		skipOnUpdate_param = ZEND_CALL_ARG(execute_data, 6);
	}
	if (ZEND_NUM_ARGS() > 6) {
		allowEmptyString_param = ZEND_CALL_ARG(execute_data, 7);
	}
	if (ZEND_NUM_ARGS() > 7) {
		defaultValue = ZEND_CALL_ARG(execute_data, 8);
	}
	if (!column) {
		ZVAL_NULL(&column_zv);
	} else {
		ZVAL_STR(&column_zv, column);
	}
	if (!type) {
		type = ZEPHIR_INTERNED(_zephir_interned[8], "string");
		ZVAL_STR(&type_zv, type);
	} else {
		ZVAL_STR(&type_zv, type);
	}
	if (!defaultValue) {
		defaultValue = &defaultValue_sub;
		defaultValue = &__$null;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "column"), 417, &column_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "type"), 418, &type_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, length);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "length"), 419, &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	if (nullable) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "nullable"), 420, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "nullable"), 420, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	if (skipOnInsert) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "skipOnInsert"), 421, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "skipOnInsert"), 421, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	if (skipOnUpdate) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "skipOnUpdate"), 422, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "skipOnUpdate"), 422, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	if (allowEmptyString) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "allowEmptyString"), 423, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "allowEmptyString"), 423, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "defaultValue"), 424, defaultValue);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

