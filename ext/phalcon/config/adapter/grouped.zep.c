
#ifdef HAVE_CONFIG_H
#include "../../../ext_config.h"
#endif

#include <php.h>
#include "../../../php_ext.h"
#include "../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"
#include "kernel/object.h"
#include "kernel/array.h"
#include "kernel/exception.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Reads multiple files (or arrays) and merges them all together.
 *
 * See `Phalcon\Config\ConfigFactory::load` To load Config Adapter class using 'adapter' option.
 *
 * ```php
 * use Phalcon\Config\Adapter\Grouped;
 *
 * $config = new Grouped(
 *     [
 *         "path/to/config.php",
 *         "path/to/config.dist.php",
 *     ]
 * );
 * ```
 *
 * ```php
 * use Phalcon\Config\Adapter\Grouped;
 *
 * $config = new Grouped(
 *     [
 *         "path/to/config.json",
 *         "path/to/config.dist.json",
 *     ],
 *     "json"
 * );
 * ```
 *
 * ```php
 * use Phalcon\Config\Adapter\Grouped;
 *
 * $config = new Grouped(
 *     [
 *         [
 *             "filePath" => "path/to/config.php",
 *             "adapter"  => "php",
 *         ],
 *         [
 *             "filePath" => "path/to/config.json",
 *             "adapter"  => "json",
 *         ],
 *         [
 *             "adapter"  => "array",
 *             "config"   => [
 *                 "property" => "value",
 *             ],
 *         ],
 *     ],
 * );
 * ```
 *
 * @phpstan-import-type config_grouped_entries from ConfigTypes
 * @phpstan-import-type config_options from ConfigTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Config_Adapter_Grouped)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Config\\Adapter, Grouped, phalcon, config_adapter_grouped, phalcon_config_config_ce, phalcon_config_adapter_grouped_method_entry, 0);

	return SUCCESS;
}

/**
 * Grouped constructor.
 *
 * @phpstan-param config_grouped_entries $arrayConfig
 *
 * @param ConfigFactory|null $factory Factory used to load file
 *                                    based fragments; a default
 *                                    one is created when not
 *                                    provided
 */
PHP_METHOD(Phalcon_Config_Adapter_Grouped, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zend_bool _6$$4, _7$$4, _13$$9;
	zephir_foreach_cursor _5;
	HashPosition _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *defaultAdapter = NULL;
	zval *arrayConfig_param = NULL, defaultAdapter_zv, *factory = NULL, factory_sub, __$null, configArray, configFactory, configInstance, configName, _0, _2, *_4, _1$$3, _11$$4, _12$$4, _8$$6, _10$$6, _9$$7, _15$$9, _16$$9, _14$$10, _17$$11;
	zval arrayConfig;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&arrayConfig);
	ZVAL_UNDEF(&defaultAdapter_zv);
	ZVAL_UNDEF(&factory_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&configArray);
	ZVAL_UNDEF(&configFactory);
	ZVAL_UNDEF(&configInstance);
	ZVAL_UNDEF(&configName);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_17$$11);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(arrayConfig, arrayConfig_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(defaultAdapter)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(factory, phalcon_config_configfactory_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	arrayConfig_param = ZEND_CALL_ARG(execute_data, 1);
	if (ZEND_NUM_ARGS() > 2) {
		factory = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_get_arrval(&arrayConfig, arrayConfig_param);
	if (!defaultAdapter) {
		defaultAdapter = ZEPHIR_INTERNED(_zephir_interned[4], "php");
		ZVAL_STR(&defaultAdapter_zv, defaultAdapter);
	} else {
		zephir_memory_observe(&defaultAdapter_zv);
	ZVAL_STR_COPY(&defaultAdapter_zv, defaultAdapter);
	}
	if (!factory) {
		factory = &factory_sub;
		factory = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_config_adapter_grouped_ce, getThis(), "__construct", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&configFactory, factory);
	if (Z_TYPE_P(&configFactory) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_config_configfactory_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		ZEPHIR_CPY_WRT(&configFactory, &_1$$3);
		ZEPHIR_INIT_NVAR(&_1$$3);
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &arrayConfig, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_2, _3, 0);
	while (1) {
		_4 = zephir_foreach_next(&_2, &_5, 0, NULL);
		if (!_4) {
			break;
		}
		ZEPHIR_INIT_NVAR(&configName);
		ZVAL_COPY_DEREF(&configName, _4);
			ZEPHIR_CPY_WRT(&configInstance, &configName);
			_6$$4 = Z_TYPE_P(&configName) == IS_OBJECT;
			if (_6$$4) {
				_6$$4 = zephir_instance_of_ev(&configName, phalcon_config_configinterface_ce);
			}
			if (_6$$4) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "merge", &_zephir_call_cache[2], &configInstance);
				zephir_check_call_status();
				continue;
			} else if (Z_TYPE_P(&configName) == IS_STRING) {
				ZEPHIR_INIT_NVAR(&_8$$6);
				ZVAL_STRING(&_8$$6, "");
				if (ZEPHIR_IS_IDENTICAL(&_8$$6, &defaultAdapter_zv)) {
					ZEPHIR_CALL_METHOD_CACHED(&_9$$7, &configFactory, "load", &_zephir_call_cache[3], &configName);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "merge", &_zephir_call_cache[4], &_9$$7);
					zephir_check_call_status();
					continue;
				}
				ZEPHIR_INIT_NVAR(&_10$$6);
				zephir_create_array(&_10$$6, 2, 0);
				zephir_array_update_key(&_10$$6, ZEPHIR_INTERNED(_zephir_interned[1], "filePath"), &configName, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_10$$6, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"), &defaultAdapter_zv, PH_COPY | PH_SEPARATE);
				ZEPHIR_CPY_WRT(&configInstance, &_10$$6);
			} else {
				_7$$4 = zephir_array_isset_value_key(&configInstance, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_7$$4)) {
					zephir_array_update_key(&configInstance, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"), &defaultAdapter_zv, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			ZEPHIR_OBS_NVAR(&_11$$4);
			zephir_array_fetch_key(&_11$$4, &configInstance, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"), PH_NOISY, "phalcon/Config/Adapter/Grouped.zep", 124);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_12$$4);
			ZVAL_STRING(&_12$$4, "array");
			if (ZEPHIR_IS_IDENTICAL(&_12$$4, &_11$$4)) {
				_13$$9 = zephir_array_isset_value_key(&configInstance, ZEPHIR_INTERNED(_zephir_interned[2], "config"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_13$$9)) {
					ZEPHIR_INIT_NVAR(&_14$$10);
					object_init_ex(&_14$$10, phalcon_config_exceptions_groupedadapterrequiresarray_ce);
					zephir_constructor_start(&_14$$10);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$10, "__construct", &_zephir_call_cache[5]);
					zephir_check_call_status();
					zephir_constructor_finish(&_14$$10);
					zephir_throw_exception_debug(&_14$$10, "phalcon/Config/Adapter/Grouped.zep", 126);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&configArray);
				zephir_array_fetch_key(&configArray, &configInstance, ZEPHIR_INTERNED(_zephir_interned[2], "config"), PH_NOISY, "phalcon/Config/Adapter/Grouped.zep", 129);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_15$$9);
				object_init_ex(&_15$$9, phalcon_config_config_ce);
				zephir_constructor_start(&_15$$9);
				zephir_read_property_cached(&_16$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "insensitive"), 540, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$9, "__construct", &_zephir_call_cache[6], &configArray, &_16$$9);
				zephir_check_call_status();
				zephir_constructor_finish(&_15$$9);
				ZEPHIR_CPY_WRT(&configInstance, &_15$$9);
				ZEPHIR_INIT_NVAR(&_15$$9);
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&_17$$11, &configFactory, "load", &_zephir_call_cache[7], &configInstance);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&configInstance, &_17$$11);
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "merge", &_zephir_call_cache[8], &configInstance);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

