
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
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/string.h"
#include "kernel/concat.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Checks if a value has a correct file
 *
 * ```php
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\File\Size;
 *
 * $validator = new Validation();
 *
 * $validator->add(
 *     "file",
 *     new Size(
 *         [
 *             "maxSize"              => "2M",
 *             "messageSize"          => ":field exceeds the max file size (:size)",
 *         ]
 *     )
 * );
 *
 * $validator->add(
 *     [
 *         "file",
 *         "anotherFile",
 *     ],
 *     new FileValidator(
 *         [
 *             "maxSize" => [
 *                 "file"        => "2M",
 *                 "anotherFile" => "4M",
 *             ],
 *             "messageSize" => [
 *                 "file"        => "file exceeds the max file size 2M",
 *                 "anotherFile" => "anotherFile exceeds the max file size 4M",
 *             ],
 *         ]
 *     )
 * );
 * ```
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_Validator_File_AbstractFile)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation\\Validator\\File, AbstractFile, phalcon, filter_validation_validator_file_abstractfile, phalcon_filter_validation_abstractvalidator_ce, phalcon_filter_validation_validator_file_abstractfile_method_entry, ZEND_ACC_EXPLICIT_ABSTRACT_CLASS);

	/**
	 * Empty is empty
	 */
	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "Field :field must not be empty", sizeof("Field :field must not be empty") - 1);
		zephir_declare_typed_property(phalcon_filter_validation_validator_file_abstractfile_ce, SL("messageFileEmpty"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * File exceeds the file size set in PHP configuration
	 */
	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "File :field exceeds the maximum file size", sizeof("File :field exceeds the maximum file size") - 1);
		zephir_declare_typed_property(phalcon_filter_validation_validator_file_abstractfile_ce, SL("messageIniSize"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	/**
	 * File is not valid
	 */
	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "Field :field is not valid", sizeof("Field :field is not valid") - 1);
		zephir_declare_typed_property(phalcon_filter_validation_validator_file_abstractfile_ce, SL("messageValid"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Check upload
 *
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, checkUpload)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _1, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, _0, _2, _4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "checkUploadMaxSize", &_zephir_call_cache[0], validation, &field_zv);
	zephir_check_call_status();
	_1 = zephir_is_true(&_0);
	if (_1) {
		ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "checkUploadIsEmpty", &_zephir_call_cache[1], validation, &field_zv);
		zephir_check_call_status();
		_1 = zephir_is_true(&_2);
	}
	_3 = _1;
	if (_3) {
		ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "checkUploadIsValid", &_zephir_call_cache[2], validation, &field_zv);
		zephir_check_call_status();
		_3 = zephir_is_true(&_4);
	}
	RETURN_MM_BOOL(_3);
}

/**
 * Check if upload is empty
 *
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, checkUploadIsEmpty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zend_bool _0, _1, _2, _3, _4, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, label, replacePairs, value, _5, _7, _8, _9$$3, _10$$3, _11$$3, _12$$3, _13$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&label);
	ZVAL_UNDEF(&replacePairs);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], &field_zv);
	zephir_check_call_status();
	_0 = 1 != (Z_TYPE_P(&value) == IS_ARRAY);
	if (!(_0)) {
		_1 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[0], "error"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0 = 1 != _1;
	}
	_2 = _0;
	if (!(_2)) {
		_3 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[1], "tmp_name"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2 = 1 != _3;
	}
	_4 = _2;
	if (!(_4)) {
		zephir_memory_observe(&_5);
		zephir_array_fetch_key(&_5, &value, ZEPHIR_INTERNED(_zephir_interned[0], "error"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 102);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = !ZEPHIR_IS_LONG_IDENTICAL(&_5, 0);
	}
	_6 = _4;
	if (!(_6)) {
		zephir_memory_observe(&_8);
		zephir_array_fetch_key(&_8, &value, ZEPHIR_INTERNED(_zephir_interned[1], "tmp_name"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 103);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "checkIsUploadedFile", &_zephir_call_cache[1], &_8);
		zephir_check_call_status();
		_6 = !ZEPHIR_IS_TRUE_IDENTICAL(&_7);
	}
	if (_6) {
		ZEPHIR_CALL_METHOD_CACHED(&label, this_ptr, "prepareLabel", &_zephir_call_cache[2], validation, &field_zv);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&replacePairs);
		zephir_create_array(&replacePairs, 1, 0);
		zephir_array_update_key(&replacePairs, ZEPHIR_INTERNED(_zephir_interned[2], ":field"), &label, PH_COPY | PH_SEPARATE);
		ZEPHIR_RESOLVE_METHOD_CACHED(validation, "appendMessage", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_9$$3);
		object_init_ex(&_9$$3, phalcon_messages_message_ce);
		zephir_constructor_start(&_9$$3);
		ZEPHIR_CALL_METHOD_CACHED(&_10$$3, this_ptr, "getMessageFileEmpty", &_zephir_call_cache[4]);
		zephir_check_call_status();
		ZEPHIR_CALL_FUNCTION(&_11$$3, "strtr", NULL, 1, &_10$$3, &replacePairs);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_12$$3);
		zephir_get_class(&_12$$3, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_13$$3, this_ptr, "prepareCode", &_zephir_call_cache[5], &field_zv);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$3, "__construct", &_zephir_call_cache[6], &_11$$3, &field_zv, &_12$$3, &_13$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, validation, "appendMessage", &_zephir_call_cache[3], &_9$$3);
		zephir_check_call_status();
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Check if upload is valid
 *
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, checkUploadIsValid)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _0, _1, _2, _3, _4, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, value;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&value);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], &field_zv);
	zephir_check_call_status();
	_0 = 1 != (Z_TYPE_P(&value) == IS_ARRAY);
	if (!(_0)) {
		_1 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[0], "name"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_0 = 1 != _1;
	}
	_2 = _0;
	if (!(_2)) {
		_3 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[1], "type"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2 = 1 != _3;
	}
	_4 = _2;
	if (!(_4)) {
		_5 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[2], "size"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = 1 != _5;
	}
	if (_4) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessageValid", &_zephir_call_cache[1], validation, &field_zv);
		zephir_check_call_status();
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Check if uploaded file is larger than PHP allowed size
 *
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, checkUploadMaxSize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zend_bool _0, _1, _3, _4, _5, _6, _7, _8, _9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, _SERVER, _POST, _FILES, files, label, length, method, post, replacePairs, server, value, _2, _10, _11$$8, _12$$8, _13$$8, _14$$8, _15$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_UNDEF(&_POST);
	ZVAL_UNDEF(&_FILES);
	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&label);
	ZVAL_UNDEF(&length);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&post);
	ZVAL_UNDEF(&replacePairs);
	ZVAL_UNDEF(&server);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$8);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);
	zephir_get_global_fast(&_FILES, ZEPHIR_INTERNED(_zephir_interned[6], "_FILES"));
	zephir_get_global_fast(&_POST, ZEPHIR_INTERNED(_zephir_interned[5], "_POST"));
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[4], "_SERVER"));
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], &field_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&server);
	array_init(&server);
	ZEPHIR_INIT_VAR(&post);
	array_init(&post);
	ZEPHIR_INIT_VAR(&files);
	array_init(&files);
	ZEPHIR_INIT_VAR(&method);
	ZVAL_STRING(&method, "GET");
	ZEPHIR_INIT_VAR(&length);
	ZVAL_LONG(&length, 0);
	if (zephir_is_true(&_SERVER)) {
		ZEPHIR_CPY_WRT(&server, &_SERVER);
	}
	if (zephir_is_true(&_POST)) {
		ZEPHIR_CPY_WRT(&post, &_POST);
	}
	if (zephir_is_true(&_FILES)) {
		ZEPHIR_CPY_WRT(&files, &_FILES);
	}
	_0 = zephir_array_isset_value_key(&server, ZEPHIR_INTERNED(_zephir_interned[0], "REQUEST_METHOD"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_OBS_NVAR(&method);
		zephir_array_fetch_key(&method, &server, ZEPHIR_INTERNED(_zephir_interned[0], "REQUEST_METHOD"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 180);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_1 = zephir_array_isset_value_key(&server, ZEPHIR_INTERNED(_zephir_interned[1], "CONTENT_LENGTH"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		ZEPHIR_OBS_NVAR(&length);
		zephir_array_fetch_key(&length, &server, ZEPHIR_INTERNED(_zephir_interned[1], "CONTENT_LENGTH"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 183);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "POST");
	_3 = ZEPHIR_IS_IDENTICAL(&_2, &method);
	if (_3) {
		_3 = 1 == ZEPHIR_IS_EMPTY(&post);
	}
	_4 = _3;
	if (_4) {
		_4 = 1 == ZEPHIR_IS_EMPTY(&files);
	}
	_5 = _4;
	if (_5) {
		_5 = zephir_get_intval(&length) > 0;
	}
	_6 = _5;
	if (!(_6)) {
		_7 = (Z_TYPE_P(&value) == IS_ARRAY);
		if (_7) {
			_8 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[2], "error"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7 = 1 == _8;
		}
		_9 = _7;
		if (_9) {
			zephir_memory_observe(&_10);
			zephir_array_fetch_key(&_10, &value, ZEPHIR_INTERNED(_zephir_interned[2], "error"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 194);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_9 = ZEPHIR_IS_LONG_IDENTICAL(&_10, 1);
		}
		_6 = _9;
	}
	if (_6) {
		ZEPHIR_CALL_METHOD_CACHED(&label, this_ptr, "prepareLabel", &_zephir_call_cache[1], validation, &field_zv);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&replacePairs);
		zephir_create_array(&replacePairs, 1, 0);
		zephir_array_update_key(&replacePairs, ZEPHIR_INTERNED(_zephir_interned[3], ":field"), &label, PH_COPY | PH_SEPARATE);
		ZEPHIR_RESOLVE_METHOD_CACHED(validation, "appendMessage", &_zephir_call_cache[2]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_11$$8);
		object_init_ex(&_11$$8, phalcon_messages_message_ce);
		zephir_constructor_start(&_11$$8);
		ZEPHIR_CALL_METHOD_CACHED(&_12$$8, this_ptr, "getMessageIniSize", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_CALL_FUNCTION(&_13$$8, "strtr", NULL, 1, &_12$$8, &replacePairs);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_14$$8);
		zephir_get_class(&_14$$8, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_15$$8, this_ptr, "prepareCode", &_zephir_call_cache[4], &field_zv);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$8, "__construct", &_zephir_call_cache[5], &_13$$8, &field_zv, &_14$$8, &_15$$8);
		zephir_check_call_status();
		zephir_constructor_finish(&_11$$8);
		ZEPHIR_CALL_METHOD_CACHED(NULL, validation, "appendMessage", &_zephir_call_cache[2], &_11$$8);
		zephir_check_call_status();
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Convert a string like "2.5MB" in bytes. The unit is case-insensitive.
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getFileSizeInBytes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zend_bool _4, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval size_zv, byteUnits, matches, unit, value, _0, _1, _2, _3, _7, _8, _9, _10, _5$$3;
	zend_string *size = NULL;

	ZVAL_UNDEF(&size_zv);
	ZVAL_UNDEF(&byteUnits);
	ZVAL_UNDEF(&matches);
	ZVAL_UNDEF(&unit);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_5$$3);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(size)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_memory_observe(&size_zv);
	ZVAL_STR_COPY(&size_zv, size);
	ZEPHIR_INIT_VAR(&byteUnits);
	zephir_create_array(&byteUnits, 9, 0);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[0], "B"), 0);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[1], "K"), 10);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[2], "M"), 20);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[3], "G"), 30);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[4], "T"), 40);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[5], "KB"), 10);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[6], "MB"), 20);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[7], "GB"), 30);
	zephir_array_add_key_long(&byteUnits, ZEPHIR_INTERNED(_zephir_interned[8], "TB"), 40);
	ZEPHIR_INIT_VAR(&unit);
	ZVAL_STRING(&unit, "B");
	ZEPHIR_INIT_VAR(&value);
	ZVAL_LONG(&value, 0);
	ZEPHIR_INIT_VAR(&matches);
	array_init(&matches);
	ZEPHIR_OBSERVE_IF_UNDEF(&matches);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_array_keys(&_2, &byteUnits);
	zephir_fast_join_str(&_1, SL("|"), &_2);
	ZEPHIR_INIT_VAR(&_3);
	ZEPHIR_CONCAT_SVS(&_3, "/^([0-9]+(?:\\.[0-9]+)?)(", &_1, ")?/Di");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_preg_match(&_0, &_3, &size_zv, &matches, 0, NULL, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_array_isset_value_long(&matches, 2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 == _4) {
		zephir_memory_observe(&_5$$3);
		zephir_array_fetch_long(&_5$$3, &matches, 2, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 247);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&unit);
		zephir_fast_strtoupper(&unit, &_5$$3);
	}
	_6 = zephir_array_isset_value_long(&matches, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 == _6) {
		ZEPHIR_OBS_NVAR(&value);
		zephir_array_fetch_long(&value, &matches, 1, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 252);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_FUNCTION(&_7, "floatval", NULL, 21, &value);
	zephir_check_call_status();
	zephir_memory_observe(&_8);
	zephir_array_fetch(&_8, &byteUnits, &unit, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 255);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_9, 2);
	ZEPHIR_CALL_FUNCTION(&_10, "pow", NULL, 22, &_9, &_8);
	zephir_check_call_status();
	mul_function(return_value, &_7, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Empty is empty
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getMessageFileEmpty)
{

	RETURN_MEMBER_TYPED(getThis(), "messageFileEmpty", IS_STRING);
}

/**
 * File exceeds the file size set in PHP configuration
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getMessageIniSize)
{

	RETURN_MEMBER_TYPED(getThis(), "messageIniSize", IS_STRING);
}

/**
 * File is not valid
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getMessageValid)
{

	RETURN_MEMBER_TYPED(getThis(), "messageValid", IS_STRING);
}

/**
 * Check on empty
 *
 * @throws Validation\Exception
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, isAllowEmpty)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, value, _4;

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[0], &field_zv);
	zephir_check_call_status();
	_0 = 1 == ZEPHIR_IS_EMPTY(&value);
	if (!(_0)) {
		_1 = (Z_TYPE_P(&value) == IS_ARRAY);
		if (_1) {
			_2 = zephir_array_isset_value_key(&value, ZEPHIR_INTERNED(_zephir_interned[0], "error"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_1 = 1 == _2;
		}
		_3 = _1;
		if (_3) {
			zephir_memory_observe(&_4);
			zephir_array_fetch_key(&_4, &value, ZEPHIR_INTERNED(_zephir_interned[0], "error"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 296);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_3 = ZEPHIR_IS_LONG_IDENTICAL(&_4, 4);
		}
		_0 = _3;
	}
	RETURN_MM_BOOL(_0);
}

/**
 * Empty is empty
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, setMessageFileEmpty)
{
	zval message_zv;
	zend_string *message = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&message_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(message)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&message_zv, message);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "messageFileEmpty"), 50, &message_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * File exceeds the file size set in PHP configuration
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, setMessageIniSize)
{
	zval message_zv;
	zend_string *message = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&message_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(message)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&message_zv, message);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "messageIniSize"), 51, &message_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * File is not valid
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, setMessageValid)
{
	zval message_zv;
	zend_string *message = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&message_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(message)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&message_zv, message);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "messageValid"), 52, &message_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Appends the "file is not valid" message for the field
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, appendMessageValid)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *field = NULL;
	zval *validation, validation_sub, field_zv, label, replacePairs, _0, _1, _2, _3, _4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&label);
	ZVAL_UNDEF(&replacePairs);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_STR(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	validation = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	ZEPHIR_CALL_METHOD_CACHED(&label, this_ptr, "prepareLabel", &_zephir_call_cache[0], validation, &field_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&replacePairs);
	zephir_create_array(&replacePairs, 1, 0);
	zephir_array_update_key(&replacePairs, ZEPHIR_INTERNED(_zephir_interned[0], ":field"), &label, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validation, "appendMessage", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_messages_message_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getMessageValid", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_2, "strtr", NULL, 1, &_1, &replacePairs);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_get_class(&_3, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "prepareCode", &_zephir_call_cache[3], &field_zv);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[4], &_2, &field_zv, &_3, &_4);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, validation, "appendMessage", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Checks if a file has been uploaded; Internal check that can be
 * overridden in a subclass if you do not want to check uploaded files
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, checkIsUploadedFile)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_RETURN_CALL_FUNCTION("is_uploaded_file", NULL, 23, &name_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the option value ("WIDTHxHEIGHT") of the field, the width and
 * the height
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getDimensionsOption)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *name = NULL;
	zval *field, field_sub, name_zv, option, parts, _1, _0$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&field_sub);
	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&option);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_ZVAL(field)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	field = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_CALL_METHOD_CACHED(&option, this_ptr, "getOption", &_zephir_call_cache[0], &name_zv);
	zephir_check_call_status();
	if (Z_TYPE_P(&option) == IS_ARRAY) {
		zephir_memory_observe(&_0$$3);
		zephir_array_fetch(&_0$$3, &option, field, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 367);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&option, &_0$$3);
	}
	ZEPHIR_INIT_VAR(&parts);
	zephir_fast_explode_str(&parts, SL("x"), &option, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_fast_append(return_value, &option);
	zephir_memory_observe(&_1);
	zephir_array_fetch_long(&_1, &parts, 0, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 372);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	ZEPHIR_OBS_NVAR(&_1);
	zephir_array_fetch_long(&_1, &parts, 1, PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 372);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_fast_append(return_value, &_1);
	RETURN_MM();
}

/**
 * Returns the size of the uploaded image, or false if the upload is not
 * valid or the file is not an image. If the file is not an image, appends
 * the "file is not valid" message.
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File_AbstractFile, getUploadedImageSize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validation, validation_sub, *field, field_sub, size, value, _0, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validation_sub);
	ZVAL_UNDEF(&field_sub);
	ZVAL_UNDEF(&size);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(validation, phalcon_filter_validation_ce)
		Z_PARAM_ZVAL(field)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 2, 0, &validation, &field);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "checkUpload", &_zephir_call_cache[0], validation, field);
	zephir_check_call_status();
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_0)) {
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&value, validation, "getValue", &_zephir_call_cache[1], field);
	zephir_check_call_status();
	zephir_memory_observe(&_1);
	zephir_array_fetch_key(&_1, &value, ZEPHIR_INTERNED(_zephir_interned[0], "tmp_name"), PH_NOISY, "phalcon/Filter/Validation/Validator/File/AbstractFile.zep", 391);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(&size, "getimagesize", NULL, 24, &_1);
	zephir_check_call_status();
	if (ZEPHIR_IS_FALSE_IDENTICAL(&size)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessageValid", &_zephir_call_cache[2], validation, field);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&size);
}

