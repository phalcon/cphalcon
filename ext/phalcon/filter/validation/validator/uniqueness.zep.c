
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
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
#include "kernel/exception.h"
#include "kernel/concat.h"
#include "kernel/string.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Check that a field is unique in the related table
 *
 * ```php
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\Uniqueness as UniquenessValidator;
 *
 * $validator = new Validation();
 *
 * $validator->add(
 *     "username",
 *     new UniquenessValidator(
 *         [
 *             "model"   => new Users(),
 *             "message" => ":field must be unique",
 *         ]
 *     )
 * );
 * ```
 *
 * Different attribute from the field:
 * ```php
 * $validator->add(
 *     "username",
 *     new UniquenessValidator(
 *         [
 *             "model"     => new Users(),
 *             "attribute" => "nick",
 *         ]
 *     )
 * );
 * ```
 *
 * In model:
 * ```php
 * $validator->add(
 *     "username",
 *     new UniquenessValidator()
 * );
 * ```
 *
 * Combination of fields in model:
 * ```php
 * $validator->add(
 *     [
 *         "firstName",
 *         "lastName",
 *     ],
 *     new UniquenessValidator()
 * );
 * ```
 *
 * It is possible to convert values before validation. This is useful in
 * situations where values need to be converted to do the database lookup:
 *
 * ```php
 * $validator->add(
 *     "username",
 *     new UniquenessValidator(
 *         [
 *             "convert" => function (array $values) {
 *                 $values["username"] = strtolower($values["username"]);
 *
 *                 return $values;
 *             }
 *         ]
 *     )
 * );
 * ```
 *
 * @phpstan-import-type filter_uniqueness_column_map from FilterTypes
 * @phpstan-import-type filter_uniqueness_fields from FilterTypes
 * @phpstan-import-type filter_uniqueness_params from FilterTypes
 * @phpstan-import-type filter_uniqueness_values from FilterTypes
 * @phpstan-import-type filter_validator_options from FilterTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_Validator_Uniqueness)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation\\Validator, Uniqueness, phalcon, filter_validation_validator_uniqueness, phalcon_filter_validation_abstractcombinedfieldsvalidator_ce, phalcon_filter_validation_validator_uniqueness_method_entry, 0);

	/**
	 * @var string|null
	 */
	zend_declare_property_string(phalcon_filter_validation_validator_uniqueness_ce, SL("template"), "Field :field must be unique", ZEND_ACC_PROTECTED);
	/**
	 * @phpstan-var filter_uniqueness_column_map|null
	 */
	zend_declare_property_null(phalcon_filter_validation_validator_uniqueness_ce, SL("columnMap"), ZEND_ACC_PRIVATE);
	return SUCCESS;
}

/**
 * Constructor
 *
 * @phpstan-param filter_validator_options $options
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *options_param = NULL;
	zval options;

	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 0, 1, &options_param);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_filter_validation_validator_uniqueness_ce, getThis(), "__construct", &_zephir_call_cache[0], &options);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns an option in the validator's options
 * Returns null if the option hasn't set
 *
 * The `attribute` option can be defined as an array when validating a
 * combination of fields; in that case resolve it to the mapped value.
 *
 * @param string     $key
 * @param mixed|null $defaultValue
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, getOption)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1, _2$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval key_zv, *defaultValue = NULL, defaultValue_sub, __$null, fieldValue, value, _0;
	zend_string *key = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&defaultValue_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&fieldValue);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(key)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(defaultValue)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		defaultValue = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	if (!defaultValue) {
		defaultValue = &defaultValue_sub;
		defaultValue = &__$null;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "hasOption", &_zephir_call_cache[0], &key_zv);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		RETVAL_ZVAL(defaultValue, 1, 0);
		RETURN_MM();
	}
	ZEPHIR_CALL_PARENT_CACHED(&value, phalcon_filter_validation_validator_uniqueness_ce, getThis(), "getOption", &_zephir_call_cache[1], &key_zv, defaultValue);
	zephir_check_call_status();
	_1 = ZEPHIR_IS_STRING_IDENTICAL(&key_zv, "attribute");
	if (_1) {
		_1 = Z_TYPE_P(&value) == IS_ARRAY;
	}
	if (_1) {
		zephir_memory_observe(&fieldValue);
		_2$$4 = zephir_array_isset_fetch(&fieldValue, &value, &key_zv, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$4) {
			RETURN_CCTOR(&fieldValue);
		}
	}
	RETURN_CCTOR(&value);
}

/**
 * Executes the validation
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, validate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validation, validation_sub, *field, field_sub, _0, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_ZVAL(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 2, 0, &validation, &field);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "isUniqueness", &_zephir_call_cache[0], validation, field);
	zephir_check_call_status();
	if (!(zephir_is_true(&_0))) {
		ZEPHIR_RESOLVE_METHOD_CACHED(validation, "appendMessage", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, this_ptr, "messageFactory", &_zephir_call_cache[2], validation, field);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, validation, "appendMessage", &_zephir_call_cache[1], &_1$$3);
		zephir_check_call_status();
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * The column map is used in the case to get real column name
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, getColumnNameReal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zend_bool _2, _9, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *record, record_sub, field_zv, _0, _1, _3, _8, _10, _4$$3, _5$$3, _6$$3, _7$$3, _12$$4, _13$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&record_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_13$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(record)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	record = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_0, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	_2 = zephir_is_true(&_0);
	if (_2) {
		zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "columnMap"), 794, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2 = !zephir_is_true(&_3);
	}
	if (_2) {
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, record, "getDI", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_6$$3);
		ZVAL_STRING(&_6$$3, "modelsMetadata");
		ZEPHIR_CALL_METHOD_CACHED(&_5$$3, &_4$$3, "getShared", &_zephir_call_cache[2], &_6$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &_5$$3, "getColumnMap", &_zephir_call_cache[3], record);
		zephir_check_call_status();
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "columnMap"), 794, &_7$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_8);
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "columnMap"), 794, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = Z_TYPE_P(&_8) == IS_ARRAY;
	if (_9) {
		zephir_read_property_cached(&_10, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "columnMap"), 794, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_11 = zephir_array_isset_value(&_10, &field_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_9 = _11;
	}
	if (_9) {
		zephir_read_property_cached(&_12$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "columnMap"), 794, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_13$$4);
		zephir_array_fetch(&_13$$4, &_12$$4, &field_zv, PH_NOISY, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 183);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_13$$4);
	}
	RETURN_MM_STR(zend_string_copy(field));
}

PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, isUniqueness)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_class_entry *_12;
	zephir_foreach_cursor _3;
	HashPosition _1;
	zend_bool isModel = 0, _8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validation, validation_sub, *field = NULL, field_sub, className, convert, record, singleField, values, params, _0, *_2, _7, _11, _4$$4, _5$$5, _6$$6, _9$$8, _10$$10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_sub);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&convert);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&singleField);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_10$$10);
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_ZVAL(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 2, 0, &validation, &field);
	ZEPHIR_SEPARATE_PARAM(field);
	ZEPHIR_INIT_VAR(&params);
	array_init(&params);
	if (Z_TYPE_P(field) != IS_ARRAY) {
		ZEPHIR_CPY_WRT(&singleField, field);
		ZEPHIR_INIT_NVAR(field);
		array_init(field);
		zephir_array_append(field, &singleField, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 198);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "convert");
	ZEPHIR_CALL_METHOD_CACHED(&convert, this_ptr, "getOption", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, field, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&singleField);
		ZVAL_COPY_DEREF(&singleField, _2);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$4, validation, "getValue", &_zephir_call_cache[1], &singleField);
			zephir_check_call_status();
			zephir_array_update_zval(&values, &singleField, &_4$$4, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&convert) != IS_NULL) {
		ZEPHIR_CALL_ZVAL_FUNCTION(&_5$$5, &convert, NULL, 0, &values);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&values, &_5$$5);
		if (UNEXPECTED(!((Z_TYPE_P(&values) == IS_ARRAY)))) {
			ZEPHIR_INIT_VAR(&_6$$6);
			object_init_ex(&_6$$6, phalcon_filter_validation_exceptions_uniquenessconversionmustbearray_ce);
			zephir_constructor_start(&_6$$6);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$6, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_6$$6);
			zephir_throw_exception_debug(&_6$$6, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 212);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_STRING(&_7, "model");
	ZEPHIR_CALL_METHOD_CACHED(&record, this_ptr, "getOption", &_zephir_call_cache[3], &_7);
	zephir_check_call_status();
	_8 = ZEPHIR_IS_EMPTY(&record);
	if (!(_8)) {
		_8 = Z_TYPE_P(&record) != IS_OBJECT;
	}
	if (_8) {
		ZEPHIR_CALL_METHOD_CACHED(&record, validation, "getEntity", &_zephir_call_cache[4]);
		zephir_check_call_status();
		if (UNEXPECTED(ZEPHIR_IS_EMPTY(&record))) {
			ZEPHIR_INIT_VAR(&_9$$8);
			object_init_ex(&_9$$8, phalcon_filter_validation_exceptions_uniquenessmodelrequired_ce);
			zephir_constructor_start(&_9$$8);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$8, "__construct", &_zephir_call_cache[5]);
			zephir_check_call_status();
			zephir_constructor_finish(&_9$$8);
			zephir_throw_exception_debug(&_9$$8, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 223);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	isModel = zephir_instance_of_ev(&record, phalcon_mvc_modelinterface_ce);
	if (isModel) {
		ZEPHIR_CALL_METHOD_CACHED(&params, this_ptr, "isUniquenessModel", &_zephir_call_cache[6], &record, field, &values);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_VAR(&_10$$10);
		object_init_ex(&_10$$10, phalcon_filter_validation_exceptions_uniquenessonlyforphalconmodel_ce);
		zephir_constructor_start(&_10$$10);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_10$$10, "__construct", &_zephir_call_cache[7]);
		zephir_check_call_status();
		zephir_constructor_finish(&_10$$10);
		zephir_throw_exception_debug(&_10$$10, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 232);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, &record, 0);
	_12 = zephir_fetch_class(&className);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_CE_STATIC_THIS_CACHED(&_11, _12, getThis(), "count", &_zephir_call_cache[8], &params);
	zephir_check_call_status();
	RETURN_MM_BOOL(ZEPHIR_IS_LONG(&_11, 0));
}

/**
 * Uniqueness method used for model
 *
 * @phpstan-param filter_uniqueness_fields $field
 * @phpstan-param filter_uniqueness_values $values
 *
 * @phpstan-return filter_uniqueness_params
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Uniqueness, isUniquenessModel)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[68];
	zval _27$$10, _40$$14, _56$$19;
	zend_bool _9$$6;
	zephir_foreach_cursor _3, _19$$7, _25$$9, _38$$13, _48$$16, _54$$18, _67$$21;
	HashPosition _1, _16$$7, _23$$9, _36$$13, _46$$16, _52$$18, _65$$21;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_14 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, index = 0;
	zval field, values;
	zval *record, record_sub, *field_param = NULL, *values_param = NULL, params, attribute, metaData, primaryField, singleField, fieldExcept, singleExcept, notInValues, exceptConditions, value, except, _0, *_2, _61, _75, _76, _4$$3, _5$$3, _6$$4, _7$$4, _8$$5, _10$$6, _11$$6, _12$$6, _13$$6, _15$$7, *_17$$7, _18$$7, _20$$8, _21$$8, _22$$9, *_24$$9, _28$$9, _29$$9, _26$$10, _30$$11, _31$$11, _32$$12, _33$$12, _34$$12, _35$$13, *_37$$13, _41$$13, _42$$13, _39$$14, _43$$15, _44$$15, _45$$16, *_47$$16, _49$$17, _50$$17, _51$$18, *_53$$18, _57$$18, _58$$18, _55$$19, _59$$20, _60$$20, _62$$21, _63$$21, _64$$21, *_66$$21, _68$$22, _69$$22, _70$$22, _71$$22, _72$$22, _73$$23, _74$$23;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&record_sub);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&primaryField);
	ZVAL_UNDEF(&singleField);
	ZVAL_UNDEF(&fieldExcept);
	ZVAL_UNDEF(&singleExcept);
	ZVAL_UNDEF(&notInValues);
	ZVAL_UNDEF(&exceptConditions);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&except);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_61);
	ZVAL_UNDEF(&_75);
	ZVAL_UNDEF(&_76);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_20$$8);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_22$$9);
	ZVAL_UNDEF(&_28$$9);
	ZVAL_UNDEF(&_29$$9);
	ZVAL_UNDEF(&_26$$10);
	ZVAL_UNDEF(&_30$$11);
	ZVAL_UNDEF(&_31$$11);
	ZVAL_UNDEF(&_32$$12);
	ZVAL_UNDEF(&_33$$12);
	ZVAL_UNDEF(&_34$$12);
	ZVAL_UNDEF(&_35$$13);
	ZVAL_UNDEF(&_41$$13);
	ZVAL_UNDEF(&_42$$13);
	ZVAL_UNDEF(&_39$$14);
	ZVAL_UNDEF(&_43$$15);
	ZVAL_UNDEF(&_44$$15);
	ZVAL_UNDEF(&_45$$16);
	ZVAL_UNDEF(&_49$$17);
	ZVAL_UNDEF(&_50$$17);
	ZVAL_UNDEF(&_51$$18);
	ZVAL_UNDEF(&_57$$18);
	ZVAL_UNDEF(&_58$$18);
	ZVAL_UNDEF(&_55$$19);
	ZVAL_UNDEF(&_59$$20);
	ZVAL_UNDEF(&_60$$20);
	ZVAL_UNDEF(&_62$$21);
	ZVAL_UNDEF(&_63$$21);
	ZVAL_UNDEF(&_64$$21);
	ZVAL_UNDEF(&_68$$22);
	ZVAL_UNDEF(&_69$$22);
	ZVAL_UNDEF(&_70$$22);
	ZVAL_UNDEF(&_71$$22);
	ZVAL_UNDEF(&_72$$22);
	ZVAL_UNDEF(&_73$$23);
	ZVAL_UNDEF(&_74$$23);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&_27$$10);
	ZVAL_UNDEF(&_40$$14);
	ZVAL_UNDEF(&_56$$19);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(record)
		ZEPHIR_Z_PARAM_ARRAY(field, field_param)
		ZEPHIR_Z_PARAM_ARRAY(values, values_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 68, __func__);
	zephir_fetch_params(1, 3, 0, &record, &field_param, &values_param);
	zephir_get_arrval(&field, field_param);
	zephir_get_arrval(&values, values_param);
	ZEPHIR_INIT_VAR(&exceptConditions);
	array_init(&exceptConditions);
	index = 0;
	ZEPHIR_INIT_VAR(&params);
	zephir_create_array(&params, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_array_update_key(&params, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	array_init(&_0);
	zephir_array_update_key(&params, ZEPHIR_INTERNED(_zephir_interned[1], "bind"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "except");
	ZEPHIR_CALL_METHOD_CACHED(&except, this_ptr, "getOption", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &field, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_3, 0, NULL);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&singleField);
		ZVAL_COPY_DEREF(&singleField, _2);
			ZEPHIR_INIT_NVAR(&fieldExcept);
			ZVAL_NULL(&fieldExcept);
			ZEPHIR_INIT_NVAR(&notInValues);
			array_init(&notInValues);
			ZEPHIR_OBS_NVAR(&value);
			zephir_array_fetch(&value, &values, &singleField, PH_NOISY, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 265);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_4$$3);
			ZVAL_STRING(&_4$$3, "attribute");
			ZEPHIR_CALL_METHOD_CACHED(&attribute, this_ptr, "getOption", &_zephir_call_cache[1], &_4$$3, &singleField);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "getColumnNameReal", &_zephir_call_cache[2], record, &attribute);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&attribute, &_5$$3);
			if (Z_TYPE_P(&value) != IS_NULL) {
				ZEPHIR_INIT_NVAR(&_6$$4);
				ZVAL_LONG(&_6$$4, index);
				ZEPHIR_INIT_NVAR(&_7$$4);
				ZEPHIR_CONCAT_VSV(&_7$$4, &attribute, " = ?", &_6$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_multi(&params, &_7$$4, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_multi(&params, &value, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				index++;
			} else {
				ZEPHIR_INIT_NVAR(&_8$$5);
				ZEPHIR_CONCAT_VS(&_8$$5, &attribute, " IS NULL");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_multi(&params, &_8$$5, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (zephir_is_true(&except)) {
				_9$$6 = Z_TYPE_P(&except) == IS_ARRAY;
				if (_9$$6) {
					ZEPHIR_INIT_NVAR(&_10$$6);
					zephir_array_keys(&_10$$6, &except);
					ZVAL_LONG(&_11$$6, 0);
					ZVAL_LONG(&_12$$6, (zephir_fast_count_int(&except) - 1));
					ZEPHIR_CALL_FUNCTION(&_13$$6, "range", &_14, 163, &_11$$6, &_12$$6);
					zephir_check_call_status();
					_9$$6 = !ZEPHIR_IS_IDENTICAL(&_10$$6, &_13$$6);
				}
				if (_9$$6) {
					ZEPHIR_INIT_NVAR(&_15$$7);
					_16$$7 = zephir_foreach_init(&_15$$7, &except, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_19$$7 = zephir_foreach_cursor_at(&_15$$7, _16$$7, 0);
					while (1) {
						_17$$7 = zephir_foreach_next(&_15$$7, &_19$$7, 0, &_18$$7);
						if (!_17$$7) {
							break;
						}
						ZEPHIR_INIT_NVAR(&fieldExcept);
						ZVAL_COPY_DEREF(&fieldExcept, _17$$7);
						ZEPHIR_INIT_NVAR(&singleField);
						ZVAL_COPY_VALUE(&singleField, &_18$$7);
							ZEPHIR_INIT_NVAR(&notInValues);
							array_init(&notInValues);
							ZEPHIR_INIT_NVAR(&_21$$8);
							ZVAL_STRING(&_21$$8, "attribute");
							ZEPHIR_CALL_METHOD_CACHED(&_20$$8, this_ptr, "getOption", &_zephir_call_cache[3], &_21$$8, &singleField);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&attribute, this_ptr, "getColumnNameReal", &_zephir_call_cache[4], record, &_20$$8);
							zephir_check_call_status();
							if (Z_TYPE_P(&fieldExcept) == IS_ARRAY) {
								ZEPHIR_INIT_NVAR(&_22$$9);
								_23$$9 = zephir_foreach_init(&_22$$9, &fieldExcept, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_25$$9 = zephir_foreach_cursor_at(&_22$$9, _23$$9, 0);
								while (1) {
									_24$$9 = zephir_foreach_next(&_22$$9, &_25$$9, 0, NULL);
									if (!_24$$9) {
										break;
									}
									ZEPHIR_INIT_NVAR(&singleExcept);
									ZVAL_COPY_DEREF(&singleExcept, _24$$9);
										ZEPHIR_INIT_NVAR(&_26$$10);
										ZVAL_LONG(&_26$$10, index);
										ZEPHIR_INIT_NVAR(&_27$$10);
										ZEPHIR_CONCAT_SV(&_27$$10, "?", &_26$$10);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_append(&notInValues, &_27$$10, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 289);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_update_multi(&params, &singleExcept, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										index++;
								}
								ZEPHIR_INIT_NVAR(&_22$$9);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_INIT_NVAR(&_28$$9);
								zephir_fast_join_str(&_28$$9, SL(","), &notInValues);
								ZEPHIR_INIT_NVAR(&_29$$9);
								ZEPHIR_CONCAT_VSVS(&_29$$9, &attribute, " NOT IN (", &_28$$9, ")");
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&exceptConditions, &_29$$9, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 294);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								ZEPHIR_INIT_NVAR(&_30$$11);
								ZVAL_LONG(&_30$$11, index);
								ZEPHIR_INIT_NVAR(&_31$$11);
								ZEPHIR_CONCAT_VSV(&_31$$11, &attribute, " <> ?", &_30$$11);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&exceptConditions, &_31$$11, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 296);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_multi(&params, &fieldExcept, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								index++;
							}
					}
					ZEPHIR_INIT_NVAR(&_15$$7);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (zephir_fast_count_int(&field) == 1) {
					ZEPHIR_OBS_NVAR(&_33$$12);
					zephir_array_fetch_long(&_33$$12, &field, 0, PH_NOISY, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 304);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_NVAR(&_34$$12);
					ZVAL_STRING(&_34$$12, "attribute");
					ZEPHIR_CALL_METHOD_CACHED(&_32$$12, this_ptr, "getOption", &_zephir_call_cache[5], &_34$$12, &_33$$12);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&attribute, this_ptr, "getColumnNameReal", &_zephir_call_cache[6], record, &_32$$12);
					zephir_check_call_status();
					if (Z_TYPE_P(&except) == IS_ARRAY) {
						ZEPHIR_INIT_NVAR(&_35$$13);
						_36$$13 = zephir_foreach_init(&_35$$13, &except, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_38$$13 = zephir_foreach_cursor_at(&_35$$13, _36$$13, 0);
						while (1) {
							_37$$13 = zephir_foreach_next(&_35$$13, &_38$$13, 0, NULL);
							if (!_37$$13) {
								break;
							}
							ZEPHIR_INIT_NVAR(&singleExcept);
							ZVAL_COPY_DEREF(&singleExcept, _37$$13);
								ZEPHIR_INIT_NVAR(&_39$$14);
								ZVAL_LONG(&_39$$14, index);
								ZEPHIR_INIT_NVAR(&_40$$14);
								ZEPHIR_CONCAT_SV(&_40$$14, "?", &_39$$14);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&notInValues, &_40$$14, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 309);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_multi(&params, &singleExcept, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								index++;
						}
						ZEPHIR_INIT_NVAR(&_35$$13);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_41$$13);
						zephir_fast_join_str(&_41$$13, SL(","), &notInValues);
						ZEPHIR_INIT_NVAR(&_42$$13);
						ZEPHIR_CONCAT_VSVS(&_42$$13, &attribute, " NOT IN (", &_41$$13, ")");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&exceptConditions, &_42$$13, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 314);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_INIT_NVAR(&_43$$15);
						ZVAL_LONG(&_43$$15, index);
						ZEPHIR_INIT_NVAR(&_44$$15);
						ZEPHIR_CONCAT_VSV(&_44$$15, &attribute, " <> ?", &_43$$15);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_multi(&params, &_44$$15, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_multi(&params, &except, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						index++;
					}
				} else if (zephir_fast_count_int(&field) > 1) {
					ZEPHIR_INIT_NVAR(&_45$$16);
					_46$$16 = zephir_foreach_init(&_45$$16, &field, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_48$$16 = zephir_foreach_cursor_at(&_45$$16, _46$$16, 0);
					while (1) {
						_47$$16 = zephir_foreach_next(&_45$$16, &_48$$16, 0, NULL);
						if (!_47$$16) {
							break;
						}
						ZEPHIR_INIT_NVAR(&singleField);
						ZVAL_COPY_DEREF(&singleField, _47$$16);
							ZEPHIR_INIT_NVAR(&_50$$17);
							ZVAL_STRING(&_50$$17, "attribute");
							ZEPHIR_CALL_METHOD_CACHED(&_49$$17, this_ptr, "getOption", &_zephir_call_cache[7], &_50$$17, &singleField);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&attribute, this_ptr, "getColumnNameReal", &_zephir_call_cache[8], record, &_49$$17);
							zephir_check_call_status();
							if (Z_TYPE_P(&except) == IS_ARRAY) {
								ZEPHIR_INIT_NVAR(&_51$$18);
								_52$$18 = zephir_foreach_init(&_51$$18, &except, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_54$$18 = zephir_foreach_cursor_at(&_51$$18, _52$$18, 0);
								while (1) {
									_53$$18 = zephir_foreach_next(&_51$$18, &_54$$18, 0, NULL);
									if (!_53$$18) {
										break;
									}
									ZEPHIR_INIT_NVAR(&singleExcept);
									ZVAL_COPY_DEREF(&singleExcept, _53$$18);
										ZEPHIR_INIT_NVAR(&_55$$19);
										ZVAL_LONG(&_55$$19, index);
										ZEPHIR_INIT_NVAR(&_56$$19);
										ZEPHIR_CONCAT_SV(&_56$$19, "?", &_55$$19);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_append(&notInValues, &_56$$19, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 329);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_update_multi(&params, &singleExcept, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										index++;
								}
								ZEPHIR_INIT_NVAR(&_51$$18);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_INIT_NVAR(&_57$$18);
								zephir_fast_join_str(&_57$$18, SL(","), &notInValues);
								ZEPHIR_INIT_NVAR(&_58$$18);
								ZEPHIR_CONCAT_VSVS(&_58$$18, &attribute, " NOT IN (", &_57$$18, ")");
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&exceptConditions, &_58$$18, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 334);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								ZEPHIR_INIT_NVAR(&_59$$20);
								ZVAL_LONG(&_59$$20, index);
								ZEPHIR_INIT_NVAR(&_60$$20);
								ZEPHIR_CONCAT_VSV(&_60$$20, &attribute, " <> ?", &_59$$20);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_multi(&params, &_60$$20, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_multi(&params, &except, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								index++;
							}
					}
					ZEPHIR_INIT_NVAR(&_45$$16);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_61, record, "getDirtyState", &_zephir_call_cache[9]);
	zephir_check_call_status();
	if (ZEPHIR_IS_LONG(&_61, 0)) {
		ZEPHIR_CALL_METHOD_CACHED(&_62$$21, record, "getDI", &_zephir_call_cache[10]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_63$$21);
		ZVAL_STRING(&_63$$21, "modelsMetadata");
		ZEPHIR_CALL_METHOD_CACHED(&metaData, &_62$$21, "getShared", &_zephir_call_cache[11], &_63$$21);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_64$$21, &metaData, "getPrimaryKeyAttributes", &_zephir_call_cache[12], record);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_63$$21);
		_65$$21 = zephir_foreach_init(&_63$$21, &_64$$21, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_67$$21 = zephir_foreach_cursor_at(&_63$$21, _65$$21, 0);
		while (1) {
			_66$$21 = zephir_foreach_next(&_63$$21, &_67$$21, 0, NULL);
			if (!_66$$21) {
				break;
			}
			ZEPHIR_INIT_NVAR(&primaryField);
			ZVAL_COPY_DEREF(&primaryField, _66$$21);
				ZEPHIR_CALL_METHOD_CACHED(&_68$$22, this_ptr, "getColumnNameReal", &_zephir_call_cache[13], record, &primaryField);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_69$$22);
				ZVAL_LONG(&_69$$22, index);
				ZEPHIR_INIT_NVAR(&_70$$22);
				ZEPHIR_CONCAT_VSV(&_70$$22, &_68$$22, " <> ?", &_69$$22);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_multi(&params, &_70$$22, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_RESOLVE_METHOD_CACHED(record, "readAttribute", &_zephir_call_cache[14]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_72$$22, this_ptr, "getColumnNameReal", &_zephir_call_cache[15], record, &primaryField);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_71$$22, record, "readAttribute", &_zephir_call_cache[14], &_72$$22);
				zephir_check_call_status();
				zephir_array_update_multi(&params, &_71$$22, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[1], "bind"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				index++;
		}
		ZEPHIR_INIT_NVAR(&_63$$21);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!(ZEPHIR_IS_EMPTY(&exceptConditions))) {
		ZEPHIR_INIT_VAR(&_73$$23);
		zephir_fast_join_str(&_73$$23, SL(" OR "), &exceptConditions);
		ZEPHIR_INIT_VAR(&_74$$23);
		ZEPHIR_CONCAT_SVS(&_74$$23, "(", &_73$$23, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_multi(&params, &_74$$23, SL("ka"), 2, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_75);
	zephir_array_fetch_key(&_76, &params, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), PH_NOISY | PH_READONLY, "phalcon/Filter/Validation/Validator/Uniqueness.zep", 369);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_fast_join_str(&_75, SL(" AND "), &_76);
	zephir_array_update_key(&params, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), &_75, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&params);
}

