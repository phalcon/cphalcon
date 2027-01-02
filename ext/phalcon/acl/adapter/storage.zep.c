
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
#include "kernel/object.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/exception.h"
#include "kernel/concat.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * ACL adapter that persists its policy to any Phalcon\Storage backend
 * (Redis, Apcu, Stream, Memcached, ...) as a whole-policy snapshot.
 *
 * The snapshot is a versioned, scalar-only structure: roles and components are
 * stored as `name => description` maps and rebuilt into objects on load, so the
 * snapshot round-trips through any serializer (php, json, igbinary, msgpack).
 *
 * Callable (closure) rules are not serializable. Any access key backed by a
 * closure is persisted as DENY, so a reloaded policy fails closed until the
 * closure is re-registered after load().
 *
 * Single-writer contract: mutations are in-memory until save() is called, and
 * save() writes the whole snapshot (last-write-wins, no atomic check-and-set).
 * Use external locking when multiple processes write the same key.
 *
 * @see Persistable
 *
 * @phpstan-import-type acl_snapshot from AclTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Acl_Adapter_Storage)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Acl\\Adapter, Storage, phalcon, acl_adapter_storage, phalcon_acl_adapter_memory_ce, phalcon_acl_adapter_storage_method_entry, 0);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_acl_adapter_storage_ce, SL("key"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_acl_adapter_storage_ce, SL("storage"), &_zc0, ZEND_ACC_PROTECTED, 0, SL("Phalcon\\Storage\\Adapter\\AdapterInterface"));
	}

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_acl_adapter_storage_ce, SL("SNAPSHOT_VERSION"), 1);

	zend_class_implements(phalcon_acl_adapter_storage_ce, 1, phalcon_contracts_acl_adapter_persistable_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Acl_Adapter_Storage, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *key = NULL;
	zval *storage, storage_sub, key_zv;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&storage_sub);
	ZVAL_UNDEF(&key_zv);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(storage, phalcon_storage_adapter_adapterinterface_ce)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	storage = ZEND_CALL_ARG(execute_data, 1);
	if (!key) {
		key = ZEPHIR_INTERNED(_zephir_interned[2], "acl-data");
		ZVAL_STR(&key_zv, key);
	} else {
		zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "storage"), 395, storage);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "key"), 396, &key_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "load", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Loads the policy snapshot from the backing store, replacing current
 * in-memory state. Returns false when no compatible snapshot exists; throws
 * Phalcon\Acl\Exceptions\InvalidSnapshot on an incompatible version or a
 * malformed structure.
 */
PHP_METHOD(Phalcon_Acl_Adapter_Storage, load)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zephir_foreach_cursor _32, _36$$10, _43$$14, _50$$14;
	HashPosition _29, _34$$10, _40$$14, _47$$14;
	zend_bool _3, _4, _12, _14, _16, _18, _20, _22, _23, _24, _25, _26, _37$$12;
	zval data, version, name, description, rebuiltRoles, rebuiltComponents, defaultAccess, noArgumentsDefaultAction, inherits, inherit, e, _0, _1, _13, _15, _17, _19, _21, _27, _28, *_30, _31, _52, _56, _57, _58, _59, _2$$3, _5$$6, _6$$6, _7$$6, _8$$6, _9$$7, _10$$7, _11$$7, _33$$10, *_35$$10, _38$$14, _39$$14, *_41$$14, _42$$14, _45$$14, _46$$14, *_48$$14, _49$$14, _44$$15, _51$$16, _53$$17, _54$$17, _55$$17;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&version);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&description);
	ZVAL_UNDEF(&rebuiltRoles);
	ZVAL_UNDEF(&rebuiltComponents);
	ZVAL_UNDEF(&defaultAccess);
	ZVAL_UNDEF(&noArgumentsDefaultAction);
	ZVAL_UNDEF(&inherits);
	ZVAL_UNDEF(&inherit);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_52);
	ZVAL_UNDEF(&_56);
	ZVAL_UNDEF(&_57);
	ZVAL_UNDEF(&_58);
	ZVAL_UNDEF(&_59);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_10$$7);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_33$$10);
	ZVAL_UNDEF(&_38$$14);
	ZVAL_UNDEF(&_39$$14);
	ZVAL_UNDEF(&_42$$14);
	ZVAL_UNDEF(&_45$$14);
	ZVAL_UNDEF(&_46$$14);
	ZVAL_UNDEF(&_49$$14);
	ZVAL_UNDEF(&_44$$15);
	ZVAL_UNDEF(&_51$$16);
	ZVAL_UNDEF(&_53$$17);
	ZVAL_UNDEF(&_54$$17);
	ZVAL_UNDEF(&_55$$17);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);

	zephir_memory_observe(&_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "storage"), 395, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_0, "get", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "key"), 396, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&data, &_0, "get", &_zephir_call_cache[0], &_1);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_check_call_status();
	if (Z_TYPE_P(&data) == IS_OBJECT) {
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "normalizeToArray", &_zephir_call_cache[1], &data);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&data, &_2$$3);
	}
	if (Z_TYPE_P(&data) != IS_ARRAY) {
		RETURN_MM_BOOL(0);
	}
	_3 = zephir_array_isset_value_key(&data, ZEPHIR_INTERNED(_zephir_interned[2], "version"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_3)) {
		RETURN_MM_BOOL(0);
	}
	zephir_memory_observe(&version);
	zephir_array_fetch_key(&version, &data, ZEPHIR_INTERNED(_zephir_interned[2], "version"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 86);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = Z_TYPE_P(&version) != IS_LONG;
	if (_4) {
		_4 = Z_TYPE_P(&version) != IS_STRING;
	}
	if (UNEXPECTED(_4)) {
		ZEPHIR_INIT_VAR(&_5$$6);
		object_init_ex(&_5$$6, phalcon_acl_exceptions_invalidsnapshot_ce);
		zephir_constructor_start(&_5$$6);
		ZEPHIR_INIT_VAR(&_6$$6);
		zephir_gettype(&_6$$6, &version);
		ZEPHIR_INIT_VAR(&_7$$6);
		ZVAL_LONG(&_7$$6, 1);
		ZEPHIR_INIT_VAR(&_8$$6);
		ZEPHIR_CONCAT_SVSVS(&_8$$6, "Incompatible ACL snapshot version of type '", &_6$$6, "'; expected '", &_7$$6, "'");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$6, "__construct", &_zephir_call_cache[2], &_8$$6);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$6);
		zephir_throw_exception_debug(&_5$$6, "phalcon/Acl/Adapter/Storage.zep", 95);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_LONG(&version, 1)) {
		ZEPHIR_INIT_VAR(&_9$$7);
		object_init_ex(&_9$$7, phalcon_acl_exceptions_invalidsnapshot_ce);
		zephir_constructor_start(&_9$$7);
		ZEPHIR_INIT_VAR(&_10$$7);
		ZVAL_LONG(&_10$$7, 1);
		ZEPHIR_INIT_VAR(&_11$$7);
		ZEPHIR_CONCAT_SVSVS(&_11$$7, "Incompatible ACL snapshot version '", &version, "'; expected '", &_10$$7, "'");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$7, "__construct", &_zephir_call_cache[3], &_11$$7);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$7);
		zephir_throw_exception_debug(&_9$$7, "phalcon/Acl/Adapter/Storage.zep", 102);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_OBS_NVAR(&_0);
	zephir_array_fetch_key(&_0, &data, ZEPHIR_INTERNED(_zephir_interned[3], "access"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 106);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = Z_TYPE_P(&_0) != IS_ARRAY;
	if (!(_12)) {
		zephir_memory_observe(&_13);
		zephir_array_fetch_key(&_13, &data, ZEPHIR_INTERNED(_zephir_interned[4], "accessList"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 107);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_12 = Z_TYPE_P(&_13) != IS_ARRAY;
	}
	_14 = _12;
	if (!(_14)) {
		zephir_memory_observe(&_15);
		zephir_array_fetch_key(&_15, &data, ZEPHIR_INTERNED(_zephir_interned[5], "components"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 108);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_14 = Z_TYPE_P(&_15) != IS_ARRAY;
	}
	_16 = _14;
	if (!(_16)) {
		zephir_memory_observe(&_17);
		zephir_array_fetch_key(&_17, &data, ZEPHIR_INTERNED(_zephir_interned[6], "componentsNames"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 109);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_16 = Z_TYPE_P(&_17) != IS_ARRAY;
	}
	_18 = _16;
	if (!(_18)) {
		zephir_memory_observe(&_19);
		zephir_array_fetch_key(&_19, &data, ZEPHIR_INTERNED(_zephir_interned[7], "roles"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 110);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_18 = Z_TYPE_P(&_19) != IS_ARRAY;
	}
	_20 = _18;
	if (!(_20)) {
		zephir_memory_observe(&_21);
		zephir_array_fetch_key(&_21, &data, ZEPHIR_INTERNED(_zephir_interned[8], "roleInherits"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 111);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_20 = Z_TYPE_P(&_21) != IS_ARRAY;
	}
	if (UNEXPECTED(_20)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_acl_exceptions_invalidsnapshot_ce, "Malformed ACL snapshot structure", "phalcon/Acl/Adapter/Storage.zep", 113);
		return;
	}
	_22 = zephir_array_isset_value_key(&data, ZEPHIR_INTERNED(_zephir_interned[9], "defaultAccess"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_22) {
		zephir_memory_observe(&defaultAccess);
		zephir_array_fetch_key(&defaultAccess, &data, ZEPHIR_INTERNED(_zephir_interned[9], "defaultAccess"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 120);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&defaultAccess);
		ZVAL_LONG(&defaultAccess, 0);
	}
	_23 = zephir_array_isset_value_key(&data, ZEPHIR_INTERNED(_zephir_interned[10], "noArgumentsDefaultAction"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_23) {
		zephir_memory_observe(&noArgumentsDefaultAction);
		zephir_array_fetch_key(&noArgumentsDefaultAction, &data, ZEPHIR_INTERNED(_zephir_interned[10], "noArgumentsDefaultAction"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 121);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&noArgumentsDefaultAction);
		ZVAL_LONG(&noArgumentsDefaultAction, 0);
	}
	_24 = !ZEPHIR_IS_LONG_IDENTICAL(&defaultAccess, 1);
	if (_24) {
		_24 = !ZEPHIR_IS_LONG_IDENTICAL(&defaultAccess, 0);
	}
	_25 = _24;
	if (!(_25)) {
		_26 = !ZEPHIR_IS_LONG_IDENTICAL(&noArgumentsDefaultAction, 1);
		if (_26) {
			_26 = !ZEPHIR_IS_LONG_IDENTICAL(&noArgumentsDefaultAction, 0);
		}
		_25 = _26;
	}
	if (UNEXPECTED(_25)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_acl_exceptions_invalidsnapshot_ce, "Malformed ACL snapshot default action", "phalcon/Acl/Adapter/Storage.zep", 127);
		return;
	}
	zephir_memory_observe(&_27);
	zephir_array_fetch_key(&_27, &data, ZEPHIR_INTERNED(_zephir_interned[8], "roleInherits"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 130);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_28);
	_29 = zephir_foreach_init(&_28, &_27, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_32 = zephir_foreach_cursor_at(&_28, _29, 0);
	while (1) {
		_30 = zephir_foreach_next(&_28, &_32, 0, &_31);
		if (!_30) {
			break;
		}
		ZEPHIR_INIT_NVAR(&inherits);
		ZVAL_COPY_DEREF(&inherits, _30);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_31);
			if (UNEXPECTED(Z_TYPE_P(&inherits) != IS_ARRAY)) {
				ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_acl_exceptions_invalidsnapshot_ce, "Malformed ACL snapshot role inheritance", "phalcon/Acl/Adapter/Storage.zep", 132);
				return;
			}
			ZEPHIR_INIT_NVAR(&_33$$10);
			_34$$10 = zephir_foreach_init(&_33$$10, &inherits, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_36$$10 = zephir_foreach_cursor_at(&_33$$10, _34$$10, 0);
			while (1) {
				_35$$10 = zephir_foreach_next(&_33$$10, &_36$$10, 0, NULL);
				if (!_35$$10) {
					break;
				}
				ZEPHIR_INIT_NVAR(&inherit);
				ZVAL_COPY_DEREF(&inherit, _35$$10);
					_37$$12 = Z_TYPE_P(&inherit) != IS_STRING;
					if (_37$$12) {
						_37$$12 = Z_TYPE_P(&inherit) != IS_LONG;
					}
					if (UNEXPECTED(_37$$12)) {
						ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_acl_exceptions_invalidsnapshot_ce, "Malformed ACL snapshot role inheritance", "phalcon/Acl/Adapter/Storage.zep", 137);
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_33$$10);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_28);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}

	/* try_start_1: */

		ZEPHIR_INIT_VAR(&rebuiltRoles);
		array_init(&rebuiltRoles);
		zephir_memory_observe(&_38$$14);
		zephir_array_fetch_key(&_38$$14, &data, ZEPHIR_INTERNED(_zephir_interned[7], "roles"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 145);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_INIT_NVAR(&_39$$14);
		_40$$14 = zephir_foreach_init(&_39$$14, &_38$$14, 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		_43$$14 = zephir_foreach_cursor_at(&_39$$14, _40$$14, 0);
		while (1) {
			_41$$14 = zephir_foreach_next(&_39$$14, &_43$$14, 0, &_42$$14);
			if (!_41$$14) {
				break;
			}
			ZEPHIR_INIT_NVAR(&description);
			ZVAL_COPY_DEREF(&description, _41$$14);
			ZEPHIR_INIT_NVAR(&name);
			ZVAL_COPY_VALUE(&name, &_42$$14);
				ZEPHIR_INIT_NVAR(&_44$$15);
				object_init_ex(&_44$$15, phalcon_acl_role_ce);
				zephir_constructor_start(&_44$$15);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_44$$15, "__construct", &_zephir_call_cache[4], &name, &description);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_44$$15);
				zephir_array_update_zval(&rebuiltRoles, &name, &_44$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
		}
		ZEPHIR_INIT_NVAR(&_39$$14);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_INIT_VAR(&rebuiltComponents);
		array_init(&rebuiltComponents);
		zephir_memory_observe(&_45$$14);
		zephir_array_fetch_key(&_45$$14, &data, ZEPHIR_INTERNED(_zephir_interned[5], "components"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 150);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_INIT_NVAR(&_46$$14);
		_47$$14 = zephir_foreach_init(&_46$$14, &_45$$14, 0);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		_50$$14 = zephir_foreach_cursor_at(&_46$$14, _47$$14, 0);
		while (1) {
			_48$$14 = zephir_foreach_next(&_46$$14, &_50$$14, 0, &_49$$14);
			if (!_48$$14) {
				break;
			}
			ZEPHIR_INIT_NVAR(&description);
			ZVAL_COPY_DEREF(&description, _48$$14);
			ZEPHIR_INIT_NVAR(&name);
			ZVAL_COPY_VALUE(&name, &_49$$14);
				ZEPHIR_INIT_NVAR(&_51$$16);
				object_init_ex(&_51$$16, phalcon_acl_component_ce);
				zephir_constructor_start(&_51$$16);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_51$$16, "__construct", &_zephir_call_cache[5], &name, &description);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_51$$16);
				zephir_array_update_zval(&rebuiltComponents, &name, &_51$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
		}
		ZEPHIR_INIT_NVAR(&_46$$14);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_52);
		ZVAL_OBJ(&_52, EG(exception));
		Z_ADDREF_P(&_52);
		if (zephir_is_instance_of(&_52, SL("Throwable"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_52);
			ZEPHIR_INIT_VAR(&_53$$17);
			object_init_ex(&_53$$17, phalcon_acl_exceptions_invalidsnapshot_ce);
			zephir_constructor_start(&_53$$17);
			ZEPHIR_CALL_METHOD_CACHED(&_54$$17, &e, "getMessage", &_zephir_call_cache[6]);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_55$$17);
			ZEPHIR_CONCAT_SV(&_55$$17, "Malformed ACL snapshot element: ", &_54$$17);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_53$$17, "__construct", &_zephir_call_cache[7], &_55$$17);
			zephir_check_call_status();
			zephir_constructor_finish(&_53$$17);
			zephir_throw_exception_debug(&_53$$17, "phalcon/Acl/Adapter/Storage.zep", 156);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&_56);
	zephir_array_fetch_key(&_56, &data, ZEPHIR_INTERNED(_zephir_interned[3], "access"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 159);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "access"), 397, &_56);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_57);
	zephir_array_fetch_key(&_57, &data, ZEPHIR_INTERNED(_zephir_interned[4], "accessList"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 160);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "accessList"), 398, &_57);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "components"), 399, &rebuiltComponents);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_58);
	zephir_array_fetch_key(&_58, &data, ZEPHIR_INTERNED(_zephir_interned[6], "componentsNames"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 162);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "componentsNames"), 400, &_58);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "roles"), 401, &rebuiltRoles);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_59);
	zephir_array_fetch_key(&_59, &data, ZEPHIR_INTERNED(_zephir_interned[8], "roleInherits"), PH_NOISY, "phalcon/Acl/Adapter/Storage.zep", 164);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "roleInherits"), 402, &_59);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "defaultAccess"), 403, &defaultAccess);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "noArgumentsDefaultAction"), 404, &noArgumentsDefaultAction);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Persists the policy snapshot. Closure-backed access keys are written as
 * DENY (fail closed); roles/components are written as scalar name =>
 * description maps for serializer independence.
 */
PHP_METHOD(Phalcon_Acl_Adapter_Storage, save)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[24];
	zval _23;
	zephir_foreach_cursor _5, _12, _19;
	HashPosition _3, _9, _16;
	zval accessKey, componentName, componentObject, roleName, roleObject, access, components, roles, _0, _1, _2, *_4, _7, _8, *_10, _11, _14, _15, *_17, _18, _21, _22, _24, _6$$3, _13$$4, _20$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&accessKey);
	ZVAL_UNDEF(&componentName);
	ZVAL_UNDEF(&componentObject);
	ZVAL_UNDEF(&roleName);
	ZVAL_UNDEF(&roleObject);
	ZVAL_UNDEF(&access);
	ZVAL_UNDEF(&components);
	ZVAL_UNDEF(&roles);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_20$$5);
	ZVAL_UNDEF(&_23);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 24, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "access"), 397, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&access, &_0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "functions"), 405, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_keys(&_1, &_0);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &_1, 0);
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
		ZEPHIR_INIT_NVAR(&accessKey);
		ZVAL_COPY_DEREF(&accessKey, _4);
			ZEPHIR_INIT_NVAR(&_6$$3);
			ZVAL_LONG(&_6$$3, 0);
			zephir_array_update_zval(&access, &accessKey, &_6$$3, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_INIT_VAR(&components);
	array_init(&components);
	zephir_read_property_cached(&_7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "components"), 399, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_8);
	_9 = zephir_foreach_init(&_8, &_7, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_8, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_8, &_12, 0, &_11);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&componentObject);
		ZVAL_COPY_DEREF(&componentObject, _10);
		ZEPHIR_INIT_NVAR(&componentName);
		ZVAL_COPY_VALUE(&componentName, &_11);
			ZEPHIR_CALL_METHOD_CACHED(&_13$$4, &componentObject, "getDescription", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_array_update_zval(&components, &componentName, &_13$$4, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_8);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&roles);
	array_init(&roles);
	zephir_read_property_cached(&_14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "roles"), 401, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_15);
	_16 = zephir_foreach_init(&_15, &_14, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_19 = zephir_foreach_cursor_at(&_15, _16, 0);
	while (1) {
		_17 = zephir_foreach_next(&_15, &_19, 0, &_18);
		if (!_17) {
			break;
		}
		ZEPHIR_INIT_NVAR(&roleObject);
		ZVAL_COPY_DEREF(&roleObject, _17);
		ZEPHIR_INIT_NVAR(&roleName);
		ZVAL_COPY_VALUE(&roleName, &_18);
			ZEPHIR_CALL_METHOD_CACHED(&_20$$5, &roleObject, "getDescription", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_array_update_zval(&roles, &roleName, &_20$$5, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_15);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_21);
	zephir_read_property_cached(&_21, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "storage"), 395, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&_21, "set", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_memory_observe(&_22);
	zephir_read_property_cached(&_22, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "key"), 396, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_23);
	zephir_create_array(&_23, 9, 0);
	zephir_array_add_key_long(&_23, ZEPHIR_INTERNED(_zephir_interned[6], "version"), 1);
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[0], "access"), &access, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "accessList"), 398, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[7], "accessList"), &_24, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[2], "components"), &components, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "componentsNames"), 400, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[8], "componentsNames"), &_24, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[3], "roles"), &roles, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "roleInherits"), 402, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[9], "roleInherits"), &_24, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "defaultAccess"), 403, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[10], "defaultAccess"), &_24, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_24);
	zephir_read_property_cached(&_24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "noArgumentsDefaultAction"), 404, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_23, ZEPHIR_INTERNED(_zephir_interned[11], "noArgumentsDefaultAction"), &_24, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_21, "set", &_zephir_call_cache[2], &_22, &_23);
	ZEPHIR_INIT_NVAR(&_21);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Recursively converts stdClass into nested arrays so a snapshot stored
 * through an object-decoding serializer (e.g. JSON) is read back the same
 * way as the array-decoding serializers (php, igbinary, msgpack). A
 * snapshot is at most three levels deep; a deeper (or cyclic) graph is
 * rejected.
 */
PHP_METHOD(Phalcon_Acl_Adapter_Storage, normalizeToArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long depth = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *value = NULL, value_sub, *depth_param = NULL, item, key, result, _1, *_3, _4, _0$$4, _6$$6, _7$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_7$$6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(value)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(depth)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 1, &value, &depth_param);
	ZEPHIR_SEPARATE_PARAM(value);
	if (UNEXPECTED(depth > 4)) {
		ZEPHIR_THROW_EXCEPTION_DEBUG_STR(phalcon_acl_exceptions_invalidsnapshot_ce, "ACL snapshot nesting is too deep", "phalcon/Acl/Adapter/Storage.zep", 224);
		return;
	}
	if (Z_TYPE_P(value) == IS_OBJECT) {
		ZEPHIR_CALL_FUNCTION(&_0$$4, "get_object_vars", NULL, 110, value);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(value, &_0$$4);
	}
	if (Z_TYPE_P(value) != IS_ARRAY) {
		RETVAL_ZVAL(value, 1, 0);
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&result);
	array_init(&result);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, value, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_5, 0, &_4);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&item);
		ZVAL_COPY_DEREF(&item, _3);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_4);
			ZVAL_LONG(&_7$$6, (depth + 1));
			ZEPHIR_CALL_METHOD_CACHED(&_6$$6, this_ptr, "normalizeToArray", &_zephir_call_cache[0], &item, &_7$$6);
			zephir_check_call_status();
			zephir_array_update_zval(&result, &key, &_6$$6, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&result);
}

