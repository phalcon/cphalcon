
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
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"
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
 * Checks if a value has a correct file
 *
 * ```php
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\File as FileValidator;
 *
 * $validator = new Validation();
 *
 * $validator->add(
 *     "file",
 *     new FileValidator(
 *         [
 *             "maxSize"              => "2M",
 *             "messageSize"          => ":field exceeds the max file size (:size)",
 *             "allowedTypes"         => [
 *                 "image/jpeg",
 *                 "image/png",
 *             ],
 *             "messageType"          => "Allowed file types are :types",
 *             "maxResolution"        => "800x600",
 *             "messageMaxResolution" => "Max resolution of :field is :resolution",
 *             "messageFileEmpty"     => "File is empty",
 *             "messageIniSize"       => "Ini size is not valid",
 *             "messageValid"         => "File is not valid",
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
 *             "allowedTypes" => [
 *                 "file"        => [
 *                     "image/jpeg",
 *                     "image/png",
 *                 ],
 *                 "anotherFile" => [
 *                     "image/gif",
 *                     "image/bmp",
 *                 ],
 *             ],
 *             "messageType" => [
 *                 "file"        => "Allowed file types are image/jpeg and image/png",
 *                 "anotherFile" => "Allowed file types are image/gif and image/bmp",
 *             ],
 *             "maxResolution" => [
 *                 "file"        => "800x600",
 *                 "anotherFile" => "1024x768",
 *             ],
 *             "messageMaxResolution" => [
 *                 "file"        => "Max resolution of file is 800x600",
 *                 "anotherFile" => "Max resolution of file is 1024x768",
 *             ],
 *         ]
 *     )
 * );
 * ```
 *
 * @phpstan-import-type filter_validator_options from FilterTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_Validator_File)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation\\Validator, File, phalcon, filter_validation_validator_file, phalcon_filter_validation_abstractvalidatorcomposite_ce, phalcon_filter_validation_validator_file_method_entry, 0);

	return SUCCESS;
}

/**
 * Constructor
 *
 * @phpstan-param filter_validator_options $options
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zephir_foreach_cursor _13;
	HashPosition _10;
	zend_bool allowWildcards, _0, _2, _4, _6, _41$$7, _44$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_16 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *options_param = NULL, key, value, included, message, messageFileEmpty, messageIniSize, messageValid, validator, _9, *_11, _12, _1$$3, _3$$4, _5$$5, _7$$6, _8$$6, _14$$7, _15$$7, _17$$7, _18$$7, _19$$7, _20$$7, _21$$7, _22$$7, _23$$7, _24$$8, _26$$9, _28$$10, _30$$11, _32$$11, _33$$12, _35$$13, _37$$14, _39$$15, _42$$20, _43$$20, _45$$21, _46$$21;
	zval options, _25$$8, _27$$9, _29$$10, _31$$11, _34$$12, _36$$13, _38$$14, _40$$15;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_25$$8);
	ZVAL_UNDEF(&_27$$9);
	ZVAL_UNDEF(&_29$$10);
	ZVAL_UNDEF(&_31$$11);
	ZVAL_UNDEF(&_34$$12);
	ZVAL_UNDEF(&_36$$13);
	ZVAL_UNDEF(&_38$$14);
	ZVAL_UNDEF(&_40$$15);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&included);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&messageFileEmpty);
	ZVAL_UNDEF(&messageIniSize);
	ZVAL_UNDEF(&messageValid);
	ZVAL_UNDEF(&validator);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_17$$7);
	ZVAL_UNDEF(&_18$$7);
	ZVAL_UNDEF(&_19$$7);
	ZVAL_UNDEF(&_20$$7);
	ZVAL_UNDEF(&_21$$7);
	ZVAL_UNDEF(&_22$$7);
	ZVAL_UNDEF(&_23$$7);
	ZVAL_UNDEF(&_24$$8);
	ZVAL_UNDEF(&_26$$9);
	ZVAL_UNDEF(&_28$$10);
	ZVAL_UNDEF(&_30$$11);
	ZVAL_UNDEF(&_32$$11);
	ZVAL_UNDEF(&_33$$12);
	ZVAL_UNDEF(&_35$$13);
	ZVAL_UNDEF(&_37$$14);
	ZVAL_UNDEF(&_39$$15);
	ZVAL_UNDEF(&_42$$20);
	ZVAL_UNDEF(&_43$$20);
	ZVAL_UNDEF(&_45$$21);
	ZVAL_UNDEF(&_46$$21);
	ZEND_TLS zend_string *_zephir_interned[33];
	ZEND_TLS zephir_method_cache _zephir_call_cache[30];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	zephir_fetch_params(1, 0, 1, &options_param);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	allowWildcards = 0;
	ZEPHIR_INIT_VAR(&included);
	ZVAL_NULL(&included);
	ZEPHIR_INIT_VAR(&message);
	ZVAL_NULL(&message);
	ZEPHIR_INIT_VAR(&messageFileEmpty);
	ZVAL_NULL(&messageFileEmpty);
	ZEPHIR_INIT_VAR(&messageIniSize);
	ZVAL_NULL(&messageIniSize);
	ZEPHIR_INIT_VAR(&messageValid);
	ZVAL_NULL(&messageValid);
	ZEPHIR_INIT_VAR(&validator);
	ZVAL_NULL(&validator);
	_0 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "messageFileEmpty"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "messageFileEmpty");
		ZEPHIR_CALL_METHOD_CACHED(&messageFileEmpty, this_ptr, "getArrVal", &_zephir_call_cache[0], &options, &_1$$3);
		zephir_check_call_status();
		zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "messageFileEmpty"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_2 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "messageIniSize"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_INIT_VAR(&_3$$4);
		ZVAL_STRING(&_3$$4, "messageIniSize");
		ZEPHIR_CALL_METHOD_CACHED(&messageIniSize, this_ptr, "getArrVal", &_zephir_call_cache[1], &options, &_3$$4);
		zephir_check_call_status();
		zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "messageIniSize"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_4 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[2], "messageValid"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		ZEPHIR_INIT_VAR(&_5$$5);
		ZVAL_STRING(&_5$$5, "messageValid");
		ZEPHIR_CALL_METHOD_CACHED(&messageValid, this_ptr, "getArrVal", &_zephir_call_cache[2], &options, &_5$$5);
		zephir_check_call_status();
		zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[2], "messageValid"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_6 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[3], "allowWildcards"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		ZEPHIR_INIT_VAR(&_8$$6);
		ZVAL_STRING(&_8$$6, "allowWildcards");
		ZEPHIR_CALL_METHOD_CACHED(&_7$$6, this_ptr, "getArrVal", &_zephir_call_cache[3], &options, &_8$$6);
		zephir_check_call_status();
		allowWildcards = zephir_get_boolval(&_7$$6);
		zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[3], "allowWildcards"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_9);
	_10 = zephir_foreach_init(&_9, &options, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_13 = zephir_foreach_cursor_at(&_9, _10, 0);
	while (1) {
		_11 = zephir_foreach_next(&_9, &_13, 0, &_12);
		if (!_11) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _11);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_12);
			ZEPHIR_INIT_NVAR(&_14$$7);
			ZVAL_STRING(&_14$$7, "minSize");
			ZEPHIR_CALL_FUNCTION(&_15$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
			zephir_check_call_status();
			if (ZEPHIR_IS_LONG_IDENTICAL(&_15$$7, 0)) {
				ZEPHIR_INIT_NVAR(&_24$$8);
				ZVAL_STRING(&_24$$8, "messageMinSize");
				ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[4], &options, &_24$$8);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_24$$8);
				ZVAL_STRING(&_24$$8, "includedMinSize");
				ZEPHIR_CALL_METHOD_CACHED(&included, this_ptr, "getArrVal", &_zephir_call_cache[5], &options, &_24$$8);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_24$$8);
				object_init_ex(&_24$$8, phalcon_filter_validation_validator_file_size_min_ce);
				zephir_constructor_start(&_24$$8);
				ZEPHIR_INIT_NVAR(&_25$$8);
				zephir_create_array(&_25$$8, 3, 0);
				zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &value, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[6], "included"), &included, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_24$$8, "__construct", &_zephir_call_cache[6], &_25$$8);
				zephir_check_call_status();
				zephir_constructor_finish(&_24$$8);
				ZEPHIR_CPY_WRT(&validator, &_24$$8);
				ZEPHIR_INIT_NVAR(&_24$$8);
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[7], "minSize"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[8], "messageMinSize"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[9], "includedMinSize"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_14$$7);
				ZVAL_STRING(&_14$$7, "maxSize");
				ZEPHIR_CALL_FUNCTION(&_17$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
				zephir_check_call_status();
				if (ZEPHIR_IS_LONG_IDENTICAL(&_17$$7, 0)) {
					ZEPHIR_INIT_NVAR(&_26$$9);
					ZVAL_STRING(&_26$$9, "messageSize");
					ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[7], &options, &_26$$9);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_26$$9);
					ZVAL_STRING(&_26$$9, "includedSize");
					ZEPHIR_CALL_METHOD_CACHED(&included, this_ptr, "getArrVal", &_zephir_call_cache[8], &options, &_26$$9);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_26$$9);
					object_init_ex(&_26$$9, phalcon_filter_validation_validator_file_size_max_ce);
					zephir_constructor_start(&_26$$9);
					ZEPHIR_INIT_NVAR(&_27$$9);
					zephir_create_array(&_27$$9, 3, 0);
					zephir_array_update_key(&_27$$9, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &value, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_27$$9, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_27$$9, ZEPHIR_INTERNED(_zephir_interned[6], "included"), &included, PH_COPY | PH_SEPARATE);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_26$$9, "__construct", &_zephir_call_cache[9], &_27$$9);
					zephir_check_call_status();
					zephir_constructor_finish(&_26$$9);
					ZEPHIR_CPY_WRT(&validator, &_26$$9);
					ZEPHIR_INIT_NVAR(&_26$$9);
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[10], "maxSize"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[11], "messageSize"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[12], "includedSize"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_14$$7);
					ZVAL_STRING(&_14$$7, "equalSize");
					ZEPHIR_CALL_FUNCTION(&_18$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
					zephir_check_call_status();
					if (ZEPHIR_IS_LONG_IDENTICAL(&_18$$7, 0)) {
						ZEPHIR_INIT_NVAR(&_28$$10);
						ZVAL_STRING(&_28$$10, "messageEqualSize");
						ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[10], &options, &_28$$10);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_28$$10);
						object_init_ex(&_28$$10, phalcon_filter_validation_validator_file_size_equal_ce);
						zephir_constructor_start(&_28$$10);
						ZEPHIR_INIT_NVAR(&_29$$10);
						zephir_create_array(&_29$$10, 2, 0);
						zephir_array_update_key(&_29$$10, ZEPHIR_INTERNED(_zephir_interned[4], "size"), &value, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_29$$10, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_28$$10, "__construct", &_zephir_call_cache[11], &_29$$10);
						zephir_check_call_status();
						zephir_constructor_finish(&_28$$10);
						ZEPHIR_CPY_WRT(&validator, &_28$$10);
						ZEPHIR_INIT_NVAR(&_28$$10);
						zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[13], "equalSize"), PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[14], "messageEqualSize"), PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_INIT_NVAR(&_14$$7);
						ZVAL_STRING(&_14$$7, "allowedTypes");
						ZEPHIR_CALL_FUNCTION(&_19$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
						zephir_check_call_status();
						if (ZEPHIR_IS_LONG_IDENTICAL(&_19$$7, 0)) {
							ZEPHIR_INIT_NVAR(&_30$$11);
							ZVAL_STRING(&_30$$11, "messageType");
							ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[12], &options, &_30$$11);
							zephir_check_call_status();
							ZEPHIR_INIT_NVAR(&_30$$11);
							object_init_ex(&_30$$11, phalcon_filter_validation_validator_file_mimetype_ce);
							zephir_constructor_start(&_30$$11);
							ZEPHIR_INIT_NVAR(&_31$$11);
							zephir_create_array(&_31$$11, 3, 0);
							zephir_array_update_key(&_31$$11, ZEPHIR_INTERNED(_zephir_interned[15], "types"), &value, PH_COPY | PH_SEPARATE);
							zephir_array_update_key(&_31$$11, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
							ZEPHIR_INIT_NVAR(&_32$$11);
							ZVAL_BOOL(&_32$$11, allowWildcards);
							zephir_array_update_key(&_31$$11, ZEPHIR_INTERNED(_zephir_interned[3], "allowWildcards"), &_32$$11, PH_COPY | PH_SEPARATE);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_30$$11, "__construct", &_zephir_call_cache[13], &_31$$11);
							zephir_check_call_status();
							zephir_constructor_finish(&_30$$11);
							ZEPHIR_CPY_WRT(&validator, &_30$$11);
							ZEPHIR_INIT_NVAR(&_30$$11);
							zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[16], "allowedTypes"), PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[17], "messageType"), PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							ZEPHIR_INIT_NVAR(&_14$$7);
							ZVAL_STRING(&_14$$7, "maxResolution");
							ZEPHIR_CALL_FUNCTION(&_20$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
							zephir_check_call_status();
							if (ZEPHIR_IS_LONG_IDENTICAL(&_20$$7, 0)) {
								ZEPHIR_INIT_NVAR(&_33$$12);
								ZVAL_STRING(&_33$$12, "messageMaxResolution");
								ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[14], &options, &_33$$12);
								zephir_check_call_status();
								ZEPHIR_INIT_NVAR(&_33$$12);
								ZVAL_STRING(&_33$$12, "includedMaxResolution");
								ZEPHIR_CALL_METHOD_CACHED(&included, this_ptr, "getArrVal", &_zephir_call_cache[15], &options, &_33$$12);
								zephir_check_call_status();
								ZEPHIR_INIT_NVAR(&_33$$12);
								object_init_ex(&_33$$12, phalcon_filter_validation_validator_file_resolution_max_ce);
								zephir_constructor_start(&_33$$12);
								ZEPHIR_INIT_NVAR(&_34$$12);
								zephir_create_array(&_34$$12, 3, 0);
								zephir_array_update_key(&_34$$12, ZEPHIR_INTERNED(_zephir_interned[18], "resolution"), &value, PH_COPY | PH_SEPARATE);
								zephir_array_update_key(&_34$$12, ZEPHIR_INTERNED(_zephir_interned[6], "included"), &included, PH_COPY | PH_SEPARATE);
								zephir_array_update_key(&_34$$12, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
								ZEPHIR_CALL_METHOD_CACHED(NULL, &_33$$12, "__construct", &_zephir_call_cache[16], &_34$$12);
								zephir_check_call_status();
								zephir_constructor_finish(&_33$$12);
								ZEPHIR_CPY_WRT(&validator, &_33$$12);
								ZEPHIR_INIT_NVAR(&_33$$12);
								zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[19], "maxResolution"), PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[20], "includedMaxResolution"), PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[21], "messageMaxResolution"), PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								ZEPHIR_INIT_NVAR(&_14$$7);
								ZVAL_STRING(&_14$$7, "minResolution");
								ZEPHIR_CALL_FUNCTION(&_21$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
								zephir_check_call_status();
								if (ZEPHIR_IS_LONG_IDENTICAL(&_21$$7, 0)) {
									ZEPHIR_INIT_NVAR(&_35$$13);
									ZVAL_STRING(&_35$$13, "messageMinResolution");
									ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[17], &options, &_35$$13);
									zephir_check_call_status();
									ZEPHIR_INIT_NVAR(&_35$$13);
									ZVAL_STRING(&_35$$13, "includedMinResolution");
									ZEPHIR_CALL_METHOD_CACHED(&included, this_ptr, "getArrVal", &_zephir_call_cache[18], &options, &_35$$13);
									zephir_check_call_status();
									ZEPHIR_INIT_NVAR(&_35$$13);
									object_init_ex(&_35$$13, phalcon_filter_validation_validator_file_resolution_min_ce);
									zephir_constructor_start(&_35$$13);
									ZEPHIR_INIT_NVAR(&_36$$13);
									zephir_create_array(&_36$$13, 3, 0);
									zephir_array_update_key(&_36$$13, ZEPHIR_INTERNED(_zephir_interned[18], "resolution"), &value, PH_COPY | PH_SEPARATE);
									zephir_array_update_key(&_36$$13, ZEPHIR_INTERNED(_zephir_interned[6], "included"), &included, PH_COPY | PH_SEPARATE);
									zephir_array_update_key(&_36$$13, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
									ZEPHIR_CALL_METHOD_CACHED(NULL, &_35$$13, "__construct", &_zephir_call_cache[19], &_36$$13);
									zephir_check_call_status();
									zephir_constructor_finish(&_35$$13);
									ZEPHIR_CPY_WRT(&validator, &_35$$13);
									ZEPHIR_INIT_NVAR(&_35$$13);
									zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[22], "minResolution"), PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[23], "includedMinResolution"), PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[24], "messageMinResolution"), PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									ZEPHIR_INIT_NVAR(&_14$$7);
									ZVAL_STRING(&_14$$7, "equalResolution");
									ZEPHIR_CALL_FUNCTION(&_22$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
									zephir_check_call_status();
									if (ZEPHIR_IS_LONG_IDENTICAL(&_22$$7, 0)) {
										ZEPHIR_INIT_NVAR(&_37$$14);
										ZVAL_STRING(&_37$$14, "messageEqualResolution");
										ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[20], &options, &_37$$14);
										zephir_check_call_status();
										ZEPHIR_INIT_NVAR(&_37$$14);
										object_init_ex(&_37$$14, phalcon_filter_validation_validator_file_resolution_equal_ce);
										zephir_constructor_start(&_37$$14);
										ZEPHIR_INIT_NVAR(&_38$$14);
										zephir_create_array(&_38$$14, 2, 0);
										zephir_array_update_key(&_38$$14, ZEPHIR_INTERNED(_zephir_interned[18], "resolution"), &value, PH_COPY | PH_SEPARATE);
										zephir_array_update_key(&_38$$14, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
										ZEPHIR_CALL_METHOD_CACHED(NULL, &_37$$14, "__construct", &_zephir_call_cache[21], &_38$$14);
										zephir_check_call_status();
										zephir_constructor_finish(&_37$$14);
										ZEPHIR_CPY_WRT(&validator, &_37$$14);
										ZEPHIR_INIT_NVAR(&_37$$14);
										zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[25], "equalResolution"), PH_SEPARATE);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[26], "messageEqualResolution"), PH_SEPARATE);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									} else {
										ZEPHIR_INIT_NVAR(&_14$$7);
										ZVAL_STRING(&_14$$7, "aspectRatio");
										ZEPHIR_CALL_FUNCTION(&_23$$7, "strcasecmp", &_16, 35, &key, &_14$$7);
										zephir_check_call_status();
										if (ZEPHIR_IS_LONG_IDENTICAL(&_23$$7, 0)) {
											ZEPHIR_INIT_NVAR(&_39$$15);
											ZVAL_STRING(&_39$$15, "messageAspectRatio");
											ZEPHIR_CALL_METHOD_CACHED(&message, this_ptr, "getArrVal", &_zephir_call_cache[22], &options, &_39$$15);
											zephir_check_call_status();
											ZEPHIR_INIT_NVAR(&_39$$15);
											object_init_ex(&_39$$15, phalcon_filter_validation_validator_file_resolution_aspectratio_ce);
											zephir_constructor_start(&_39$$15);
											ZEPHIR_INIT_NVAR(&_40$$15);
											zephir_create_array(&_40$$15, 2, 0);
											zephir_array_update_key(&_40$$15, ZEPHIR_INTERNED(_zephir_interned[27], "ratio"), &value, PH_COPY | PH_SEPARATE);
											zephir_array_update_key(&_40$$15, ZEPHIR_INTERNED(_zephir_interned[5], "message"), &message, PH_COPY | PH_SEPARATE);
											ZEPHIR_CALL_METHOD_CACHED(NULL, &_39$$15, "__construct", &_zephir_call_cache[23], &_40$$15);
											zephir_check_call_status();
											zephir_constructor_finish(&_39$$15);
											ZEPHIR_CPY_WRT(&validator, &_39$$15);
											ZEPHIR_INIT_NVAR(&_39$$15);
											zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[28], "aspectRatio"), PH_SEPARATE);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[29], "messageAspectRatio"), PH_SEPARATE);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
										} else {
											continue;
										}
									}
								}
							}
						}
					}
				}
			}
			if (Z_TYPE_P(&messageFileEmpty) != IS_NULL) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setMessageFileEmpty", &_zephir_call_cache[24], &messageFileEmpty);
				zephir_check_call_status();
			}
			if (Z_TYPE_P(&messageIniSize) != IS_NULL) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setMessageIniSize", &_zephir_call_cache[25], &messageIniSize);
				zephir_check_call_status();
			}
			if (Z_TYPE_P(&messageValid) != IS_NULL) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setMessageValid", &_zephir_call_cache[26], &messageValid);
				zephir_check_call_status();
			}
			_41$$7 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[30], "code"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_41$$7) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&validator, "setOption", &_zephir_call_cache[27]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_42$$20);
				zephir_array_fetch_key(&_42$$20, &options, ZEPHIR_INTERNED(_zephir_interned[30], "code"), PH_NOISY, "phalcon/Filter/Validation/Validator/File.zep", 289);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_43$$20);
				ZVAL_STRING(&_43$$20, "code");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setOption", &_zephir_call_cache[27], &_43$$20, &_42$$20);
				zephir_check_call_status();
			}
			_44$$7 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[31], "label"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_44$$7) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&validator, "setOption", &_zephir_call_cache[28]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_45$$21);
				zephir_array_fetch_key(&_45$$21, &options, ZEPHIR_INTERNED(_zephir_interned[31], "label"), PH_NOISY, "phalcon/Filter/Validation/Validator/File.zep", 293);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_46$$21);
				ZVAL_STRING(&_46$$21, "label");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setOption", &_zephir_call_cache[28], &_46$$21, &_45$$21);
				zephir_check_call_status();
			}
			zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[32], "validators"), 789, &validator);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_filter_validation_validator_file_ce, getThis(), "__construct", &_zephir_call_cache[29], &options);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * @param array       $collection
 * @param mixed       $index
 * @param mixed|null  $defaultValue
 * @param string|null $cast
 *
 * @return mixed|null
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_File, getArrVal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *cast = NULL;
	zval *collection_param = NULL, *index, index_sub, *defaultValue = NULL, defaultValue_sub, cast_zv, __$null, value;
	zval collection;

	ZVAL_UNDEF(&collection);
	ZVAL_UNDEF(&index_sub);
	ZVAL_UNDEF(&defaultValue_sub);
	ZVAL_UNDEF(&cast_zv);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&value);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 4)
		ZEPHIR_Z_PARAM_ARRAY(collection, collection_param)
		Z_PARAM_ZVAL(index)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(defaultValue)
		Z_PARAM_STR_OR_NULL(cast)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	collection_param = ZEND_CALL_ARG(execute_data, 1);
	index = ZEND_CALL_ARG(execute_data, 2);
	if (ZEND_NUM_ARGS() > 2) {
		defaultValue = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&collection, collection_param);
	if (!defaultValue) {
		defaultValue = &defaultValue_sub;
		defaultValue = &__$null;
	}
	if (!cast) {
		ZVAL_NULL(&cast_zv);
	} else {
		zephir_memory_observe(&cast_zv);
	ZVAL_STR_COPY(&cast_zv, cast);
	}
	ZEPHIR_CPY_WRT(&value, defaultValue);
	_0 = zephir_array_isset_value(&collection, index);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 == _0) {
		ZEPHIR_OBS_NVAR(&value);
		zephir_array_fetch(&value, &collection, index, PH_NOISY, "phalcon/Traits/Support/Helper/Arr/GetTrait.zep", 38);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!(ZEPHIR_IS_EMPTY(&cast_zv))) {
		ZEPHIR_OBSERVE_IF_UNDEF(&value);
		ZEPHIR_MAKE_REF(&value);
		ZEPHIR_CALL_FUNCTION(NULL, "settype", NULL, 10, &value, &cast_zv);
		ZEPHIR_UNREF(&value);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&value);
}

