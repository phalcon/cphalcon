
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
#include "kernel/operators.h"
#include "kernel/iterator.h"
#include "kernel/memory.h"
#include "kernel/array.h"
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
 * Validates an array of uploaded files by delegating each file to the `File`
 * validator. Accepts the same options as `Phalcon\Filter\Validation\Validator\File`
 * and forwards them to each delegated file. A standard multiple-file upload
 * (`<input name="files[]" type="file" multiple>`) arrives as a transposed
 * `$_FILES` node; this validator normalizes it into individual files and fails
 * on the first file that violates a rule.
 *
 * ```php
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\Files as FilesValidator;
 *
 * $validation = new Validation();
 *
 * $validation->add(
 *     "photos",
 *     new FilesValidator(
 *         [
 *             "maxSize"      => "2M",
 *             "messageSize"  => ":field exceeds the max file size (:size)",
 *             "allowedTypes" => ["image/jpeg", "image/png"],
 *             "messageType"  => "Allowed file types are :types",
 *         ]
 *     )
 * );
 * ```
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_Validator_Files)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation\\Validator, Files, phalcon, filter_validation_validator_files, phalcon_filter_validation_abstractvalidator_ce, phalcon_filter_validation_validator_files_method_entry, 0);

	return SUCCESS;
}

/**
 * Whole-field empty check: true when the field carries no uploaded files.
 *
 * @param Validation $validation
 * @param string     $field
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Files, isAllowEmpty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _4$$4, _5$$4, _6$$4;
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, value, files, single, _0, *_2, _7$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&single);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_7$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], &field_zv);
	zephir_check_call_status();
	if (ZEPHIR_IS_EMPTY(&value)) {
		RETURN_MM_BOOL(1);
	}
	ZEPHIR_CALL_METHOD_CACHED(&files, this_ptr, "normalizeFiles", &_zephir_call_cache[1], &value);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &files, 0);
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
		ZEPHIR_INIT_NVAR(&single);
		ZVAL_COPY_DEREF(&single, _2);
			_4$$4 = Z_TYPE_P(&single) == IS_ARRAY;
			if (_4$$4) {
				_5$$4 = zephir_array_isset_value_key(&single, ZEPHIR_INTERNED(_zephir_interned[0], "error"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_4$$4 = _5$$4;
			}
			_6$$4 = _4$$4;
			if (_6$$4) {
				ZEPHIR_OBS_NVAR(&_7$$4);
				zephir_array_fetch_key(&_7$$4, &single, ZEPHIR_INTERNED(_zephir_interned[0], "error"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 70);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_6$$4 = ZEPHIR_IS_LONG_IDENTICAL(&_7$$4, 4);
			}
			if (!(_6$$4)) {
				RETURN_MM_BOOL(0);
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Executes the validation, delegating each file to a `File` validator.
 *
 * @param Validation $validation
 * @param mixed      $field
 *
 * @return bool
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Files, validate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zval _6$$3;
	zephir_foreach_cursor _4, _11$$4;
	HashPosition _2, _9$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validation, validation_sub, *field, field_sub, value, files, single, validator, inner, messages, message, data, _0, _1, *_3, _5$$3, _7$$3, _8$$4, *_10$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_sub);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&single);
	ZVAL_UNDEF(&validator);
	ZVAL_UNDEF(&inner);
	ZVAL_UNDEF(&messages);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_6$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_ZVAL(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 2, 0, &validation, &field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], field);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&files, this_ptr, "normalizeFiles", &_zephir_call_cache[1], &value);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_filter_validation_validator_file_ce);
	zephir_constructor_start(&_0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "options"), 789, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[2], &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&validator, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_INIT_NVAR(&_0);
	_2 = zephir_foreach_init(&_0, &files, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_0, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&single);
		ZVAL_COPY_DEREF(&single, _3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			object_init_ex(&_5$$3, phalcon_filter_validation_ce);
			zephir_constructor_start(&_5$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$3, "__construct", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_constructor_finish(&_5$$3);
			ZEPHIR_CPY_WRT(&inner, &_5$$3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			ZEPHIR_RESOLVE_METHOD_CACHED(&inner, "setLabels", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_6$$3);
			zephir_create_array(&_6$$3, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, validation, "getLabel", &_zephir_call_cache[5], field);
			zephir_check_call_status();
			zephir_array_update_zval(&_6$$3, field, &_7$$3, PH_COPY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &inner, "setLabels", &_zephir_call_cache[4], &_6$$3);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, &inner, "add", &_zephir_call_cache[6], field, &validator);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&data);
			array_init(&data);
			zephir_array_update_zval(&data, field, &single, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&messages, &inner, "validate", &_zephir_call_cache[7], &data);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &messages, "count", &_zephir_call_cache[8]);
			zephir_check_call_status();
			if (ZEPHIR_GT_LONG(&_7$$3, 0)) {
				ZEPHIR_INIT_NVAR(&_8$$4);
				_9$$4 = zephir_foreach_init(&_8$$4, &messages, ZEPHIR_FOREACH_TRAVERSABLE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_11$$4 = zephir_foreach_cursor_at(&_8$$4, _9$$4, 0);
				while (1) {
					_10$$4 = zephir_foreach_next(&_8$$4, &_11$$4, 0, NULL);
					if (!_10$$4) {
						break;
					}
					ZEPHIR_INIT_NVAR(&message);
					ZVAL_COPY_DEREF(&message, _10$$4);
						ZEPHIR_CALL_METHOD_CACHED(NULL, validation, "appendMessage", &_zephir_call_cache[9], &message);
						zephir_check_call_status();
				}
				ZEPHIR_INIT_NVAR(&_8$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				RETURN_MM_BOOL(0);
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Normalizes a single file or a transposed multi-file `$_FILES` node into a
 * list of single-file structures.
 *
 * @param mixed $value
 *
 * @return array
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_Files, normalizeFiles)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zval _16$$5;
	zephir_foreach_cursor _11;
	HashPosition _8;
	zend_bool _0, _1, _3, _4, _5, _6, _12$$5, _13$$5, _14$$5, _15$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *value, value_sub, files, names, types, tmpNames, sizes, errors, index, name, type, tmpName, size, error, _2, _7, *_9, _10;

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&names);
	ZVAL_UNDEF(&types);
	ZVAL_UNDEF(&tmpNames);
	ZVAL_UNDEF(&sizes);
	ZVAL_UNDEF(&errors);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&tmpName);
	ZVAL_UNDEF(&size);
	ZVAL_UNDEF(&error);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_16$$5);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	zephir_fetch_params(1, 1, 0, &value);
	if (Z_TYPE_P(value) != IS_ARRAY) {
		zephir_create_array(return_value, 1, 0);
		zephir_array_fast_append(return_value, value);
		RETURN_MM();
	}
	_0 = zephir_array_isset_value_key(value, ZEPHIR_INTERNED(_zephir_interned[0], "name"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = !(_0);
	if (!(_1)) {
		zephir_memory_observe(&_2);
		zephir_array_fetch_key(&_2, value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 136);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1 = Z_TYPE_P(&_2) != IS_ARRAY;
	}
	if (_1) {
		zephir_create_array(return_value, 1, 0);
		zephir_array_fast_append(return_value, value);
		RETURN_MM();
	}
	zephir_memory_observe(&names);
	zephir_array_fetch_key(&names, value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 140);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value_key(value, ZEPHIR_INTERNED(_zephir_interned[1], "type"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		zephir_memory_observe(&types);
		zephir_array_fetch_key(&types, value, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 141);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&types);
		array_init(&types);
	}
	_4 = zephir_array_isset_value_key(value, ZEPHIR_INTERNED(_zephir_interned[2], "tmp_name"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		zephir_memory_observe(&tmpNames);
		zephir_array_fetch_key(&tmpNames, value, ZEPHIR_INTERNED(_zephir_interned[2], "tmp_name"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 142);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&tmpNames);
		array_init(&tmpNames);
	}
	_5 = zephir_array_isset_value_key(value, ZEPHIR_INTERNED(_zephir_interned[3], "size"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		zephir_memory_observe(&sizes);
		zephir_array_fetch_key(&sizes, value, ZEPHIR_INTERNED(_zephir_interned[3], "size"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 143);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&sizes);
		array_init(&sizes);
	}
	_6 = zephir_array_isset_value_key(value, ZEPHIR_INTERNED(_zephir_interned[4], "error"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		zephir_memory_observe(&errors);
		zephir_array_fetch_key(&errors, value, ZEPHIR_INTERNED(_zephir_interned[4], "error"), PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 144);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&errors);
		array_init(&errors);
	}
	ZEPHIR_INIT_VAR(&files);
	array_init(&files);
	ZEPHIR_INIT_NVAR(&_7);
	_8 = zephir_foreach_init(&_7, &names, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_foreach_cursor_at(&_7, _8, 0);
	while (1) {
		_9 = zephir_foreach_next(&_7, &_11, 0, &_10);
		if (!_9) {
			break;
		}
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_DEREF(&name, _9);
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_VALUE(&index, &_10);
			ZEPHIR_INIT_NVAR(&type);
			ZVAL_NULL(&type);
			ZEPHIR_INIT_NVAR(&tmpName);
			ZVAL_NULL(&tmpName);
			ZEPHIR_INIT_NVAR(&size);
			ZVAL_NULL(&size);
			ZEPHIR_INIT_NVAR(&error);
			ZVAL_NULL(&error);
			_12$$5 = zephir_array_isset_value(&types, &index);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_12$$5) {
				ZEPHIR_OBS_NVAR(&type);
				zephir_array_fetch(&type, &types, &index, PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 154);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_13$$5 = zephir_array_isset_value(&tmpNames, &index);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_13$$5) {
				ZEPHIR_OBS_NVAR(&tmpName);
				zephir_array_fetch(&tmpName, &tmpNames, &index, PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 158);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_14$$5 = zephir_array_isset_value(&sizes, &index);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_14$$5) {
				ZEPHIR_OBS_NVAR(&size);
				zephir_array_fetch(&size, &sizes, &index, PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 162);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_15$$5 = zephir_array_isset_value(&errors, &index);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_15$$5) {
				ZEPHIR_OBS_NVAR(&error);
				zephir_array_fetch(&error, &errors, &index, PH_NOISY, "phalcon/Filter/Validation/Validator/Files.zep", 166);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_16$$5);
			zephir_create_array(&_16$$5, 5, 0);
			zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &name, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[1], "type"), &type, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[2], "tmp_name"), &tmpName, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[3], "size"), &size, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[4], "error"), &error, PH_COPY | PH_SEPARATE);
			zephir_array_append(&files, &_16$$5, PH_SEPARATE, "phalcon/Filter/Validation/Validator/Files.zep", 175);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&files);
}

