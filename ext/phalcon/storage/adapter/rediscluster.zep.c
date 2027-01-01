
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
#include "kernel/object.h"
#include "kernel/iterator.h"
#include "kernel/array.h"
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
 * RedisCluster adapter
 *
 * Capabilities (in addition to Redis):
 * - Counters: native atomic (incrBy()/decrBy()).
 * - getKeys(): blocking KEYS across all master nodes (per-node SCAN is left to
 *   the redesign); clear() flushes every master.
 * - Serializers: Phalcon-side, or backend-native via OPT_SERIALIZER.
 *
 * @phpstan-import-type storage_keys from StorageTypes
 * @phpstan-import-type storage_options from StorageTypes
 * @phpstan-import-type storage_rediscluster_options from StorageTypes
 * @phpstan-import-type storage_rediscluster_settings from StorageTypes
 *
 * @phpstan-property RedisService|null $adapter
 * @phpstan-property storage_rediscluster_settings $options
 */
ZEPHIR_INIT_CLASS(Phalcon_Storage_Adapter_RedisCluster)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Storage\\Adapter, RedisCluster, phalcon, storage_adapter_rediscluster, phalcon_storage_adapter_redis_ce, phalcon_storage_adapter_rediscluster_method_entry, 0);

	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "ph-redc-", sizeof("ph-redc-") - 1);
		zephir_declare_typed_property(phalcon_storage_adapter_rediscluster_ce, SL("prefix"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	return SUCCESS;
}

/**
 * You can create and connect to a cluster either by passing it one or more
 * 'seed' nodes, or by defining these in redis.ini as a 'named' cluster.
 *
 * If you are connecting with the cluster by offering a name, that is
 * configured in redis.ini:
 *
 *      ```
 *      # In redis.ini
 *      redis.clusters.seeds = "mycluster[]=localhost:7000&test[]=localhost:7001"
 *      redis.clusters.timeout = "mycluster=5"
 *      redis.clusters.read_timeout = "mycluster=10"
 *      redis.clusters.auth = "mycluster=password"
 *      ```
 * you can use `$options = ["name" => "mycluster"]`.
 *
 * If you don't have cluster seeds configured in your redis.ini,
 * you should pass hosts as an array,
 * eg. `$options = ["hosts" => ["a-host:7000", "b-host:7001"]]`.
 *
 * You can provide authentication data offering a string `user=password`
 * or array `["user" => "name", "password" => "secret"]`.
 *
 * The `timeout` is the amount of time library will wait when connecting
 * or writing to the cluster. `readTimeout` is the amount of time library
 * will wait for a result from the cluster.
 *
 * The `context` is an array of values used for ssl/tls stream context
 * options eg `["verify_peer" => 0, "local_cert" => "file:///path/to/cert.pem"]`
 *
 * @param array             $options = [
 *     "name"        => null,
 *     "hosts"       => ["127.0.0.1:6379"],
 *     "timeout"     => 0,
 *     "readTimeout" => 0,
 *     "persistent"  => false,
 *     "auth"        => "",
 *     "context"     => null,
 * ]
 *
 * @phpstan-param storage_rediscluster_options $options
 *
 * @throws SupportException
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zval *factory, factory_sub, *options_param = NULL;

	ZVAL_UNDEF(&factory_sub);
	ZVAL_UNDEF(&options);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_OBJECT_OF_CLASS(factory, phalcon_storage_serializerfactory_ce)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 1, &factory, &options_param);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	ZEPHIR_CALL_PARENT_CACHED(NULL, phalcon_storage_adapter_rediscluster_ce, getThis(), "__construct", &_zephir_call_cache[0], factory, &options);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Flushes/clears the cache
 *
 * @return bool
 * @throws ClusterConnectionFailed|SupportException
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, clear)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval adapter, master, _0, _1, *_3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&adapter);
	ZVAL_UNDEF(&master);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&adapter, this_ptr, "getAdapter", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, &adapter, "_masters", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &_0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_4, 0, NULL);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&master);
		ZVAL_COPY_DEREF(&master, _3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &adapter, "flushAll", &_zephir_call_cache[2], &master);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Returns the already connected adapter or connects to the Redis
 * server(s)
 *
 * @return RedisService
 * @throws ClusterConnectionFailed|SupportException
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, getAdapter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zval connection, ex, options, _0, _1$$3, _10$$3, _15$$3, _2$$4, _3$$4, _4$$4, _5$$4, _6$$4, _7$$4, _8$$4, _9$$4, _11$$5, _12$$5, _13$$5, _14$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&ex);
	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$5);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_14$$5);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"), 336, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) == IS_NULL) {
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "options"), 337, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&options, &_1$$3);

		/* try_start_1: */

			ZEPHIR_INIT_VAR(&_2$$4);
			object_init_ex(&_2$$4, zephir_get_internal_ce(SL("rediscluster")));
			zephir_constructor_start(&_2$$4);
			zephir_memory_observe(&_3$$4);
			zephir_array_fetch_key(&_3$$4, &options, ZEPHIR_INTERNED(_zephir_interned[2], "name"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 126);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_4$$4);
			zephir_array_fetch_key(&_4$$4, &options, ZEPHIR_INTERNED(_zephir_interned[3], "hosts"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 127);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_5$$4);
			zephir_array_fetch_key(&_5$$4, &options, ZEPHIR_INTERNED(_zephir_interned[4], "timeout"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 128);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_6$$4);
			zephir_array_fetch_key(&_6$$4, &options, ZEPHIR_INTERNED(_zephir_interned[5], "readTimeout"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 129);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_7$$4);
			zephir_array_fetch_key(&_7$$4, &options, ZEPHIR_INTERNED(_zephir_interned[6], "persistent"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 130);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_8$$4);
			zephir_array_fetch_key(&_8$$4, &options, ZEPHIR_INTERNED(_zephir_interned[7], "auth"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 131);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			zephir_memory_observe(&_9$$4);
			zephir_array_fetch_key(&_9$$4, &options, ZEPHIR_INTERNED(_zephir_interned[8], "context"), PH_NOISY, "phalcon/Storage/Adapter/RedisCluster.zep", 133);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[0], &_3$$4, &_4$$4, &_5$$4, &_6$$4, &_7$$4, &_8$$4, &_9$$4);
			zephir_check_call_status_or_jump(try_end_1);
			zephir_constructor_finish(&_2$$4);
			ZEPHIR_CPY_WRT(&connection, &_2$$4);
			ZEPHIR_INIT_NVAR(&_2$$4);

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_VAR(&_10$$3);
			ZVAL_OBJ(&_10$$3, EG(exception));
			Z_ADDREF_P(&_10$$3);
			if (zephir_is_instance_of(&_10$$3, SL("Throwable"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&ex, &_10$$3);
				ZEPHIR_INIT_VAR(&_11$$5);
				object_init_ex(&_11$$5, phalcon_storage_exceptions_clusterconnectionfailed_ce);
				zephir_constructor_start(&_11$$5);
				ZEPHIR_CALL_METHOD_CACHED(&_12$$5, &ex, "getMessage", &_zephir_call_cache[1]);
				zephir_check_call_status();
				ZEPHIR_INIT_VAR(&_13$$5);
				ZEPHIR_CONCAT_SV(&_13$$5, "Could not connect to the Redis Cluster server due to: ", &_12$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZVAL_LONG(&_14$$5, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$5, "__construct", &_zephir_call_cache[2], &_13$$5, &_14$$5, &ex);
				zephir_check_call_status();
				zephir_constructor_finish(&_11$$5);
				zephir_throw_exception_debug(&_11$$5, "phalcon/Storage/Adapter/RedisCluster.zep", 140);
				ZEPHIR_MM_RESTORE();
				return;
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(&connection, "setOption", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_15$$3);
		zephir_get_class_constant(&_15$$3, zephir_fetch_class_str_ex(SL("Redis"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("OPT_PREFIX"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "prefix"), 338, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "setOption", &_zephir_call_cache[3], &_15$$3, &_1$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setSerializer", &_zephir_call_cache[4], &connection);
		zephir_check_call_status();
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "adapter"), 336, &connection);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_MEMBER(getThis(), "adapter");
}

/**
 * Returns all the keys stored
 *
 * RedisCluster::scan() iterates one node at a time, so the blocking KEYS
 * command is retained here (phpredis routes it across the masters). The
 * per-node SCAN migration is left to the storage redesign.
 *
 * @phpstan-return storage_keys
 *
 * @throws ClusterConnectionFailed|SupportException
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, getKeys)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval prefix_zv, keys, _0, _1;
	zend_string *prefix = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&prefix_zv);
	ZVAL_UNDEF(&keys);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR(prefix)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	if (!prefix) {
		prefix = ZEPHIR_INTERNED(_zephir_interned[0], "");
		ZVAL_STR(&prefix_zv, prefix);
	} else {
		zephir_memory_observe(&prefix_zv);
	ZVAL_STR_COPY(&prefix_zv, prefix);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getAdapter", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "*");
	ZEPHIR_CALL_METHOD_CACHED(&keys, &_0, "keys", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getFilteredKeys", &_zephir_call_cache[2], &keys, &prefix_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @phpstan-param storage_options $options
 *
 * @phpstan-return storage_options
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, getDefaultOptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *options_param = NULL, _0, _1, _2, _3, _5, _6, _7, _8, _9, _10;
	zval options, _4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "name");
	ZVAL_NULL(&_2);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getArrVal", &_zephir_call_cache[0], &options, &_1, &_2);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &_0, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 1, 0);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "127.0.0.1:6379");
	zephir_array_fast_append(&_4, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "hosts");
	ZEPHIR_CALL_METHOD_CACHED(&_3, this_ptr, "getArrVal", &_zephir_call_cache[1], &options, &_1, &_4);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[1], "hosts"), &_3, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "timeout");
	ZVAL_LONG(&_2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getArrVal", &_zephir_call_cache[2], &options, &_1, &_2);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[2], "timeout"), &_5, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "readTimeout");
	ZVAL_LONG(&_2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "getArrVal", &_zephir_call_cache[3], &options, &_1, &_2);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[3], "readTimeout"), &_6, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "persistent");
	ZVAL_BOOL(&_2, 0);
	ZEPHIR_INIT_VAR(&_8);
	ZVAL_STRING(&_8, "bool");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "getArrVal", &_zephir_call_cache[4], &options, &_1, &_2, &_8);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[4], "persistent"), &_7, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "auth");
	ZEPHIR_INIT_NVAR(&_8);
	ZVAL_STRING(&_8, "");
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "getArrVal", &_zephir_call_cache[5], &options, &_1, &_8);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[5], "auth"), &_9, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "context");
	ZVAL_NULL(&_2);
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "getArrVal", &_zephir_call_cache[6], &options, &_1, &_2);
	zephir_check_call_status();
	zephir_array_update_key(&options, ZEPHIR_INTERNED(_zephir_interned[6], "context"), &_10, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&options);
}

/**
 * Checks the serializer. If it is a supported one it is set, otherwise
 * the custom one is set.
 *
 * @throws SupportException
 */
PHP_METHOD(Phalcon_Storage_Adapter_RedisCluster, setSerializer)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _13;
	zval map;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_2 = NULL, *_5 = NULL;
	zval *connection, connection_sub, serializer, _0, _1, _6, _9, _12, _3$$3, _4$$3, _7$$4, _8$$4, _10$$5, _11$$5, _14$$6, _15$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&serializer);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_14$$6);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&map);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(connection, zephir_get_internal_ce(SL("rediscluster")))
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 0, &connection);
	ZEPHIR_INIT_VAR(&map);
	zephir_create_array(&map, 2, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_get_class_constant(&_0, zephir_fetch_class_str_ex(SL("Redis"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("SERIALIZER_NONE"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&map, ZEPHIR_INTERNED(_zephir_interned[0], "redis_none"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	zephir_get_class_constant(&_0, zephir_fetch_class_str_ex(SL("Redis"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("SERIALIZER_PHP"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&map, ZEPHIR_INTERNED(_zephir_interned[1], "redis_php"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "\\Redis::SERIALIZER_IGBINARY");
	ZEPHIR_CALL_FUNCTION(&_1, "defined", &_2, 39, &_0);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		ZEPHIR_INIT_VAR(&_3$$3);
		ZVAL_STRING(&_3$$3, "\\Redis::SERIALIZER_IGBINARY");
		ZEPHIR_CALL_FUNCTION(&_4$$3, "constant", &_5, 40, &_3$$3);
		zephir_check_call_status();
		zephir_array_update_key(&map, ZEPHIR_INTERNED(_zephir_interned[2], "redis_igbinary"), &_4$$3, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "\\Redis::SERIALIZER_MSGPACK");
	ZEPHIR_CALL_FUNCTION(&_6, "defined", &_2, 39, &_0);
	zephir_check_call_status();
	if (zephir_is_true(&_6)) {
		ZEPHIR_INIT_VAR(&_7$$4);
		ZVAL_STRING(&_7$$4, "\\Redis::SERIALIZER_MSGPACK");
		ZEPHIR_CALL_FUNCTION(&_8$$4, "constant", &_5, 40, &_7$$4);
		zephir_check_call_status();
		zephir_array_update_key(&map, ZEPHIR_INTERNED(_zephir_interned[3], "redis_msgpack"), &_8$$4, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "\\Redis::SERIALIZER_JSON");
	ZEPHIR_CALL_FUNCTION(&_9, "defined", &_2, 39, &_0);
	zephir_check_call_status();
	if (zephir_is_true(&_9)) {
		ZEPHIR_INIT_VAR(&_10$$5);
		ZVAL_STRING(&_10$$5, "\\Redis::SERIALIZER_JSON");
		ZEPHIR_CALL_FUNCTION(&_11$$5, "constant", &_5, 40, &_10$$5);
		zephir_check_call_status();
		zephir_array_update_key(&map, ZEPHIR_INTERNED(_zephir_interned[4], "redis_json"), &_11$$5, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_read_property_cached(&_12, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "defaultSerializer"), 339, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&serializer);
	zephir_fast_strtolower(&serializer, &_12);
	_13 = zephir_array_isset_value(&map, &serializer);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (1 == _13) {
		ZEPHIR_INIT_VAR(&_14$$6);
		ZEPHIR_INIT_NVAR(&_14$$6);
		ZVAL_STRING(&_14$$6, "");
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "defaultSerializer"), 339, &_14$$6);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RESOLVE_METHOD_CACHED(connection, "setOption", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_14$$6);
		zephir_get_class_constant(&_14$$6, zephir_fetch_class_str_ex(SL("Redis"), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION), SL("OPT_SERIALIZER"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_fetch(&_15$$6, &map, &serializer, PH_NOISY | PH_READONLY, "phalcon/Storage/Adapter/RedisCluster.zep", 230);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "setOption", &_zephir_call_cache[0], &_14$$6, &_15$$6);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "initSerializer", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

