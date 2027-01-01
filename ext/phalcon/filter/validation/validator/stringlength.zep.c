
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
#include "kernel/iterator.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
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
 * Validates that a string has the specified maximum and minimum constraints
 * The test is passed if for a string's length L, min<=L<=max, i.e. L must
 * be at least min, and at most max.
 * Since Phalcon v4.0 this validator works like a container
 *
 * The "includedMinimum" and "includedMaximum" options are true by
 * default. Set an option to false to exclude that boundary. The two
 * options are independent of each other. The "included" option sets
 * the two boundaries together and has precedence.
 *
 * ```php
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\StringLength as StringLength;
 *
 * $validator = new Validation();
 *
 * $validation->add(
 *     "name_last",
 *     new StringLength(
 *         [
 *             "max"             => 50,
 *             "min"             => 2,
 *             "messageMaximum"  => "We don't like really long names",
 *             "messageMinimum"  => "We want more than just their initials",
 *             "includedMaximum" => true,
 *             "includedMinimum" => false,
 *         ]
 *     )
 * );
 *
 * $validation->add(
 *     [
 *         "name_last",
 *         "name_first",
 *     ],
 *     new StringLength(
 *         [
 *             "max" => [
 *                 "name_last"  => 50,
 *                 "name_first" => 40,
 *             ],
 *             "min" => [
 *                 "name_last"  => 2,
 *                 "name_first" => 4,
 *             ],
 *             "messageMaximum" => [
 *                 "name_last"  => "We don't like really long last names",
 *                 "name_first" => "We don't like really long first names",
 *             ],
 *             "messageMinimum" => [
 *                 "name_last"  => "We don't like too short last names",
 *                 "name_first" => "We don't like too short first names",
 *             ],
 *             "includedMaximum" => [
 *                 "name_last"  => false,
 *                 "name_first" => true,
 *             ],
 *             "includedMinimum" => [
 *                 "name_last"  => false,
 *                 "name_first" => true,
 *             ]
 *         ]
 *     )
 * );
 * ```
 *
 * @phpstan-import-type filter_validator_options from FilterTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Filter_Validation_Validator_StringLength)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Filter\\Validation\\Validator, StringLength, phalcon, filter_validation_validator_stringlength, phalcon_filter_validation_abstractvalidatorcomposite_ce, phalcon_filter_validation_validator_stringlength_method_entry, 0);

	return SUCCESS;
}

/**
 * Constructor
 *
 * @phpstan-param filter_validator_options $options
 */
PHP_METHOD(Phalcon_Filter_Validation_Validator_StringLength, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zephir_foreach_cursor _6;
	HashPosition _3;
	zend_bool hasIncluded, hasMessage, _0, _1, _23$$5, _26$$5, _11$$6, _12$$6, _13$$6, _14$$6, _17$$9, _18$$9, _19$$9, _20$$9;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_9 = NULL;
	zval *options_param = NULL, includedMaximum, includedMinimum, key, messageMaximum, messageMinimum, value, included, message, validator, _2, *_4, _5, _7$$5, _8$$5, _10$$5, _15$$6, _21$$9, _24$$13, _25$$13, _27$$14, _28$$14;
	zval options, _16$$6, _22$$9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_22$$9);
	ZVAL_UNDEF(&includedMaximum);
	ZVAL_UNDEF(&includedMinimum);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&messageMaximum);
	ZVAL_UNDEF(&messageMinimum);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&included);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&validator);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&_21$$9);
	ZVAL_UNDEF(&_24$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_28$$14);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	zephir_fetch_params(1, 0, 1, &options_param);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	hasIncluded = 0;
	hasMessage = 0;
	ZEPHIR_INIT_VAR(&included);
	ZVAL_NULL(&included);
	ZEPHIR_INIT_VAR(&message);
	ZVAL_NULL(&message);
	ZEPHIR_INIT_VAR(&validator);
	ZVAL_NULL(&validator);
	_0 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "included"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	hasIncluded = _0;
	_1 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "message"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	hasMessage = _1;
	if (hasIncluded) {
		ZEPHIR_OBS_NVAR(&included);
		zephir_array_fetch_key(&included, &options, ZEPHIR_INTERNED(_zephir_interned[0], "included"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 112);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (hasMessage) {
		ZEPHIR_OBS_NVAR(&message);
		zephir_array_fetch_key(&message, &options, ZEPHIR_INTERNED(_zephir_interned[1], "message"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 116);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &options, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_6, 0, &_5);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _4);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_5);
			ZEPHIR_INIT_NVAR(&_7$$5);
			ZVAL_STRING(&_7$$5, "min");
			ZEPHIR_CALL_FUNCTION(&_8$$5, "strcasecmp", &_9, 34, &key, &_7$$5);
			zephir_check_call_status();
			if (ZEPHIR_IS_LONG_IDENTICAL(&_8$$5, 0)) {
				ZEPHIR_CPY_WRT(&messageMinimum, &message);
				_11$$6 = !hasMessage;
				if (_11$$6) {
					_12$$6 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[2], "messageMinimum"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_11$$6 = _12$$6;
				}
				if (_11$$6) {
					ZEPHIR_OBS_NVAR(&messageMinimum);
					zephir_array_fetch_key(&messageMinimum, &options, ZEPHIR_INTERNED(_zephir_interned[2], "messageMinimum"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 126);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_CPY_WRT(&includedMinimum, &included);
				_13$$6 = !hasIncluded;
				if (_13$$6) {
					_14$$6 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[3], "includedMinimum"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_13$$6 = _14$$6;
				}
				if (_13$$6) {
					ZEPHIR_OBS_NVAR(&includedMinimum);
					zephir_array_fetch_key(&includedMinimum, &options, ZEPHIR_INTERNED(_zephir_interned[3], "includedMinimum"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 133);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_INIT_NVAR(&_15$$6);
				object_init_ex(&_15$$6, phalcon_filter_validation_validator_stringlength_min_ce);
				zephir_constructor_start(&_15$$6);
				ZEPHIR_INIT_NVAR(&_16$$6);
				zephir_create_array(&_16$$6, 3, 0);
				zephir_array_update_key(&_16$$6, ZEPHIR_INTERNED(_zephir_interned[4], "min"), &value, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_16$$6, ZEPHIR_INTERNED(_zephir_interned[1], "message"), &messageMinimum, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_16$$6, ZEPHIR_INTERNED(_zephir_interned[0], "included"), &includedMinimum, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$6, "__construct", &_zephir_call_cache[0], &_16$$6);
				zephir_check_call_status();
				zephir_constructor_finish(&_15$$6);
				ZEPHIR_CPY_WRT(&validator, &_15$$6);
				ZEPHIR_INIT_NVAR(&_15$$6);
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[4], "min"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "message"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[2], "messageMinimum"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "included"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[3], "includedMinimum"), PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_7$$5);
				ZVAL_STRING(&_7$$5, "max");
				ZEPHIR_CALL_FUNCTION(&_10$$5, "strcasecmp", &_9, 34, &key, &_7$$5);
				zephir_check_call_status();
				if (ZEPHIR_IS_LONG_IDENTICAL(&_10$$5, 0)) {
					ZEPHIR_CPY_WRT(&messageMaximum, &message);
					_17$$9 = !hasMessage;
					if (_17$$9) {
						_18$$9 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[5], "messageMaximum"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_17$$9 = _18$$9;
					}
					if (_17$$9) {
						ZEPHIR_OBS_NVAR(&messageMaximum);
						zephir_array_fetch_key(&messageMaximum, &options, ZEPHIR_INTERNED(_zephir_interned[5], "messageMaximum"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 154);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					ZEPHIR_CPY_WRT(&includedMaximum, &included);
					_19$$9 = !hasIncluded;
					if (_19$$9) {
						_20$$9 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[6], "includedMaximum"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_19$$9 = _20$$9;
					}
					if (_19$$9) {
						ZEPHIR_OBS_NVAR(&includedMaximum);
						zephir_array_fetch_key(&includedMaximum, &options, ZEPHIR_INTERNED(_zephir_interned[6], "includedMaximum"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 161);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					ZEPHIR_INIT_NVAR(&_21$$9);
					object_init_ex(&_21$$9, phalcon_filter_validation_validator_stringlength_max_ce);
					zephir_constructor_start(&_21$$9);
					ZEPHIR_INIT_NVAR(&_22$$9);
					zephir_create_array(&_22$$9, 3, 0);
					zephir_array_update_key(&_22$$9, ZEPHIR_INTERNED(_zephir_interned[7], "max"), &value, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_22$$9, ZEPHIR_INTERNED(_zephir_interned[1], "message"), &messageMaximum, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_22$$9, ZEPHIR_INTERNED(_zephir_interned[0], "included"), &includedMaximum, PH_COPY | PH_SEPARATE);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$9, "__construct", &_zephir_call_cache[1], &_22$$9);
					zephir_check_call_status();
					zephir_constructor_finish(&_21$$9);
					ZEPHIR_CPY_WRT(&validator, &_21$$9);
					ZEPHIR_INIT_NVAR(&_21$$9);
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[7], "max"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "message"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[5], "messageMaximum"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "included"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_unset_key(&options, ZEPHIR_INTERNED(_zephir_interned[6], "includedMaximum"), PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					continue;
				}
			}
			_23$$5 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[8], "code"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_23$$5) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&validator, "setOption", &_zephir_call_cache[2]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_24$$13);
				zephir_array_fetch_key(&_24$$13, &options, ZEPHIR_INTERNED(_zephir_interned[8], "code"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 182);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_25$$13);
				ZVAL_STRING(&_25$$13, "code");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setOption", &_zephir_call_cache[2], &_25$$13, &_24$$13);
				zephir_check_call_status();
			}
			_26$$5 = zephir_array_isset_value_key(&options, ZEPHIR_INTERNED(_zephir_interned[9], "label"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_26$$5) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&validator, "setOption", &_zephir_call_cache[3]);
				zephir_check_call_status();
				ZEPHIR_OBS_NVAR(&_27$$14);
				zephir_array_fetch_key(&_27$$14, &options, ZEPHIR_INTERNED(_zephir_interned[9], "label"), PH_NOISY, "phalcon/Filter/Validation/Validator/StringLength.zep", 186);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_28$$14);
				ZVAL_STRING(&_28$$14, "label");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &validator, "setOption", &_zephir_call_cache[3], &_28$$14, &_27$$14);
				zephir_check_call_status();
			}
			zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "validators"), 788, &validator);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_filter_validation_validator_stringlength_ce, getThis(), "__construct", &_zephir_call_cache[4], &options);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

