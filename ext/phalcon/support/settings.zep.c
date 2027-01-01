
#ifdef HAVE_CONFIG_H
#include "../../ext_config.h"
#endif

#include <php.h>
#include "../../php_ext.h"
#include "../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/fcall.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Phalcon\Support\Settings
 *
 * Provides a PHP-userland layer for reading and overriding the Phalcon
 * extension's ini settings (orm.*, db.*, form.*).
 *
 * get() checks PHP-level overrides first, then falls back to globals_get()
 * which reads the value configured in php.ini / .htaccess / per-virtualhost.
 *
 * set() stores the value in the PHP-level overrides array only. It does NOT
 * call globals_set(), so the change is confined to this static state and never
 * modifies the underlying C struct. This prevents settings changed by one
 * project from leaking into another project sharing the same PHP worker process.
 *
 * NOTE: In non-ZTS (non-thread-safe) PHP builds, globals_get() reads from a
 * process-level C struct. Because set() does not write to that struct, any
 * value set via ini_set("phalcon.orm.*", ...) or globals_set() by other code
 * remains visible through get() as the fallback for keys that have no
 * PHP-level override. In ZTS builds each thread has its own copy of the struct.
 *
 * reset() clears only the keys that were previously set via set(), restoring
 * those keys to their globals_get() fallback values.
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Settings)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support, Settings, phalcon, support_settings, phalcon_support_settings_method_entry, 0);

	/**
	 * PHP-level overrides. Keys stored here take priority over globals_get().
	 *
	 * @var array
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_settings_ce, SL("overrides"), &_zc0, ZEND_ACC_PROTECTED|ZEND_ACC_STATIC, MAY_BE_ARRAY, NULL, 0);
	}

	return SUCCESS;
}

/**
 * Returns the value of a known setting.
 *
 * Resolution order:
 *   1. PHP-level override (set via Settings::set())
 *   2. globals_get() - the C-level value, honoring php.ini / .htaccess
 *   3. null - for unknown keys
 */
PHP_METHOD(Phalcon_Support_Settings, get)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval key_zv, localOverrides, _1$$3, _2$$25;
	zend_string *key = NULL;

	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&localOverrides);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$25);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	zephir_memory_observe(&localOverrides);
	zephir_read_static_property_cached(&localOverrides, phalcon_support_settings_ce, phalcon_support_settings_ce, SL("overrides"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_array_isset_value(&localOverrides, &key_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_memory_observe(&_1$$3);
		zephir_array_fetch(&_1$$3, &localOverrides, &key_zv, PH_NOISY, "phalcon/Support/Settings.zep", 61);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&_1$$3);
	}
	if (ZEPHIR_IS_STRING(&key_zv, "db.escape_identifiers")) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_STRING(&key_zv, "db.force_casting")) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_STRING(&key_zv, "form.bind_only_elements")) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_STRING(&key_zv, "form.strict_entity_property_check")) { goto zephir_switch_0_clause_3; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.cache_level")) { goto zephir_switch_0_clause_4; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.call_setters_on_hydration")) { goto zephir_switch_0_clause_5; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.case_insensitive_column_map")) { goto zephir_switch_0_clause_6; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.cast_last_insert_id_to_int")) { goto zephir_switch_0_clause_7; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.cast_on_hydrate")) { goto zephir_switch_0_clause_8; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.column_renaming")) { goto zephir_switch_0_clause_9; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.disable_assign_setters")) { goto zephir_switch_0_clause_10; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.dynamic_update")) { goto zephir_switch_0_clause_11; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.enable_implicit_joins")) { goto zephir_switch_0_clause_12; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.enable_literals")) { goto zephir_switch_0_clause_13; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.events")) { goto zephir_switch_0_clause_14; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.exception_on_failed_metadata_save")) { goto zephir_switch_0_clause_15; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.exception_on_failed_save")) { goto zephir_switch_0_clause_16; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.ignore_unknown_columns")) { goto zephir_switch_0_clause_17; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.late_state_binding")) { goto zephir_switch_0_clause_18; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.not_null_validations")) { goto zephir_switch_0_clause_19; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.resultset_empty_left_join_model")) { goto zephir_switch_0_clause_20; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.resultset_prefetch_records")) { goto zephir_switch_0_clause_21; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.unique_cache_id")) { goto zephir_switch_0_clause_22; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.update_snapshot_on_save")) { goto zephir_switch_0_clause_23; }
	if (ZEPHIR_IS_STRING(&key_zv, "orm.virtual_foreign_keys")) { goto zephir_switch_0_clause_24; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(db).escape_identifiers);
	zephir_switch_0_clause_1: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(db).force_casting);
	zephir_switch_0_clause_2: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(form).bind_only_elements);
	zephir_switch_0_clause_3: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(form).strict_entity_property_check);
	zephir_switch_0_clause_4: ;
		RETURN_MM_LONG(ZEPHIR_GLOBAL(orm).cache_level);
	zephir_switch_0_clause_5: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).call_setters_on_hydration);
	zephir_switch_0_clause_6: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).case_insensitive_column_map);
	zephir_switch_0_clause_7: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).cast_last_insert_id_to_int);
	zephir_switch_0_clause_8: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).cast_on_hydrate);
	zephir_switch_0_clause_9: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).column_renaming);
	zephir_switch_0_clause_10: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).disable_assign_setters);
	zephir_switch_0_clause_11: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).dynamic_update);
	zephir_switch_0_clause_12: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).enable_implicit_joins);
	zephir_switch_0_clause_13: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).enable_literals);
	zephir_switch_0_clause_14: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).events);
	zephir_switch_0_clause_15: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).exception_on_failed_metadata_save);
	zephir_switch_0_clause_16: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).exception_on_failed_save);
	zephir_switch_0_clause_17: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).ignore_unknown_columns);
	zephir_switch_0_clause_18: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).late_state_binding);
	zephir_switch_0_clause_19: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).not_null_validations);
	zephir_switch_0_clause_20: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).resultset_empty_left_join_model);
	zephir_switch_0_clause_21: ;
		ZEPHIR_INIT_VAR(&_2$$25);
		ZVAL_STRING(&_2$$25, ZEPHIR_GLOBAL(orm).resultset_prefetch_records);
		RETURN_MM_LONG(zephir_get_intval(&_2$$25));
	zephir_switch_0_clause_22: ;
		RETURN_MM_LONG(ZEPHIR_GLOBAL(orm).unique_cache_id);
	zephir_switch_0_clause_23: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).update_snapshot_on_save);
	zephir_switch_0_clause_24: ;
		RETURN_MM_BOOL(ZEPHIR_GLOBAL(orm).virtual_foreign_keys);
	zephir_switch_0_end: ;

	RETURN_MM_NULL();
}

/**
 * Overrides a setting at the PHP level.
 *
 * Does NOT call globals_set(), so the C-level struct is not modified and
 * no other project sharing this PHP process is affected.
 *
 * Unknown keys are silently ignored.
 */
PHP_METHOD(Phalcon_Support_Settings, set)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval key_zv, *value, value_sub, localOverrides, _0;
	zend_string *key = NULL;

	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&localOverrides);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(key)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	ZEPHIR_CALL_SELF_CACHED(&_0, "get", &_zephir_call_cache[0], &key_zv);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) == IS_NULL) {
		RETURN_MM_NULL();
	}
	zephir_memory_observe(&localOverrides);
	zephir_read_static_property_cached(&localOverrides, phalcon_support_settings_ce, phalcon_support_settings_ce, SL("overrides"), &_zephir_sprop_cache[0], PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_zval(&localOverrides, &key_zv, value, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_static_property_cached(phalcon_support_settings_ce, phalcon_support_settings_ce, SL("overrides"), &_zephir_sprop_cache[1], &localOverrides);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Clears all PHP-level overrides, restoring get() to return globals_get()
 * fallback values (as configured in php.ini or .htaccess).
 */
PHP_METHOD(Phalcon_Support_Settings, reset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(phalcon_support_settings_ce, phalcon_support_settings_ce, SL("overrides"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

