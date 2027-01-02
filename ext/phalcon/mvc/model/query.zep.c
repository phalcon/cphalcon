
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
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "phalcon/mvc/model/orm.h"
#include "kernel/exception.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
#include "kernel/string.h"
#include "kernel/main.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * This class takes a PHQL intermediate representation and executes it.
 *
 *```php
 * $phql = "SELECT c.price*0.16 AS taxes, c.* FROM Cars AS c JOIN Brands AS b
 *          WHERE b.name = :name: ORDER BY c.name";
 *
 * $result = $manager->executeQuery(
 *     $phql,
 *     [
 *         "name" => "Lamborghini",
 *     ]
 * );
 *
 * foreach ($result as $row) {
 *     echo "Name: ",  $row->cars->name, "\n";
 *     echo "Price: ", $row->cars->price, "\n";
 *     echo "Taxes: ", $row->taxes, "\n";
 * }
 *
 * // with transaction
 * use Phalcon\Mvc\Model\Query;
 * use Phalcon\Mvc\Model\Transaction;
 *
 * // $di needs to have the service "db" registered for this to work
 * $di = Phalcon\Di\FactoryDefault::getDefault();
 *
 * $phql = 'SELECT * FROM Invoices';
 *
 * $myTransaction = new Transaction($di);
 * $myTransaction->begin();
 *
 * $newInvoice = new Invoices();
 * $newInvoice->setTransaction($myTransaction);
 * $newInvoice->inv_status_flag = 1;
 * $newInvoice->inv_title = "Test Invoice";
 * $newInvoice->inv_total = 100;
 * $newInvoice->save();
 *
 * $queryWithTransaction = new Query($phql, $di);
 * $queryWithTransaction->setTransaction($myTransaction);
 *
 * $resultWithEntries = $queryWithTransaction->execute();
 *
 * $queryWithOutTransaction = new Query($phql, $di);
 * $resultWithOutEntries = $queryWithTransaction->execute();
 *```
 *
 * @phpstan-import-type mvc_model_bind_params from MvcTypes
 * @phpstan-import-type mvc_model_bind_types from MvcTypes
 * @phpstan-import-type mvc_model_cache_options from MvcTypes
 * @phpstan-import-type mvc_query_ir from MvcTypes
 * @phpstan-import-type mvc_query_ast from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_Query)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model, Query, phalcon, mvc_model_query, phalcon_mvc_model_query_method_entry, 0);

	/**
	 * @var array
	 * TODO: Add default value, instead of null, also remove type check
	 *
	 * @phpstan-var mvc_query_ast
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("ast"), ZEND_ACC_PROTECTED);
	/**
	 * @var array
	 *
	 * @phpstan-var mvc_model_bind_params
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_mvc_model_query_ce, SL("bindParams"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @var array
	 *
	 * @phpstan-var mvc_model_bind_types
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_mvc_model_query_ce, SL("bindTypes"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @var mixed|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("cache"), ZEND_ACC_PROTECTED);
	/**
	 * @var array|null
	 *
	 * @phpstan-var mvc_model_cache_options|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("cacheOptions"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("container"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Di\\DiInterface"));
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("enableImplicitJoins"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @var array
	 *
	 * @phpstan-var mvc_query_ir|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("intermediate"), ZEND_ACC_PROTECTED);
	/**
	 * @var array|null
	 *
	 * @phpstan-var array<array-key, mvc_query_ir>|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("internalPhqlCache"), ZEND_ACC_PROTECTED|ZEND_ACC_STATIC);
	/**
	 * The schema and the source of each model in the cached statements
	 *
	 * @var array|null
	 *
	 * @phpstan-var array<array-key, array<string, array{string|null, string}>>|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("internalPhqlSources"), ZEND_ACC_PROTECTED|ZEND_ACC_STATIC);
	/**
	 * @var \Phalcon\Mvc\Model\ManagerInterface|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("manager"), ZEND_ACC_PROTECTED);
	/**
	 * @var \Phalcon\Mvc\Model\MetaDataInterface|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("metaData"), ZEND_ACC_PROTECTED);
	/**
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("models"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, ModelInterface>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("modelsInstances"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * The schema and the source of each model in the prepared statement
	 *
	 * @phpstan-var array<string, array{string|null, string}>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("modelsSources"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, -1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("nestingLevel"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("phql"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_STRINGL(&_zc0, "", sizeof("") - 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("resultsetRowClass"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_STRING, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sharedLock"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sqlAliases"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sqlAliasesModels"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, ModelInterface>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sqlAliasesModelsInstances"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<int, array<string, bool>>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sqlColumnAliases"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, string>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("sqlModelsAliases"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * TransactionInterface so that the query can wrap a transaction
	 * around batch updates and intermediate selects within the transaction.
	 * however if a model got a transaction set inside it will use the local
	 * transaction instead of this one
	 */
	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("transaction"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\Model\\TransactionInterface"));
	}

	/**
	 * @var int|null
	 */
	zend_declare_property_null(phalcon_mvc_model_query_ce, SL("type"), ZEND_ACC_PROTECTED);
	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_model_query_ce, SL("uniqueRow"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_query_ce, SL("TYPE_DELETE"), 303);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_query_ce, SL("TYPE_INSERT"), 306);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_query_ce, SL("TYPE_SELECT"), 309);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_query_ce, SL("TYPE_UPDATE"), 300);

	zend_class_implements(phalcon_mvc_model_query_ce, 1, phalcon_mvc_model_queryinterface_ce);
	zend_class_implements(phalcon_mvc_model_query_ce, 1, phalcon_di_injectionawareinterface_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\Model\Query constructor
 *
 * @param string|null phql
 * @param DiInterface|null container
 * @param array options
 *
 * @phpstan-param array<string, mixed> $options
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zval phql_zv, *container = NULL, container_sub, *options_param = NULL, __$true, __$false, __$null, enableImplicitJoins, _3, _4, _1$$5, _2$$5;
	zend_string *phql = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&phql_zv);
	ZVAL_UNDEF(&container_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&enableImplicitJoins);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(phql)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(container, phalcon_di_diinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		container = ZEND_CALL_ARG(execute_data, 2);
	}
	if (ZEND_NUM_ARGS() > 2) {
		options_param = ZEND_CALL_ARG(execute_data, 3);
	}
	if (!phql) {
		ZVAL_NULL(&phql_zv);
	} else {
		zephir_memory_observe(&phql_zv);
	ZVAL_STR_COPY(&phql_zv, phql);
	}
	if (!container) {
		container = &container_sub;
		container = &__$null;
	}
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "phql"), 1078, &phql_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(container) == IS_OBJECT) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setDI", &_zephir_call_cache[0], container);
		zephir_check_call_status();
	}
	zephir_memory_observe(&enableImplicitJoins);
	_0 = zephir_array_isset_key_fetch(&enableImplicitJoins, &options, ZEPHIR_INTERNED(_zephir_interned[1], "enable_implicit_joins"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		if (ZEPHIR_IS_TRUE(&enableImplicitJoins)) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "enableImplicitJoins"), 1079, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "enableImplicitJoins"), 1079, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_INIT_VAR(&_2$$5);
		ZVAL_STRING(&_2$$5, "orm.enable_implicit_joins");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_1$$5, phalcon_support_settings_ce, "get", &_zephir_call_cache[1], &_2$$5);
		zephir_check_call_status();
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "enableImplicitJoins"), 1079, &_1$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_3);
	array_init(&_3);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "bindParams"), 1080, &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_4);
	array_init(&_4);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "bindTypes"), 1081, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Destroys the internal PHQL cache, and the parsed statements it is keyed
 * by
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, clean)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval _0, _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_static_property_cached(phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlCache"), &_zephir_sprop_cache[0], &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	array_init(&_1);
	zephir_update_static_property_cached(phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlSources"), &_zephir_sprop_cache[1], &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	phalcon_orm_destroy_cache();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the cache parameters of the query
 *
 * @phpstan-param mvc_model_cache_options $cacheOptions
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, cache)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *cacheOptions_param = NULL;
	zval cacheOptions;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cacheOptions);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(cacheOptions, cacheOptions_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &cacheOptions_param);
	zephir_get_arrval(&cacheOptions, cacheOptions_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "cacheOptions"), 1082, &cacheOptions);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Executes a parsed PHQL statement
 *
 * @return mixed
 *
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, execute)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[30];
	zend_bool _2$$3, _4$$3, _9$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *bindParams_param = NULL, *bindTypes_param = NULL, adapter, cacheLifetime, cacheOptions, cacheService, defaultBindParams, defaultBindTypes, intermediate, mergedParams, mergedTypes, preparedResult, type, uniqueRow, cache, key, lifetime, result, _0, _1$$4, _5$$3, _6$$3, _7$$3, _10$$3, _3$$5, _8$$7, _11$$11, _12$$10, _13$$20, _14$$22;
	zval bindParams, bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&adapter);
	ZVAL_UNDEF(&cacheLifetime);
	ZVAL_UNDEF(&cacheOptions);
	ZVAL_UNDEF(&cacheService);
	ZVAL_UNDEF(&defaultBindParams);
	ZVAL_UNDEF(&defaultBindTypes);
	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&mergedParams);
	ZVAL_UNDEF(&mergedTypes);
	ZVAL_UNDEF(&preparedResult);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&uniqueRow);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&lifetime);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_11$$11);
	ZVAL_UNDEF(&_12$$10);
	ZVAL_UNDEF(&_13$$20);
	ZVAL_UNDEF(&_14$$22);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[20];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 30, __func__);
	zephir_fetch_params(1, 0, 2, &bindParams_param, &bindTypes_param);
	if (!bindParams_param) {
		ZEPHIR_INIT_VAR(&bindParams);
		array_init(&bindParams);
	} else {
		zephir_get_arrval(&bindParams, bindParams_param);
	}
	if (!bindTypes_param) {
		ZEPHIR_INIT_VAR(&bindTypes);
		array_init(&bindTypes);
	} else {
		zephir_get_arrval(&bindTypes, bindTypes_param);
	}
	ZEPHIR_INIT_VAR(&cache);
	ZVAL_NULL(&cache);
	ZEPHIR_INIT_VAR(&key);
	ZVAL_STRING(&key, "");
	ZEPHIR_INIT_VAR(&lifetime);
	ZVAL_NULL(&lifetime);
	ZEPHIR_INIT_VAR(&result);
	ZVAL_BOOL(&result, 0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueRow"), 1083, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueRow, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "cacheOptions"), 1082, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&cacheOptions, &_0);
	if (Z_TYPE_P(&cacheOptions) != IS_NULL) {
		if (UNEXPECTED(Z_TYPE_P(&cacheOptions) != IS_ARRAY)) {
			ZEPHIR_INIT_VAR(&_1$$4);
			object_init_ex(&_1$$4, phalcon_mvc_model_query_exceptions_invalidcachingoptions_ce);
			zephir_constructor_start(&_1$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_1$$4);
			zephir_throw_exception_debug(&_1$$4, "phalcon/Mvc/Model/Query.zep", 372);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&key);
		_2$$3 = zephir_array_isset_key_fetch(&key, &cacheOptions, ZEPHIR_INTERNED(_zephir_interned[2], "key"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_2$$3))) {
			ZEPHIR_INIT_VAR(&_3$$5);
			object_init_ex(&_3$$5, phalcon_mvc_model_query_exceptions_missingcachekey_ce);
			zephir_constructor_start(&_3$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[1]);
			zephir_check_call_status();
			zephir_constructor_finish(&_3$$5);
			zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model/Query.zep", 379);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&cacheService);
		_4$$3 = zephir_array_isset_key_fetch(&cacheService, &cacheOptions, ZEPHIR_INTERNED(_zephir_interned[3], "service"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_4$$3)) {
			ZEPHIR_INIT_NVAR(&cacheService);
			ZVAL_STRING(&cacheService, "modelsCache");
		}
		zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "container"), 1084, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&cache, &_5$$3, "getShared", &_zephir_call_cache[2], &cacheService);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_6$$3);
		ZVAL_STRING(&_6$$3, "Phalcon\\Cache\\CacheInterface");
		ZEPHIR_CALL_FUNCTION(&_7$$3, "is_a", NULL, 65, &cache, &_6$$3);
		zephir_check_call_status();
		if (UNEXPECTED(!ZEPHIR_IS_TRUE_IDENTICAL(&_7$$3))) {
			ZEPHIR_INIT_VAR(&_8$$7);
			object_init_ex(&_8$$7, phalcon_mvc_model_query_exceptions_invalidquerycacheservice_ce);
			zephir_constructor_start(&_8$$7);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$7, "__construct", &_zephir_call_cache[3]);
			zephir_check_call_status();
			zephir_constructor_finish(&_8$$7);
			zephir_throw_exception_debug(&_8$$7, "phalcon/Mvc/Model/Query.zep", 389);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&adapter, &cache, "getAdapter", &_zephir_call_cache[4]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&cacheLifetime, &adapter, "getLifetime", &_zephir_call_cache[5]);
		zephir_check_call_status();
		ZEPHIR_OBS_NVAR(&lifetime);
		_9$$3 = zephir_array_isset_key_fetch(&lifetime, &cacheOptions, ZEPHIR_INTERNED(_zephir_interned[5], "lifetime"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_9$$3)) {
			ZEPHIR_CPY_WRT(&lifetime, &cacheLifetime);
		}
		ZEPHIR_INIT_NVAR(&result);
		ZVAL_BOOL(&result, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_10$$3, &cache, "has", &_zephir_call_cache[6], &key);
		zephir_check_call_status();
		if (zephir_is_true(&_10$$3)) {
			ZEPHIR_CALL_METHOD_CACHED(&result, &cache, "get", &_zephir_call_cache[7], &key);
			zephir_check_call_status();
		}
		if (!(ZEPHIR_IS_EMPTY(&result))) {
			if (UNEXPECTED(Z_TYPE_P(&result) != IS_OBJECT)) {
				ZEPHIR_INIT_VAR(&_11$$11);
				object_init_ex(&_11$$11, phalcon_mvc_model_query_exceptions_invalidcachedresultset_ce);
				zephir_constructor_start(&_11$$11);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$11, "__construct", &_zephir_call_cache[8]);
				zephir_check_call_status();
				zephir_constructor_finish(&_11$$11);
				zephir_throw_exception_debug(&_11$$11, "phalcon/Mvc/Model/Query.zep", 410);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_BOOL(&_12$$10, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &result, "setIsFresh", &_zephir_call_cache[9], &_12$$10);
			zephir_check_call_status();
			if (zephir_is_true(&uniqueRow)) {
				ZEPHIR_CALL_METHOD_CACHED(&preparedResult, &result, "getFirst", &_zephir_call_cache[10]);
				zephir_check_call_status();
			} else {
				ZEPHIR_CPY_WRT(&preparedResult, &result);
			}
			RETURN_CCTOR(&preparedResult);
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "cache"), 1085, &cache);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&intermediate, this_ptr, "parse", &_zephir_call_cache[11]);
	zephir_check_call_status();
	zephir_memory_observe(&defaultBindParams);
	zephir_read_property_cached(&defaultBindParams, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "bindParams"), 1080, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&mergedParams);
	zephir_add_function(&mergedParams, &defaultBindParams, &bindParams);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&defaultBindTypes);
	zephir_read_property_cached(&defaultBindTypes, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "bindTypes"), 1081, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&defaultBindTypes) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&mergedTypes);
		zephir_add_function(&mergedTypes, &defaultBindTypes, &bindTypes);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CPY_WRT(&mergedTypes, &bindTypes);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "type"), 1086, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&type, &_0);
	if (ZEPHIR_IS_LONG(&type, 309)) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_LONG(&type, 306)) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_LONG(&type, 300)) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_LONG(&type, 303)) { goto zephir_switch_0_clause_3; }
	goto zephir_switch_0_clause_4;
	zephir_switch_0_clause_0: ;
		ZEPHIR_CALL_METHOD_CACHED(&result, this_ptr, "executeSelect", &_zephir_call_cache[12], &intermediate, &mergedParams, &mergedTypes);
		zephir_check_call_status();
		goto zephir_switch_0_end;
	zephir_switch_0_clause_1: ;
		ZEPHIR_CALL_METHOD_CACHED(&result, this_ptr, "executeInsert", &_zephir_call_cache[13], &intermediate, &mergedParams, &mergedTypes);
		zephir_check_call_status();
		goto zephir_switch_0_end;
	zephir_switch_0_clause_2: ;
		ZEPHIR_CALL_METHOD_CACHED(&result, this_ptr, "executeUpdate", &_zephir_call_cache[14], &intermediate, &mergedParams, &mergedTypes);
		zephir_check_call_status();
		goto zephir_switch_0_end;
	zephir_switch_0_clause_3: ;
		ZEPHIR_CALL_METHOD_CACHED(&result, this_ptr, "executeDelete", &_zephir_call_cache[15], &intermediate, &mergedParams, &mergedTypes);
		zephir_check_call_status();
		goto zephir_switch_0_end;
	zephir_switch_0_clause_4: ;
		ZEPHIR_INIT_VAR(&_13$$20);
		object_init_ex(&_13$$20, phalcon_mvc_model_query_exceptions_unknownphqlstatement_ce);
		zephir_constructor_start(&_13$$20);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$20, "__construct", &_zephir_call_cache[16], &type);
		zephir_check_call_status();
		zephir_constructor_finish(&_13$$20);
		zephir_throw_exception_debug(&_13$$20, "phalcon/Mvc/Model/Query.zep", 493);
		ZEPHIR_MM_RESTORE();
		return;
	zephir_switch_0_end: ;

	if (Z_TYPE_P(&cacheOptions) != IS_NULL) {
		if (!ZEPHIR_IS_LONG(&type, 309)) {
			ZEPHIR_INIT_VAR(&_14$$22);
			object_init_ex(&_14$$22, phalcon_mvc_model_query_exceptions_resultsetnoncacheable_ce);
			zephir_constructor_start(&_14$$22);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$22, "__construct", &_zephir_call_cache[17]);
			zephir_check_call_status();
			zephir_constructor_finish(&_14$$22);
			zephir_throw_exception_debug(&_14$$22, "phalcon/Mvc/Model/Query.zep", 504);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &cache, "set", &_zephir_call_cache[18], &key, &result, &lifetime);
		zephir_check_call_status();
	}
	if (zephir_is_true(&uniqueRow)) {
		ZEPHIR_CALL_METHOD_CACHED(&preparedResult, &result, "getFirst", &_zephir_call_cache[19]);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&preparedResult, &result);
	}
	RETURN_CCTOR(&preparedResult);
}

/**
 * Returns default bind params
 *
 * @phpstan-return mvc_model_bind_params
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getBindParams)
{

	RETURN_MEMBER_TYPED(getThis(), "bindParams", IS_ARRAY);
}

/**
 * Returns default bind types
 *
 * @phpstan-return mvc_model_bind_types
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getBindTypes)
{

	RETURN_MEMBER_TYPED(getThis(), "bindTypes", IS_ARRAY);
}

/**
 * Returns the current cache backend instance
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getCache)
{

	RETURN_MEMBER(getThis(), "cache");
}

/**
 * Returns the current cache options
 *
 * @phpstan-return mvc_model_cache_options
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getCacheOptions)
{

	RETURN_MEMBER_TYPED(getThis(), "cacheOptions", IS_ARRAY);
}

/**
 * Returns the dependency injection container
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getDI)
{

	RETURN_MEMBER(getThis(), "container");
}

/**
 * Returns the intermediate representation of the PHQL statement
 *
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getIntermediate)
{

	RETURN_MEMBER_TYPED(getThis(), "intermediate", IS_ARRAY);
}

/**
 * Executes the query returning the first result
 *
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getSingleResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *bindParams_param = NULL, *bindTypes_param = NULL, _0, _1;
	zval bindParams, bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 2, &bindParams_param, &bindTypes_param);
	if (!bindParams_param) {
		ZEPHIR_INIT_VAR(&bindParams);
		array_init(&bindParams);
	} else {
		zephir_get_arrval(&bindParams, bindParams_param);
	}
	if (!bindTypes_param) {
		ZEPHIR_INIT_VAR(&bindTypes);
		array_init(&bindTypes);
	} else {
		zephir_get_arrval(&bindTypes, bindTypes_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueRow"), 1083, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "execute", &_zephir_call_cache[0], &bindParams, &bindTypes);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "execute", &_zephir_call_cache[1], &bindParams, &bindTypes);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1, "getFirst", &_zephir_call_cache[2]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns an associative array with the SQL to be generated by the internal PHQL,
 * and arrays with bound parameters and their types (only works in SELECT statements).
 *
 *```php
 * [
 *     'sql' => 'SELECT * FROM co_invoices WHERE inv_cst_id = :cst_id',
 *     'bind' => ['cst_id' => 123],
 *     'bindTypes => ['cst_id' => 1] // 1 corresponds to int
 * ]
 *```
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getSql)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zval intermediate, _0, _4, _1$$3, _2$$3, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&intermediate, this_ptr, "parse", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 1086, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_0, 309)) {
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "bindParams"), 1080, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "bindTypes"), 1081, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZVAL_BOOL(&_3$$3, 1);
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "executeSelect", &_zephir_call_cache[1], &intermediate, &_1$$3, &_2$$3, &_3$$3);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_4);
	object_init_ex(&_4, phalcon_mvc_model_query_exceptions_multiplesqlstatementsnotsupported_ce);
	zephir_constructor_start(&_4);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "__construct", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_constructor_finish(&_4);
	zephir_throw_exception_debug(&_4, "phalcon/Mvc/Model/Query.zep", 629);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * @return TransactionInterface|null
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getTransaction)
{

	RETURN_MEMBER(getThis(), "transaction");
}

/**
 * Gets the type of PHQL statement executed
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getType)
{

	RETURN_MEMBER_TYPED(getThis(), "type", IS_LONG);
}

/**
 * Returns the class that will be used to hydrate rows that are not mapped
 * to a model (custom columns/joins). An empty string means the default
 * Phalcon\Mvc\Model\Row is used.
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getResultsetRowClass)
{

	RETURN_MEMBER_TYPED(getThis(), "resultsetRowClass", IS_STRING);
}

/**
 * Check if the query is programmed to get only the first row in the
 * resultset
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getUniqueRow)
{

	RETURN_MEMBER(getThis(), "uniqueRow");
}

/**
 * Parses the intermediate code produced by Phalcon\Mvc\Model\Query\Lang
 * generating another intermediate representation that could be executed by
 * Phalcon\Mvc\Model\Query
 *
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, parse)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zend_bool _1$$4, _9$$4, _5$$5, _6$$6;
	zval intermediate, phql, ast, irPhql, uniqueId, type, cacheKey, _0, _2$$5, _3$$5, _4$$5, _7$$6, _8$$7, _10$$8, _11$$13, _12$$14, _13$$15;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&phql);
	ZVAL_UNDEF(&ast);
	ZVAL_UNDEF(&irPhql);
	ZVAL_UNDEF(&uniqueId);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&cacheKey);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_11$$13);
	ZVAL_UNDEF(&_12$$14);
	ZVAL_UNDEF(&_13$$15);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "intermediate"), 1087, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&intermediate, &_0);
	if (Z_TYPE_P(&intermediate) == IS_ARRAY) {
		RETURN_CCTOR(&intermediate);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&phql, &_0);
	ZEPHIR_CALL_CE_STATIC_CACHED(&ast, phalcon_mvc_model_query_lang_ce, "parsePHQL", &_zephir_call_cache[0], &phql);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&irPhql);
	ZVAL_NULL(&irPhql);
	ZEPHIR_INIT_VAR(&uniqueId);
	ZVAL_NULL(&uniqueId);
	ZEPHIR_INIT_VAR(&cacheKey);
	ZVAL_NULL(&cacheKey);
	if (Z_TYPE_P(&ast) == IS_ARRAY) {
		ZEPHIR_OBS_NVAR(&uniqueId);
		_1$$4 = zephir_array_isset_key_fetch(&uniqueId, &ast, ZEPHIR_INTERNED(_zephir_interned[2], "id"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$4) {
			zephir_memory_observe(&_2$$5);
			zephir_read_property_cached(&_2$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "enableImplicitJoins"), 1079, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_3$$5);
			ZVAL_LONG(&_3$$5, zephir_get_intval(&_2$$5));
			ZEPHIR_INIT_NVAR(&cacheKey);
			ZEPHIR_CONCAT_VSV(&cacheKey, &uniqueId, ":", &_3$$5);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&irPhql);
			zephir_read_static_property_cached(&_4$$5, phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlCache"), &_zephir_sprop_cache[0], PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_5$$5 = zephir_array_isset_fetch(&irPhql, &_4$$5, &cacheKey, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_5$$5) {
				_6$$6 = Z_TYPE_P(&irPhql) == IS_ARRAY;
				if (_6$$6) {
					ZEPHIR_CALL_METHOD_CACHED(&_7$$6, this_ptr, "hasSameSources", &_zephir_call_cache[1], &cacheKey);
					zephir_check_call_status();
					_6$$6 = zephir_is_true(&_7$$6);
				}
				if (_6$$6) {
					zephir_memory_observe(&_8$$7);
					zephir_array_fetch_key(&_8$$7, &ast, ZEPHIR_INTERNED(_zephir_interned[4], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 709);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 1086, &_8$$7);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "intermediate"), 1087, &irPhql);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					RETURN_CCTOR(&irPhql);
				}
			}
		}
		zephir_memory_observe(&type);
		_9$$4 = zephir_array_isset_key_fetch(&type, &ast, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_9$$4) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "ast"), 1088, &ast);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_10$$8);
			array_init(&_10$$8);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "modelsSources"), 1089, &_10$$8);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 1086, &type);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&type, 309)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&type, 306)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&type, 300)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&type, 303)) { goto zephir_switch_0_clause_3; }
			goto zephir_switch_0_clause_4;
			zephir_switch_0_clause_0: ;
				ZEPHIR_CALL_METHOD_CACHED(&irPhql, this_ptr, "prepareSelect", &_zephir_call_cache[2]);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				ZEPHIR_CALL_METHOD_CACHED(&irPhql, this_ptr, "prepareInsert", &_zephir_call_cache[3]);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_CALL_METHOD_CACHED(&irPhql, this_ptr, "prepareUpdate", &_zephir_call_cache[4]);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_CALL_METHOD_CACHED(&irPhql, this_ptr, "prepareDelete", &_zephir_call_cache[5]);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_INIT_VAR(&_11$$13);
				object_init_ex(&_11$$13, phalcon_mvc_model_query_exceptions_unknownphqlstatement_ce);
				zephir_constructor_start(&_11$$13);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$13, "__construct", &_zephir_call_cache[6], &type, &phql);
				zephir_check_call_status();
				zephir_constructor_finish(&_11$$13);
				zephir_throw_exception_debug(&_11$$13, "phalcon/Mvc/Model/Query.zep", 743);
				ZEPHIR_MM_RESTORE();
				return;
			zephir_switch_0_end: ;

		}
	}
	if (UNEXPECTED(Z_TYPE_P(&irPhql) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_12$$14);
		object_init_ex(&_12$$14, phalcon_mvc_model_query_exceptions_corruptedast_ce);
		zephir_constructor_start(&_12$$14);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$14, "__construct", &_zephir_call_cache[7]);
		zephir_check_call_status();
		zephir_constructor_finish(&_12$$14);
		zephir_throw_exception_debug(&_12$$14, "phalcon/Mvc/Model/Query.zep", 749);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&cacheKey) == IS_STRING) {
		zephir_update_static_property_array_multi_cached(phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlCache"), &_zephir_sprop_cache[1], &irPhql, SL("z"), 1, &cacheKey);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_13$$15, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "modelsSources"), 1089, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_static_property_array_multi_cached(phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlSources"), &_zephir_sprop_cache[2], &_13$$15, SL("z"), 1, &cacheKey);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "intermediate"), 1087, &irPhql);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&irPhql);
}

/**
 * Set default bind parameters
 *
 * @phpstan-param mvc_model_bind_params $bindParams
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setBindParams)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool merge = 0;
	zval *bindParams_param = NULL, *merge_param = NULL, currentBindParams, _0$$3;
	zval bindParams;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&currentBindParams);
	ZVAL_UNDEF(&_0$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(merge)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &bindParams_param, &merge_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	if (merge) {
		zephir_memory_observe(&currentBindParams);
		zephir_read_property_cached(&currentBindParams, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindParams"), 1080, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_0$$3);
		zephir_add_function(&_0$$3, &currentBindParams, &bindParams);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindParams"), 1080, &_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindParams"), 1080, &bindParams);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
}

/**
 * Set default bind parameters
 *
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setBindTypes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool merge = 0;
	zval *bindTypes_param = NULL, *merge_param = NULL, currentBindTypes, _0$$4;
	zval bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&currentBindTypes);
	ZVAL_UNDEF(&_0$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(merge)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 1, &bindTypes_param, &merge_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	if (UNEXPECTED(merge)) {
		zephir_memory_observe(&currentBindTypes);
		zephir_read_property_cached(&currentBindTypes, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindTypes"), 1081, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&currentBindTypes) == IS_ARRAY) {
			ZEPHIR_INIT_VAR(&_0$$4);
			zephir_add_function(&_0$$4, &currentBindTypes, &bindTypes);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindTypes"), 1081, &_0$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindTypes"), 1081, &bindTypes);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "bindTypes"), 1081, &bindTypes);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_THIS();
}

/**
 * Sets the dependency injection container
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setDI)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *container, container_sub, manager, metaData, _0, _1$$3, _2$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &container);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(&manager, container, "getShared", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&manager) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_invalidinjectedmanager_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 818);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "modelsMetadata");
	ZEPHIR_CALL_METHOD_CACHED(&metaData, container, "getShared", &_zephir_call_cache[2], &_0);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&metaData) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_model_query_exceptions_invalidinjectedmetadata_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Model/Query.zep", 824);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1090, &manager);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "metaData"), 1091, &metaData);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "container"), 1084, container);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Allows to set the IR to be executed
 *
 * @phpstan-param mvc_query_ir $intermediate
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setIntermediate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *intermediate_param = NULL;
	zval intermediate;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &intermediate_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "intermediate"), 1087, &intermediate);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Sets the class used to hydrate rows that are not mapped to a model
 * (custom columns/joins). The class must be a subclass of
 * Phalcon\Mvc\Model\Row.
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setResultsetRowClass)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval resultsetRowClass_zv, _0$$3, _1, _2, _3$$4;
	zend_string *resultsetRowClass = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&resultsetRowClass_zv);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(resultsetRowClass)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_memory_observe(&resultsetRowClass_zv);
	ZVAL_STR_COPY(&resultsetRowClass_zv, resultsetRowClass);
	if (UNEXPECTED(!(zephir_class_exists(&resultsetRowClass_zv, 1)))) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_model_query_exceptions_resultsetrowclassnotfound_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0], &resultsetRowClass_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/Model/Query.zep", 853);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "Phalcon\\Mvc\\Model\\Row");
	ZEPHIR_CALL_FUNCTION(&_2, "is_subclass_of", NULL, 41, &resultsetRowClass_zv, &_1);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_2))) {
		ZEPHIR_INIT_VAR(&_3$$4);
		object_init_ex(&_3$$4, phalcon_mvc_model_query_exceptions_invalidresultsetrowclass_ce);
		zephir_constructor_start(&_3$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[1], &resultsetRowClass_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$4);
		zephir_throw_exception_debug(&_3$$4, "phalcon/Mvc/Model/Query.zep", 857);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "resultsetRowClass"), 1092, &resultsetRowClass_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Set SHARED LOCK clause
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setSharedLock)
{
	zval *sharedLock_param = NULL, __$true, __$false;
	zend_bool sharedLock = 0;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(sharedLock)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(0, 1, &sharedLock_param);
	if (sharedLock) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "sharedLock"), 1093, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "sharedLock"), 1093, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	RETURN_THISW();
}

/**
 * allows to wrap a transaction around all queries
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setTransaction)
{
	zval *transaction, transaction_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&transaction_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(transaction, phalcon_mvc_model_transactioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &transaction);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1094, transaction);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the type of PHQL statement to be executed
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setType)
{
	zval *type_param = NULL, _0;
	zend_long type;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &type_param);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, type);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 1086, &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Tells to the query if only the first row in the resultset must be
 * returned
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, setUniqueRow)
{
	zval *uniqueRow_param = NULL, __$true, __$false;
	zend_bool uniqueRow;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(uniqueRow)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &uniqueRow_param);
	if (uniqueRow) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueRow"), 1083, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueRow"), 1083, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
	RETURN_THISW();
}

/**
 * Executes the DELETE intermediate representation producing a
 * Phalcon\Mvc\Model\Query\Status
 *
 * @phpstan-param mvc_query_ir $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, executeDelete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zend_bool _0, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, models, modelName, model, records, connection, record, exception, _2, _6, _11, _1$$3, _4$$4, _5$$5, _7$$7, _8$$8, _9$$8, _10$$6;
	zval intermediate, bindParams, bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_10$$6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);
	zephir_fetch_params(1, 3, 0, &intermediate_param, &bindParams_param, &bindTypes_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	zephir_memory_observe(&models);
	zephir_array_fetch_key(&models, &intermediate, ZEPHIR_INTERNED(_zephir_interned[0], "models"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 918);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_array_isset_value_long(&models, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_0)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_deletemultiplenotsupported_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 921);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&modelName);
	zephir_array_fetch_long(&modelName, &models, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 924);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&model);
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsInstances"), 1095, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_fetch(&model, &_2, &modelName, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_3)) {
		zephir_read_property_cached(&_4$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&model, &_4$$4, "load", &_zephir_call_cache[1], &modelName);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&records, this_ptr, "getRelatedRecords", &_zephir_call_cache[2], &model, &intermediate, &bindParams, &bindTypes);
	zephir_check_call_status();
	if (!(zephir_fast_count_int(&records))) {
		object_init_ex(return_value, phalcon_mvc_model_query_status_ce);
		zephir_constructor_start(return_value);
		ZVAL_BOOL(&_5$$5, 1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[3], &_5$$5);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getWriteConnection", &_zephir_call_cache[4], &model, &intermediate, &bindParams, &bindTypes);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "begin", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &records, "rewind", &_zephir_call_cache[6]);
	zephir_check_call_status();
	while (1) {
		ZEPHIR_CALL_METHOD_CACHED(&_6, &records, "valid", &_zephir_call_cache[7]);
		zephir_check_call_status();
		if (!(zephir_is_true(&_6))) {
			break;
		}

		/* try_start_1: */

			ZEPHIR_CALL_METHOD_CACHED(&record, &records, "current", &_zephir_call_cache[8]);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$7, &record, "delete", &_zephir_call_cache[9]);
			zephir_check_call_status_or_jump(try_end_1);
			if (!(zephir_is_true(&_7$$7))) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "rollback", &_zephir_call_cache[10]);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_INIT_NVAR(&_8$$8);
				object_init_ex(&_8$$8, phalcon_mvc_model_query_status_ce);
				zephir_constructor_start(&_8$$8);
				ZVAL_BOOL(&_9$$8, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$8, "__construct", &_zephir_call_cache[11], &_9$$8, &record);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_8$$8);
				RETURN_CCTOR(&_8$$8);
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &records, "next", &_zephir_call_cache[12]);
			zephir_check_call_status_or_jump(try_end_1);

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_NVAR(&_10$$6);
			ZVAL_OBJ(&_10$$6, EG(exception));
			Z_ADDREF_P(&_10$$6);
			if (zephir_is_instance_of(&_10$$6, SL("PDOException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&exception, &_10$$6);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "rollback", &_zephir_call_cache[13]);
				zephir_check_call_status();
				zephir_throw_exception_debug(&exception, "phalcon/Mvc/Model/Query.zep", 983);
				ZEPHIR_MM_RESTORE();
				return;
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "commit", &_zephir_call_cache[14]);
	zephir_check_call_status();
	object_init_ex(return_value, phalcon_mvc_model_query_status_ce);
	zephir_constructor_start(return_value);
	ZVAL_BOOL(&_11, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[15], &_11);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Executes the INSERT intermediate representation producing a
 * Phalcon\Mvc\Model\Query\Status
 *
 * @phpstan-param mvc_query_ir $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, executeInsert)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[38];
	zephir_foreach_cursor _11;
	HashPosition _9;
	zend_bool automaticFields = 0, _1, _3, _21$$8, _16$$11, _22$$14;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, _6;
	zval *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, attributeName, attributes, connection, dialect, exprValue, fieldName, fields, insertModel, insertValue, insertValues, manager, metaData, model, modelName, number, value, values, wildcard, columnMap, _0, _2, _8, *_10, _24, _4$$4, _5$$4, _7$$7, _12$$8, _13$$11, _14$$11, _15$$11, _17$$12, _18$$13, _19$$13, _20$$13, _23$$15;
	zval intermediate, bindParams, bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&attributeName);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&dialect);
	ZVAL_UNDEF(&exprValue);
	ZVAL_UNDEF(&fieldName);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&insertModel);
	ZVAL_UNDEF(&insertValue);
	ZVAL_UNDEF(&insertValues);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&number);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&wildcard);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$11);
	ZVAL_UNDEF(&_14$$11);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_17$$12);
	ZVAL_UNDEF(&_18$$13);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_23$$15);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_method_cache _zephir_call_cache[18];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 38, __func__);
	zephir_fetch_params(1, 3, 0, &intermediate_param, &bindParams_param, &bindTypes_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	ZEPHIR_INIT_VAR(&columnMap);
	ZVAL_NULL(&columnMap);
	zephir_memory_observe(&modelName);
	zephir_array_fetch_key(&modelName, &intermediate, ZEPHIR_INTERNED(_zephir_interned[0], "model"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1014);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	zephir_memory_observe(&model);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsInstances"), 1095, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&model, &_0, &modelName, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_CALL_METHOD_CACHED(&model, &manager, "load", &_zephir_call_cache[0], &modelName);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getWriteConnection", &_zephir_call_cache[1], &model, &intermediate, &bindParams, &bindTypes);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "metaData"), 1091, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&metaData, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&attributes, &metaData, "getAttributes", &_zephir_call_cache[2], &model);
	zephir_check_call_status();
	automaticFields = 0;
	zephir_memory_observe(&fields);
	_3 = zephir_array_isset_key_fetch(&fields, &intermediate, ZEPHIR_INTERNED(_zephir_interned[4], "fields"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_3)) {
		automaticFields = 1;
		ZEPHIR_CPY_WRT(&fields, &attributes);
		ZEPHIR_INIT_VAR(&_5$$4);
		ZVAL_STRING(&_5$$4, "orm.column_renaming");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_4$$4, phalcon_support_settings_ce, "get", &_zephir_call_cache[3], &_5$$4);
		zephir_check_call_status();
		if (zephir_is_true(&_4$$4)) {
			ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[4], &model);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&columnMap);
			ZVAL_NULL(&columnMap);
		}
	}
	zephir_memory_observe(&values);
	zephir_array_fetch_key(&values, &intermediate, ZEPHIR_INTERNED(_zephir_interned[5], "values"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1049);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_fast_count_int(&fields);
	if (UNEXPECTED(_6 != zephir_fast_count_int(&values))) {
		ZEPHIR_INIT_VAR(&_7$$7);
		object_init_ex(&_7$$7, phalcon_mvc_model_query_exceptions_insertcolumncountmismatch_ce);
		zephir_constructor_start(&_7$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$7, "__construct", &_zephir_call_cache[5]);
		zephir_check_call_status();
		zephir_constructor_finish(&_7$$7);
		zephir_throw_exception_debug(&_7$$7, "phalcon/Mvc/Model/Query.zep", 1056);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&dialect, &connection, "getDialect", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&insertValues);
	array_init(&insertValues);
	ZEPHIR_INIT_NVAR(&_8);
	_9 = zephir_foreach_init(&_8, &values, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_foreach_cursor_at(&_8, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_8, &_11, 0, &_2);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _10);
		ZEPHIR_INIT_NVAR(&number);
		ZVAL_COPY_VALUE(&number, &_2);
			ZEPHIR_OBS_NVAR(&exprValue);
			zephir_array_fetch_key(&exprValue, &value, ZEPHIR_INTERNED(_zephir_interned[6], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1066);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_12$$8);
			zephir_array_fetch_key(&_12$$8, &value, ZEPHIR_INTERNED(_zephir_interned[7], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1068);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_12$$8, 260)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&_12$$8, 258)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&_12$$8, 259)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&_12$$8, 322)) { goto zephir_switch_0_clause_3; }
			if (ZEPHIR_IS_LONG(&_12$$8, 273)) { goto zephir_switch_0_clause_4; }
			if (ZEPHIR_IS_LONG(&_12$$8, 274)) { goto zephir_switch_0_clause_5; }
			if (ZEPHIR_IS_LONG(&_12$$8, 277)) { goto zephir_switch_0_clause_6; }
			goto zephir_switch_0_clause_7;
			zephir_switch_0_clause_0: ;
			zephir_switch_0_clause_1: ;
			zephir_switch_0_clause_2: ;
				ZEPHIR_CALL_METHOD_CACHED(&insertValue, &dialect, "getSqlExpression", &_zephir_call_cache[7], &exprValue);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&insertValue);
				ZVAL_NULL(&insertValue);
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
			zephir_switch_0_clause_5: ;
			zephir_switch_0_clause_6: ;
				ZEPHIR_CALL_METHOD_CACHED(&_13$$11, &dialect, "getSqlExpression", &_zephir_call_cache[8], &exprValue);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_14$$11);
				ZVAL_STRING(&_14$$11, ":");
				ZEPHIR_INIT_NVAR(&_15$$11);
				ZVAL_STRING(&_15$$11, "");
				ZEPHIR_INIT_NVAR(&wildcard);
				zephir_fast_str_replace(&wildcard, &_14$$11, &_15$$11, &_13$$11);
				ZEPHIR_OBS_NVAR(&insertValue);
				_16$$11 = zephir_array_isset_fetch(&insertValue, &bindParams, &wildcard, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_16$$11))) {
					ZEPHIR_INIT_NVAR(&_17$$12);
					object_init_ex(&_17$$12, phalcon_mvc_model_query_exceptions_bindparameternotinplaceholders_ce);
					zephir_constructor_start(&_17$$12);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_17$$12, "__construct", &_zephir_call_cache[9], &wildcard);
					zephir_check_call_status();
					zephir_constructor_finish(&_17$$12);
					zephir_throw_exception_debug(&_17$$12, "phalcon/Mvc/Model/Query.zep", 1090);
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_INIT_NVAR(&_18$$13);
				object_init_ex(&_18$$13, phalcon_db_rawvalue_ce);
				zephir_constructor_start(&_18$$13);
				ZEPHIR_RESOLVE_METHOD_CACHED(&dialect, "getSqlExpression", &_zephir_call_cache[10]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_20$$13, this_ptr, "replacePlaceholders", &_zephir_call_cache[11], &connection, &exprValue, &bindParams);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_19$$13, &dialect, "getSqlExpression", &_zephir_call_cache[10], &_20$$13);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_18$$13, "__construct", &_zephir_call_cache[12], &_19$$13);
				zephir_check_call_status();
				zephir_constructor_finish(&_18$$13);
				ZEPHIR_CPY_WRT(&insertValue, &_18$$13);
				ZEPHIR_INIT_NVAR(&_18$$13);
				goto zephir_switch_0_end;
			zephir_switch_0_end: ;

			ZEPHIR_OBS_NVAR(&fieldName);
			zephir_array_fetch(&fieldName, &fields, &number, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1105);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_21$$8 = automaticFields;
			if (_21$$8) {
				_21$$8 = Z_TYPE_P(&columnMap) == IS_ARRAY;
			}
			if (_21$$8) {
				ZEPHIR_OBS_NVAR(&attributeName);
				_22$$14 = zephir_array_isset_fetch(&attributeName, &columnMap, &fieldName, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_22$$14))) {
					ZEPHIR_INIT_NVAR(&_23$$15);
					object_init_ex(&_23$$15, phalcon_mvc_model_query_exceptions_phqlcolumnnotinmap_ce);
					zephir_constructor_start(&_23$$15);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$15, "__construct", &_zephir_call_cache[13], &fieldName);
					zephir_check_call_status();
					zephir_constructor_finish(&_23$$15);
					zephir_throw_exception_debug(&_23$$15, "phalcon/Mvc/Model/Query.zep", 1113);
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CPY_WRT(&attributeName, &fieldName);
			}
			zephir_array_update_zval(&insertValues, &attributeName, &insertValue, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_CALL_METHOD_CACHED(&insertModel, &manager, "load", &_zephir_call_cache[14], &modelName);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &insertModel, "assign", &_zephir_call_cache[15], &insertValues);
	zephir_check_call_status();
	object_init_ex(return_value, phalcon_mvc_model_query_status_ce);
	zephir_constructor_start(return_value);
	ZEPHIR_CALL_METHOD_CACHED(&_24, &insertModel, "create", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[17], &_24, &insertModel);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Executes the SELECT intermediate representation producing a
 * Phalcon\Mvc\Model\Resultset
 *
 * @phpstan-param mvc_query_ir $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 * @phpstan-return array<array-key, mixed>|ResultsetInterface
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, executeSelect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[104];
	zval _72$$49;
	zephir_foreach_cursor _4, _15, _23, _50, _56, _64, _70, _32$$24, _40$$29, _91$$62, _98$$64;
	HashPosition _2, _13, _21, _47, _53, _61, _68, _30$$24, _38$$29, _89$$62, _95$$64;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_76 = NULL, *_80 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, numberObjects = 0;
	zend_bool simulate = 0, haveObjects = 0, haveScalars = 0, isComplex = 0, isKeepingSnapshots = 0, isSimpleStd, _6$$3, _7$$3, _8$$3, _18$$9, _19$$11, _25$$21, _44$$21, _27$$22, _45$$34, _65$$46, _102$$53;
	zval *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, *simulate_param = NULL, __$true, __$null, aliasCopy, attribute, attributes, bindCounts, cache, column, columnAlias, columnMap, columns, columns1, connectionTypes, dialect, instance, manager, metaData, modelName, models, processed, processedTypes, result, resultData, resultObject, resultsetClassName, selectColumns, simpleColumnMap, sqlAlias, sqlColumn, sqlSelect, typeWildcard, typesColumnMap, value, wildcard, wildcardValue, connection, model, _0, _1, *_3, _12, *_14, _20, *_22, _46, *_48, _49, _52, *_54, _55, _58, rawWildcards, rawValue, placeholder, _60, *_62, _63, _67, *_69, _81, _5$$3, _9$$3, _10$$7, _11$$8, _16$$10, _17$$9, _24$$21, _26$$22, _28$$24, _29$$24, *_31$$24, _35$$24, _34$$27, _36$$28, _37$$29, *_39$$29, _42$$32, _43$$33, _51$$40, _57$$42, _59$$45, _66$$48, _71$$49, _73$$49, _74$$49, _75$$49, _77$$49, _78$$49, _79$$49, _82$$54, _83$$55, _84$$56, _85$$57, _86$$57, _101$$57, _87$$62, _88$$62, *_90$$62, _93$$63, _94$$64, *_96$$64, _97$$64, _100$$65, _108$$53, _103$$68, _104$$67, _105$$67, _106$$69;
	zval intermediate, bindParams, bindTypes, _33$$27, _41$$30, _92$$63, _99$$65, _107$$67;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&_33$$27);
	ZVAL_UNDEF(&_41$$30);
	ZVAL_UNDEF(&_92$$63);
	ZVAL_UNDEF(&_99$$65);
	ZVAL_UNDEF(&_107$$67);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&aliasCopy);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&bindCounts);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&columnAlias);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&columns1);
	ZVAL_UNDEF(&connectionTypes);
	ZVAL_UNDEF(&dialect);
	ZVAL_UNDEF(&instance);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&processed);
	ZVAL_UNDEF(&processedTypes);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&resultData);
	ZVAL_UNDEF(&resultObject);
	ZVAL_UNDEF(&resultsetClassName);
	ZVAL_UNDEF(&selectColumns);
	ZVAL_UNDEF(&simpleColumnMap);
	ZVAL_UNDEF(&sqlAlias);
	ZVAL_UNDEF(&sqlColumn);
	ZVAL_UNDEF(&sqlSelect);
	ZVAL_UNDEF(&typeWildcard);
	ZVAL_UNDEF(&typesColumnMap);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&wildcard);
	ZVAL_UNDEF(&wildcardValue);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_46);
	ZVAL_UNDEF(&_49);
	ZVAL_UNDEF(&_52);
	ZVAL_UNDEF(&_55);
	ZVAL_UNDEF(&_58);
	ZVAL_UNDEF(&rawWildcards);
	ZVAL_UNDEF(&rawValue);
	ZVAL_UNDEF(&placeholder);
	ZVAL_UNDEF(&_60);
	ZVAL_UNDEF(&_63);
	ZVAL_UNDEF(&_67);
	ZVAL_UNDEF(&_81);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$7);
	ZVAL_UNDEF(&_11$$8);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_17$$9);
	ZVAL_UNDEF(&_24$$21);
	ZVAL_UNDEF(&_26$$22);
	ZVAL_UNDEF(&_28$$24);
	ZVAL_UNDEF(&_29$$24);
	ZVAL_UNDEF(&_35$$24);
	ZVAL_UNDEF(&_34$$27);
	ZVAL_UNDEF(&_36$$28);
	ZVAL_UNDEF(&_37$$29);
	ZVAL_UNDEF(&_42$$32);
	ZVAL_UNDEF(&_43$$33);
	ZVAL_UNDEF(&_51$$40);
	ZVAL_UNDEF(&_57$$42);
	ZVAL_UNDEF(&_59$$45);
	ZVAL_UNDEF(&_66$$48);
	ZVAL_UNDEF(&_71$$49);
	ZVAL_UNDEF(&_73$$49);
	ZVAL_UNDEF(&_74$$49);
	ZVAL_UNDEF(&_75$$49);
	ZVAL_UNDEF(&_77$$49);
	ZVAL_UNDEF(&_78$$49);
	ZVAL_UNDEF(&_79$$49);
	ZVAL_UNDEF(&_82$$54);
	ZVAL_UNDEF(&_83$$55);
	ZVAL_UNDEF(&_84$$56);
	ZVAL_UNDEF(&_85$$57);
	ZVAL_UNDEF(&_86$$57);
	ZVAL_UNDEF(&_101$$57);
	ZVAL_UNDEF(&_87$$62);
	ZVAL_UNDEF(&_88$$62);
	ZVAL_UNDEF(&_93$$63);
	ZVAL_UNDEF(&_94$$64);
	ZVAL_UNDEF(&_97$$64);
	ZVAL_UNDEF(&_100$$65);
	ZVAL_UNDEF(&_108$$53);
	ZVAL_UNDEF(&_103$$68);
	ZVAL_UNDEF(&_104$$67);
	ZVAL_UNDEF(&_105$$67);
	ZVAL_UNDEF(&_106$$69);
	ZVAL_UNDEF(&_72$$49);
	ZEND_TLS zend_string *_zephir_interned[23];
	ZEND_TLS zephir_method_cache _zephir_call_cache[27];
	ZEND_PARSE_PARAMETERS_START(3, 4)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(simulate)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 104, __func__);
	zephir_fetch_params(1, 3, 1, &intermediate_param, &bindParams_param, &bindTypes_param, &simulate_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	ZEPHIR_INIT_VAR(&connection);
	ZVAL_NULL(&connection);
	ZEPHIR_INIT_VAR(&model);
	ZVAL_NULL(&model);
	isSimpleStd = 1;
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_VAR(&connectionTypes);
	array_init(&connectionTypes);
	zephir_memory_observe(&models);
	zephir_array_fetch_key(&models, &intermediate, ZEPHIR_INTERNED(_zephir_interned[1], "models"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1168);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &models, 0);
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
		ZEPHIR_INIT_NVAR(&modelName);
		ZVAL_COPY_DEREF(&modelName, _3);
			ZEPHIR_OBS_NVAR(&model);
			zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsInstances"), 1095, PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_6$$3 = zephir_array_isset_fetch(&model, &_5$$3, &modelName, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_6$$3)) {
				ZEPHIR_CALL_METHOD_CACHED(&model, &manager, "load", &_zephir_call_cache[0], &modelName);
				zephir_check_call_status();
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsInstances"), 1095, &modelName, &model);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_7$$3 = zephir_array_isset_value_key(&intermediate, ZEPHIR_INTERNED(_zephir_interned[3], "forUpdate"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$3 = _7$$3;
			if (_8$$3) {
				ZEPHIR_OBS_NVAR(&_9$$3);
				zephir_array_fetch_key(&_9$$3, &intermediate, ZEPHIR_INTERNED(_zephir_interned[3], "forUpdate"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1177);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_8$$3 = zephir_is_true(&_9$$3);
			}
			if (_8$$3) {
				ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getWriteConnection", &_zephir_call_cache[1], &model, &intermediate, &bindParams, &bindTypes);
				zephir_check_call_status();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getReadConnection", &_zephir_call_cache[2], &model, &intermediate, &bindParams, &bindTypes);
				zephir_check_call_status();
			}
			if (Z_TYPE_P(&connection) == IS_OBJECT) {
				ZEPHIR_CALL_METHOD_CACHED(&_10$$7, &connection, "getType", &_zephir_call_cache[3]);
				zephir_check_call_status();
				zephir_array_update_zval(&connectionTypes, &_10$$7, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(zephir_fast_count_int(&connectionTypes) == 2)) {
					ZEPHIR_INIT_NVAR(&_11$$8);
					object_init_ex(&_11$$8, phalcon_mvc_model_query_exceptions_mixeddatabasesystems_ce);
					zephir_constructor_start(&_11$$8);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$8, "__construct", &_zephir_call_cache[4]);
					zephir_check_call_status();
					zephir_constructor_finish(&_11$$8);
					zephir_throw_exception_debug(&_11$$8, "phalcon/Mvc/Model/Query.zep", 1198);
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&columns);
	zephir_array_fetch_key(&columns, &intermediate, ZEPHIR_INTERNED(_zephir_interned[4], "columns"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1203);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	haveObjects = 0;
	haveScalars = 0;
	isComplex = 0;
	numberObjects = 0;
	ZEPHIR_CPY_WRT(&columns1, &columns);
	ZEPHIR_INIT_NVAR(&_12);
	_13 = zephir_foreach_init(&_12, &columns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_15 = zephir_foreach_cursor_at(&_12, _13, 0);
	while (1) {
		_14 = zephir_foreach_next(&_12, &_15, 0, NULL);
		if (!_14) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _14);
			if (UNEXPECTED(Z_TYPE_P(&column) != IS_ARRAY)) {
				ZEPHIR_INIT_NVAR(&_16$$10);
				object_init_ex(&_16$$10, phalcon_mvc_model_query_exceptions_invalidcolumndefinition_ce);
				zephir_constructor_start(&_16$$10);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_16$$10, "__construct", &_zephir_call_cache[5]);
				zephir_check_call_status();
				zephir_constructor_finish(&_16$$10);
				zephir_throw_exception_debug(&_16$$10, "phalcon/Mvc/Model/Query.zep", 1215);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_17$$9);
			zephir_array_fetch_key(&_17$$9, &column, ZEPHIR_INTERNED(_zephir_interned[5], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1218);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_18$$9 = ZEPHIR_IS_STRING(&_17$$9, "scalar");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_18$$9) {
				_19$$11 = zephir_array_isset_value_key(&column, ZEPHIR_INTERNED(_zephir_interned[6], "balias"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_19$$11)) {
					isComplex = 1;
				}
				haveScalars = 1;
			} else {
				haveObjects = 1;
				numberObjects++;
			}
	}
	ZEPHIR_INIT_NVAR(&_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(isComplex)) {
		if (haveObjects) {
			if (haveScalars) {
				isComplex = 1;
			} else {
				if (numberObjects == 1) {
					isSimpleStd = 0;
				} else {
					isComplex = 1;
				}
			}
		} else {
			isSimpleStd = 1;
		}
	}
	ZEPHIR_INIT_VAR(&instance);
	ZVAL_NULL(&instance);
	ZEPHIR_INIT_VAR(&selectColumns);
	array_init(&selectColumns);
	ZEPHIR_INIT_VAR(&simpleColumnMap);
	array_init(&simpleColumnMap);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "metaData"), 1091, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&metaData, &_0);
	ZEPHIR_INIT_NVAR(&_20);
	_21 = zephir_foreach_init(&_20, &columns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_23 = zephir_foreach_cursor_at(&_20, _21, 0);
	while (1) {
		_22 = zephir_foreach_next(&_20, &_23, 0, &_0);
		if (!_22) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _22);
		ZEPHIR_INIT_NVAR(&aliasCopy);
		ZVAL_COPY_VALUE(&aliasCopy, &_0);
			ZEPHIR_OBS_NVAR(&sqlColumn);
			zephir_array_fetch_key(&sqlColumn, &column, ZEPHIR_INTERNED(_zephir_interned[8], "column"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1254);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_24$$21);
			zephir_array_fetch_key(&_24$$21, &column, ZEPHIR_INTERNED(_zephir_interned[5], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1257);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_25$$21 = ZEPHIR_IS_STRING(&_24$$21, "object");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_25$$21) {
				ZEPHIR_OBS_NVAR(&modelName);
				zephir_array_fetch_key(&modelName, &column, ZEPHIR_INTERNED(_zephir_interned[9], "model"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1258);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&instance);
				zephir_read_property_cached(&_26$$22, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsInstances"), 1095, PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_27$$22 = zephir_array_isset_fetch(&instance, &_26$$22, &modelName, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_27$$22)) {
					ZEPHIR_CALL_METHOD_CACHED(&instance, &manager, "load", &_zephir_call_cache[6], &modelName);
					zephir_check_call_status();
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsInstances"), 1095, &modelName, &instance);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_CALL_METHOD_CACHED(&attributes, &metaData, "getAttributes", &_zephir_call_cache[7], &instance);
				zephir_check_call_status();
				if (isComplex) {
					ZEPHIR_INIT_NVAR(&_29$$24);
					ZVAL_STRING(&_29$$24, "orm.column_renaming");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_28$$24, phalcon_support_settings_ce, "get", &_zephir_call_cache[8], &_29$$24);
					zephir_check_call_status();
					if (zephir_is_true(&_28$$24)) {
						ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[9], &instance);
						zephir_check_call_status();
					} else {
						ZEPHIR_INIT_NVAR(&columnMap);
						ZVAL_NULL(&columnMap);
					}
					ZEPHIR_INIT_NVAR(&_29$$24);
					_30$$24 = zephir_foreach_init(&_29$$24, &attributes, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_32$$24 = zephir_foreach_cursor_at(&_29$$24, _30$$24, 0);
					while (1) {
						_31$$24 = zephir_foreach_next(&_29$$24, &_32$$24, 0, NULL);
						if (!_31$$24) {
							break;
						}
						ZEPHIR_INIT_NVAR(&attribute);
						ZVAL_COPY_DEREF(&attribute, _31$$24);
							ZEPHIR_INIT_NVAR(&_33$$27);
							zephir_create_array(&_33$$27, 3, 0);
							zephir_array_fast_append(&_33$$27, &attribute);
							zephir_array_fast_append(&_33$$27, &sqlColumn);
							ZEPHIR_INIT_NVAR(&_34$$27);
							ZEPHIR_CONCAT_SVSV(&_34$$27, "_", &sqlColumn, "_", &attribute);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_fast_append(&_33$$27, &_34$$27);
							zephir_array_append(&selectColumns, &_33$$27, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1287);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_29$$24);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_multi(&columns1, &instance, SL("zk"), 2, &aliasCopy, ZEPHIR_INTERNED(_zephir_interned[10], "instance"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_multi(&columns1, &attributes, SL("zk"), 2, &aliasCopy, ZEPHIR_INTERNED(_zephir_interned[11], "attributes"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_multi(&columns1, &columnMap, SL("zk"), 2, &aliasCopy, ZEPHIR_INTERNED(_zephir_interned[12], "columnMap"));
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_35$$24, &manager, "isKeepingSnapshots", &_zephir_call_cache[10], &instance);
					zephir_check_call_status();
					isKeepingSnapshots = zephir_get_boolval(&_35$$24);
					if (isKeepingSnapshots) {
						ZEPHIR_INIT_NVAR(&_36$$28);
						ZVAL_BOOL(&_36$$28, isKeepingSnapshots);
						zephir_array_update_multi(&columns1, &_36$$28, SL("zk"), 2, &aliasCopy, ZEPHIR_INTERNED(_zephir_interned[13], "keepSnapshots"));
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					ZEPHIR_INIT_NVAR(&_37$$29);
					_38$$29 = zephir_foreach_init(&_37$$29, &attributes, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_40$$29 = zephir_foreach_cursor_at(&_37$$29, _38$$29, 0);
					while (1) {
						_39$$29 = zephir_foreach_next(&_37$$29, &_40$$29, 0, NULL);
						if (!_39$$29) {
							break;
						}
						ZEPHIR_INIT_NVAR(&attribute);
						ZVAL_COPY_DEREF(&attribute, _39$$29);
							ZEPHIR_INIT_NVAR(&_41$$30);
							zephir_create_array(&_41$$30, 2, 0);
							zephir_array_fast_append(&_41$$30, &attribute);
							zephir_array_fast_append(&_41$$30, &sqlColumn);
							zephir_array_append(&selectColumns, &_41$$30, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1309);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_37$$29);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				ZEPHIR_INIT_NVAR(&columnAlias);
				if (Z_TYPE_P(&aliasCopy) == IS_LONG) {
					ZEPHIR_INIT_NVAR(&_42$$32);
					zephir_create_array(&_42$$32, 2, 0);
					zephir_array_fast_append(&_42$$32, &sqlColumn);
					zephir_array_fast_append(&_42$$32, &__$null);
					ZEPHIR_CPY_WRT(&columnAlias, &_42$$32);
				} else {
					ZEPHIR_INIT_NVAR(&_43$$33);
					zephir_create_array(&_43$$33, 3, 0);
					zephir_array_fast_append(&_43$$33, &sqlColumn);
					zephir_array_fast_append(&_43$$33, &__$null);
					zephir_array_fast_append(&_43$$33, &aliasCopy);
					ZEPHIR_CPY_WRT(&columnAlias, &_43$$33);
				}
				zephir_array_append(&selectColumns, &columnAlias, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1322);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			_44$$21 = !isComplex;
			if (_44$$21) {
				_44$$21 = isSimpleStd;
			}
			if (_44$$21) {
				ZEPHIR_OBS_NVAR(&sqlAlias);
				_45$$34 = zephir_array_isset_key_fetch(&sqlAlias, &column, ZEPHIR_INTERNED(_zephir_interned[14], "sqlAlias"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_45$$34) {
					zephir_array_update_zval(&simpleColumnMap, &sqlAlias, &aliasCopy, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_update_zval(&simpleColumnMap, &aliasCopy, &aliasCopy, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_20);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&processed);
	array_init(&processed);
	ZEPHIR_INIT_VAR(&bindCounts);
	array_init(&bindCounts);
	zephir_array_update_key(&intermediate, ZEPHIR_INTERNED(_zephir_interned[4], "columns"), &selectColumns, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_46);
	_47 = zephir_foreach_init(&_46, &bindParams, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_50 = zephir_foreach_cursor_at(&_46, _47, 0);
	while (1) {
		_48 = zephir_foreach_next(&_46, &_50, 0, &_49);
		if (!_48) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _48);
		ZEPHIR_INIT_NVAR(&wildcard);
		ZVAL_COPY_VALUE(&wildcard, &_49);
			if (Z_TYPE_P(&wildcard) == IS_LONG) {
				ZEPHIR_INIT_NVAR(&wildcardValue);
				ZEPHIR_CONCAT_SV(&wildcardValue, ":", &wildcard);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CPY_WRT(&wildcardValue, &wildcard);
			}
			zephir_array_update_zval(&processed, &wildcardValue, &value, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&value) == IS_ARRAY) {
				ZEPHIR_INIT_NVAR(&_51$$40);
				ZVAL_LONG(&_51$$40, zephir_fast_count_int(&value));
				zephir_array_update_zval(&bindCounts, &wildcardValue, &_51$$40, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_46);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&processedTypes);
	array_init(&processedTypes);
	ZEPHIR_INIT_NVAR(&_52);
	_53 = zephir_foreach_init(&_52, &bindTypes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_56 = zephir_foreach_cursor_at(&_52, _53, 0);
	while (1) {
		_54 = zephir_foreach_next(&_52, &_56, 0, &_55);
		if (!_54) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _54);
		ZEPHIR_INIT_NVAR(&typeWildcard);
		ZVAL_COPY_VALUE(&typeWildcard, &_55);
			if (Z_TYPE_P(&typeWildcard) == IS_LONG) {
				ZEPHIR_INIT_NVAR(&_57$$42);
				ZEPHIR_CONCAT_SV(&_57$$42, ":", &typeWildcard);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&processedTypes, &_57$$42, &value, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_zval(&processedTypes, &typeWildcard, &value, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_52);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(ZEPHIR_IS_EMPTY(&bindCounts))) {
		zephir_array_update_key(&intermediate, ZEPHIR_INTERNED(_zephir_interned[15], "bindCounts"), &bindCounts, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&dialect, &connection, "getDialect", &_zephir_call_cache[11]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&sqlSelect, &dialect, "select", &_zephir_call_cache[12], &intermediate);
	zephir_check_call_status();
	zephir_read_property_cached(&_58, this_ptr, ZEPHIR_INTERNED(_zephir_interned[16], "sharedLock"), 1093, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_58)) {
		ZEPHIR_CALL_METHOD_CACHED(&_59$$45, &dialect, "sharedLock", &_zephir_call_cache[13], &sqlSelect);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&sqlSelect, &_59$$45);
	}
	ZEPHIR_INIT_VAR(&rawWildcards);
	array_init(&rawWildcards);
	ZEPHIR_INIT_NVAR(&_60);
	_61 = zephir_foreach_init(&_60, &processed, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_64 = zephir_foreach_cursor_at(&_60, _61, 0);
	while (1) {
		_62 = zephir_foreach_next(&_60, &_64, 0, &_63);
		if (!_62) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _62);
		ZEPHIR_INIT_NVAR(&wildcard);
		ZVAL_COPY_VALUE(&wildcard, &_63);
			_65$$46 = Z_TYPE_P(&value) == IS_OBJECT;
			if (_65$$46) {
				_65$$46 = zephir_instance_of_ev(&value, phalcon_db_rawvalue_ce);
			}
			if (_65$$46) {
				zephir_array_append(&rawWildcards, &wildcard, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1397);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_60);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_fast_count_int(&rawWildcards) > 1) {
		ZEPHIR_INIT_VAR(&_66$$48);
		ZEPHIR_INIT_NVAR(&_66$$48);
		zephir_create_closure_ex(&_66$$48, NULL, phalcon_89__closure_ce, SL("__invoke"));
		ZEPHIR_OBSERVE_IF_UNDEF(&rawWildcards);
		ZEPHIR_MAKE_REF(&rawWildcards);
		ZEPHIR_CALL_FUNCTION(NULL, "usort", NULL, 234, &rawWildcards, &_66$$48);
		ZEPHIR_UNREF(&rawWildcards);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_67);
	_68 = zephir_foreach_init(&_67, &rawWildcards, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_70 = zephir_foreach_cursor_at(&_67, _68, 0);
	while (1) {
		_69 = zephir_foreach_next(&_67, &_70, 0, NULL);
		if (!_69) {
			break;
		}
		ZEPHIR_INIT_NVAR(&wildcard);
		ZVAL_COPY_DEREF(&wildcard, _69);
			ZEPHIR_OBS_NVAR(&_71$$49);
			zephir_array_fetch(&_71$$49, &processed, &wildcard, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1420);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_cast_to_string(&_72$$49, &_71$$49);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&rawValue, &_72$$49);
			ZEPHIR_INIT_NVAR(&_73$$49);
			zephir_substr(&_73$$49, &wildcard, 0 , 1 , 0);
			if (ZEPHIR_IS_STRING_IDENTICAL(&_73$$49, ":")) {
				ZEPHIR_INIT_NVAR(&placeholder);
				zephir_substr(&placeholder, &wildcard, 1 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
			} else {
				ZEPHIR_CPY_WRT(&placeholder, &wildcard);
			}
			ZEPHIR_INIT_NVAR(&_74$$49);
			ZVAL_STRING(&_74$$49, "/");
			ZEPHIR_CALL_FUNCTION(&_75$$49, "preg_quote", &_76, 175, &placeholder, &_74$$49);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_77$$49);
			ZEPHIR_CONCAT_SVS(&_77$$49, "/:", &_75$$49, "\\b/");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_74$$49);
			object_init_ex(&_74$$49, phalcon_90__closure_ce);
			zephir_update_property_zval_cached(&_74$$49, ZEPHIR_INTERNED(_zephir_interned[17], "rawValue"), 0, &rawValue);
			ZEPHIR_INIT_NVAR(&_78$$49);
			ZEPHIR_INIT_NVAR(&_78$$49);
			zephir_create_closure_bound(&_78$$49, &_74$$49, NULL, phalcon_90__closure_ce, SL("__invoke"));
			ZEPHIR_CALL_FUNCTION(&_79$$49, "preg_replace_callback", &_80, 229, &_77$$49, &_78$$49, &sqlSelect);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&sqlSelect, &_79$$49);
			zephir_array_unset(&processed, &wildcard, PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_unset(&processedTypes, &wildcard, PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_67);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (simulate) {
		zephir_create_array(return_value, 3, 0);
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[18], "sql"), &sqlSelect, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[19], "bind"), &processed, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[20], "bindTypes"), &processedTypes, PH_COPY | PH_SEPARATE);
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&result, &connection, "query", &_zephir_call_cache[14], &sqlSelect, &processed, &processedTypes);
	zephir_check_call_status();
	if (zephir_instance_of_ev(&result, phalcon_db_resultinterface_ce)) {
		ZEPHIR_CPY_WRT(&resultData, &result);
	} else {
		ZEPHIR_INIT_NVAR(&resultData);
		ZVAL_NULL(&resultData);
	}
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "cache"), 1085, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&cache, &_81);
	if (!(isComplex)) {
		if (isSimpleStd) {
			zephir_read_property_cached(&_82$$54, this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "resultsetRowClass"), 1092, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!ZEPHIR_IS_STRING_IDENTICAL(&_82$$54, "")) {
				zephir_read_property_cached(&_83$$55, this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "resultsetRowClass"), 1092, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&resultObject);
				ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&resultObject, &_83$$55);
				zephir_check_call_status();
			} else {
				ZEPHIR_INIT_VAR(&_84$$56);
				object_init_ex(&_84$$56, phalcon_mvc_model_row_ce);
				if (zephir_has_constructor(&_84$$56)) {
					zephir_constructor_start(&_84$$56);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_84$$56, "__construct", &_zephir_call_cache[15]);
					zephir_check_call_status();
					zephir_constructor_finish(&_84$$56);
				}

				ZEPHIR_CPY_WRT(&resultObject, &_84$$56);
				ZEPHIR_INIT_NVAR(&_84$$56);
			}
			isKeepingSnapshots = 0;
		} else {
			if (Z_TYPE_P(&instance) == IS_OBJECT) {
				ZEPHIR_CPY_WRT(&resultObject, &instance);
			} else {
				ZEPHIR_CPY_WRT(&resultObject, &model);
			}
			ZEPHIR_INIT_VAR(&_86$$57);
			ZVAL_STRING(&_86$$57, "orm.cast_on_hydrate");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_85$$57, phalcon_support_settings_ce, "get", &_zephir_call_cache[16], &_86$$57);
			zephir_check_call_status();
			if (!(zephir_is_true(&_85$$57))) {
				ZEPHIR_CALL_METHOD_CACHED(&simpleColumnMap, &metaData, "getColumnMap", &_zephir_call_cache[17], &resultObject);
				zephir_check_call_status();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[18], &resultObject);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&typesColumnMap, &metaData, "getDataTypes", &_zephir_call_cache[19], &resultObject);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&simpleColumnMap);
				if (Z_TYPE_P(&columnMap) == IS_NULL) {
					array_init(&simpleColumnMap);
					ZEPHIR_CALL_METHOD_CACHED(&_87$$62, &metaData, "getAttributes", &_zephir_call_cache[20], &resultObject);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_88$$62);
					_89$$62 = zephir_foreach_init(&_88$$62, &_87$$62, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_91$$62 = zephir_foreach_cursor_at(&_88$$62, _89$$62, 0);
					while (1) {
						_90$$62 = zephir_foreach_next(&_88$$62, &_91$$62, 0, NULL);
						if (!_90$$62) {
							break;
						}
						ZEPHIR_INIT_NVAR(&attribute);
						ZVAL_COPY_DEREF(&attribute, _90$$62);
							ZEPHIR_INIT_NVAR(&_92$$63);
							zephir_create_array(&_92$$63, 2, 0);
							zephir_array_fast_append(&_92$$63, &attribute);
							ZEPHIR_OBS_NVAR(&_93$$63);
							zephir_array_fetch(&_93$$63, &typesColumnMap, &attribute, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1509);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_fast_append(&_92$$63, &_93$$63);
							zephir_array_update_zval(&simpleColumnMap, &attribute, &_92$$63, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_88$$62);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					array_init(&simpleColumnMap);
					ZEPHIR_INIT_NVAR(&_94$$64);
					_95$$64 = zephir_foreach_init(&_94$$64, &columnMap, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_98$$64 = zephir_foreach_cursor_at(&_94$$64, _95$$64, 0);
					while (1) {
						_96$$64 = zephir_foreach_next(&_94$$64, &_98$$64, 0, &_97$$64);
						if (!_96$$64) {
							break;
						}
						ZEPHIR_INIT_NVAR(&attribute);
						ZVAL_COPY_DEREF(&attribute, _96$$64);
						ZEPHIR_INIT_NVAR(&column);
						ZVAL_COPY_VALUE(&column, &_97$$64);
							ZEPHIR_INIT_NVAR(&_99$$65);
							zephir_create_array(&_99$$65, 2, 0);
							zephir_array_fast_append(&_99$$65, &attribute);
							ZEPHIR_OBS_NVAR(&_100$$65);
							zephir_array_fetch(&_100$$65, &typesColumnMap, &column, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1518);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_fast_append(&_99$$65, &_100$$65);
							zephir_array_update_zval(&simpleColumnMap, &column, &_99$$65, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
					}
					ZEPHIR_INIT_NVAR(&_94$$64);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
			ZEPHIR_CALL_METHOD_CACHED(&_101$$57, &manager, "isKeepingSnapshots", &_zephir_call_cache[21], &resultObject);
			zephir_check_call_status();
			isKeepingSnapshots = zephir_get_boolval(&_101$$57);
		}
		_102$$53 = zephir_instance_of_ev(&resultObject, phalcon_mvc_modelinterface_ce);
		if (_102$$53) {
			_102$$53 = (zephir_method_exists_ex(&resultObject, ZEND_STRL("getresultsetclass")) == SUCCESS);
		}
		if (_102$$53) {
			ZEPHIR_CALL_METHOD_CACHED(&resultsetClassName, &resultObject, "getResultsetClass", &_zephir_call_cache[22]);
			zephir_check_call_status();
			if (zephir_is_true(&resultsetClassName)) {
				if (UNEXPECTED(!(zephir_class_exists(&resultsetClassName, 1)))) {
					ZEPHIR_INIT_VAR(&_103$$68);
					object_init_ex(&_103$$68, phalcon_mvc_model_query_exceptions_resultsetclassnotfound_ce);
					zephir_constructor_start(&_103$$68);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_103$$68, "__construct", &_zephir_call_cache[23], &resultsetClassName);
					zephir_check_call_status();
					zephir_constructor_finish(&_103$$68);
					zephir_throw_exception_debug(&_103$$68, "phalcon/Mvc/Model/Query.zep", 1534);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_104$$67);
				ZVAL_STRING(&_104$$67, "Phalcon\\Mvc\\Model\\ResultsetInterface");
				ZEPHIR_CALL_FUNCTION(&_105$$67, "is_subclass_of", NULL, 41, &resultsetClassName, &_104$$67);
				zephir_check_call_status();
				if (UNEXPECTED(!zephir_is_true(&_105$$67))) {
					ZEPHIR_INIT_VAR(&_106$$69);
					object_init_ex(&_106$$69, phalcon_mvc_model_query_exceptions_invalidresultsetclass_ce);
					zephir_constructor_start(&_106$$69);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_106$$69, "__construct", &_zephir_call_cache[24], &resultsetClassName);
					zephir_check_call_status();
					zephir_constructor_finish(&_106$$69);
					zephir_throw_exception_debug(&_106$$69, "phalcon/Mvc/Model/Query.zep", 1538);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_107$$67);
				zephir_create_array(&_107$$67, 5, 0);
				zephir_array_fast_append(&_107$$67, &simpleColumnMap);
				zephir_array_fast_append(&_107$$67, &resultObject);
				zephir_array_fast_append(&_107$$67, &resultData);
				zephir_array_fast_append(&_107$$67, &cache);
				ZEPHIR_INIT_NVAR(&_104$$67);
				ZVAL_BOOL(&_104$$67, isKeepingSnapshots);
				zephir_array_fast_append(&_107$$67, &_104$$67);
				ZEPHIR_LAST_CALL_STATUS = zephir_create_instance_params(return_value, &resultsetClassName, &_107$$67);
				zephir_check_call_status();
				RETURN_MM();
			}
		}
		object_init_ex(return_value, phalcon_mvc_model_resultset_simple_ce);
		zephir_constructor_start(return_value);
		if (isKeepingSnapshots) {
			ZVAL_BOOL(&_108$$53, 1);
		} else {
			ZVAL_BOOL(&_108$$53, 0);
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[25], &simpleColumnMap, &resultObject, &resultData, &cache, &_108$$53);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
		RETURN_MM();
	}
	object_init_ex(return_value, phalcon_mvc_model_resultset_complex_ce);
	zephir_constructor_start(return_value);
	zephir_read_property_cached(&_81, this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "resultsetRowClass"), 1092, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[26], &columns1, &resultData, &cache, &_81);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Executes the UPDATE intermediate representation producing a
 * Phalcon\Mvc\Model\Query\Status
 *
 * @phpstan-param mvc_query_ir $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, executeUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[45];
	zephir_foreach_cursor _9, _21$$12;
	HashPosition _6, _19$$12;
	zend_bool _0, _3, _10$$5, _15$$10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, models, modelName, model, connection, dialect, fields, values, updateValues, fieldName, value, selectBindParams, selectBindTypes, number, field, records, exprValue, updateValue, wildcard, record, exception, _2, _5, *_7, _8, _26, _31, _1$$3, _4$$4, _11$$5, _12$$10, _13$$10, _14$$10, _16$$11, _17$$12, _18$$12, *_20$$12, _22$$12, _23$$12, _24$$12, _25$$14, _27$$16, _28$$17, _29$$17, _30$$15;
	zval intermediate, bindParams, bindTypes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&dialect);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&updateValues);
	ZVAL_UNDEF(&fieldName);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&selectBindParams);
	ZVAL_UNDEF(&selectBindTypes);
	ZVAL_UNDEF(&number);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&exprValue);
	ZVAL_UNDEF(&updateValue);
	ZVAL_UNDEF(&wildcard);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&exception);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_26);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$10);
	ZVAL_UNDEF(&_13$$10);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_16$$11);
	ZVAL_UNDEF(&_17$$12);
	ZVAL_UNDEF(&_18$$12);
	ZVAL_UNDEF(&_22$$12);
	ZVAL_UNDEF(&_23$$12);
	ZVAL_UNDEF(&_24$$12);
	ZVAL_UNDEF(&_25$$14);
	ZVAL_UNDEF(&_27$$16);
	ZVAL_UNDEF(&_28$$17);
	ZVAL_UNDEF(&_29$$17);
	ZVAL_UNDEF(&_30$$15);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_method_cache _zephir_call_cache[26];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 45, __func__);
	zephir_fetch_params(1, 3, 0, &intermediate_param, &bindParams_param, &bindTypes_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	zephir_memory_observe(&models);
	zephir_array_fetch_key(&models, &intermediate, ZEPHIR_INTERNED(_zephir_interned[0], "models"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1592);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_0 = zephir_array_isset_value_long(&models, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(_0)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_updatemultiplenotsupported_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 1595);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&modelName);
	zephir_array_fetch_long(&modelName, &models, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1598);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&model);
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsInstances"), 1095, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_fetch(&model, &_2, &modelName, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_3)) {
		zephir_read_property_cached(&_4$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&model, &_4$$4, "load", &_zephir_call_cache[1], &modelName);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getWriteConnection", &_zephir_call_cache[2], &model, &intermediate, &bindParams, &bindTypes);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&dialect, &connection, "getDialect", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_memory_observe(&fields);
	zephir_array_fetch_key(&fields, &intermediate, ZEPHIR_INTERNED(_zephir_interned[3], "fields"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1617);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&values);
	zephir_array_fetch_key(&values, &intermediate, ZEPHIR_INTERNED(_zephir_interned[4], "values"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1618);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&updateValues);
	array_init(&updateValues);
	ZEPHIR_CPY_WRT(&selectBindParams, &bindParams);
	ZEPHIR_CPY_WRT(&selectBindTypes, &bindTypes);
	ZEPHIR_INIT_NVAR(&_5);
	_6 = zephir_foreach_init(&_5, &fields, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_5, _6, 0);
	while (1) {
		_7 = zephir_foreach_next(&_5, &_9, 0, &_8);
		if (!_7) {
			break;
		}
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _7);
		ZEPHIR_INIT_NVAR(&number);
		ZVAL_COPY_VALUE(&number, &_8);
			ZEPHIR_OBS_NVAR(&value);
			zephir_array_fetch(&value, &values, &number, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1633);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&exprValue);
			zephir_array_fetch_key(&exprValue, &value, ZEPHIR_INTERNED(_zephir_interned[5], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1634);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_10$$5 = zephir_array_isset_value_key(&field, ZEPHIR_INTERNED(_zephir_interned[6], "balias"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_10$$5) {
				ZEPHIR_OBS_NVAR(&fieldName);
				zephir_array_fetch_key(&fieldName, &field, ZEPHIR_INTERNED(_zephir_interned[6], "balias"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1637);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_OBS_NVAR(&fieldName);
				zephir_array_fetch_key(&fieldName, &field, ZEPHIR_INTERNED(_zephir_interned[7], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1639);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&_11$$5);
			zephir_array_fetch_key(&_11$$5, &value, ZEPHIR_INTERNED(_zephir_interned[8], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1642);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (ZEPHIR_IS_LONG(&_11$$5, 260)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&_11$$5, 258)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&_11$$5, 259)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&_11$$5, 322)) { goto zephir_switch_0_clause_3; }
			if (ZEPHIR_IS_LONG(&_11$$5, 273)) { goto zephir_switch_0_clause_4; }
			if (ZEPHIR_IS_LONG(&_11$$5, 274)) { goto zephir_switch_0_clause_5; }
			if (ZEPHIR_IS_LONG(&_11$$5, 277)) { goto zephir_switch_0_clause_6; }
			goto zephir_switch_0_clause_7;
			zephir_switch_0_clause_0: ;
			zephir_switch_0_clause_1: ;
			zephir_switch_0_clause_2: ;
				ZEPHIR_CALL_METHOD_CACHED(&updateValue, &dialect, "getSqlExpression", &_zephir_call_cache[4], &exprValue);
				zephir_check_call_status();
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&updateValue);
				ZVAL_NULL(&updateValue);
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
			zephir_switch_0_clause_5: ;
			zephir_switch_0_clause_6: ;
				ZEPHIR_CALL_METHOD_CACHED(&_12$$10, &dialect, "getSqlExpression", &_zephir_call_cache[5], &exprValue);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_13$$10);
				ZVAL_STRING(&_13$$10, ":");
				ZEPHIR_INIT_NVAR(&_14$$10);
				ZVAL_STRING(&_14$$10, "");
				ZEPHIR_INIT_NVAR(&wildcard);
				zephir_fast_str_replace(&wildcard, &_13$$10, &_14$$10, &_12$$10);
				ZEPHIR_OBS_NVAR(&updateValue);
				_15$$10 = zephir_array_isset_fetch(&updateValue, &bindParams, &wildcard, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_15$$10))) {
					ZEPHIR_INIT_NVAR(&_16$$11);
					object_init_ex(&_16$$11, phalcon_mvc_model_query_exceptions_bindparameternotinplaceholders_ce);
					zephir_constructor_start(&_16$$11);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_16$$11, "__construct", &_zephir_call_cache[6], &wildcard);
					zephir_check_call_status();
					zephir_constructor_finish(&_16$$11);
					zephir_throw_exception_debug(&_16$$11, "phalcon/Mvc/Model/Query.zep", 1663);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset(&selectBindParams, &wildcard, PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_unset(&selectBindTypes, &wildcard, PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_CALL_METHOD_CACHED(&_17$$12, this_ptr, "getPlaceholderNames", &_zephir_call_cache[7], &exprValue);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_18$$12);
				_19$$12 = zephir_foreach_init(&_18$$12, &_17$$12, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_21$$12 = zephir_foreach_cursor_at(&_18$$12, _19$$12, 0);
				while (1) {
					_20$$12 = zephir_foreach_next(&_18$$12, &_21$$12, 0, NULL);
					if (!_20$$12) {
						break;
					}
					ZEPHIR_INIT_NVAR(&wildcard);
					ZVAL_COPY_DEREF(&wildcard, _20$$12);
						zephir_array_unset(&selectBindParams, &wildcard, PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_unset(&selectBindTypes, &wildcard, PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
				}
				ZEPHIR_INIT_NVAR(&_18$$12);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_22$$12);
				object_init_ex(&_22$$12, phalcon_db_rawvalue_ce);
				zephir_constructor_start(&_22$$12);
				ZEPHIR_RESOLVE_METHOD_CACHED(&dialect, "getSqlExpression", &_zephir_call_cache[8]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_24$$12, this_ptr, "replacePlaceholders", &_zephir_call_cache[9], &connection, &exprValue, &bindParams);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_23$$12, &dialect, "getSqlExpression", &_zephir_call_cache[8], &_24$$12);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_22$$12, "__construct", &_zephir_call_cache[10], &_23$$12);
				zephir_check_call_status();
				zephir_constructor_finish(&_22$$12);
				ZEPHIR_CPY_WRT(&updateValue, &_22$$12);
				ZEPHIR_INIT_NVAR(&_22$$12);
				goto zephir_switch_0_end;
			zephir_switch_0_end: ;

			zephir_array_update_zval(&updateValues, &fieldName, &updateValue, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&records, this_ptr, "getRelatedRecords", &_zephir_call_cache[11], &model, &intermediate, &selectBindParams, &selectBindTypes);
	zephir_check_call_status();
	if (!(zephir_fast_count_int(&records))) {
		object_init_ex(return_value, phalcon_mvc_model_query_status_ce);
		zephir_constructor_start(return_value);
		ZVAL_BOOL(&_25$$14, 1);
		ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[12], &_25$$14);
		zephir_check_call_status();
		zephir_constructor_finish(return_value);
		RETURN_MM();
	}
	ZEPHIR_CALL_METHOD_CACHED(&connection, this_ptr, "getWriteConnection", &_zephir_call_cache[13], &model, &intermediate, &bindParams, &bindTypes);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "begin", &_zephir_call_cache[14]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &records, "rewind", &_zephir_call_cache[15]);
	zephir_check_call_status();
	while (1) {
		ZEPHIR_CALL_METHOD_CACHED(&_26, &records, "valid", &_zephir_call_cache[16]);
		zephir_check_call_status();
		if (!(zephir_is_true(&_26))) {
			break;
		}

		/* try_start_1: */

			ZEPHIR_CALL_METHOD_CACHED(&record, &records, "current", &_zephir_call_cache[17]);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &record, "assign", &_zephir_call_cache[18], &updateValues);
			zephir_check_call_status_or_jump(try_end_1);
			ZEPHIR_CALL_METHOD_CACHED(&_27$$16, &record, "update", &_zephir_call_cache[19]);
			zephir_check_call_status_or_jump(try_end_1);
			if (!(zephir_is_true(&_27$$16))) {
				ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "rollback", &_zephir_call_cache[20]);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_INIT_NVAR(&_28$$17);
				object_init_ex(&_28$$17, phalcon_mvc_model_query_status_ce);
				zephir_constructor_start(&_28$$17);
				ZVAL_BOOL(&_29$$17, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_28$$17, "__construct", &_zephir_call_cache[21], &_29$$17, &record);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_28$$17);
				RETURN_CCTOR(&_28$$17);
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &records, "next", &_zephir_call_cache[22]);
			zephir_check_call_status_or_jump(try_end_1);

		try_end_1:

		if (EG(exception)) {
			ZEPHIR_INIT_NVAR(&_30$$15);
			ZVAL_OBJ(&_30$$15, EG(exception));
			Z_ADDREF_P(&_30$$15);
			if (zephir_is_instance_of(&_30$$15, SL("PDOException"))) {
				zend_clear_exception();
				ZEPHIR_CPY_WRT(&exception, &_30$$15);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "rollback", &_zephir_call_cache[23]);
				zephir_check_call_status();
				zephir_throw_exception_debug(&exception, "phalcon/Mvc/Model/Query.zep", 1747);
				ZEPHIR_MM_RESTORE();
				return;
			} else {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &connection, "commit", &_zephir_call_cache[24]);
	zephir_check_call_status();
	object_init_ex(return_value, phalcon_mvc_model_query_status_ce);
	zephir_constructor_start(return_value);
	ZVAL_BOOL(&_31, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[25], &_31);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * Resolves an expression in a single call argument
 *
 * @phpstan-param array<array-key, mixed> $argument
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getCallArgument)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *argument_param = NULL, _0;
	zval argument;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(argument, argument_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &argument_param);
	zephir_get_arrval(&argument, argument_param);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &argument, ZEPHIR_INTERNED(_zephir_interned[0], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1767);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_0, 352)) {
		zephir_create_array(return_value, 1, 0);
		zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("all"));
		RETURN_MM();
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getExpression", &_zephir_call_cache[0], &argument);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolves an expression in a single call argument
 *
 * @phpstan-param array<array-key, mixed> $expr
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getCaseExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zend_bool _5$$3;
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *expr_param = NULL, whenClauses, whenExpr, _0, _1, *_3, _13, _14, _7$$4, _8$$4, _9$$4, _11$$5, _12$$5;
	zval expr, _6$$4, _10$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&whenClauses);
	ZVAL_UNDEF(&whenExpr);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_12$$5);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 0, &expr_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&whenClauses);
	array_init(&whenClauses);
	zephir_memory_observe(&_0);
	zephir_array_fetch_key(&_0, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "right"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1788);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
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
		ZEPHIR_INIT_NVAR(&whenExpr);
		ZVAL_COPY_DEREF(&whenExpr, _3);
			_5$$3 = zephir_array_isset_value_key(&whenExpr, ZEPHIR_INTERNED(_zephir_interned[0], "right"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_5$$3) {
				ZEPHIR_INIT_NVAR(&_6$$4);
				zephir_create_array(&_6$$4, 3, 0);
				zephir_array_add_key_stringl(&_6$$4, ZEPHIR_INTERNED(_zephir_interned[1], "type"), SL("when"));
				ZEPHIR_OBS_NVAR(&_8$$4);
				zephir_array_fetch_key(&_8$$4, &whenExpr, ZEPHIR_INTERNED(_zephir_interned[2], "left"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1792);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_7$$4, this_ptr, "getExpression", &_zephir_call_cache[0], &_8$$4);
				zephir_check_call_status();
				zephir_array_update_key(&_6$$4, ZEPHIR_INTERNED(_zephir_interned[3], "expr"), &_7$$4, PH_COPY | PH_SEPARATE);
				ZEPHIR_OBS_NVAR(&_9$$4);
				zephir_array_fetch_key(&_9$$4, &whenExpr, ZEPHIR_INTERNED(_zephir_interned[0], "right"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1793);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_7$$4, this_ptr, "getExpression", &_zephir_call_cache[1], &_9$$4);
				zephir_check_call_status();
				zephir_array_update_key(&_6$$4, ZEPHIR_INTERNED(_zephir_interned[4], "then"), &_7$$4, PH_COPY | PH_SEPARATE);
				zephir_array_append(&whenClauses, &_6$$4, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1794);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_INIT_NVAR(&_10$$5);
				zephir_create_array(&_10$$5, 2, 0);
				zephir_array_add_key_stringl(&_10$$5, ZEPHIR_INTERNED(_zephir_interned[1], "type"), SL("else"));
				ZEPHIR_OBS_NVAR(&_12$$5);
				zephir_array_fetch_key(&_12$$5, &whenExpr, ZEPHIR_INTERNED(_zephir_interned[2], "left"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1798);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_11$$5, this_ptr, "getExpression", &_zephir_call_cache[2], &_12$$5);
				zephir_check_call_status();
				zephir_array_update_key(&_10$$5, ZEPHIR_INTERNED(_zephir_interned[3], "expr"), &_11$$5, PH_COPY | PH_SEPARATE);
				zephir_array_append(&whenClauses, &_10$$5, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 1799);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "type"), SL("case"));
	zephir_memory_observe(&_14);
	zephir_array_fetch_key(&_14, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "left"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 1805);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_13, this_ptr, "getExpression", &_zephir_call_cache[3], &_14);
	zephir_check_call_status();
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "expr"), &_13, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "when-clauses"), &whenClauses, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Resolves an expression from its intermediate code into an array
 *
 * @phpstan-param array<array-key, mixed> $expr
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getExpression)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[116];
	zephir_foreach_cursor _117$$80;
	HashPosition _115$$80;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool quoting = 1, tempNotQuoting = 0, _0, _112, _113, _1$$4, _3$$4, _36$$34, _37$$34, _38$$34, _39$$34, _40$$34, _41$$34, _42$$34, _43$$34, _44$$34, _64$$41;
	zval *expr_param = NULL, *quoting_param = NULL, __$true, bind, bindType, exprType, exprLeft, exprListItem, exprRight, listItems, name, value, valueParts, exprReturn, left, right, _119, _2$$5, _4$$6, _5$$7, _6$$8, _7$$9, _8$$10, _9$$11, _10$$12, _11$$13, _12$$14, _13$$16, _14$$17, _15$$18, _16$$19, _17$$20, _18$$21, _19$$22, _20$$23, _21$$24, _22$$25, _23$$25, _24$$26, _25$$27, _26$$29, _27$$30, _28$$31, _29$$31, _30$$31, _31$$31, _32$$31, _33$$32, _34$$32, _35$$32, _45$$35, _46$$35, _47$$35, _48$$36, _49$$36, _50$$36, _51$$37, _52$$37, _53$$37, _54$$38, _55$$38, _56$$38, _57$$39, _58$$39, _59$$39, _60$$40, _61$$40, _62$$40, _63$$41, _68$$41, _69$$41, _65$$42, _66$$43, _67$$44, _70$$45, _71$$46, _72$$46, _73$$47, _74$$48, _75$$49, _76$$50, _77$$51, _78$$52, _79$$53, _80$$54, _81$$55, _82$$56, _83$$57, _84$$58, _85$$59, _86$$60, _87$$61, _88$$62, _89$$63, _90$$64, _91$$64, _92$$64, _93$$64, _97$$64, _98$$64, _94$$65, _95$$65, _96$$65, _99$$68, _100$$68, _101$$68, _102$$69, _103$$70, _104$$71, _105$$72, _106$$73, _107$$74, _108$$75, _109$$76, _110$$77, _111$$78, _114$$80, *_116$$80, _118$$81;
	zval expr;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&bind);
	ZVAL_UNDEF(&bindType);
	ZVAL_UNDEF(&exprType);
	ZVAL_UNDEF(&exprLeft);
	ZVAL_UNDEF(&exprListItem);
	ZVAL_UNDEF(&exprRight);
	ZVAL_UNDEF(&listItems);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&valueParts);
	ZVAL_UNDEF(&exprReturn);
	ZVAL_UNDEF(&left);
	ZVAL_UNDEF(&right);
	ZVAL_UNDEF(&_119);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_5$$7);
	ZVAL_UNDEF(&_6$$8);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_8$$10);
	ZVAL_UNDEF(&_9$$11);
	ZVAL_UNDEF(&_10$$12);
	ZVAL_UNDEF(&_11$$13);
	ZVAL_UNDEF(&_12$$14);
	ZVAL_UNDEF(&_13$$16);
	ZVAL_UNDEF(&_14$$17);
	ZVAL_UNDEF(&_15$$18);
	ZVAL_UNDEF(&_16$$19);
	ZVAL_UNDEF(&_17$$20);
	ZVAL_UNDEF(&_18$$21);
	ZVAL_UNDEF(&_19$$22);
	ZVAL_UNDEF(&_20$$23);
	ZVAL_UNDEF(&_21$$24);
	ZVAL_UNDEF(&_22$$25);
	ZVAL_UNDEF(&_23$$25);
	ZVAL_UNDEF(&_24$$26);
	ZVAL_UNDEF(&_25$$27);
	ZVAL_UNDEF(&_26$$29);
	ZVAL_UNDEF(&_27$$30);
	ZVAL_UNDEF(&_28$$31);
	ZVAL_UNDEF(&_29$$31);
	ZVAL_UNDEF(&_30$$31);
	ZVAL_UNDEF(&_31$$31);
	ZVAL_UNDEF(&_32$$31);
	ZVAL_UNDEF(&_33$$32);
	ZVAL_UNDEF(&_34$$32);
	ZVAL_UNDEF(&_35$$32);
	ZVAL_UNDEF(&_45$$35);
	ZVAL_UNDEF(&_46$$35);
	ZVAL_UNDEF(&_47$$35);
	ZVAL_UNDEF(&_48$$36);
	ZVAL_UNDEF(&_49$$36);
	ZVAL_UNDEF(&_50$$36);
	ZVAL_UNDEF(&_51$$37);
	ZVAL_UNDEF(&_52$$37);
	ZVAL_UNDEF(&_53$$37);
	ZVAL_UNDEF(&_54$$38);
	ZVAL_UNDEF(&_55$$38);
	ZVAL_UNDEF(&_56$$38);
	ZVAL_UNDEF(&_57$$39);
	ZVAL_UNDEF(&_58$$39);
	ZVAL_UNDEF(&_59$$39);
	ZVAL_UNDEF(&_60$$40);
	ZVAL_UNDEF(&_61$$40);
	ZVAL_UNDEF(&_62$$40);
	ZVAL_UNDEF(&_63$$41);
	ZVAL_UNDEF(&_68$$41);
	ZVAL_UNDEF(&_69$$41);
	ZVAL_UNDEF(&_65$$42);
	ZVAL_UNDEF(&_66$$43);
	ZVAL_UNDEF(&_67$$44);
	ZVAL_UNDEF(&_70$$45);
	ZVAL_UNDEF(&_71$$46);
	ZVAL_UNDEF(&_72$$46);
	ZVAL_UNDEF(&_73$$47);
	ZVAL_UNDEF(&_74$$48);
	ZVAL_UNDEF(&_75$$49);
	ZVAL_UNDEF(&_76$$50);
	ZVAL_UNDEF(&_77$$51);
	ZVAL_UNDEF(&_78$$52);
	ZVAL_UNDEF(&_79$$53);
	ZVAL_UNDEF(&_80$$54);
	ZVAL_UNDEF(&_81$$55);
	ZVAL_UNDEF(&_82$$56);
	ZVAL_UNDEF(&_83$$57);
	ZVAL_UNDEF(&_84$$58);
	ZVAL_UNDEF(&_85$$59);
	ZVAL_UNDEF(&_86$$60);
	ZVAL_UNDEF(&_87$$61);
	ZVAL_UNDEF(&_88$$62);
	ZVAL_UNDEF(&_89$$63);
	ZVAL_UNDEF(&_90$$64);
	ZVAL_UNDEF(&_91$$64);
	ZVAL_UNDEF(&_92$$64);
	ZVAL_UNDEF(&_93$$64);
	ZVAL_UNDEF(&_97$$64);
	ZVAL_UNDEF(&_98$$64);
	ZVAL_UNDEF(&_94$$65);
	ZVAL_UNDEF(&_95$$65);
	ZVAL_UNDEF(&_96$$65);
	ZVAL_UNDEF(&_99$$68);
	ZVAL_UNDEF(&_100$$68);
	ZVAL_UNDEF(&_101$$68);
	ZVAL_UNDEF(&_102$$69);
	ZVAL_UNDEF(&_103$$70);
	ZVAL_UNDEF(&_104$$71);
	ZVAL_UNDEF(&_105$$72);
	ZVAL_UNDEF(&_106$$73);
	ZVAL_UNDEF(&_107$$74);
	ZVAL_UNDEF(&_108$$75);
	ZVAL_UNDEF(&_109$$76);
	ZVAL_UNDEF(&_110$$77);
	ZVAL_UNDEF(&_111$$78);
	ZVAL_UNDEF(&_114$$80);
	ZVAL_UNDEF(&_118$$81);
	ZEND_TLS zend_string *_zephir_interned[14];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(quoting)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 116, __func__);
	zephir_fetch_params(1, 1, 1, &expr_param, &quoting_param);
	zephir_get_arrval(&expr, expr_param);
	ZEPHIR_INIT_VAR(&exprReturn);
	array_init(&exprReturn);
	ZEPHIR_INIT_VAR(&left);
	ZVAL_NULL(&left);
	ZEPHIR_INIT_VAR(&right);
	ZVAL_NULL(&right);
	zephir_memory_observe(&exprType);
	_0 = zephir_array_isset_key_fetch(&exprType, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		tempNotQuoting = 1;
		if (!ZEPHIR_IS_LONG(&exprType, 409)) {
			zephir_memory_observe(&exprLeft);
			_1$$4 = zephir_array_isset_key_fetch(&exprLeft, &expr, ZEPHIR_INTERNED(_zephir_interned[1], "left"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_1$$4) {
				if (tempNotQuoting) {
					ZVAL_BOOL(&_2$$5, 1);
				} else {
					ZVAL_BOOL(&_2$$5, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&left, this_ptr, "getExpression", &_zephir_call_cache[0], &exprLeft, &_2$$5);
				zephir_check_call_status();
			}
			zephir_memory_observe(&exprRight);
			_3$$4 = zephir_array_isset_key_fetch(&exprRight, &expr, ZEPHIR_INTERNED(_zephir_interned[2], "right"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_3$$4) {
				if (tempNotQuoting) {
					ZVAL_BOOL(&_4$$6, 1);
				} else {
					ZVAL_BOOL(&_4$$6, 0);
				}
				ZEPHIR_CALL_METHOD_CACHED(&right, this_ptr, "getExpression", &_zephir_call_cache[1], &exprRight, &_4$$6);
				zephir_check_call_status();
			}
		}
		if (ZEPHIR_IS_CHAR(&exprType, '<')) { goto zephir_switch_0_clause_0; }
		if (ZEPHIR_IS_CHAR(&exprType, '=')) { goto zephir_switch_0_clause_1; }
		if (ZEPHIR_IS_CHAR(&exprType, '>')) { goto zephir_switch_0_clause_2; }
		if (ZEPHIR_IS_LONG(&exprType, 270)) { goto zephir_switch_0_clause_3; }
		if (ZEPHIR_IS_LONG(&exprType, 271)) { goto zephir_switch_0_clause_4; }
		if (ZEPHIR_IS_LONG(&exprType, 272)) { goto zephir_switch_0_clause_5; }
		if (ZEPHIR_IS_LONG(&exprType, 266)) { goto zephir_switch_0_clause_6; }
		if (ZEPHIR_IS_LONG(&exprType, 267)) { goto zephir_switch_0_clause_7; }
		if (ZEPHIR_IS_LONG(&exprType, 355)) { goto zephir_switch_0_clause_8; }
		if (ZEPHIR_IS_CHAR(&exprType, '+')) { goto zephir_switch_0_clause_9; }
		if (ZEPHIR_IS_CHAR(&exprType, '-')) { goto zephir_switch_0_clause_10; }
		if (ZEPHIR_IS_CHAR(&exprType, '*')) { goto zephir_switch_0_clause_11; }
		if (ZEPHIR_IS_CHAR(&exprType, '/')) { goto zephir_switch_0_clause_12; }
		if (ZEPHIR_IS_CHAR(&exprType, '%')) { goto zephir_switch_0_clause_13; }
		if (ZEPHIR_IS_CHAR(&exprType, '&')) { goto zephir_switch_0_clause_14; }
		if (ZEPHIR_IS_CHAR(&exprType, '|')) { goto zephir_switch_0_clause_15; }
		if (ZEPHIR_IS_LONG(&exprType, 356)) { goto zephir_switch_0_clause_16; }
		if (ZEPHIR_IS_LONG(&exprType, 407)) { goto zephir_switch_0_clause_17; }
		if (ZEPHIR_IS_LONG(&exprType, 367)) { goto zephir_switch_0_clause_18; }
		if (ZEPHIR_IS_LONG(&exprType, 258)) { goto zephir_switch_0_clause_19; }
		if (ZEPHIR_IS_LONG(&exprType, 259)) { goto zephir_switch_0_clause_20; }
		if (ZEPHIR_IS_LONG(&exprType, 414)) { goto zephir_switch_0_clause_21; }
		if (ZEPHIR_IS_LONG(&exprType, 334)) { goto zephir_switch_0_clause_22; }
		if (ZEPHIR_IS_LONG(&exprType, 335)) { goto zephir_switch_0_clause_23; }
		if (ZEPHIR_IS_LONG(&exprType, 260)) { goto zephir_switch_0_clause_24; }
		if (ZEPHIR_IS_LONG(&exprType, 273)) { goto zephir_switch_0_clause_25; }
		if (ZEPHIR_IS_LONG(&exprType, 274)) { goto zephir_switch_0_clause_26; }
		if (ZEPHIR_IS_LONG(&exprType, 277)) { goto zephir_switch_0_clause_27; }
		if (ZEPHIR_IS_LONG(&exprType, 322)) { goto zephir_switch_0_clause_28; }
		if (ZEPHIR_IS_LONG(&exprType, 268)) { goto zephir_switch_0_clause_29; }
		if (ZEPHIR_IS_LONG(&exprType, 351)) { goto zephir_switch_0_clause_30; }
		if (ZEPHIR_IS_LONG(&exprType, 275)) { goto zephir_switch_0_clause_31; }
		if (ZEPHIR_IS_LONG(&exprType, 357)) { goto zephir_switch_0_clause_32; }
		if (ZEPHIR_IS_CHAR(&exprType, '!')) { goto zephir_switch_0_clause_33; }
		if (ZEPHIR_IS_LONG(&exprType, 365)) { goto zephir_switch_0_clause_34; }
		if (ZEPHIR_IS_LONG(&exprType, 366)) { goto zephir_switch_0_clause_35; }
		if (ZEPHIR_IS_LONG(&exprType, 315)) { goto zephir_switch_0_clause_36; }
		if (ZEPHIR_IS_LONG(&exprType, 323)) { goto zephir_switch_0_clause_37; }
		if (ZEPHIR_IS_LONG(&exprType, 408)) { goto zephir_switch_0_clause_38; }
		if (ZEPHIR_IS_LONG(&exprType, 330)) { goto zephir_switch_0_clause_39; }
		if (ZEPHIR_IS_LONG(&exprType, 332)) { goto zephir_switch_0_clause_40; }
		if (ZEPHIR_IS_LONG(&exprType, 331)) { goto zephir_switch_0_clause_41; }
		if (ZEPHIR_IS_LONG(&exprType, 276)) { goto zephir_switch_0_clause_42; }
		if (ZEPHIR_IS_LONG(&exprType, 333)) { goto zephir_switch_0_clause_43; }
		if (ZEPHIR_IS_LONG(&exprType, 336)) { goto zephir_switch_0_clause_44; }
		if (ZEPHIR_IS_LONG(&exprType, 358)) { goto zephir_switch_0_clause_45; }
		if (ZEPHIR_IS_LONG(&exprType, 350)) { goto zephir_switch_0_clause_46; }
		if (ZEPHIR_IS_LONG(&exprType, 409)) { goto zephir_switch_0_clause_47; }
		if (ZEPHIR_IS_LONG(&exprType, 309)) { goto zephir_switch_0_clause_48; }
		if (ZEPHIR_IS_LONG(&exprType, 401)) { goto zephir_switch_0_clause_49; }
		if (ZEPHIR_IS_LONG(&exprType, 402)) { goto zephir_switch_0_clause_50; }
		if (ZEPHIR_IS_LONG(&exprType, 403)) { goto zephir_switch_0_clause_51; }
		if (ZEPHIR_IS_LONG(&exprType, 404)) { goto zephir_switch_0_clause_52; }
		if (ZEPHIR_IS_LONG(&exprType, 405)) { goto zephir_switch_0_clause_53; }
		if (ZEPHIR_IS_LONG(&exprType, 406)) { goto zephir_switch_0_clause_54; }
		if (ZEPHIR_IS_LONG(&exprType, 416)) { goto zephir_switch_0_clause_55; }
		if (ZEPHIR_IS_LONG(&exprType, 417)) { goto zephir_switch_0_clause_56; }
		if (ZEPHIR_IS_LONG(&exprType, 418)) { goto zephir_switch_0_clause_57; }
		goto zephir_switch_0_clause_58;
		zephir_switch_0_clause_0: ;
			ZEPHIR_INIT_VAR(&_5$$7);
			zephir_create_array(&_5$$7, 4, 0);
			zephir_array_add_key_stringl(&_5$$7, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_5$$7, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("<"));
			zephir_array_update_key(&_5$$7, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_5$$7, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_5$$7);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_1: ;
			ZEPHIR_INIT_VAR(&_6$$8);
			zephir_create_array(&_6$$8, 4, 0);
			zephir_array_add_key_stringl(&_6$$8, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_6$$8, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("="));
			zephir_array_update_key(&_6$$8, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_6$$8, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_6$$8);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_2: ;
			ZEPHIR_INIT_VAR(&_7$$9);
			zephir_create_array(&_7$$9, 4, 0);
			zephir_array_add_key_stringl(&_7$$9, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_7$$9, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL(">"));
			zephir_array_update_key(&_7$$9, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_7$$9, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_7$$9);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_3: ;
			ZEPHIR_INIT_VAR(&_8$$10);
			zephir_create_array(&_8$$10, 4, 0);
			zephir_array_add_key_stringl(&_8$$10, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_8$$10, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("<>"));
			zephir_array_update_key(&_8$$10, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_8$$10, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_8$$10);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_4: ;
			ZEPHIR_INIT_VAR(&_9$$11);
			zephir_create_array(&_9$$11, 4, 0);
			zephir_array_add_key_stringl(&_9$$11, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_9$$11, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("<="));
			zephir_array_update_key(&_9$$11, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_9$$11, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_9$$11);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_5: ;
			ZEPHIR_INIT_VAR(&_10$$12);
			zephir_create_array(&_10$$12, 4, 0);
			zephir_array_add_key_stringl(&_10$$12, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_10$$12, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL(">="));
			zephir_array_update_key(&_10$$12, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_10$$12, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_10$$12);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_6: ;
			ZEPHIR_INIT_VAR(&_11$$13);
			zephir_create_array(&_11$$13, 4, 0);
			zephir_array_add_key_stringl(&_11$$13, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_11$$13, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("AND"));
			zephir_array_update_key(&_11$$13, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_11$$13, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_11$$13);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_7: ;
			ZEPHIR_INIT_VAR(&_12$$14);
			zephir_create_array(&_12$$14, 4, 0);
			zephir_array_add_key_stringl(&_12$$14, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_12$$14, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("OR"));
			zephir_array_update_key(&_12$$14, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_12$$14, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_12$$14);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_8: ;
			ZEPHIR_CALL_METHOD_CACHED(&exprReturn, this_ptr, "getQualified", &_zephir_call_cache[2], &expr);
			zephir_check_call_status();
			goto zephir_switch_0_end;
		zephir_switch_0_clause_9: ;
			ZEPHIR_INIT_VAR(&_13$$16);
			zephir_create_array(&_13$$16, 4, 0);
			zephir_array_add_key_stringl(&_13$$16, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_13$$16, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("+"));
			zephir_array_update_key(&_13$$16, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_13$$16, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_13$$16);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_10: ;
			ZEPHIR_INIT_VAR(&_14$$17);
			zephir_create_array(&_14$$17, 4, 0);
			zephir_array_add_key_stringl(&_14$$17, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_14$$17, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("-"));
			zephir_array_update_key(&_14$$17, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_14$$17, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_14$$17);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_11: ;
			ZEPHIR_INIT_VAR(&_15$$18);
			zephir_create_array(&_15$$18, 4, 0);
			zephir_array_add_key_stringl(&_15$$18, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_15$$18, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("*"));
			zephir_array_update_key(&_15$$18, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_15$$18, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_15$$18);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_12: ;
			ZEPHIR_INIT_VAR(&_16$$19);
			zephir_create_array(&_16$$19, 4, 0);
			zephir_array_add_key_stringl(&_16$$19, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_16$$19, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("/"));
			zephir_array_update_key(&_16$$19, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_16$$19, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_16$$19);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_13: ;
			ZEPHIR_INIT_VAR(&_17$$20);
			zephir_create_array(&_17$$20, 4, 0);
			zephir_array_add_key_stringl(&_17$$20, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_17$$20, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("%"));
			zephir_array_update_key(&_17$$20, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_17$$20, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_17$$20);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_14: ;
			ZEPHIR_INIT_VAR(&_18$$21);
			zephir_create_array(&_18$$21, 4, 0);
			zephir_array_add_key_stringl(&_18$$21, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_18$$21, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("&"));
			zephir_array_update_key(&_18$$21, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_18$$21, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_18$$21);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_15: ;
			ZEPHIR_INIT_VAR(&_19$$22);
			zephir_create_array(&_19$$22, 4, 0);
			zephir_array_add_key_stringl(&_19$$22, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_19$$22, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("|"));
			zephir_array_update_key(&_19$$22, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_19$$22, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_19$$22);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_16: ;
		zephir_switch_0_clause_17: ;
			ZEPHIR_INIT_VAR(&_20$$23);
			zephir_create_array(&_20$$23, 2, 0);
			zephir_array_add_key_stringl(&_20$$23, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("parentheses"));
			zephir_array_update_key(&_20$$23, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_20$$23);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_18: ;
			ZEPHIR_INIT_VAR(&_21$$24);
			zephir_create_array(&_21$$24, 3, 0);
			zephir_array_add_key_stringl(&_21$$24, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_21$$24, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("-"));
			zephir_array_update_key(&_21$$24, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_21$$24);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_19: ;
		zephir_switch_0_clause_20: ;
		zephir_switch_0_clause_21: ;
			ZEPHIR_INIT_VAR(&_22$$25);
			zephir_create_array(&_22$$25, 2, 0);
			zephir_array_add_key_stringl(&_22$$25, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			zephir_memory_observe(&_23$$25);
			zephir_array_fetch_key(&_23$$25, &expr, ZEPHIR_INTERNED(_zephir_interned[4], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2026);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_22$$25, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_23$$25, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_22$$25);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_22: ;
			ZEPHIR_INIT_VAR(&_24$$26);
			zephir_create_array(&_24$$26, 2, 0);
			zephir_array_add_key_stringl(&_24$$26, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			zephir_array_add_key_stringl(&_24$$26, ZEPHIR_INTERNED(_zephir_interned[4], "value"), SL("TRUE"));
			ZEPHIR_CPY_WRT(&exprReturn, &_24$$26);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_23: ;
			ZEPHIR_INIT_VAR(&_25$$27);
			zephir_create_array(&_25$$27, 2, 0);
			zephir_array_add_key_stringl(&_25$$27, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			zephir_array_add_key_stringl(&_25$$27, ZEPHIR_INTERNED(_zephir_interned[4], "value"), SL("FALSE"));
			ZEPHIR_CPY_WRT(&exprReturn, &_25$$27);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_24: ;
			zephir_memory_observe(&value);
			zephir_array_fetch_key(&value, &expr, ZEPHIR_INTERNED(_zephir_interned[4], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2047);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&exprReturn);
			if (quoting) {
				ZEPHIR_INIT_VAR(&_26$$29);
				zephir_create_array(&_26$$29, 3, 0);
				zephir_array_add_key_stringl(&_26$$29, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
				zephir_array_update_key(&_26$$29, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &value, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_26$$29, ZEPHIR_INTERNED(_zephir_interned[5], "escape"), &__$true, PH_COPY | PH_SEPARATE);
				ZEPHIR_CPY_WRT(&exprReturn, &_26$$29);
			} else {
				ZEPHIR_INIT_VAR(&_27$$30);
				zephir_create_array(&_27$$30, 2, 0);
				zephir_array_add_key_stringl(&_27$$30, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
				zephir_array_update_key(&_27$$30, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &value, PH_COPY | PH_SEPARATE);
				ZEPHIR_CPY_WRT(&exprReturn, &_27$$30);
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_25: ;
			ZEPHIR_INIT_VAR(&_28$$31);
			zephir_create_array(&_28$$31, 2, 0);
			zephir_array_add_key_stringl(&_28$$31, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
			ZEPHIR_INIT_VAR(&_29$$31);
			zephir_memory_observe(&_30$$31);
			zephir_array_fetch_key(&_30$$31, &expr, ZEPHIR_INTERNED(_zephir_interned[4], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2073);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_31$$31);
			ZVAL_STRING(&_31$$31, "?");
			ZEPHIR_INIT_VAR(&_32$$31);
			ZVAL_STRING(&_32$$31, ":");
			zephir_fast_str_replace(&_29$$31, &_31$$31, &_32$$31, &_30$$31);
			zephir_array_update_key(&_28$$31, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_29$$31, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_28$$31);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_26: ;
			ZEPHIR_INIT_VAR(&_33$$32);
			zephir_create_array(&_33$$32, 2, 0);
			zephir_array_add_key_stringl(&_33$$32, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
			zephir_memory_observe(&_34$$32);
			zephir_array_fetch_key(&_34$$32, &expr, ZEPHIR_INTERNED(_zephir_interned[4], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2082);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_35$$32);
			ZEPHIR_CONCAT_SV(&_35$$32, ":", &_34$$32);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_33$$32, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_35$$32, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_33$$32);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_27: ;
			ZEPHIR_OBS_NVAR(&value);
			zephir_array_fetch_key(&value, &expr, ZEPHIR_INTERNED(_zephir_interned[4], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2087);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (zephir_memnstr_str(&value, SL(":"), "phalcon/Mvc/Model/Query.zep", 2089)) {
				ZEPHIR_INIT_VAR(&valueParts);
				zephir_fast_explode_str(&valueParts, SL(":"), &value, NULL);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&name);
				zephir_array_fetch_long(&name, &valueParts, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2091);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_memory_observe(&bindType);
				zephir_array_fetch_long(&bindType, &valueParts, 1, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2092);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_36$$34 = ZEPHIR_IS_STRING(&bindType, "str");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_36$$34) { goto zephir_switch_1_clause_0; }
				_37$$34 = ZEPHIR_IS_STRING(&bindType, "int");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_37$$34) { goto zephir_switch_1_clause_1; }
				_38$$34 = ZEPHIR_IS_STRING(&bindType, "double");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_38$$34) { goto zephir_switch_1_clause_2; }
				_39$$34 = ZEPHIR_IS_STRING(&bindType, "bool");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_39$$34) { goto zephir_switch_1_clause_3; }
				_40$$34 = ZEPHIR_IS_STRING(&bindType, "blob");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_40$$34) { goto zephir_switch_1_clause_4; }
				_41$$34 = ZEPHIR_IS_STRING(&bindType, "null");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_41$$34) { goto zephir_switch_1_clause_5; }
				_42$$34 = ZEPHIR_IS_STRING(&bindType, "array");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_42$$34) { goto zephir_switch_1_clause_6; }
				_43$$34 = ZEPHIR_IS_STRING(&bindType, "array-str");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_43$$34) { goto zephir_switch_1_clause_7; }
				_44$$34 = ZEPHIR_IS_STRING(&bindType, "array-int");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_44$$34) { goto zephir_switch_1_clause_8; }
				goto zephir_switch_1_clause_9;
				zephir_switch_1_clause_0: ;
					ZEPHIR_INIT_VAR(&_45$$35);
					ZVAL_LONG(&_45$$35, 2);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_45$$35);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_46$$35);
					zephir_create_array(&_46$$35, 2, 0);
					zephir_array_add_key_stringl(&_46$$35, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_47$$35);
					ZEPHIR_CONCAT_SV(&_47$$35, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_46$$35, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_47$$35, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_46$$35);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_1: ;
					ZEPHIR_INIT_VAR(&_48$$36);
					ZVAL_LONG(&_48$$36, 1);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_48$$36);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_49$$36);
					zephir_create_array(&_49$$36, 2, 0);
					zephir_array_add_key_stringl(&_49$$36, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_50$$36);
					ZEPHIR_CONCAT_SV(&_50$$36, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_49$$36, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_50$$36, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_49$$36);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_2: ;
					ZEPHIR_INIT_VAR(&_51$$37);
					ZVAL_LONG(&_51$$37, 32);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_51$$37);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_52$$37);
					zephir_create_array(&_52$$37, 2, 0);
					zephir_array_add_key_stringl(&_52$$37, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_53$$37);
					ZEPHIR_CONCAT_SV(&_53$$37, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_52$$37, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_53$$37, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_52$$37);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_3: ;
					ZEPHIR_INIT_VAR(&_54$$38);
					ZVAL_LONG(&_54$$38, 5);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_54$$38);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_55$$38);
					zephir_create_array(&_55$$38, 2, 0);
					zephir_array_add_key_stringl(&_55$$38, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_56$$38);
					ZEPHIR_CONCAT_SV(&_56$$38, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_55$$38, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_56$$38, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_55$$38);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_4: ;
					ZEPHIR_INIT_VAR(&_57$$39);
					ZVAL_LONG(&_57$$39, 3);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_57$$39);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_58$$39);
					zephir_create_array(&_58$$39, 2, 0);
					zephir_array_add_key_stringl(&_58$$39, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_59$$39);
					ZEPHIR_CONCAT_SV(&_59$$39, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_58$$39, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_59$$39, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_58$$39);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_5: ;
					ZEPHIR_INIT_VAR(&_60$$40);
					ZVAL_LONG(&_60$$40, 0);
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "bindTypes"), 1081, &name, &_60$$40);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_61$$40);
					zephir_create_array(&_61$$40, 2, 0);
					zephir_array_add_key_stringl(&_61$$40, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_62$$40);
					ZEPHIR_CONCAT_SV(&_62$$40, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_61$$40, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_62$$40, PH_COPY | PH_SEPARATE);
					ZEPHIR_CPY_WRT(&exprReturn, &_61$$40);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_6: ;
				zephir_switch_1_clause_7: ;
				zephir_switch_1_clause_8: ;
					zephir_memory_observe(&bind);
					zephir_read_property_cached(&_63$$41, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "bindParams"), 1080, PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_64$$41 = zephir_array_isset_fetch(&bind, &_63$$41, &name, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(!(_64$$41))) {
						ZEPHIR_INIT_VAR(&_65$$42);
						object_init_ex(&_65$$42, phalcon_mvc_model_query_exceptions_bindvaluerequired_ce);
						zephir_constructor_start(&_65$$42);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_65$$42, "__construct", &_zephir_call_cache[3], &name);
						zephir_check_call_status();
						zephir_constructor_finish(&_65$$42);
						zephir_throw_exception_debug(&_65$$42, "phalcon/Mvc/Model/Query.zep", 2160);
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(Z_TYPE_P(&bind) != IS_ARRAY)) {
						ZEPHIR_INIT_VAR(&_66$$43);
						object_init_ex(&_66$$43, phalcon_mvc_model_query_exceptions_bindtyperequiresarray_ce);
						zephir_constructor_start(&_66$$43);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_66$$43, "__construct", &_zephir_call_cache[4], &name);
						zephir_check_call_status();
						zephir_constructor_finish(&_66$$43);
						zephir_throw_exception_debug(&_66$$43, "phalcon/Mvc/Model/Query.zep", 2164);
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(ZEPHIR_IS_EMPTY(&bind))) {
						ZEPHIR_INIT_VAR(&_67$$44);
						object_init_ex(&_67$$44, phalcon_mvc_model_query_exceptions_emptyarrayplaceholdervalue_ce);
						zephir_constructor_start(&_67$$44);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_67$$44, "__construct", &_zephir_call_cache[5], &name);
						zephir_check_call_status();
						zephir_constructor_finish(&_67$$44);
						zephir_throw_exception_debug(&_67$$44, "phalcon/Mvc/Model/Query.zep", 2168);
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_INIT_VAR(&_68$$41);
					zephir_create_array(&_68$$41, 4, 0);
					zephir_array_add_key_stringl(&_68$$41, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
					ZEPHIR_INIT_VAR(&_69$$41);
					ZEPHIR_CONCAT_SV(&_69$$41, ":", &name);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&_68$$41, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_69$$41, PH_COPY | PH_SEPARATE);
					zephir_array_update_key(&_68$$41, ZEPHIR_INTERNED(_zephir_interned[8], "rawValue"), &name, PH_COPY | PH_SEPARATE);
					zephir_array_add_key_long(&_68$$41, ZEPHIR_INTERNED(_zephir_interned[9], "times"), zephir_fast_count_int(&bind));
					ZEPHIR_CPY_WRT(&exprReturn, &_68$$41);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_9: ;
					ZEPHIR_INIT_VAR(&_70$$45);
					object_init_ex(&_70$$45, phalcon_mvc_model_query_exceptions_unknownbindtype_ce);
					zephir_constructor_start(&_70$$45);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_70$$45, "__construct", &_zephir_call_cache[6], &bindType);
					zephir_check_call_status();
					zephir_constructor_finish(&_70$$45);
					zephir_throw_exception_debug(&_70$$45, "phalcon/Mvc/Model/Query.zep", 2181);
					ZEPHIR_MM_RESTORE();
					return;
				zephir_switch_1_end: ;

			} else {
				ZEPHIR_INIT_VAR(&_71$$46);
				zephir_create_array(&_71$$46, 2, 0);
				zephir_array_add_key_stringl(&_71$$46, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("placeholder"));
				ZEPHIR_INIT_VAR(&_72$$46);
				ZEPHIR_CONCAT_SV(&_72$$46, ":", &value);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&_71$$46, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_72$$46, PH_COPY | PH_SEPARATE);
				ZEPHIR_CPY_WRT(&exprReturn, &_71$$46);
			}
			goto zephir_switch_0_end;
		zephir_switch_0_clause_28: ;
			ZEPHIR_INIT_VAR(&_73$$47);
			zephir_create_array(&_73$$47, 2, 0);
			zephir_array_add_key_stringl(&_73$$47, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			zephir_array_add_key_stringl(&_73$$47, ZEPHIR_INTERNED(_zephir_interned[4], "value"), SL("NULL"));
			ZEPHIR_CPY_WRT(&exprReturn, &_73$$47);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_29: ;
			ZEPHIR_INIT_VAR(&_74$$48);
			zephir_create_array(&_74$$48, 4, 0);
			zephir_array_add_key_stringl(&_74$$48, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_74$$48, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("LIKE"));
			zephir_array_update_key(&_74$$48, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_74$$48, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_74$$48);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_30: ;
			ZEPHIR_INIT_VAR(&_75$$49);
			zephir_create_array(&_75$$49, 4, 0);
			zephir_array_add_key_stringl(&_75$$49, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_75$$49, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("NOT LIKE"));
			zephir_array_update_key(&_75$$49, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_75$$49, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_75$$49);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_31: ;
			ZEPHIR_INIT_VAR(&_76$$50);
			zephir_create_array(&_76$$50, 4, 0);
			zephir_array_add_key_stringl(&_76$$50, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_76$$50, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("ILIKE"));
			zephir_array_update_key(&_76$$50, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_76$$50, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_76$$50);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_32: ;
			ZEPHIR_INIT_VAR(&_77$$51);
			zephir_create_array(&_77$$51, 4, 0);
			zephir_array_add_key_stringl(&_77$$51, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_77$$51, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("NOT ILIKE"));
			zephir_array_update_key(&_77$$51, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_77$$51, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_77$$51);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_33: ;
			ZEPHIR_INIT_VAR(&_78$$52);
			zephir_create_array(&_78$$52, 3, 0);
			zephir_array_add_key_stringl(&_78$$52, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_78$$52, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("NOT "));
			zephir_array_update_key(&_78$$52, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_78$$52);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_34: ;
			ZEPHIR_INIT_VAR(&_79$$53);
			zephir_create_array(&_79$$53, 3, 0);
			zephir_array_add_key_stringl(&_79$$53, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_79$$53, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL(" IS NULL"));
			zephir_array_update_key(&_79$$53, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_79$$53);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_35: ;
			ZEPHIR_INIT_VAR(&_80$$54);
			zephir_create_array(&_80$$54, 3, 0);
			zephir_array_add_key_stringl(&_80$$54, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_80$$54, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL(" IS NOT NULL"));
			zephir_array_update_key(&_80$$54, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_80$$54);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_36: ;
			ZEPHIR_INIT_VAR(&_81$$55);
			zephir_create_array(&_81$$55, 4, 0);
			zephir_array_add_key_stringl(&_81$$55, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_81$$55, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("IN"));
			zephir_array_update_key(&_81$$55, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_81$$55, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_81$$55);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_37: ;
			ZEPHIR_INIT_VAR(&_82$$56);
			zephir_create_array(&_82$$56, 4, 0);
			zephir_array_add_key_stringl(&_82$$56, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_82$$56, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("NOT IN"));
			zephir_array_update_key(&_82$$56, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_82$$56, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_82$$56);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_38: ;
			ZEPHIR_INIT_VAR(&_83$$57);
			zephir_create_array(&_83$$57, 3, 0);
			zephir_array_add_key_stringl(&_83$$57, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_83$$57, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("EXISTS"));
			zephir_array_update_key(&_83$$57, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_83$$57);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_39: ;
			ZEPHIR_INIT_VAR(&_84$$58);
			zephir_create_array(&_84$$58, 3, 0);
			zephir_array_add_key_stringl(&_84$$58, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("unary-op"));
			zephir_array_add_key_stringl(&_84$$58, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("DISTINCT "));
			zephir_array_update_key(&_84$$58, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_84$$58);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_40: ;
			ZEPHIR_INIT_VAR(&_85$$59);
			zephir_create_array(&_85$$59, 4, 0);
			zephir_array_add_key_stringl(&_85$$59, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_85$$59, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("NOT BETWEEN"));
			zephir_array_update_key(&_85$$59, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_85$$59, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_85$$59);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_41: ;
			ZEPHIR_INIT_VAR(&_86$$60);
			zephir_create_array(&_86$$60, 4, 0);
			zephir_array_add_key_stringl(&_86$$60, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_86$$60, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("BETWEEN"));
			zephir_array_update_key(&_86$$60, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_86$$60, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_86$$60);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_42: ;
			ZEPHIR_INIT_VAR(&_87$$61);
			zephir_create_array(&_87$$61, 4, 0);
			zephir_array_add_key_stringl(&_87$$61, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_87$$61, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("AGAINST"));
			zephir_array_update_key(&_87$$61, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_87$$61, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_87$$61);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_43: ;
			ZEPHIR_INIT_VAR(&_88$$62);
			zephir_create_array(&_88$$62, 3, 0);
			zephir_array_add_key_stringl(&_88$$62, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("cast"));
			zephir_array_update_key(&_88$$62, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_88$$62, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_88$$62);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_44: ;
			ZEPHIR_INIT_VAR(&_89$$63);
			zephir_create_array(&_89$$63, 3, 0);
			zephir_array_add_key_stringl(&_89$$63, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("convert"));
			zephir_array_update_key(&_89$$63, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_89$$63, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_89$$63);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_45: ;
			ZEPHIR_INIT_VAR(&_90$$64);
			ZEPHIR_INIT_VAR(&_91$$64);
			ZEPHIR_INIT_VAR(&_92$$64);
			ZVAL_INTERNED_STR(&_92$$64, ZEPHIR_INTERNED(_zephir_interned[10], "/^\\\\?[a-zA-Z_][a-zA-Z0-9_\\\\:]*$/"));
			zephir_memory_observe(&_93$$64);
			zephir_array_fetch_key(&_93$$64, &expr, ZEPHIR_INTERNED(_zephir_interned[11], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2359);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_preg_match(&_91$$64, &_92$$64, &_93$$64, &_90$$64, 0, NULL, NULL);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!zephir_is_true(&_91$$64))) {
				ZEPHIR_INIT_VAR(&_94$$65);
				object_init_ex(&_94$$65, phalcon_mvc_model_query_exceptions_unsafeidentifier_ce);
				zephir_constructor_start(&_94$$65);
				zephir_memory_observe(&_95$$65);
				zephir_array_fetch_key(&_95$$65, &expr, ZEPHIR_INTERNED(_zephir_interned[11], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2360);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_read_property_cached(&_96$$65, this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_94$$65, "__construct", &_zephir_call_cache[7], &_95$$65, &_96$$65);
				zephir_check_call_status();
				zephir_constructor_finish(&_94$$65);
				zephir_throw_exception_debug(&_94$$65, "phalcon/Mvc/Model/Query.zep", 2360);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_97$$64);
			zephir_create_array(&_97$$64, 2, 0);
			zephir_array_add_key_stringl(&_97$$64, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			zephir_memory_observe(&_98$$64);
			zephir_array_fetch_key(&_98$$64, &expr, ZEPHIR_INTERNED(_zephir_interned[11], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2366);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_97$$64, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_98$$64, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_97$$64);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_46: ;
			ZEPHIR_CALL_METHOD_CACHED(&exprReturn, this_ptr, "getFunctionCall", &_zephir_call_cache[8], &expr);
			zephir_check_call_status();
			goto zephir_switch_0_end;
		zephir_switch_0_clause_47: ;
			ZEPHIR_CALL_METHOD_CACHED(&exprReturn, this_ptr, "getCaseExpression", &_zephir_call_cache[9], &expr);
			zephir_check_call_status();
			goto zephir_switch_0_end;
		zephir_switch_0_clause_48: ;
			ZEPHIR_INIT_VAR(&_99$$68);
			zephir_create_array(&_99$$68, 2, 0);
			zephir_array_add_key_stringl(&_99$$68, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("select"));
			ZVAL_BOOL(&_101$$68, 1);
			ZEPHIR_CALL_METHOD_CACHED(&_100$$68, this_ptr, "prepareSelect", &_zephir_call_cache[10], &expr, &_101$$68);
			zephir_check_call_status();
			zephir_array_update_key(&_99$$68, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_100$$68, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_99$$68);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_49: ;
			ZEPHIR_INIT_VAR(&_102$$69);
			zephir_create_array(&_102$$69, 4, 0);
			zephir_array_add_key_stringl(&_102$$69, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_102$$69, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("@@"));
			zephir_array_update_key(&_102$$69, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_102$$69, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_102$$69);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_50: ;
			ZEPHIR_INIT_VAR(&_103$$70);
			zephir_create_array(&_103$$70, 4, 0);
			zephir_array_add_key_stringl(&_103$$70, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_103$$70, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("@>"));
			zephir_array_update_key(&_103$$70, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_103$$70, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_103$$70);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_51: ;
			ZEPHIR_INIT_VAR(&_104$$71);
			zephir_create_array(&_104$$71, 4, 0);
			zephir_array_add_key_stringl(&_104$$71, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_104$$71, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("<@"));
			zephir_array_update_key(&_104$$71, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_104$$71, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_104$$71);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_52: ;
			ZEPHIR_INIT_VAR(&_105$$72);
			zephir_create_array(&_105$$72, 4, 0);
			zephir_array_add_key_stringl(&_105$$72, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_105$$72, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("&&"));
			zephir_array_update_key(&_105$$72, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_105$$72, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_105$$72);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_53: ;
			ZEPHIR_INIT_VAR(&_106$$73);
			zephir_create_array(&_106$$73, 4, 0);
			zephir_array_add_key_stringl(&_106$$73, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_106$$73, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("||"));
			zephir_array_update_key(&_106$$73, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_106$$73, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_106$$73);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_54: ;
			ZEPHIR_INIT_VAR(&_107$$74);
			zephir_create_array(&_107$$74, 4, 0);
			zephir_array_add_key_stringl(&_107$$74, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_107$$74, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("->"));
			zephir_array_update_key(&_107$$74, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_107$$74, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_107$$74);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_55: ;
			ZEPHIR_INIT_VAR(&_108$$75);
			zephir_create_array(&_108$$75, 4, 0);
			zephir_array_add_key_stringl(&_108$$75, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_108$$75, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("->>"));
			zephir_array_update_key(&_108$$75, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_108$$75, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_108$$75);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_56: ;
			ZEPHIR_INIT_VAR(&_109$$76);
			zephir_create_array(&_109$$76, 4, 0);
			zephir_array_add_key_stringl(&_109$$76, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_109$$76, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("#>"));
			zephir_array_update_key(&_109$$76, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_109$$76, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_109$$76);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_57: ;
			ZEPHIR_INIT_VAR(&_110$$77);
			zephir_create_array(&_110$$77, 4, 0);
			zephir_array_add_key_stringl(&_110$$77, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
			zephir_array_add_key_stringl(&_110$$77, ZEPHIR_INTERNED(_zephir_interned[3], "op"), SL("#>>"));
			zephir_array_update_key(&_110$$77, ZEPHIR_INTERNED(_zephir_interned[1], "left"), &left, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_110$$77, ZEPHIR_INTERNED(_zephir_interned[2], "right"), &right, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&exprReturn, &_110$$77);
			goto zephir_switch_0_end;
		zephir_switch_0_clause_58: ;
			ZEPHIR_INIT_VAR(&_111$$78);
			object_init_ex(&_111$$78, phalcon_mvc_model_query_exceptions_unknownphqlexpressiontype_ce);
			zephir_constructor_start(&_111$$78);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_111$$78, "__construct", &_zephir_call_cache[11], &exprType);
			zephir_check_call_status();
			zephir_constructor_finish(&_111$$78);
			zephir_throw_exception_debug(&_111$$78, "phalcon/Mvc/Model/Query.zep", 2479);
			ZEPHIR_MM_RESTORE();
			return;
		zephir_switch_0_end: ;

		RETURN_CCTOR(&exprReturn);
	}
	_112 = zephir_array_isset_value_key(&expr, ZEPHIR_INTERNED(_zephir_interned[13], "domain"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_112) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getQualified", &_zephir_call_cache[12], &expr);
		zephir_check_call_status();
		RETURN_MM();
	}
	_113 = zephir_array_isset_value_long(&expr, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_113) {
		ZEPHIR_INIT_VAR(&listItems);
		array_init(&listItems);
		ZEPHIR_INIT_NVAR(&_114$$80);
		_115$$80 = zephir_foreach_init(&_114$$80, &expr, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_117$$80 = zephir_foreach_cursor_at(&_114$$80, _115$$80, 0);
		while (1) {
			_116$$80 = zephir_foreach_next(&_114$$80, &_117$$80, 0, NULL);
			if (!_116$$80) {
				break;
			}
			ZEPHIR_INIT_NVAR(&exprListItem);
			ZVAL_COPY_DEREF(&exprListItem, _116$$80);
				ZEPHIR_CALL_METHOD_CACHED(&_118$$81, this_ptr, "getExpression", &_zephir_call_cache[13], &exprListItem);
				zephir_check_call_status();
				zephir_array_append(&listItems, &_118$$81, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2499);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_114$$80);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_create_array(return_value, 2, 0);
		zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("list"));
		zephir_array_fast_append(return_value, &listItems);
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_119);
	object_init_ex(&_119, phalcon_mvc_model_query_exceptions_unknownphqlexpression_ce);
	zephir_constructor_start(&_119);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_119, "__construct", &_zephir_call_cache[14]);
	zephir_check_call_status();
	zephir_constructor_finish(&_119);
	zephir_throw_exception_debug(&_119, "phalcon/Mvc/Model/Query.zep", 2508);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Resolves an expression in a single call argument
 *
 * @phpstan-param array<array-key, mixed> $expr
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getFunctionCall)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[18];
	zephir_foreach_cursor _11$$7;
	HashPosition _9$$7;
	zend_bool _5, _6$$4, _7$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, distinct = 0;
	zval *expr_param = NULL, arguments, argument, name, _0, _1, _2, _18, _3$$3, _4$$3, _8$$7, *_10$$7, _12$$8, _13$$9, _14$$9, _15$$10, _16$$10, _17$$11;
	zval expr, functionArgs;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&functionArgs);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&_14$$9);
	ZVAL_UNDEF(&_15$$10);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_17$$11);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 18, __func__);
	zephir_fetch_params(1, 1, 0, &expr_param);
	zephir_get_arrval(&expr, expr_param);
	zephir_memory_observe(&name);
	zephir_array_fetch_key(&name, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2523);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_INTERNED_STR(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "/^\\\\?[a-zA-Z_][a-zA-Z0-9_\\\\:]*$/"));
	zephir_preg_match(&_1, &_2, &name, &_0, 0, NULL, NULL);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!zephir_is_true(&_1))) {
		ZEPHIR_INIT_VAR(&_3$$3);
		object_init_ex(&_3$$3, phalcon_mvc_model_query_exceptions_unsafeidentifier_ce);
		zephir_constructor_start(&_3$$3);
		zephir_read_property_cached(&_4$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$3, "__construct", &_zephir_call_cache[0], &name, &_4$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$3);
		zephir_throw_exception_debug(&_3$$3, "phalcon/Mvc/Model/Query.zep", 2530);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&arguments);
	_5 = zephir_array_isset_key_fetch(&arguments, &expr, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		_6$$4 = zephir_array_isset_value_key(&expr, ZEPHIR_INTERNED(_zephir_interned[4], "distinct"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_6$$4) {
			distinct = 1;
		} else {
			distinct = 0;
		}
		_7$$4 = zephir_array_isset_value_long(&arguments, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_7$$4) {
			ZEPHIR_INIT_VAR(&functionArgs);
			array_init(&functionArgs);
			ZEPHIR_INIT_NVAR(&_8$$7);
			_9$$7 = zephir_foreach_init(&_8$$7, &arguments, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_11$$7 = zephir_foreach_cursor_at(&_8$$7, _9$$7, 0);
			while (1) {
				_10$$7 = zephir_foreach_next(&_8$$7, &_11$$7, 0, NULL);
				if (!_10$$7) {
					break;
				}
				ZEPHIR_INIT_NVAR(&argument);
				ZVAL_COPY_DEREF(&argument, _10$$7);
					ZEPHIR_CALL_METHOD_CACHED(&_12$$8, this_ptr, "getCallArgument", &_zephir_call_cache[1], &argument);
					zephir_check_call_status();
					zephir_array_append(&functionArgs, &_12$$8, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2545);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
			}
			ZEPHIR_INIT_NVAR(&_8$$7);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_VAR(&_13$$9);
			zephir_create_array(&_13$$9, 1, 0);
			ZEPHIR_CALL_METHOD_CACHED(&_14$$9, this_ptr, "getCallArgument", &_zephir_call_cache[2], &arguments);
			zephir_check_call_status();
			zephir_array_fast_append(&_13$$9, &_14$$9);
			ZEPHIR_CPY_WRT(&functionArgs, &_13$$9);
		}
		if (distinct) {
			zephir_create_array(return_value, 4, 0);
			zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "type"), SL("functionCall"));
			zephir_memory_observe(&_15$$10);
			zephir_array_fetch_key(&_15$$10, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2557);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &_15$$10, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), &functionArgs, PH_COPY | PH_SEPARATE);
			ZEPHIR_INIT_VAR(&_16$$10);
			ZVAL_LONG(&_16$$10, distinct);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "distinct"), &_16$$10, PH_COPY | PH_SEPARATE);
			RETURN_MM();
		} else {
			zephir_create_array(return_value, 3, 0);
			zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "type"), SL("functionCall"));
			zephir_memory_observe(&_17$$11);
			zephir_array_fetch_key(&_17$$11, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2564);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &_17$$11, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "arguments"), &functionArgs, PH_COPY | PH_SEPARATE);
			RETURN_MM();
		}
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "type"), SL("functionCall"));
	zephir_memory_observe(&_18);
	zephir_array_fetch_key(&_18, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2573);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &_18, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Returns a processed group clause for a SELECT statement
 *
 * @phpstan-param array<array-key, mixed> $group
 * @phpstan-return list<array<array-key, mixed>>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getGroupClause)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _4$$3;
	HashPosition _2$$3;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *group_param = NULL, groupItem, _1$$3, *_3$$3, _5$$4, _6$$5, _7$$5;
	zval group, groupParts;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&group);
	ZVAL_UNDEF(&groupParts);
	ZVAL_UNDEF(&groupItem);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(group, group_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &group_param);
	zephir_get_arrval(&group, group_param);
	_0 = zephir_array_isset_value_long(&group, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&groupParts);
		array_init(&groupParts);
		ZEPHIR_INIT_NVAR(&_1$$3);
		_2$$3 = zephir_foreach_init(&_1$$3, &group, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$3 = zephir_foreach_cursor_at(&_1$$3, _2$$3, 0);
		while (1) {
			_3$$3 = zephir_foreach_next(&_1$$3, &_4$$3, 0, NULL);
			if (!_3$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&groupItem);
			ZVAL_COPY_DEREF(&groupItem, _3$$3);
				ZEPHIR_CALL_METHOD_CACHED(&_5$$4, this_ptr, "getExpression", &_zephir_call_cache[0], &groupItem);
				zephir_check_call_status();
				zephir_array_append(&groupParts, &_5$$4, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2594);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_VAR(&_6$$5);
		zephir_create_array(&_6$$5, 1, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_7$$5, this_ptr, "getExpression", &_zephir_call_cache[1], &group);
		zephir_check_call_status();
		zephir_array_fast_append(&_6$$5, &_7$$5);
		ZEPHIR_CPY_WRT(&groupParts, &_6$$5);
	}
	RETURN_CTOR(&groupParts);
}

/**
 * Resolves a JOIN clause checking if the associated models exist
 *
 * @phpstan-param array<array-key, mixed> $join
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getJoin)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval join;
	zval *manager, manager_sub, *join_param = NULL, qualified, modelName, source, model, schema, _2, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager_sub);
	ZVAL_UNDEF(&qualified);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&join);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(manager, phalcon_mvc_model_managerinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(join, join_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 2, 0, &manager, &join_param);
	zephir_get_arrval(&join, join_param);
	zephir_memory_observe(&qualified);
	_0 = zephir_array_isset_key_fetch(&qualified, &join, ZEPHIR_INTERNED(_zephir_interned[0], "qualified"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_memory_observe(&_1$$3);
		zephir_array_fetch_key(&_1$$3, &qualified, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2615);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_LONG(&_1$$3, 355)) {
			zephir_memory_observe(&modelName);
			zephir_array_fetch_key(&modelName, &qualified, ZEPHIR_INTERNED(_zephir_interned[2], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2616);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[0], manager, &modelName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[1]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_create_array(return_value, 4, 0);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "schema"), &schema, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "source"), &source, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[5], "modelName"), &modelName, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[6], "model"), &model, PH_COPY | PH_SEPARATE);
			RETURN_MM();
		}
	}
	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
	zephir_constructor_start(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_constructor_finish(&_2);
	zephir_throw_exception_debug(&_2, "phalcon/Mvc/Model/Query.zep", 2631);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Processes the JOINs in the query returning an internal representation for
 * the database dialect
 *
 * @phpstan-param mvc_query_ir $select
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getJoins)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[71];
	zephir_foreach_cursor _6, _17, _32, _39, _25$$14, _44$$17, _53$$26;
	HashPosition _4, _15, _30, _36, _22$$14, _41$$17, _51$$26;
	zend_bool _1, _2, _7$$7, _8$$8, _11$$10, _18$$12, _26$$15, _45$$18, _49$$23;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *select_param = NULL, __$true, models, sqlAliases, sqlAliasesModels, sqlModelsAliases, sqlAliasesModelsInstances, modelsInstances, fromModels, manager, selectJoins, joinItem, joins, joinData, schema, source, model, realModelName, completeSource, joinType, aliasExpr, alias, joinAliasName, joinExpr, fromModelName, joinAlias, joinModel, joinSource, preCondition, modelNameAlias, relation, relations, modelAlias, sqlJoin, sqlJoinItem, selectTables, tables, tableItem, _0, _3, *_5, _14, *_16, _20, _29, *_31, _35, *_37, _38, _9$$9, _10$$9, _12$$11, _13$$11, _19$$13, _21$$14, *_23$$14, _24$$14, _33$$16, _34$$16, _40$$17, *_42$$17, _43$$17, _46$$22, _47$$22, _48$$23, _50$$26, *_52$$26, _55$$29;
	zval select, sqlJoins, joinModels, joinSources, joinTypes, joinPreCondition, joinPrepared, _27$$15, _28$$15, _54$$29, _56$$30, _57$$30;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&select);
	ZVAL_UNDEF(&sqlJoins);
	ZVAL_UNDEF(&joinModels);
	ZVAL_UNDEF(&joinSources);
	ZVAL_UNDEF(&joinTypes);
	ZVAL_UNDEF(&joinPreCondition);
	ZVAL_UNDEF(&joinPrepared);
	ZVAL_UNDEF(&_27$$15);
	ZVAL_UNDEF(&_28$$15);
	ZVAL_UNDEF(&_54$$29);
	ZVAL_UNDEF(&_56$$30);
	ZVAL_UNDEF(&_57$$30);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&sqlAliasesModels);
	ZVAL_UNDEF(&sqlModelsAliases);
	ZVAL_UNDEF(&sqlAliasesModelsInstances);
	ZVAL_UNDEF(&modelsInstances);
	ZVAL_UNDEF(&fromModels);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&selectJoins);
	ZVAL_UNDEF(&joinItem);
	ZVAL_UNDEF(&joins);
	ZVAL_UNDEF(&joinData);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&realModelName);
	ZVAL_UNDEF(&completeSource);
	ZVAL_UNDEF(&joinType);
	ZVAL_UNDEF(&aliasExpr);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&joinAliasName);
	ZVAL_UNDEF(&joinExpr);
	ZVAL_UNDEF(&fromModelName);
	ZVAL_UNDEF(&joinAlias);
	ZVAL_UNDEF(&joinModel);
	ZVAL_UNDEF(&joinSource);
	ZVAL_UNDEF(&preCondition);
	ZVAL_UNDEF(&modelNameAlias);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&relations);
	ZVAL_UNDEF(&modelAlias);
	ZVAL_UNDEF(&sqlJoin);
	ZVAL_UNDEF(&sqlJoinItem);
	ZVAL_UNDEF(&selectTables);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&tableItem);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_29);
	ZVAL_UNDEF(&_35);
	ZVAL_UNDEF(&_38);
	ZVAL_UNDEF(&_9$$9);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_12$$11);
	ZVAL_UNDEF(&_13$$11);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_21$$14);
	ZVAL_UNDEF(&_24$$14);
	ZVAL_UNDEF(&_33$$16);
	ZVAL_UNDEF(&_34$$16);
	ZVAL_UNDEF(&_40$$17);
	ZVAL_UNDEF(&_43$$17);
	ZVAL_UNDEF(&_46$$22);
	ZVAL_UNDEF(&_47$$22);
	ZVAL_UNDEF(&_48$$23);
	ZVAL_UNDEF(&_50$$26);
	ZVAL_UNDEF(&_55$$29);
	ZEND_TLS zend_string *_zephir_interned[20];
	ZEND_TLS zephir_method_cache _zephir_call_cache[11];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(select, select_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 71, __func__);
	zephir_fetch_params(1, 1, 0, &select_param);
	zephir_get_arrval(&select, select_param);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "models"), 1096, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&models, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "sqlAliases"), 1097, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&sqlAliases, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "sqlAliasesModels"), 1098, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&sqlAliasesModels, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "sqlModelsAliases"), 1099, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&sqlModelsAliases, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "sqlAliasesModelsInstances"), 1100, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&sqlAliasesModelsInstances, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "modelsInstances"), 1095, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&modelsInstances, &_0);
	ZEPHIR_CPY_WRT(&fromModels, &models);
	ZEPHIR_INIT_VAR(&sqlJoins);
	array_init(&sqlJoins);
	ZEPHIR_INIT_VAR(&joinModels);
	array_init(&joinModels);
	ZEPHIR_INIT_VAR(&joinSources);
	array_init(&joinSources);
	ZEPHIR_INIT_VAR(&joinTypes);
	array_init(&joinTypes);
	ZEPHIR_INIT_VAR(&joinPreCondition);
	array_init(&joinPreCondition);
	ZEPHIR_INIT_VAR(&joinPrepared);
	array_init(&joinPrepared);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	zephir_memory_observe(&tables);
	zephir_array_fetch_key(&tables, &select, ZEPHIR_INTERNED(_zephir_interned[7], "tables"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2670);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value_long(&tables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_INIT_VAR(&selectTables);
		zephir_create_array(&selectTables, 1, 0);
		zephir_array_fast_append(&selectTables, &tables);
	} else {
		ZEPHIR_CPY_WRT(&selectTables, &tables);
	}
	zephir_memory_observe(&joins);
	zephir_array_fetch_key(&joins, &select, ZEPHIR_INTERNED(_zephir_interned[8], "joins"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2678);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_isset_value_long(&joins, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_2)) {
		ZEPHIR_INIT_VAR(&selectJoins);
		zephir_create_array(&selectJoins, 1, 0);
		zephir_array_fast_append(&selectJoins, &joins);
	} else {
		ZEPHIR_CPY_WRT(&selectJoins, &joins);
	}
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &selectJoins, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&joinItem);
		ZVAL_COPY_DEREF(&joinItem, _5);
			ZEPHIR_CALL_METHOD_CACHED(&joinData, this_ptr, "getJoin", &_zephir_call_cache[0], &manager, &joinItem);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&source);
			zephir_array_fetch_key(&source, &joinData, ZEPHIR_INTERNED(_zephir_interned[9], "source"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2692);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&schema);
			zephir_array_fetch_key(&schema, &joinData, ZEPHIR_INTERNED(_zephir_interned[10], "schema"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2693);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&model);
			zephir_array_fetch_key(&model, &joinData, ZEPHIR_INTERNED(_zephir_interned[11], "model"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2694);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&realModelName);
			zephir_array_fetch_key(&realModelName, &joinData, ZEPHIR_INTERNED(_zephir_interned[12], "modelName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2695);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&completeSource);
			zephir_create_array(&completeSource, 2, 0);
			zephir_array_fast_append(&completeSource, &source);
			zephir_array_fast_append(&completeSource, &schema);
			ZEPHIR_CALL_METHOD_CACHED(&joinType, this_ptr, "getJoinType", &_zephir_call_cache[1], &joinItem);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&aliasExpr);
			_7$$7 = zephir_array_isset_key_fetch(&aliasExpr, &joinItem, ZEPHIR_INTERNED(_zephir_interned[13], "alias"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_7$$7) {
				ZEPHIR_OBS_NVAR(&alias);
				zephir_array_fetch_key(&alias, &aliasExpr, ZEPHIR_INTERNED(_zephir_interned[14], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2707);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_8$$8 = zephir_array_isset_value(&joinModels, &alias);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(_8$$8)) {
					ZEPHIR_INIT_NVAR(&_9$$9);
					object_init_ex(&_9$$9, phalcon_mvc_model_query_exceptions_joinaliasalreadyused_ce);
					zephir_constructor_start(&_9$$9);
					zephir_read_property_cached(&_10$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$9, "__construct", &_zephir_call_cache[2], &alias, &_10$$9);
					zephir_check_call_status();
					zephir_constructor_finish(&_9$$9);
					zephir_throw_exception_debug(&_9$$9, "phalcon/Mvc/Model/Query.zep", 2713);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&completeSource, &alias, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2719);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinTypes, &alias, &joinType, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliases, &alias, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinModels, &alias, &realModelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &realModelName, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &alias, &realModelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &alias, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &realModelName, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinSources, &alias, &completeSource, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinPrepared, &alias, &joinItem, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				_11$$10 = zephir_array_isset_value(&joinModels, &realModelName);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(_11$$10)) {
					ZEPHIR_INIT_NVAR(&_12$$11);
					object_init_ex(&_12$$11, phalcon_mvc_model_query_exceptions_joinaliasalreadyused_ce);
					zephir_constructor_start(&_12$$11);
					zephir_read_property_cached(&_13$$11, this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$11, "__construct", &_zephir_call_cache[3], &realModelName, &_13$$11);
					zephir_check_call_status();
					zephir_constructor_finish(&_12$$11);
					zephir_throw_exception_debug(&_12$$11, "phalcon/Mvc/Model/Query.zep", 2770);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinTypes, &realModelName, &joinType, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliases, &realModelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinModels, &realModelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &realModelName, &realModelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &realModelName, &realModelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &realModelName, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &realModelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinSources, &realModelName, &completeSource, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&joinPrepared, &realModelName, &joinItem, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_update_zval(&modelsInstances, &realModelName, &model, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "models"), 1096, &models);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "sqlAliases"), 1097, &sqlAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "sqlAliasesModels"), 1098, &sqlAliasesModels);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "sqlModelsAliases"), 1099, &sqlModelsAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "sqlAliasesModelsInstances"), 1100, &sqlAliasesModelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "modelsInstances"), 1095, &modelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_14);
	_15 = zephir_foreach_init(&_14, &joinPrepared, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_17 = zephir_foreach_cursor_at(&_14, _15, 0);
	while (1) {
		_16 = zephir_foreach_next(&_14, &_17, 0, &_0);
		if (!_16) {
			break;
		}
		ZEPHIR_INIT_NVAR(&joinItem);
		ZVAL_COPY_DEREF(&joinItem, _16);
		ZEPHIR_INIT_NVAR(&joinAliasName);
		ZVAL_COPY_VALUE(&joinAliasName, &_0);
			ZEPHIR_OBS_NVAR(&joinExpr);
			_18$$12 = zephir_array_isset_key_fetch(&joinExpr, &joinItem, ZEPHIR_INTERNED(_zephir_interned[16], "conditions"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_18$$12) {
				ZEPHIR_CALL_METHOD_CACHED(&_19$$13, this_ptr, "getExpression", &_zephir_call_cache[4], &joinExpr);
				zephir_check_call_status();
				zephir_array_update_zval(&joinPreCondition, &joinAliasName, &_19$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_20, this_ptr, ZEPHIR_INTERNED(_zephir_interned[17], "enableImplicitJoins"), 1079, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(zephir_is_true(&_20))) {
		ZEPHIR_INIT_NVAR(&_21$$14);
		_22$$14 = zephir_foreach_init(&_21$$14, &joinPrepared, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_25$$14 = zephir_foreach_cursor_at(&_21$$14, _22$$14, 0);
		while (1) {
			_23$$14 = zephir_foreach_next(&_21$$14, &_25$$14, 0, &_24$$14);
			if (!_23$$14) {
				break;
			}
			ZEPHIR_INIT_NVAR(&joinAliasName);
			ZVAL_COPY_VALUE(&joinAliasName, &_24$$14);
				ZEPHIR_OBS_NVAR(&preCondition);
				_26$$15 = zephir_array_isset_fetch(&preCondition, &joinPreCondition, &joinAliasName, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&joinType);
				zephir_array_fetch(&joinType, &joinTypes, &joinAliasName, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2852);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&joinSource);
				zephir_array_fetch(&joinSource, &joinSources, &joinAliasName, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2853);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_27$$15);
				zephir_create_array(&_27$$15, 3, 0);
				zephir_array_update_key(&_27$$15, ZEPHIR_INTERNED(_zephir_interned[18], "type"), &joinType, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_27$$15, ZEPHIR_INTERNED(_zephir_interned[9], "source"), &joinSource, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_28$$15);
				zephir_create_array(&_28$$15, 1, 0);
				zephir_array_fast_append(&_28$$15, &preCondition);
				zephir_array_update_key(&_27$$15, ZEPHIR_INTERNED(_zephir_interned[16], "conditions"), &_28$$15, PH_COPY | PH_SEPARATE);
				zephir_array_append(&sqlJoins, &_27$$15, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2858);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_21$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&sqlJoins);
	}
	ZEPHIR_INIT_NVAR(&fromModels);
	array_init(&fromModels);
	ZEPHIR_INIT_NVAR(&_29);
	_30 = zephir_foreach_init(&_29, &selectTables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_32 = zephir_foreach_cursor_at(&_29, _30, 0);
	while (1) {
		_31 = zephir_foreach_next(&_29, &_32, 0, NULL);
		if (!_31) {
			break;
		}
		ZEPHIR_INIT_NVAR(&tableItem);
		ZVAL_COPY_DEREF(&tableItem, _31);
			ZEPHIR_OBS_NVAR(&_33$$16);
			zephir_array_fetch_key(&_33$$16, &tableItem, ZEPHIR_INTERNED(_zephir_interned[19], "qualifiedName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2870);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&_34$$16);
			zephir_array_fetch_key(&_34$$16, &_33$$16, ZEPHIR_INTERNED(_zephir_interned[14], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2870);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&fromModels, &_34$$16, &__$true, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_29);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_35);
	_36 = zephir_foreach_init(&_35, &fromModels, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_39 = zephir_foreach_cursor_at(&_35, _36, 0);
	while (1) {
		_37 = zephir_foreach_next(&_35, &_39, 0, &_38);
		if (!_37) {
			break;
		}
		ZEPHIR_INIT_NVAR(&fromModelName);
		ZVAL_COPY_VALUE(&fromModelName, &_38);
			ZEPHIR_INIT_NVAR(&_40$$17);
			_41$$17 = zephir_foreach_init(&_40$$17, &joinModels, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_44$$17 = zephir_foreach_cursor_at(&_40$$17, _41$$17, 0);
			while (1) {
				_42$$17 = zephir_foreach_next(&_40$$17, &_44$$17, 0, &_43$$17);
				if (!_42$$17) {
					break;
				}
				ZEPHIR_INIT_NVAR(&joinModel);
				ZVAL_COPY_DEREF(&joinModel, _42$$17);
				ZEPHIR_INIT_NVAR(&joinAlias);
				ZVAL_COPY_VALUE(&joinAlias, &_43$$17);
					ZEPHIR_OBS_NVAR(&joinSource);
					zephir_array_fetch(&joinSource, &joinSources, &joinAlias, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2881);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&joinType);
					zephir_array_fetch(&joinType, &joinTypes, &joinAlias, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2886);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&preCondition);
					_45$$18 = zephir_array_isset_fetch(&preCondition, &joinPreCondition, &joinAlias, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_45$$18)) {
						ZEPHIR_OBS_NVAR(&modelNameAlias);
						zephir_array_fetch(&modelNameAlias, &sqlAliasesModels, &joinAlias, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2895);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_METHOD_CACHED(&relation, &manager, "getRelationByAlias", &_zephir_call_cache[5], &fromModelName, &modelNameAlias);
						zephir_check_call_status();
						if (ZEPHIR_IS_FALSE_IDENTICAL(&relation)) {
							ZEPHIR_CALL_METHOD_CACHED(&relations, &manager, "getRelationsBetween", &_zephir_call_cache[6], &fromModelName, &modelNameAlias);
							zephir_check_call_status();
							if (Z_TYPE_P(&relations) == IS_ARRAY) {
								if (UNEXPECTED(zephir_fast_count_int(&relations) != 1)) {
									ZEPHIR_INIT_NVAR(&_46$$22);
									object_init_ex(&_46$$22, phalcon_mvc_model_query_exceptions_ambiguousjoinrelation_ce);
									zephir_constructor_start(&_46$$22);
									zephir_read_property_cached(&_47$$22, this_ptr, ZEPHIR_INTERNED(_zephir_interned[15], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, &_46$$22, "__construct", &_zephir_call_cache[7], &fromModelName, &joinModel, &_47$$22);
									zephir_check_call_status();
									zephir_constructor_finish(&_46$$22);
									zephir_throw_exception_debug(&_46$$22, "phalcon/Mvc/Model/Query.zep", 2919);
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_OBS_NVAR(&relation);
								zephir_array_fetch_long(&relation, &relations, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2925);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
						if (Z_TYPE_P(&relation) == IS_OBJECT) {
							ZEPHIR_OBS_NVAR(&modelAlias);
							zephir_array_fetch(&modelAlias, &sqlModelsAliases, &fromModelName, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 2936);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CALL_METHOD_CACHED(&_48$$23, &relation, "isThrough", &_zephir_call_cache[8]);
							zephir_check_call_status();
							if (!(zephir_is_true(&_48$$23))) {
								ZEPHIR_CALL_METHOD_CACHED(&sqlJoin, this_ptr, "getSingleJoin", &_zephir_call_cache[9], &joinType, &joinSource, &modelAlias, &joinAlias, &relation);
								zephir_check_call_status();
							} else {
								ZEPHIR_CALL_METHOD_CACHED(&sqlJoin, this_ptr, "getMultiJoin", &_zephir_call_cache[10], &joinType, &joinSource, &modelAlias, &joinAlias, &relation);
								zephir_check_call_status();
							}
							_49$$23 = zephir_array_isset_value_long(&sqlJoin, 0);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (_49$$23) {
								ZEPHIR_INIT_NVAR(&_50$$26);
								_51$$26 = zephir_foreach_init(&_50$$26, &sqlJoin, 0);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_53$$26 = zephir_foreach_cursor_at(&_50$$26, _51$$26, 0);
								while (1) {
									_52$$26 = zephir_foreach_next(&_50$$26, &_53$$26, 0, NULL);
									if (!_52$$26) {
										break;
									}
									ZEPHIR_INIT_NVAR(&sqlJoinItem);
									ZVAL_COPY_DEREF(&sqlJoinItem, _52$$26);
										zephir_array_append(&sqlJoins, &sqlJoinItem, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2964);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
								}
								ZEPHIR_INIT_NVAR(&_50$$26);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								zephir_array_append(&sqlJoins, &sqlJoin, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2967);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						} else {
							ZEPHIR_INIT_NVAR(&_54$$29);
							zephir_create_array(&_54$$29, 3, 0);
							zephir_array_update_key(&_54$$29, ZEPHIR_INTERNED(_zephir_interned[18], "type"), &joinType, PH_COPY | PH_SEPARATE);
							zephir_array_update_key(&_54$$29, ZEPHIR_INTERNED(_zephir_interned[9], "source"), &joinSource, PH_COPY | PH_SEPARATE);
							ZEPHIR_INIT_NVAR(&_55$$29);
							array_init(&_55$$29);
							zephir_array_update_key(&_54$$29, ZEPHIR_INTERNED(_zephir_interned[16], "conditions"), &_55$$29, PH_COPY | PH_SEPARATE);
							zephir_array_append(&sqlJoins, &_54$$29, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2978);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					} else {
						ZEPHIR_INIT_NVAR(&_56$$30);
						zephir_create_array(&_56$$30, 3, 0);
						zephir_array_update_key(&_56$$30, ZEPHIR_INTERNED(_zephir_interned[18], "type"), &joinType, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_56$$30, ZEPHIR_INTERNED(_zephir_interned[9], "source"), &joinSource, PH_COPY | PH_SEPARATE);
						ZEPHIR_INIT_NVAR(&_57$$30);
						zephir_create_array(&_57$$30, 1, 0);
						zephir_array_fast_append(&_57$$30, &preCondition);
						zephir_array_update_key(&_56$$30, ZEPHIR_INTERNED(_zephir_interned[16], "conditions"), &_57$$30, PH_COPY | PH_SEPARATE);
						zephir_array_append(&sqlJoins, &_56$$30, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 2989);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_40$$17);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_35);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&sqlJoins);
}

/**
 * Resolves a JOIN type
 *
 * @phpstan-param array<array-key, mixed> $join
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getJoinType)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *join_param = NULL, type, _2, _3, _1$$3;
	zval join;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&join);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(join, join_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &join_param);
	zephir_get_arrval(&join, join_param);
	zephir_memory_observe(&type);
	_0 = zephir_array_isset_key_fetch(&type, &join, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 3007);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&type, 360)) { goto zephir_switch_0_clause_0; }
	if (ZEPHIR_IS_LONG(&type, 361)) { goto zephir_switch_0_clause_1; }
	if (ZEPHIR_IS_LONG(&type, 362)) { goto zephir_switch_0_clause_2; }
	if (ZEPHIR_IS_LONG(&type, 363)) { goto zephir_switch_0_clause_3; }
	if (ZEPHIR_IS_LONG(&type, 364)) { goto zephir_switch_0_clause_4; }
	goto zephir_switch_0_end;
	zephir_switch_0_clause_0: ;
		RETURN_MM_STRING("INNER");
	zephir_switch_0_clause_1: ;
		RETURN_MM_STRING("LEFT");
	zephir_switch_0_clause_2: ;
		RETURN_MM_STRING("RIGHT");
	zephir_switch_0_clause_3: ;
		RETURN_MM_STRING("CROSS");
	zephir_switch_0_clause_4: ;
		RETURN_MM_STRING("FULL OUTER");
	zephir_switch_0_end: ;

	ZEPHIR_INIT_VAR(&_2);
	object_init_ex(&_2, phalcon_mvc_model_query_exceptions_unknownjointype_ce);
	zephir_constructor_start(&_2);
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[1], &type, &_3);
	zephir_check_call_status();
	zephir_constructor_finish(&_2);
	zephir_throw_exception_debug(&_2, "phalcon/Mvc/Model/Query.zep", 3027);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Returns a processed limit clause for a SELECT statement
 *
 * @phpstan-param array<array-key, mixed> $limitClause
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getLimitClause)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *limitClause_param = NULL, number, offset, _1$$3, _3$$4;
	zval limitClause, limit;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&limitClause);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&number);
	ZVAL_UNDEF(&offset);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(limitClause, limitClause_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &limitClause_param);
	zephir_get_arrval(&limitClause, limitClause_param);
	ZEPHIR_INIT_VAR(&limit);
	array_init(&limit);
	zephir_memory_observe(&number);
	_0 = zephir_array_isset_key_fetch(&number, &limitClause, ZEPHIR_INTERNED(_zephir_interned[0], "number"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, this_ptr, "getExpression", &_zephir_call_cache[0], &number);
		zephir_check_call_status();
		zephir_array_update_key(&limit, ZEPHIR_INTERNED(_zephir_interned[0], "number"), &_1$$3, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&offset);
	_2 = zephir_array_isset_key_fetch(&offset, &limitClause, ZEPHIR_INTERNED(_zephir_interned[1], "offset"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "getExpression", &_zephir_call_cache[1], &offset);
		zephir_check_call_status();
		zephir_array_update_key(&limit, ZEPHIR_INTERNED(_zephir_interned[1], "offset"), &_3$$4, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CTOR(&limit);
}

/**
 * Resolves joins involving many-to-many relations
 *
 * @param string joinSource
 *
 * @phpstan-param array<array-key, mixed>|string $joinSource
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getMultiJoin)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[37];
	zend_bool _6$$4;
	zephir_foreach_cursor _5$$3;
	HashPosition _2$$3;
	zval sqlJoins, _10$$4, _11$$4, _13$$6, _14$$6, _15$$6, _17$$6, _18$$6, _19$$6, _20$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval joinType_zv, *joinSource, joinSource_sub, modelAlias_zv, joinAlias_zv, *relation, relation_sub, fields, referencedFields, intermediateModelName, intermediateModel, intermediateSource, intermediateSchema, intermediateFields, intermediateReferencedFields, referencedModelName, manager, field, position, intermediateField, sqlEqualsJoinCondition, _0, _1$$3, *_3$$3, _4$$3, _9$$4, _7$$5, _8$$5, _12$$6, _16$$6;
	zend_string *joinType = NULL, *modelAlias = NULL, *joinAlias = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&joinType_zv);
	ZVAL_UNDEF(&joinSource_sub);
	ZVAL_UNDEF(&modelAlias_zv);
	ZVAL_UNDEF(&joinAlias_zv);
	ZVAL_UNDEF(&relation_sub);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&intermediateModelName);
	ZVAL_UNDEF(&intermediateModel);
	ZVAL_UNDEF(&intermediateSource);
	ZVAL_UNDEF(&intermediateSchema);
	ZVAL_UNDEF(&intermediateFields);
	ZVAL_UNDEF(&intermediateReferencedFields);
	ZVAL_UNDEF(&referencedModelName);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&intermediateField);
	ZVAL_UNDEF(&sqlEqualsJoinCondition);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&sqlJoins);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_14$$6);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&_17$$6);
	ZVAL_UNDEF(&_18$$6);
	ZVAL_UNDEF(&_19$$6);
	ZVAL_UNDEF(&_20$$6);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[16];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_STR(joinType)
		Z_PARAM_ZVAL(joinSource)
		Z_PARAM_STR(modelAlias)
		Z_PARAM_STR(joinAlias)
		Z_PARAM_OBJECT_OF_CLASS(relation, phalcon_mvc_model_relationinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 37, __func__);
	joinSource = ZEND_CALL_ARG(execute_data, 2);
	relation = ZEND_CALL_ARG(execute_data, 5);
	zephir_memory_observe(&joinType_zv);
	ZVAL_STR_COPY(&joinType_zv, joinType);
	zephir_memory_observe(&modelAlias_zv);
	ZVAL_STR_COPY(&modelAlias_zv, modelAlias);
	zephir_memory_observe(&joinAlias_zv);
	ZVAL_STR_COPY(&joinAlias_zv, joinAlias);
	ZEPHIR_INIT_VAR(&sqlJoins);
	array_init(&sqlJoins);
	ZEPHIR_CALL_METHOD_CACHED(&fields, relation, "getFields", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedFields, relation, "getReferencedFields", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateModelName, relation, "getIntermediateModel", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&intermediateModel, this_ptr, "loadModel", &_zephir_call_cache[3], &manager, &intermediateModelName);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateSource, &intermediateModel, "getSource", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateSchema, &intermediateModel, "getSchema", &_zephir_call_cache[5]);
	zephir_check_call_status();
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "sqlAliases"), 1097, &intermediateModelName, &intermediateSource);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "sqlAliasesModelsInstances"), 1100, &intermediateModelName, &intermediateModel);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&intermediateFields, relation, "getIntermediateFields", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&intermediateReferencedFields, relation, "getIntermediateReferencedFields", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedModelName, relation, "getReferencedModel", &_zephir_call_cache[8]);
	zephir_check_call_status();
	if (Z_TYPE_P(&fields) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&_1$$3);
		_2$$3 = zephir_foreach_init(&_1$$3, &fields, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5$$3 = zephir_foreach_cursor_at(&_1$$3, _2$$3, 0);
		while (1) {
			_3$$3 = zephir_foreach_next(&_1$$3, &_5$$3, 0, &_4$$3);
			if (!_3$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&position);
			ZVAL_COPY_DEREF(&position, _3$$3);
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_VALUE(&field, &_4$$3);
				_6$$4 = zephir_array_isset_value(&referencedFields, &position);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_6$$4))) {
					ZEPHIR_INIT_NVAR(&_7$$5);
					object_init_ex(&_7$$5, phalcon_mvc_model_query_exceptions_joinfieldcountmismatch_ce);
					zephir_constructor_start(&_7$$5);
					zephir_read_property_cached(&_8$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$5, "__construct", &_zephir_call_cache[9], &modelAlias_zv, &joinAlias_zv, &_8$$5);
					zephir_check_call_status();
					zephir_constructor_finish(&_7$$5);
					zephir_throw_exception_debug(&_7$$5, "phalcon/Mvc/Model/Query.zep", 3134);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_OBS_NVAR(&intermediateField);
				zephir_array_fetch(&intermediateField, &intermediateFields, &position, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3140);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&sqlEqualsJoinCondition);
				zephir_create_array(&sqlEqualsJoinCondition, 4, 0);
				zephir_array_add_key_stringl(&sqlEqualsJoinCondition, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("binary-op"));
				zephir_array_add_key_stringl(&sqlEqualsJoinCondition, ZEPHIR_INTERNED(_zephir_interned[5], "op"), SL("="));
				ZEPHIR_INIT_NVAR(&_10$$4);
				zephir_create_array(&_10$$4, 3, 0);
				zephir_array_add_key_long(&_10$$4, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 355);
				zephir_array_update_key(&_10$$4, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &modelAlias_zv, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_10$$4, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &field, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_9$$4, this_ptr, "getQualified", &_zephir_call_cache[10], &_10$$4);
				zephir_check_call_status();
				zephir_array_update_key(&sqlEqualsJoinCondition, ZEPHIR_INTERNED(_zephir_interned[8], "left"), &_9$$4, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_11$$4);
				zephir_create_array(&_11$$4, 3, 0);
				zephir_array_add_key_stringl(&_11$$4, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("qualified"));
				zephir_array_update_key(&_11$$4, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &joinAlias_zv, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_11$$4, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &referencedFields, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_9$$4, this_ptr, "getQualified", &_zephir_call_cache[11], &_11$$4);
				zephir_check_call_status();
				zephir_array_update_key(&sqlEqualsJoinCondition, ZEPHIR_INTERNED(_zephir_interned[9], "right"), &_9$$4, PH_COPY | PH_SEPARATE);
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_VAR(&_12$$6);
		zephir_create_array(&_12$$6, 2, 0);
		ZEPHIR_INIT_VAR(&_13$$6);
		zephir_create_array(&_13$$6, 3, 0);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), &joinType_zv, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_14$$6);
		zephir_create_array(&_14$$6, 2, 0);
		zephir_array_fast_append(&_14$$6, &intermediateSource);
		zephir_array_fast_append(&_14$$6, &intermediateSchema);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[10], "source"), &_14$$6, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_14$$6);
		zephir_create_array(&_14$$6, 1, 0);
		ZEPHIR_INIT_VAR(&_15$$6);
		zephir_create_array(&_15$$6, 4, 0);
		zephir_array_add_key_stringl(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("binary-op"));
		zephir_array_add_key_stringl(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[5], "op"), SL("="));
		ZEPHIR_INIT_VAR(&_17$$6);
		zephir_create_array(&_17$$6, 3, 0);
		zephir_array_add_key_long(&_17$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 355);
		zephir_array_update_key(&_17$$6, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &modelAlias_zv, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_17$$6, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &fields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_16$$6, this_ptr, "getQualified", &_zephir_call_cache[12], &_17$$6);
		zephir_check_call_status();
		zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[8], "left"), &_16$$6, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_18$$6);
		zephir_create_array(&_18$$6, 3, 0);
		zephir_array_add_key_stringl(&_18$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("qualified"));
		zephir_array_update_key(&_18$$6, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &intermediateModelName, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_18$$6, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &intermediateFields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_16$$6, this_ptr, "getQualified", &_zephir_call_cache[13], &_18$$6);
		zephir_check_call_status();
		zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[9], "right"), &_16$$6, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_14$$6, &_15$$6);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[11], "conditions"), &_14$$6, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_12$$6, &_13$$6);
		ZEPHIR_INIT_NVAR(&_13$$6);
		zephir_create_array(&_13$$6, 3, 0);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), &joinType_zv, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[10], "source"), joinSource, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_14$$6);
		zephir_create_array(&_14$$6, 1, 0);
		ZEPHIR_INIT_NVAR(&_15$$6);
		zephir_create_array(&_15$$6, 4, 0);
		zephir_array_add_key_stringl(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("binary-op"));
		zephir_array_add_key_stringl(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[5], "op"), SL("="));
		ZEPHIR_INIT_VAR(&_19$$6);
		zephir_create_array(&_19$$6, 3, 0);
		zephir_array_add_key_long(&_19$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), 355);
		zephir_array_update_key(&_19$$6, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &intermediateModelName, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_19$$6, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &intermediateReferencedFields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_16$$6, this_ptr, "getQualified", &_zephir_call_cache[14], &_19$$6);
		zephir_check_call_status();
		zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[8], "left"), &_16$$6, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_20$$6);
		zephir_create_array(&_20$$6, 3, 0);
		zephir_array_add_key_stringl(&_20$$6, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("qualified"));
		zephir_array_update_key(&_20$$6, ZEPHIR_INTERNED(_zephir_interned[6], "domain"), &referencedModelName, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_20$$6, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &referencedFields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_16$$6, this_ptr, "getQualified", &_zephir_call_cache[15], &_20$$6);
		zephir_check_call_status();
		zephir_array_update_key(&_15$$6, ZEPHIR_INTERNED(_zephir_interned[9], "right"), &_16$$6, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_14$$6, &_15$$6);
		zephir_array_update_key(&_13$$6, ZEPHIR_INTERNED(_zephir_interned[11], "conditions"), &_14$$6, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_12$$6, &_13$$6);
		ZEPHIR_CPY_WRT(&sqlJoins, &_12$$6);
	}
	RETURN_CTOR(&sqlJoins);
}

/**
 * Returns a processed order clause for a SELECT statement
 *
 * @param array|string order
 *
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getOrderClause)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zend_bool _0, _6$$5;
	zval orderParts, orderPartSort;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *order, order_sub, orderColumns, orderItem, orderPartExpr, orderSort, _1, *_3, _5$$5, _7$$7, _8$$8, _9$$8, _10$$9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&order_sub);
	ZVAL_UNDEF(&orderColumns);
	ZVAL_UNDEF(&orderItem);
	ZVAL_UNDEF(&orderPartExpr);
	ZVAL_UNDEF(&orderSort);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&orderParts);
	ZVAL_UNDEF(&orderPartSort);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(order)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 1, 0, &order);
	_0 = zephir_array_isset_value_long(order, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_INIT_VAR(&orderColumns);
		zephir_create_array(&orderColumns, 1, 0);
		zephir_array_fast_append(&orderColumns, order);
	} else {
		ZEPHIR_CPY_WRT(&orderColumns, order);
	}
	ZEPHIR_INIT_VAR(&orderParts);
	array_init(&orderParts);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &orderColumns, 0);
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
		ZEPHIR_INIT_NVAR(&orderItem);
		ZVAL_COPY_DEREF(&orderItem, _3);
			ZEPHIR_OBS_NVAR(&_5$$5);
			zephir_array_fetch_key(&_5$$5, &orderItem, ZEPHIR_INTERNED(_zephir_interned[0], "column"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3258);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&orderPartExpr, this_ptr, "getExpression", &_zephir_call_cache[0], &_5$$5);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&orderSort);
			_6$$5 = zephir_array_isset_key_fetch(&orderSort, &orderItem, ZEPHIR_INTERNED(_zephir_interned[1], "sort"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_6$$5) {
				if (ZEPHIR_IS_LONG(&orderSort, 327)) {
					ZEPHIR_INIT_NVAR(&orderPartSort);
					zephir_create_array(&orderPartSort, 2, 0);
					zephir_array_fast_append(&orderPartSort, &orderPartExpr);
					ZEPHIR_INIT_NVAR(&_7$$7);
					ZVAL_STRING(&_7$$7, "ASC");
					zephir_array_fast_append(&orderPartSort, &_7$$7);
				} else {
					ZEPHIR_INIT_NVAR(&_8$$8);
					zephir_create_array(&_8$$8, 2, 0);
					zephir_array_fast_append(&_8$$8, &orderPartExpr);
					ZEPHIR_INIT_NVAR(&_9$$8);
					ZVAL_STRING(&_9$$8, "DESC");
					zephir_array_fast_append(&_8$$8, &_9$$8);
					ZEPHIR_CPY_WRT(&orderPartSort, &_8$$8);
				}
			} else {
				ZEPHIR_INIT_NVAR(&_10$$9);
				zephir_create_array(&_10$$9, 1, 0);
				zephir_array_fast_append(&_10$$9, &orderPartExpr);
				ZEPHIR_CPY_WRT(&orderPartSort, &_10$$9);
			}
			zephir_array_append(&orderParts, &orderPartSort, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3273);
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
	RETURN_CTOR(&orderParts);
}

/**
 * Replaces the model's name to its source name in a qualified-name
 * expression
 *
 * @phpstan-param array<array-key, mixed> $expr
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getQualified)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[47];
	zephir_foreach_cursor _29$$14;
	HashPosition _27$$14;
	zend_bool _1, _4, _5, _6, _7, _8, _10, _12$$6, _19$$8, _22$$11, _38$$14, _43$$23;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, number = 0;
	zval *expr_param = NULL, columnName, nestingLevel, sqlColumnAliases, metaData, sqlAliases, source, sqlAliasesModelsInstances, realColumnName, columnDomain, model, models, columnMap, hasModel, className, _0, _9, _2$$3, _3$$3, _11$$6, _16$$6, _17$$6, _13$$7, _14$$7, _15$$7, _18$$8, _20$$9, _21$$9, _23$$12, _24$$12, _25$$14, _26$$14, *_28$$14, _36$$14, _41$$14, _42$$14, _30$$15, _31$$17, _32$$17, _33$$18, _34$$18, _35$$18, _37$$19, _39$$20, _40$$20, _44$$24, _45$$24, _46$$24;
	zval expr;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expr);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&nestingLevel);
	ZVAL_UNDEF(&sqlColumnAliases);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&sqlAliasesModelsInstances);
	ZVAL_UNDEF(&realColumnName);
	ZVAL_UNDEF(&columnDomain);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&hasModel);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_16$$6);
	ZVAL_UNDEF(&_17$$6);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_21$$9);
	ZVAL_UNDEF(&_23$$12);
	ZVAL_UNDEF(&_24$$12);
	ZVAL_UNDEF(&_25$$14);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_36$$14);
	ZVAL_UNDEF(&_41$$14);
	ZVAL_UNDEF(&_42$$14);
	ZVAL_UNDEF(&_30$$15);
	ZVAL_UNDEF(&_31$$17);
	ZVAL_UNDEF(&_32$$17);
	ZVAL_UNDEF(&_33$$18);
	ZVAL_UNDEF(&_34$$18);
	ZVAL_UNDEF(&_35$$18);
	ZVAL_UNDEF(&_37$$19);
	ZVAL_UNDEF(&_39$$20);
	ZVAL_UNDEF(&_40$$20);
	ZVAL_UNDEF(&_44$$24);
	ZVAL_UNDEF(&_45$$24);
	ZVAL_UNDEF(&_46$$24);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[13];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expr, expr_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 47, __func__);
	zephir_fetch_params(1, 1, 0, &expr_param);
	zephir_get_arrval(&expr, expr_param);
	zephir_memory_observe(&columnName);
	zephir_array_fetch_key(&columnName, &expr, ZEPHIR_INTERNED(_zephir_interned[0], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3293);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "nestingLevel"), 1101, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&nestingLevel, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "sqlColumnAliases"), 1102, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&_0, &nestingLevel);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		zephir_read_property_cached(&_2$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "sqlColumnAliases"), 1102, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_3$$3);
		zephir_array_fetch(&_3$$3, &_2$$3, &nestingLevel, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3301);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&sqlColumnAliases, &_3$$3);
	} else {
		ZEPHIR_INIT_NVAR(&sqlColumnAliases);
		array_init(&sqlColumnAliases);
	}
	_4 = zephir_array_isset_value(&sqlColumnAliases, &columnName);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = _4;
	if (_5) {
		_6 = zephir_array_isset_value_key(&expr, ZEPHIR_INTERNED(_zephir_interned[3], "domain"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7 = !(_6);
		if (!(_7)) {
			_8 = zephir_isempty_dim_key(&expr, ZEPHIR_INTERNED(_zephir_interned[3], "domain"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_7 = _8;
		}
		_5 = _7;
	}
	if (_5) {
		zephir_create_array(return_value, 2, 0);
		zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("qualified"));
		zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &columnName, PH_COPY | PH_SEPARATE);
		RETURN_MM();
	}
	zephir_read_property_cached(&_9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "metaData"), 1091, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&metaData, &_9);
	zephir_memory_observe(&columnDomain);
	_10 = zephir_array_isset_key_fetch(&columnDomain, &expr, ZEPHIR_INTERNED(_zephir_interned[3], "domain"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_10) {
		zephir_read_property_cached(&_11$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "sqlAliases"), 1097, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&sqlAliases, &_11$$6);
		zephir_memory_observe(&source);
		_12$$6 = zephir_array_isset_fetch(&source, &sqlAliases, &columnDomain, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_12$$6))) {
			ZEPHIR_INIT_VAR(&_13$$7);
			object_init_ex(&_13$$7, phalcon_mvc_model_query_exceptions_unknownmodeloralias_ce);
			zephir_constructor_start(&_13$$7);
			zephir_read_property_cached(&_14$$7, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_15$$7);
			ZVAL_STRING(&_15$$7, "11");
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$7, "__construct", &_zephir_call_cache[0], &columnDomain, &_15$$7, &_14$$7);
			zephir_check_call_status();
			zephir_constructor_finish(&_13$$7);
			zephir_throw_exception_debug(&_13$$7, "phalcon/Mvc/Model/Query.zep", 3325);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_17$$6);
		ZVAL_STRING(&_17$$6, "orm.column_renaming");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_16$$6, phalcon_support_settings_ce, "get", &_zephir_call_cache[1], &_17$$6);
		zephir_check_call_status();
		if (zephir_is_true(&_16$$6)) {
			zephir_read_property_cached(&_18$$8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "sqlAliasesModelsInstances"), 1100, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&sqlAliasesModelsInstances, &_18$$8);
			zephir_memory_observe(&model);
			_19$$8 = zephir_array_isset_fetch(&model, &sqlAliasesModelsInstances, &columnDomain, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_19$$8))) {
				ZEPHIR_INIT_VAR(&_20$$9);
				object_init_ex(&_20$$9, phalcon_mvc_model_query_exceptions_nomodelforalias_ce);
				zephir_constructor_start(&_20$$9);
				zephir_read_property_cached(&_21$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_20$$9, "__construct", &_zephir_call_cache[2], &columnDomain, &_21$$9);
				zephir_check_call_status();
				zephir_constructor_finish(&_20$$9);
				zephir_throw_exception_debug(&_20$$9, "phalcon/Mvc/Model/Query.zep", 3342);
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getReverseColumnMap", &_zephir_call_cache[3], &model);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&columnMap);
			ZVAL_NULL(&columnMap);
		}
		if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
			zephir_memory_observe(&realColumnName);
			_22$$11 = zephir_array_isset_fetch(&realColumnName, &columnMap, &columnName, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_22$$11))) {
				ZEPHIR_INIT_VAR(&_23$$12);
				object_init_ex(&_23$$12, phalcon_mvc_model_query_exceptions_columnnotindomain_ce);
				zephir_constructor_start(&_23$$12);
				zephir_read_property_cached(&_24$$12, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$12, "__construct", &_zephir_call_cache[4], &columnName, &columnDomain, &_24$$12);
				zephir_check_call_status();
				zephir_constructor_finish(&_23$$12);
				zephir_throw_exception_debug(&_23$$12, "phalcon/Mvc/Model/Query.zep", 3352);
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_CPY_WRT(&realColumnName, &columnName);
		}
	} else {
		number = 0;
		ZEPHIR_INIT_VAR(&hasModel);
		ZVAL_BOOL(&hasModel, 0);
		zephir_read_property_cached(&_25$$14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "modelsInstances"), 1095, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_26$$14);
		_27$$14 = zephir_foreach_init(&_26$$14, &_25$$14, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_29$$14 = zephir_foreach_cursor_at(&_26$$14, _27$$14, 0);
		while (1) {
			_28$$14 = zephir_foreach_next(&_26$$14, &_29$$14, 0, NULL);
			if (!_28$$14) {
				break;
			}
			ZEPHIR_INIT_NVAR(&model);
			ZVAL_COPY_DEREF(&model, _28$$14);
				ZEPHIR_CALL_METHOD_CACHED(&_30$$15, &metaData, "hasAttribute", &_zephir_call_cache[5], &model, &columnName);
				zephir_check_call_status();
				if (zephir_is_true(&_30$$15)) {
					number++;
					if (UNEXPECTED(number > 1)) {
						ZEPHIR_INIT_NVAR(&_31$$17);
						object_init_ex(&_31$$17, phalcon_mvc_model_query_exceptions_ambiguouscolumn_ce);
						zephir_constructor_start(&_31$$17);
						zephir_read_property_cached(&_32$$17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_31$$17, "__construct", &_zephir_call_cache[6], &columnName, &_32$$17);
						zephir_check_call_status();
						zephir_constructor_finish(&_31$$17);
						zephir_throw_exception_debug(&_31$$17, "phalcon/Mvc/Model/Query.zep", 3373);
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&hasModel, &model);
				}
		}
		ZEPHIR_INIT_NVAR(&_26$$14);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&hasModel))) {
			ZEPHIR_INIT_VAR(&_33$$18);
			object_init_ex(&_33$$18, phalcon_mvc_model_query_exceptions_columnnotinselectedmodels_ce);
			zephir_constructor_start(&_33$$18);
			zephir_read_property_cached(&_34$$18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_35$$18);
			ZVAL_STRING(&_35$$18, "1");
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_33$$18, "__construct", &_zephir_call_cache[7], &columnName, &_35$$18, &_34$$18);
			zephir_check_call_status();
			zephir_constructor_finish(&_33$$18);
			zephir_throw_exception_debug(&_33$$18, "phalcon/Mvc/Model/Query.zep", 3385);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_36$$14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "models"), 1096, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&models, &_36$$14);
		if (UNEXPECTED(Z_TYPE_P(&models) != IS_ARRAY)) {
			ZEPHIR_INIT_VAR(&_37$$19);
			object_init_ex(&_37$$19, phalcon_mvc_model_query_exceptions_modelslistnotloaded_ce);
			zephir_constructor_start(&_37$$19);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_37$$19, "__construct", &_zephir_call_cache[8]);
			zephir_check_call_status();
			zephir_constructor_finish(&_37$$19);
			zephir_throw_exception_debug(&_37$$19, "phalcon/Mvc/Model/Query.zep", 3394);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&className);
		zephir_get_class(&className, &hasModel, 0);
		ZEPHIR_OBS_NVAR(&source);
		_38$$14 = zephir_array_isset_fetch(&source, &models, &className, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_38$$14))) {
			ZEPHIR_INIT_VAR(&_39$$20);
			object_init_ex(&_39$$20, phalcon_mvc_model_query_exceptions_modelsourcenotfound_ce);
			zephir_constructor_start(&_39$$20);
			zephir_read_property_cached(&_40$$20, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_39$$20, "__construct", &_zephir_call_cache[9], &className, &_40$$20);
			zephir_check_call_status();
			zephir_constructor_finish(&_39$$20);
			zephir_throw_exception_debug(&_39$$20, "phalcon/Mvc/Model/Query.zep", 3403);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_42$$14);
		ZVAL_STRING(&_42$$14, "orm.column_renaming");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_41$$14, phalcon_support_settings_ce, "get", &_zephir_call_cache[10], &_42$$14);
		zephir_check_call_status();
		if (zephir_is_true(&_41$$14)) {
			ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getReverseColumnMap", &_zephir_call_cache[11], &hasModel);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&columnMap);
			ZVAL_NULL(&columnMap);
		}
		if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
			ZEPHIR_OBS_NVAR(&realColumnName);
			_43$$23 = zephir_array_isset_fetch(&realColumnName, &columnMap, &columnName, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_43$$23))) {
				ZEPHIR_INIT_VAR(&_44$$24);
				object_init_ex(&_44$$24, phalcon_mvc_model_query_exceptions_columnnotinselectedmodels_ce);
				zephir_constructor_start(&_44$$24);
				zephir_read_property_cached(&_45$$24, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_VAR(&_46$$24);
				ZVAL_STRING(&_46$$24, "3");
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_44$$24, "__construct", &_zephir_call_cache[12], &columnName, &_46$$24, &_45$$24);
				zephir_check_call_status();
				zephir_constructor_finish(&_44$$24);
				zephir_throw_exception_debug(&_44$$24, "phalcon/Mvc/Model/Query.zep", 3420);
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_CPY_WRT(&realColumnName, &columnName);
		}
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[4], "type"), SL("qualified"));
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "domain"), &source, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "name"), &realColumnName, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[11], "balias"), &columnName, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Gets the read connection from the model if there is no transaction set
 * inside the query object
 *
 * @phpstan-param mvc_query_ir|null $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getReadConnection)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval intermediate, bindParams, bindTypes;
	zval *model, model_sub, *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, connection, transaction, _0, _2$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&transaction);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 3, &model, &intermediate_param, &bindParams_param, &bindTypes_param);
	if (!intermediate_param || Z_TYPE_P(intermediate_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&intermediate);
	} else {
		zephir_get_arrval(&intermediate, intermediate_param);
	}
	if (!bindParams_param) {
		ZEPHIR_INIT_VAR(&bindParams);
		array_init(&bindParams);
	} else {
		zephir_get_arrval(&bindParams, bindParams_param);
	}
	if (!bindTypes_param) {
		ZEPHIR_INIT_VAR(&bindTypes);
		array_init(&bindTypes);
	} else {
		zephir_get_arrval(&bindTypes, bindTypes_param);
	}
	ZEPHIR_INIT_VAR(&connection);
	ZVAL_NULL(&connection);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1094, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&transaction, &_0);
	_1 = Z_TYPE_P(&transaction) == IS_OBJECT;
	if (_1) {
		_1 = zephir_instance_of_ev(&transaction, phalcon_mvc_model_transactioninterface_ce);
	}
	if (_1) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&transaction, "getConnection", &_zephir_call_cache[0]);
		zephir_check_call_status();
		RETURN_MM();
	}
	if ((zephir_method_exists_ex(model, ZEND_STRL("selectreadconnection")) == SUCCESS)) {
		ZEPHIR_CALL_METHOD_CACHED(&connection, model, "selectReadConnection", &_zephir_call_cache[1], &intermediate, &bindParams, &bindTypes);
		zephir_check_call_status();
		if (UNEXPECTED(Z_TYPE_P(&connection) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_2$$5);
			object_init_ex(&_2$$5, phalcon_mvc_model_query_exceptions_readconnectionmissing_ce);
			zephir_constructor_start(&_2$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$5);
			zephir_throw_exception_debug(&_2$$5, "phalcon/Mvc/Model/Query.zep", 3465);
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&connection);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(model, "getReadConnection", &_zephir_call_cache[3]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Query the records on which the UPDATE/DELETE operation will be done
 *
 * @return ResultsetInterface
 *
 * @phpstan-param mvc_query_ir $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getRelatedRecords)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _5, _6, _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval intermediate, bindParams, bindTypes, _0, _1;
	zval *model, model_sub, *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, selectIr, joinConditions, whereConditions, limitConditions, query, _2, _3, _4, _8, _9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&selectIr);
	ZVAL_UNDEF(&joinConditions);
	ZVAL_UNDEF(&whereConditions);
	ZVAL_UNDEF(&limitConditions);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 4, 0, &model, &intermediate_param, &bindParams_param, &bindTypes_param);
	zephir_get_arrval(&intermediate, intermediate_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_get_arrval(&bindTypes, bindTypes_param);
	ZEPHIR_INIT_VAR(&selectIr);
	zephir_create_array(&selectIr, 3, 0);
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 1, 0);
	ZEPHIR_INIT_VAR(&_1);
	zephir_create_array(&_1, 3, 0);
	zephir_array_add_key_stringl(&_1, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("object"));
	ZEPHIR_INIT_VAR(&_2);
	zephir_get_class(&_2, model, 0);
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[1], "model"), &_2, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_3, model, "getSource", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_array_update_key(&_1, ZEPHIR_INTERNED(_zephir_interned[2], "column"), &_3, PH_COPY | PH_SEPARATE);
	zephir_array_fast_append(&_0, &_1);
	zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), &_0, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_4);
	zephir_array_fetch_key(&_4, &intermediate, ZEPHIR_INTERNED(_zephir_interned[4], "models"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3499);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[4], "models"), &_4, PH_COPY | PH_SEPARATE);
	ZEPHIR_OBS_NVAR(&_4);
	zephir_array_fetch_key(&_4, &intermediate, ZEPHIR_INTERNED(_zephir_interned[5], "tables"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3501);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[5], "tables"), &_4, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&joinConditions);
	_5 = zephir_array_isset_key_fetch(&joinConditions, &intermediate, ZEPHIR_INTERNED(_zephir_interned[6], "joins"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[6], "joins"), &joinConditions, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&whereConditions);
	_6 = zephir_array_isset_key_fetch(&whereConditions, &intermediate, ZEPHIR_INTERNED(_zephir_interned[7], "where"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[7], "where"), &whereConditions, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&limitConditions);
	_7 = zephir_array_isset_key_fetch(&limitConditions, &intermediate, ZEPHIR_INTERNED(_zephir_interned[8], "limit"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) {
		zephir_array_update_key(&selectIr, ZEPHIR_INTERNED(_zephir_interned[8], "limit"), &limitConditions, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_2);
	object_init_ex(&_2, phalcon_mvc_model_query_ce);
	zephir_constructor_start(&_2);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_2, "__construct", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_constructor_finish(&_2);
	ZEPHIR_CPY_WRT(&query, &_2);
	ZEPHIR_INIT_NVAR(&_2);
	ZEPHIR_RESOLVE_METHOD_CACHED(&query, "setDI", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "container"), 1084, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setDI", &_zephir_call_cache[2], &_8);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&query, "setType", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZVAL_LONG(&_9, 309);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setType", &_zephir_call_cache[3], &_9);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setIntermediate", &_zephir_call_cache[4], &selectIr);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&query, "execute", &_zephir_call_cache[5], &bindParams, &bindTypes);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Resolves a column from its intermediate representation into an array
 * used to determine if the resultset produced is simple or complex
 *
 * @phpstan-param array<array-key, mixed> $column
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getSelectColumn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[35];
	zephir_foreach_cursor _8$$4;
	HashPosition _5$$4;
	zend_bool _0, _2, _14, _17$$8, _21$$8, _22$$10, _28$$14;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_12 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *column_param = NULL, columnType, sqlAliases, modelName, source, columnDomain, sqlColumnAlias, preparedAlias, sqlExprColumn, sqlAliasesModels, columnData, balias, eager, _30, _1$$3, _3$$4, _4$$4, *_6$$4, _7$$4, _9$$5, _10$$5, _11$$5, _13$$6, _15$$7, _16$$8, _25$$8, _18$$9, _19$$9, _20$$9, _23$$11, _24$$11, _26$$13, _27$$14, _29$$16;
	zval column, sqlColumns, sqlColumn;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&sqlColumns);
	ZVAL_UNDEF(&sqlColumn);
	ZVAL_UNDEF(&columnType);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&columnDomain);
	ZVAL_UNDEF(&sqlColumnAlias);
	ZVAL_UNDEF(&preparedAlias);
	ZVAL_UNDEF(&sqlExprColumn);
	ZVAL_UNDEF(&sqlAliasesModels);
	ZVAL_UNDEF(&columnData);
	ZVAL_UNDEF(&balias);
	ZVAL_UNDEF(&eager);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_13$$6);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_25$$8);
	ZVAL_UNDEF(&_18$$9);
	ZVAL_UNDEF(&_19$$9);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_23$$11);
	ZVAL_UNDEF(&_24$$11);
	ZVAL_UNDEF(&_26$$13);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_29$$16);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(column, column_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 35, __func__);
	zephir_fetch_params(1, 1, 0, &column_param);
	zephir_get_arrval(&column, column_param);
	zephir_memory_observe(&columnType);
	_0 = zephir_array_isset_key_fetch(&columnType, &column, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 3552);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlColumns);
	array_init(&sqlColumns);
	zephir_memory_observe(&eager);
	_2 = zephir_array_isset_key_fetch(&eager, &column, ZEPHIR_INTERNED(_zephir_interned[1], "eager"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&columnType, 352)) {
		zephir_read_property_cached(&_3$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "models"), 1096, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_4$$4);
		_5$$4 = zephir_foreach_init(&_4$$4, &_3$$4, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$4 = zephir_foreach_cursor_at(&_4$$4, _5$$4, 0);
		while (1) {
			_6$$4 = zephir_foreach_next(&_4$$4, &_8$$4, 0, &_7$$4);
			if (!_6$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&source);
			ZVAL_COPY_DEREF(&source, _6$$4);
			ZEPHIR_INIT_NVAR(&modelName);
			ZVAL_COPY_VALUE(&modelName, &_7$$4);
				ZEPHIR_INIT_NVAR(&sqlColumn);
				zephir_create_array(&sqlColumn, 4, 0);
				zephir_array_add_key_stringl(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("object"));
				zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[3], "model"), &modelName, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[4], "column"), &source, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_9$$5);
				ZEPHIR_INIT_NVAR(&_10$$5);
				ZVAL_STRING(&_10$$5, "\\");
				ZEPHIR_INIT_NVAR(&_11$$5);
				zephir_fast_strpos(&_11$$5, &modelName, &_10$$5, 0 );
				if (!ZEPHIR_IS_FALSE_IDENTICAL(&_11$$5)) {
					ZEPHIR_CPY_WRT(&_9$$5, &modelName);
				} else {
					ZEPHIR_CALL_FUNCTION(&_9$$5, "lcfirst", &_12, 57, &modelName);
					zephir_check_call_status();
				}
				zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[5], "balias"), &_9$$5, PH_COPY | PH_SEPARATE);
				if (Z_TYPE_P(&eager) != IS_NULL) {
					zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[1], "eager"), &eager, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&_13$$6);
					zephir_array_fetch_key(&_13$$6, &column, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3576);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), &_13$$6, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				zephir_array_append(&sqlColumns, &sqlColumn, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3579);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_4$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&sqlColumns);
	}
	_14 = zephir_array_isset_value_key(&column, ZEPHIR_INTERNED(_zephir_interned[4], "column"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_14))) {
		ZEPHIR_INIT_VAR(&_15$$7);
		object_init_ex(&_15$$7, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_15$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$7, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_15$$7);
		zephir_throw_exception_debug(&_15$$7, "phalcon/Mvc/Model/Query.zep", 3586);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&columnType, 353)) {
		zephir_read_property_cached(&_16$$8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "sqlAliases"), 1097, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&sqlAliases, &_16$$8);
		zephir_memory_observe(&columnDomain);
		zephir_array_fetch_key(&columnDomain, &column, ZEPHIR_INTERNED(_zephir_interned[4], "column"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3598);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&source);
		_17$$8 = zephir_array_isset_fetch(&source, &sqlAliases, &columnDomain, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_17$$8))) {
			ZEPHIR_INIT_VAR(&_18$$9);
			object_init_ex(&_18$$9, phalcon_mvc_model_query_exceptions_unknownmodeloralias_ce);
			zephir_constructor_start(&_18$$9);
			zephir_read_property_cached(&_19$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_20$$9);
			ZVAL_STRING(&_20$$9, "2");
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_18$$9, "__construct", &_zephir_call_cache[2], &columnDomain, &_20$$9, &_19$$9);
			zephir_check_call_status();
			zephir_constructor_finish(&_18$$9);
			zephir_throw_exception_debug(&_18$$9, "phalcon/Mvc/Model/Query.zep", 3601);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&sqlColumnAlias, &source);
		zephir_memory_observe(&preparedAlias);
		_21$$8 = zephir_array_isset_key_fetch(&preparedAlias, &column, ZEPHIR_INTERNED(_zephir_interned[5], "balias"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_16$$8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "sqlAliasesModels"), 1098, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&sqlAliasesModels, &_16$$8);
		ZEPHIR_OBS_NVAR(&modelName);
		zephir_array_fetch(&modelName, &sqlAliasesModels, &columnDomain, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3615);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (Z_TYPE_P(&preparedAlias) != IS_STRING) {
			_22$$10 = ZEPHIR_IS_EQUAL(&columnDomain, &modelName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_22$$10) {
				ZEPHIR_INIT_VAR(&_23$$11);
				ZVAL_STRING(&_23$$11, "\\");
				ZEPHIR_INIT_VAR(&_24$$11);
				zephir_fast_strpos(&_24$$11, &modelName, &_23$$11, 0 );
				if (!ZEPHIR_IS_FALSE_IDENTICAL(&_24$$11)) {
					ZEPHIR_CPY_WRT(&preparedAlias, &modelName);
				} else {
					ZEPHIR_CALL_FUNCTION(&preparedAlias, "lcfirst", &_12, 57, &modelName);
					zephir_check_call_status();
				}
			} else {
				ZEPHIR_CPY_WRT(&preparedAlias, &columnDomain);
			}
		}
		ZEPHIR_INIT_VAR(&_25$$8);
		zephir_create_array(&_25$$8, 4, 0);
		zephir_array_add_key_stringl(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("object"));
		zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[3], "model"), &modelName, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[4], "column"), &sqlColumnAlias, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_25$$8, ZEPHIR_INTERNED(_zephir_interned[5], "balias"), &preparedAlias, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&sqlColumn, &_25$$8);
		if (Z_TYPE_P(&eager) != IS_NULL) {
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[1], "eager"), &eager, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_26$$13);
			zephir_array_fetch_key(&_26$$13, &column, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3637);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), &_26$$13, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_array_append(&sqlColumns, &sqlColumn, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3640);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&sqlColumns);
	}
	if (ZEPHIR_IS_LONG(&columnType, 354)) {
		ZEPHIR_INIT_VAR(&_27$$14);
		zephir_create_array(&_27$$14, 1, 0);
		zephir_array_add_key_stringl(&_27$$14, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("scalar"));
		ZEPHIR_CPY_WRT(&sqlColumn, &_27$$14);
		zephir_memory_observe(&columnData);
		zephir_array_fetch_key(&columnData, &column, ZEPHIR_INTERNED(_zephir_interned[4], "column"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3654);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&sqlExprColumn, this_ptr, "getExpression", &_zephir_call_cache[3], &columnData);
		zephir_check_call_status();
		zephir_memory_observe(&balias);
		_28$$14 = zephir_array_isset_key_fetch(&balias, &sqlExprColumn, ZEPHIR_INTERNED(_zephir_interned[5], "balias"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_28$$14) {
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[5], "balias"), &balias, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[10], "sqlAlias"), &balias, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		if (Z_TYPE_P(&eager) != IS_NULL) {
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[1], "eager"), &eager, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_29$$16);
			zephir_array_fetch_key(&_29$$16, &column, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3667);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[6], "eagerType"), &_29$$16, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[4], "column"), &sqlExprColumn, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_append(&sqlColumns, &sqlColumn, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3671);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&sqlColumns);
	}
	ZEPHIR_INIT_VAR(&_30);
	object_init_ex(&_30, phalcon_mvc_model_query_exceptions_unknowncolumntype_ce);
	zephir_constructor_start(&_30);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_30, "__construct", &_zephir_call_cache[4], &columnType);
	zephir_check_call_status();
	zephir_constructor_finish(&_30);
	zephir_throw_exception_debug(&_30, "phalcon/Mvc/Model/Query.zep", 3676);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Resolves joins involving has-one/belongs-to/has-many relations
 *
 * @param string joinSource
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getSingleJoin)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zend_bool _10$$5;
	zephir_foreach_cursor _9$$4;
	HashPosition _6$$4;
	zval _1$$3, _3$$3, _4$$3, _13$$5, _15$$5, _16$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval joinType_zv, *joinSource, joinSource_sub, modelAlias_zv, joinAlias_zv, *relation, relation_sub, fields, referencedFields, sqlJoinConditions, sqlJoinPartialConditions, position, field, referencedField, _0$$3, _2$$3, _5$$4, *_7$$4, _8$$4, _14$$5, _11$$6, _12$$6;
	zend_string *joinType = NULL, *modelAlias = NULL, *joinAlias = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&joinType_zv);
	ZVAL_UNDEF(&joinSource_sub);
	ZVAL_UNDEF(&modelAlias_zv);
	ZVAL_UNDEF(&joinAlias_zv);
	ZVAL_UNDEF(&relation_sub);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&sqlJoinConditions);
	ZVAL_UNDEF(&sqlJoinPartialConditions);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&referencedField);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_14$$5);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$5);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_STR(joinType)
		Z_PARAM_ZVAL(joinSource)
		Z_PARAM_STR(modelAlias)
		Z_PARAM_STR(joinAlias)
		Z_PARAM_OBJECT_OF_CLASS(relation, phalcon_mvc_model_relationinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);
	joinSource = ZEND_CALL_ARG(execute_data, 2);
	relation = ZEND_CALL_ARG(execute_data, 5);
	zephir_memory_observe(&joinType_zv);
	ZVAL_STR_COPY(&joinType_zv, joinType);
	zephir_memory_observe(&modelAlias_zv);
	ZVAL_STR_COPY(&modelAlias_zv, modelAlias);
	zephir_memory_observe(&joinAlias_zv);
	ZVAL_STR_COPY(&joinAlias_zv, joinAlias);
	ZEPHIR_INIT_VAR(&sqlJoinConditions);
	ZVAL_NULL(&sqlJoinConditions);
	ZEPHIR_CALL_METHOD_CACHED(&fields, relation, "getFields", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&referencedFields, relation, "getReferencedFields", &_zephir_call_cache[1]);
	zephir_check_call_status();
	if (Z_TYPE_P(&fields) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&_0$$3);
		zephir_create_array(&_0$$3, 1, 0);
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 4, 0);
		zephir_array_add_key_stringl(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
		zephir_array_add_key_stringl(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[1], "op"), SL("="));
		ZEPHIR_INIT_VAR(&_3$$3);
		zephir_create_array(&_3$$3, 3, 0);
		zephir_array_add_key_long(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 355);
		zephir_array_update_key(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &modelAlias_zv, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_3$$3, ZEPHIR_INTERNED(_zephir_interned[3], "name"), &fields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "getQualified", &_zephir_call_cache[2], &_3$$3);
		zephir_check_call_status();
		zephir_array_update_key(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[4], "left"), &_2$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_4$$3);
		zephir_create_array(&_4$$3, 3, 0);
		zephir_array_add_key_stringl(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("qualified"));
		zephir_array_update_key(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &joinAlias_zv, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[3], "name"), &referencedFields, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "getQualified", &_zephir_call_cache[3], &_4$$3);
		zephir_check_call_status();
		zephir_array_update_key(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[5], "right"), &_2$$3, PH_COPY | PH_SEPARATE);
		zephir_array_fast_append(&_0$$3, &_1$$3);
		ZEPHIR_CPY_WRT(&sqlJoinConditions, &_0$$3);
	} else {
		ZEPHIR_INIT_VAR(&sqlJoinPartialConditions);
		array_init(&sqlJoinPartialConditions);
		ZEPHIR_INIT_NVAR(&_5$$4);
		_6$$4 = zephir_foreach_init(&_5$$4, &fields, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_9$$4 = zephir_foreach_cursor_at(&_5$$4, _6$$4, 0);
		while (1) {
			_7$$4 = zephir_foreach_next(&_5$$4, &_9$$4, 0, &_8$$4);
			if (!_7$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _7$$4);
			ZEPHIR_INIT_NVAR(&position);
			ZVAL_COPY_VALUE(&position, &_8$$4);
				ZEPHIR_OBS_NVAR(&referencedField);
				_10$$5 = zephir_array_isset_fetch(&referencedField, &referencedFields, &position, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_10$$5))) {
					ZEPHIR_INIT_NVAR(&_11$$6);
					object_init_ex(&_11$$6, phalcon_mvc_model_query_exceptions_joinfieldcountmismatch_ce);
					zephir_constructor_start(&_11$$6);
					zephir_read_property_cached(&_12$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$6, "__construct", &_zephir_call_cache[4], &modelAlias_zv, &joinAlias_zv, &_12$$6);
					zephir_check_call_status();
					zephir_constructor_finish(&_11$$6);
					zephir_throw_exception_debug(&_11$$6, "phalcon/Mvc/Model/Query.zep", 3738);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_13$$5);
				zephir_create_array(&_13$$5, 4, 0);
				zephir_array_add_key_stringl(&_13$$5, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("binary-op"));
				zephir_array_add_key_stringl(&_13$$5, ZEPHIR_INTERNED(_zephir_interned[1], "op"), SL("="));
				ZEPHIR_INIT_NVAR(&_15$$5);
				zephir_create_array(&_15$$5, 3, 0);
				zephir_array_add_key_long(&_15$$5, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 355);
				zephir_array_update_key(&_15$$5, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &modelAlias_zv, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_15$$5, ZEPHIR_INTERNED(_zephir_interned[3], "name"), &field, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_14$$5, this_ptr, "getQualified", &_zephir_call_cache[5], &_15$$5);
				zephir_check_call_status();
				zephir_array_update_key(&_13$$5, ZEPHIR_INTERNED(_zephir_interned[4], "left"), &_14$$5, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_16$$5);
				zephir_create_array(&_16$$5, 3, 0);
				zephir_array_add_key_stringl(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("qualified"));
				zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[2], "domain"), &joinAlias_zv, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_16$$5, ZEPHIR_INTERNED(_zephir_interned[3], "name"), &referencedField, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_14$$5, this_ptr, "getQualified", &_zephir_call_cache[6], &_16$$5);
				zephir_check_call_status();
				zephir_array_update_key(&_13$$5, ZEPHIR_INTERNED(_zephir_interned[5], "right"), &_14$$5, PH_COPY | PH_SEPARATE);
				zephir_array_append(&sqlJoinPartialConditions, &_13$$5, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3763);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_5$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "type"), &joinType_zv, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[7], "source"), joinSource, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[8], "conditions"), &sqlJoinConditions, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Resolves a table in a SELECT statement checking if the model exists
 *
 * @return string
 *
 * @phpstan-param array<array-key, mixed> $qualifiedName
 * @phpstan-return array<array-key, mixed>|string
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getTable)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval qualifiedName;
	zval *manager, manager_sub, *qualifiedName_param = NULL, modelName, model, source, schema, _1$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager_sub);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&qualifiedName);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(manager, phalcon_mvc_model_managerinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(qualifiedName, qualifiedName_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 2, 0, &manager, &qualifiedName_param);
	zephir_get_arrval(&qualifiedName, qualifiedName_param);
	zephir_memory_observe(&modelName);
	_0 = zephir_array_isset_key_fetch(&modelName, &qualifiedName, ZEPHIR_INTERNED(_zephir_interned[0], "name"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model/Query.zep", 3790);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[1], manager, &modelName);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[3]);
	zephir_check_call_status();
	if (zephir_is_true(&schema)) {
		zephir_create_array(return_value, 2, 0);
		zephir_array_fast_append(return_value, &schema);
		zephir_array_fast_append(return_value, &source);
		RETURN_MM();
	}
	RETURN_CCTOR(&source);
}

/**
 * Gets the write connection from the model if there is no transaction
 * inside the query object
 *
 * @phpstan-param mvc_query_ir|null $intermediate
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-param mvc_model_bind_types $bindTypes
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getWriteConnection)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval intermediate, bindParams, bindTypes;
	zval *model, model_sub, *intermediate_param = NULL, *bindParams_param = NULL, *bindTypes_param = NULL, connection, transaction, _0, _2$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&connection);
	ZVAL_UNDEF(&transaction);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&intermediate);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY_OR_NULL(intermediate, intermediate_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		ZEPHIR_Z_PARAM_ARRAY(bindTypes, bindTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_fetch_params(1, 1, 3, &model, &intermediate_param, &bindParams_param, &bindTypes_param);
	if (!intermediate_param || Z_TYPE_P(intermediate_param) == IS_NULL) {
		ZEPHIR_INIT_VAR(&intermediate);
	} else {
		zephir_get_arrval(&intermediate, intermediate_param);
	}
	if (!bindParams_param) {
		ZEPHIR_INIT_VAR(&bindParams);
		array_init(&bindParams);
	} else {
		zephir_get_arrval(&bindParams, bindParams_param);
	}
	if (!bindTypes_param) {
		ZEPHIR_INIT_VAR(&bindTypes);
		array_init(&bindTypes);
	} else {
		zephir_get_arrval(&bindTypes, bindTypes_param);
	}
	ZEPHIR_INIT_VAR(&connection);
	ZVAL_NULL(&connection);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1094, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&transaction, &_0);
	_1 = Z_TYPE_P(&transaction) == IS_OBJECT;
	if (_1) {
		_1 = zephir_instance_of_ev(&transaction, phalcon_mvc_model_transactioninterface_ce);
	}
	if (_1) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&transaction, "getConnection", &_zephir_call_cache[0]);
		zephir_check_call_status();
		RETURN_MM();
	}
	if ((zephir_method_exists_ex(model, ZEND_STRL("selectwriteconnection")) == SUCCESS)) {
		ZEPHIR_CALL_METHOD_CACHED(&connection, model, "selectWriteConnection", &_zephir_call_cache[1], &intermediate, &bindParams, &bindTypes);
		zephir_check_call_status();
		if (UNEXPECTED(Z_TYPE_P(&connection) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_2$$5);
			object_init_ex(&_2$$5, phalcon_mvc_model_query_exceptions_writeconnectionmissing_ce);
			zephir_constructor_start(&_2$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$5);
			zephir_throw_exception_debug(&_2$$5, "phalcon/Mvc/Model/Query.zep", 3830);
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CCTOR(&connection);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(model, "getWriteConnection", &_zephir_call_cache[3]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Analyzes a DELETE intermediate code and produces an array to be executed
 * later
 *
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, prepareDelete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[31];
	zephir_foreach_cursor _9;
	HashPosition _7;
	zend_bool _1, _3, _5, _13, _16, _12$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$null, ast, delete, tables, models, modelsInstances, sqlTables, sqlModels, sqlAliases, sqlAliasesModelsInstances, deleteTables, manager, table, qualifiedName, modelName, model, source, schema, completeSource, alias, sqlDelete, where, limit, _0, _6, *_8, _2$$3, _4$$4, _10$$8, _11$$9, _14$$12, _15$$12, _17$$13;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&ast);
	ZVAL_UNDEF(&delete);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&modelsInstances);
	ZVAL_UNDEF(&sqlTables);
	ZVAL_UNDEF(&sqlModels);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&sqlAliasesModelsInstances);
	ZVAL_UNDEF(&deleteTables);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&qualifiedName);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&completeSource);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&sqlDelete);
	ZVAL_UNDEF(&where);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_14$$12);
	ZVAL_UNDEF(&_15$$12);
	ZVAL_UNDEF(&_17$$13);
	ZEND_TLS zend_string *_zephir_interned[13];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 31, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "ast"), 1088, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&ast, &_0);
	zephir_memory_observe(&delete);
	_1 = zephir_array_isset_key_fetch(&delete, &ast, ZEPHIR_INTERNED(_zephir_interned[1], "delete"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_model_query_exceptions_corrupteddeleteast_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Mvc/Model/Query.zep", 3854);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&tables);
	_3 = zephir_array_isset_key_fetch(&tables, &delete, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_3))) {
		ZEPHIR_INIT_VAR(&_4$$4);
		object_init_ex(&_4$$4, phalcon_mvc_model_query_exceptions_corrupteddeleteast_ce);
		zephir_constructor_start(&_4$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$4);
		zephir_throw_exception_debug(&_4$$4, "phalcon/Mvc/Model/Query.zep", 3858);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&models);
	array_init(&models);
	ZEPHIR_INIT_VAR(&modelsInstances);
	array_init(&modelsInstances);
	ZEPHIR_INIT_VAR(&sqlTables);
	array_init(&sqlTables);
	ZEPHIR_INIT_VAR(&sqlModels);
	array_init(&sqlModels);
	ZEPHIR_INIT_VAR(&sqlAliases);
	array_init(&sqlAliases);
	ZEPHIR_INIT_VAR(&sqlAliasesModelsInstances);
	array_init(&sqlAliasesModelsInstances);
	_5 = zephir_array_isset_value_long(&tables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_5)) {
		ZEPHIR_INIT_VAR(&deleteTables);
		zephir_create_array(&deleteTables, 1, 0);
		zephir_array_fast_append(&deleteTables, &tables);
	} else {
		ZEPHIR_CPY_WRT(&deleteTables, &tables);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_NVAR(&_6);
	_7 = zephir_foreach_init(&_6, &deleteTables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_9 = zephir_foreach_cursor_at(&_6, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_6, &_9, 0, NULL);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&table);
		ZVAL_COPY_DEREF(&table, _8);
			ZEPHIR_OBS_NVAR(&qualifiedName);
			zephir_array_fetch_key(&qualifiedName, &table, ZEPHIR_INTERNED(_zephir_interned[4], "qualifiedName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3882);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&modelName);
			zephir_array_fetch_key(&modelName, &qualifiedName, ZEPHIR_INTERNED(_zephir_interned[5], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3883);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[2], &manager, &modelName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&completeSource);
			if (zephir_is_true(&schema)) {
				ZEPHIR_INIT_NVAR(&_10$$8);
				zephir_create_array(&_10$$8, 2, 0);
				zephir_array_fast_append(&_10$$8, &source);
				zephir_array_fast_append(&_10$$8, &schema);
				ZEPHIR_CPY_WRT(&completeSource, &_10$$8);
			} else {
				ZEPHIR_INIT_NVAR(&_11$$9);
				zephir_create_array(&_11$$9, 2, 0);
				zephir_array_fast_append(&_11$$9, &source);
				zephir_array_fast_append(&_11$$9, &__$null);
				ZEPHIR_CPY_WRT(&completeSource, &_11$$9);
			}
			ZEPHIR_OBS_NVAR(&alias);
			_12$$7 = zephir_array_isset_key_fetch(&alias, &table, ZEPHIR_INTERNED(_zephir_interned[6], "alias"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_12$$7) {
				zephir_array_update_zval(&sqlAliases, &alias, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&completeSource, &alias, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3900);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&sqlTables, &completeSource, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3901);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &alias, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &alias, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_zval(&sqlAliases, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&sqlTables, &source, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3907);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&sqlModels, &modelName, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3911);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&modelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "models"), 1096, &models);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "modelsInstances"), 1095, &modelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "sqlAliases"), 1097, &sqlAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "sqlAliasesModelsInstances"), 1100, &sqlAliasesModelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlDelete);
	array_init(&sqlDelete);
	zephir_array_update_key(&sqlDelete, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), &sqlTables, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&sqlDelete, ZEPHIR_INTERNED(_zephir_interned[7], "models"), &sqlModels, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&where);
	_13 = zephir_array_isset_key_fetch(&where, &ast, ZEPHIR_INTERNED(_zephir_interned[11], "where"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_13) {
		ZVAL_BOOL(&_15$$12, 1);
		ZEPHIR_CALL_METHOD_CACHED(&_14$$12, this_ptr, "getExpression", &_zephir_call_cache[5], &where, &_15$$12);
		zephir_check_call_status();
		zephir_array_update_key(&sqlDelete, ZEPHIR_INTERNED(_zephir_interned[11], "where"), &_14$$12, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&limit);
	_16 = zephir_array_isset_key_fetch(&limit, &ast, ZEPHIR_INTERNED(_zephir_interned[12], "limit"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_16) {
		ZEPHIR_CALL_METHOD_CACHED(&_17$$13, this_ptr, "getLimitClause", &_zephir_call_cache[6], &limit);
		zephir_check_call_status();
		zephir_array_update_key(&sqlDelete, ZEPHIR_INTERNED(_zephir_interned[12], "limit"), &_17$$13, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&sqlDelete);
}

/**
 * Analyzes an INSERT intermediate code and produces an array to be executed
 * later
 *
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, prepareInsert)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[30];
	zval _13$$7;
	zephir_foreach_cursor _12, _21$$8;
	HashPosition _10, _19$$8;
	zend_bool notQuoting = 0, _1, _3, _5, _17;
	zval ast, qualifiedName, manager, modelName, model, source, schema, exprValues, exprValue, sqlInsert, metaData, fields, sqlFields, field, name, _0, _8, _9, *_11, _2$$3, _4$$4, _6$$5, _7$$6, _14$$7, _15$$7, _16$$7, _18$$8, *_20$$8, _22$$9, _23$$10, _24$$10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&ast);
	ZVAL_UNDEF(&qualifiedName);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&exprValues);
	ZVAL_UNDEF(&exprValue);
	ZVAL_UNDEF(&sqlInsert);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&sqlFields);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$7);
	ZVAL_UNDEF(&_18$$8);
	ZVAL_UNDEF(&_22$$9);
	ZVAL_UNDEF(&_23$$10);
	ZVAL_UNDEF(&_24$$10);
	ZVAL_UNDEF(&_13$$7);
	ZEND_TLS zend_string *_zephir_interned[12];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 30, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "ast"), 1088, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&ast, &_0);
	_1 = zephir_array_isset_value_key(&ast, ZEPHIR_INTERNED(_zephir_interned[1], "qualifiedName"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_model_query_exceptions_corruptedinsertast_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Mvc/Model/Query.zep", 3954);
		ZEPHIR_MM_RESTORE();
		return;
	}
	_3 = zephir_array_isset_value_key(&ast, ZEPHIR_INTERNED(_zephir_interned[2], "values"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_3))) {
		ZEPHIR_INIT_VAR(&_4$$4);
		object_init_ex(&_4$$4, phalcon_mvc_model_query_exceptions_corruptedinsertast_ce);
		zephir_constructor_start(&_4$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$4);
		zephir_throw_exception_debug(&_4$$4, "phalcon/Mvc/Model/Query.zep", 3958);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&qualifiedName);
	zephir_array_fetch_key(&qualifiedName, &ast, ZEPHIR_INTERNED(_zephir_interned[1], "qualifiedName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3961);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_array_isset_value_key(&qualifiedName, ZEPHIR_INTERNED(_zephir_interned[3], "name"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_5))) {
		ZEPHIR_INIT_VAR(&_6$$5);
		object_init_ex(&_6$$5, phalcon_mvc_model_query_exceptions_corruptedinsertast_ce);
		zephir_constructor_start(&_6$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$5, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$5);
		zephir_throw_exception_debug(&_6$$5, "phalcon/Mvc/Model/Query.zep", 3965);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	zephir_memory_observe(&modelName);
	zephir_array_fetch_key(&modelName, &qualifiedName, ZEPHIR_INTERNED(_zephir_interned[3], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3969);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[3], &manager, &modelName);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[5]);
	zephir_check_call_status();
	if (zephir_is_true(&schema)) {
		ZEPHIR_INIT_VAR(&_7$$6);
		zephir_create_array(&_7$$6, 2, 0);
		zephir_array_fast_append(&_7$$6, &schema);
		zephir_array_fast_append(&_7$$6, &source);
		ZEPHIR_CPY_WRT(&source, &_7$$6);
	}
	notQuoting = 0;
	ZEPHIR_INIT_VAR(&exprValues);
	array_init(&exprValues);
	zephir_memory_observe(&_8);
	zephir_array_fetch_key(&_8, &ast, ZEPHIR_INTERNED(_zephir_interned[2], "values"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3982);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_9);
	_10 = zephir_foreach_init(&_9, &_8, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_9, _10, 0);
	while (1) {
		_11 = zephir_foreach_next(&_9, &_12, 0, NULL);
		if (!_11) {
			break;
		}
		ZEPHIR_INIT_NVAR(&exprValue);
		ZVAL_COPY_DEREF(&exprValue, _11);
			ZEPHIR_INIT_NVAR(&_13$$7);
			zephir_create_array(&_13$$7, 2, 0);
			ZEPHIR_OBS_NVAR(&_14$$7);
			zephir_array_fetch_key(&_14$$7, &exprValue, ZEPHIR_INTERNED(_zephir_interned[5], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 3985);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_13$$7, ZEPHIR_INTERNED(_zephir_interned[5], "type"), &_14$$7, PH_COPY | PH_SEPARATE);
			if (notQuoting) {
				ZVAL_BOOL(&_16$$7, 1);
			} else {
				ZVAL_BOOL(&_16$$7, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&_15$$7, this_ptr, "getExpression", &_zephir_call_cache[6], &exprValue, &_16$$7);
			zephir_check_call_status();
			zephir_array_update_key(&_13$$7, ZEPHIR_INTERNED(_zephir_interned[6], "value"), &_15$$7, PH_COPY | PH_SEPARATE);
			zephir_array_append(&exprValues, &_13$$7, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 3987);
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
	ZEPHIR_INIT_VAR(&sqlInsert);
	zephir_create_array(&sqlInsert, 2, 0);
	zephir_array_update_key(&sqlInsert, ZEPHIR_INTERNED(_zephir_interned[7], "model"), &modelName, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlInsert, ZEPHIR_INTERNED(_zephir_interned[8], "table"), &source, PH_COPY | PH_SEPARATE);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "metaData"), 1091, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&metaData, &_0);
	zephir_memory_observe(&fields);
	_17 = zephir_array_isset_key_fetch(&fields, &ast, ZEPHIR_INTERNED(_zephir_interned[10], "fields"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_17) {
		ZEPHIR_INIT_VAR(&sqlFields);
		array_init(&sqlFields);
		ZEPHIR_INIT_NVAR(&_18$$8);
		_19$$8 = zephir_foreach_init(&_18$$8, &fields, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_21$$8 = zephir_foreach_cursor_at(&_18$$8, _19$$8, 0);
		while (1) {
			_20$$8 = zephir_foreach_next(&_18$$8, &_21$$8, 0, NULL);
			if (!_20$$8) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _20$$8);
				ZEPHIR_OBS_NVAR(&name);
				zephir_array_fetch_key(&name, &field, ZEPHIR_INTERNED(_zephir_interned[3], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4001);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_22$$9, &metaData, "hasAttribute", &_zephir_call_cache[7], &model, &name);
				zephir_check_call_status();
				if (UNEXPECTED(!zephir_is_true(&_22$$9))) {
					ZEPHIR_INIT_NVAR(&_23$$10);
					object_init_ex(&_23$$10, phalcon_mvc_model_query_exceptions_missingmodelattribute_ce);
					zephir_constructor_start(&_23$$10);
					zephir_read_property_cached(&_24$$10, this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$10, "__construct", &_zephir_call_cache[8], &modelName, &name, &_24$$10);
					zephir_check_call_status();
					zephir_constructor_finish(&_23$$10);
					zephir_throw_exception_debug(&_23$$10, "phalcon/Mvc/Model/Query.zep", 4005);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&sqlFields, &name, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4009);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_18$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&sqlInsert, ZEPHIR_INTERNED(_zephir_interned[10], "fields"), &sqlFields, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_array_update_key(&sqlInsert, ZEPHIR_INTERNED(_zephir_interned[2], "values"), &exprValues, PH_COPY | PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&sqlInsert);
}

/**
 * Analyzes a SELECT intermediate code and produces an array to be executed later
 *
 * @phpstan-param mvc_query_ast|null $ast
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, prepareSelect)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[102];
	zval _27$$24, _84$$50;
	zephir_foreach_cursor _14, _73, _25$$21, _41$$30, _46$$30, _51$$30, _56$$30, _61$$30, _66$$30, _78$$44;
	HashPosition _12, _71, _23$$21, _38$$30, _43$$30, _48$$30, _53$$30, _58$$30, _63$$30, _76$$44;
	zval models, modelsInstances, sqlAliases, sqlAliasesModels, sqlAliasesModelsInstances, sqlColumns, sqlModels, sqlModelsAliases, sqlTables, _34$$24, _35$$24, _36$$24;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, position = 0, number = 0;
	zend_bool merge = 0, _1, _2, _4, _6, _7, _67, _86, _87, _89, _91, _93, _95, _97, _15$$13, _20$$13, _16$$16, _21$$21, _68$$38, _79$$45, _80$$47, _82$$49;
	zval *ast = NULL, ast_sub, *merge_param = NULL, __$null, __$true, alias, automaticJoins, bestAlias, column, columns, completeSource, distinct, eagerType, groupBy, having, joinAlias, joins, limit, manager, mergeKey, mergeValue, metaData, model, modelName, order, qualifiedName, relation, relationModel, relations, schema, select, selectColumns, selectedModel, selectedModels, source, sqlColumn, sqlColumnAliases, sqlJoins, sqlSelect, tables, where, with, withItem, withs, tempModels, tempModelsInstances, tempSqlAliasesModels, tempSqlAliasesModelsInstances, tempSqlModelsAliases, tempSqlAliases, _8, _11, *_13, _70, *_72, _85, _0$$3, _3$$5, _5$$6, _9$$11, _10$$12, _17$$17, _18$$17, _19$$19, _22$$21, *_24$$21, _26$$24, _28$$25, _29$$27, _30$$27, _31$$28, _32$$28, _33$$26, _37$$30, *_39$$30, _40$$30, _42$$30, *_44$$30, _45$$30, _47$$30, *_49$$30, _50$$30, _52$$30, *_54$$30, _55$$30, _57$$30, *_59$$30, _60$$30, _62$$30, *_64$$30, _65$$30, _69$$39, _74$$44, _75$$44, *_77$$44, _81$$49, _83$$50, _88$$54, _90$$55, _92$$56, _94$$57, _96$$58;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&ast_sub);
	ZVAL_NULL(&__$null);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&automaticJoins);
	ZVAL_UNDEF(&bestAlias);
	ZVAL_UNDEF(&column);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&completeSource);
	ZVAL_UNDEF(&distinct);
	ZVAL_UNDEF(&eagerType);
	ZVAL_UNDEF(&groupBy);
	ZVAL_UNDEF(&having);
	ZVAL_UNDEF(&joinAlias);
	ZVAL_UNDEF(&joins);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&mergeKey);
	ZVAL_UNDEF(&mergeValue);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&order);
	ZVAL_UNDEF(&qualifiedName);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&relationModel);
	ZVAL_UNDEF(&relations);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&select);
	ZVAL_UNDEF(&selectColumns);
	ZVAL_UNDEF(&selectedModel);
	ZVAL_UNDEF(&selectedModels);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&sqlColumn);
	ZVAL_UNDEF(&sqlColumnAliases);
	ZVAL_UNDEF(&sqlJoins);
	ZVAL_UNDEF(&sqlSelect);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&where);
	ZVAL_UNDEF(&with);
	ZVAL_UNDEF(&withItem);
	ZVAL_UNDEF(&withs);
	ZVAL_UNDEF(&tempModels);
	ZVAL_UNDEF(&tempModelsInstances);
	ZVAL_UNDEF(&tempSqlAliasesModels);
	ZVAL_UNDEF(&tempSqlAliasesModelsInstances);
	ZVAL_UNDEF(&tempSqlModelsAliases);
	ZVAL_UNDEF(&tempSqlAliases);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_70);
	ZVAL_UNDEF(&_85);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_9$$11);
	ZVAL_UNDEF(&_10$$12);
	ZVAL_UNDEF(&_17$$17);
	ZVAL_UNDEF(&_18$$17);
	ZVAL_UNDEF(&_19$$19);
	ZVAL_UNDEF(&_22$$21);
	ZVAL_UNDEF(&_26$$24);
	ZVAL_UNDEF(&_28$$25);
	ZVAL_UNDEF(&_29$$27);
	ZVAL_UNDEF(&_30$$27);
	ZVAL_UNDEF(&_31$$28);
	ZVAL_UNDEF(&_32$$28);
	ZVAL_UNDEF(&_33$$26);
	ZVAL_UNDEF(&_37$$30);
	ZVAL_UNDEF(&_40$$30);
	ZVAL_UNDEF(&_42$$30);
	ZVAL_UNDEF(&_45$$30);
	ZVAL_UNDEF(&_47$$30);
	ZVAL_UNDEF(&_50$$30);
	ZVAL_UNDEF(&_52$$30);
	ZVAL_UNDEF(&_55$$30);
	ZVAL_UNDEF(&_57$$30);
	ZVAL_UNDEF(&_60$$30);
	ZVAL_UNDEF(&_62$$30);
	ZVAL_UNDEF(&_65$$30);
	ZVAL_UNDEF(&_69$$39);
	ZVAL_UNDEF(&_74$$44);
	ZVAL_UNDEF(&_75$$44);
	ZVAL_UNDEF(&_81$$49);
	ZVAL_UNDEF(&_83$$50);
	ZVAL_UNDEF(&_88$$54);
	ZVAL_UNDEF(&_90$$55);
	ZVAL_UNDEF(&_92$$56);
	ZVAL_UNDEF(&_94$$57);
	ZVAL_UNDEF(&_96$$58);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&modelsInstances);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&sqlAliasesModels);
	ZVAL_UNDEF(&sqlAliasesModelsInstances);
	ZVAL_UNDEF(&sqlColumns);
	ZVAL_UNDEF(&sqlModels);
	ZVAL_UNDEF(&sqlModelsAliases);
	ZVAL_UNDEF(&sqlTables);
	ZVAL_UNDEF(&_34$$24);
	ZVAL_UNDEF(&_35$$24);
	ZVAL_UNDEF(&_36$$24);
	ZVAL_UNDEF(&_27$$24);
	ZVAL_UNDEF(&_84$$50);
	ZEND_TLS zend_string *_zephir_interned[36];
	ZEND_TLS zephir_method_cache _zephir_call_cache[26];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(ast)
		Z_PARAM_BOOL(merge)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 102, __func__);
	zephir_fetch_params(1, 0, 2, &ast, &merge_param);
	if (!ast) {
		ast = &ast_sub;
		ZEPHIR_CPY_WRT(ast, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(ast);
	}
	ZEPHIR_INIT_VAR(&tempModels);
	array_init(&tempModels);
	ZEPHIR_INIT_VAR(&tempModelsInstances);
	array_init(&tempModelsInstances);
	ZEPHIR_INIT_VAR(&tempSqlAliasesModels);
	array_init(&tempSqlAliasesModels);
	ZEPHIR_INIT_VAR(&tempSqlAliasesModelsInstances);
	array_init(&tempSqlAliasesModelsInstances);
	ZEPHIR_INIT_VAR(&tempSqlModelsAliases);
	array_init(&tempSqlModelsAliases);
	ZEPHIR_INIT_VAR(&tempSqlAliases);
	array_init(&tempSqlAliases);
	if (ZEPHIR_IS_EMPTY(ast)) {
		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "ast"), 1088, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(ast, &_0$$3);
	}
	zephir_memory_observe(&select);
	_1 = zephir_array_isset_key_fetch(&select, ast, ZEPHIR_INTERNED(_zephir_interned[1], "select"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_CPY_WRT(&select, ast);
	}
	zephir_memory_observe(&tables);
	_2 = zephir_array_isset_key_fetch(&tables, &select, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_2))) {
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_3$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$5);
		zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model/Query.zep", 4054);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&columns);
	_4 = zephir_array_isset_key_fetch(&columns, &select, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_4))) {
		ZEPHIR_INIT_VAR(&_5$$6);
		object_init_ex(&_5$$6, phalcon_mvc_model_query_exceptions_corruptedselectast_ce);
		zephir_constructor_start(&_5$$6);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$6, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$6);
		zephir_throw_exception_debug(&_5$$6, "phalcon/Mvc/Model/Query.zep", 4058);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "nestingLevel"), 1101, 1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlModels);
	array_init(&sqlModels);
	ZEPHIR_INIT_VAR(&sqlTables);
	array_init(&sqlTables);
	ZEPHIR_INIT_VAR(&sqlColumns);
	array_init(&sqlColumns);
	ZEPHIR_INIT_VAR(&sqlAliases);
	array_init(&sqlAliases);
	ZEPHIR_INIT_VAR(&sqlAliasesModels);
	array_init(&sqlAliasesModels);
	ZEPHIR_INIT_VAR(&sqlModelsAliases);
	array_init(&sqlModelsAliases);
	ZEPHIR_INIT_VAR(&sqlAliasesModelsInstances);
	array_init(&sqlAliasesModelsInstances);
	ZEPHIR_INIT_VAR(&models);
	array_init(&models);
	ZEPHIR_INIT_VAR(&modelsInstances);
	array_init(&modelsInstances);
	_6 = zephir_array_isset_value_long(&tables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_6)) {
		ZEPHIR_INIT_VAR(&selectedModels);
		zephir_create_array(&selectedModels, 1, 0);
		zephir_array_fast_append(&selectedModels, &tables);
	} else {
		ZEPHIR_CPY_WRT(&selectedModels, &tables);
	}
	_7 = zephir_array_isset_value_long(&columns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_7)) {
		ZEPHIR_INIT_VAR(&selectColumns);
		zephir_create_array(&selectColumns, 1, 0);
		zephir_array_fast_append(&selectColumns, &columns);
	} else {
		ZEPHIR_CPY_WRT(&selectColumns, &columns);
	}
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_8);
	zephir_read_property_cached(&_8, this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "metaData"), 1091, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&metaData, &_8);
	if (UNEXPECTED(Z_TYPE_P(&manager) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_9$$11);
		object_init_ex(&_9$$11, phalcon_mvc_model_query_exceptions_missingmodelsmanager_ce);
		zephir_constructor_start(&_9$$11);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$11, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_9$$11);
		zephir_throw_exception_debug(&_9$$11, "phalcon/Mvc/Model/Query.zep", 4123);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(Z_TYPE_P(&metaData) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_10$$12);
		object_init_ex(&_10$$12, phalcon_mvc_model_query_exceptions_missingmetadata_ce);
		zephir_constructor_start(&_10$$12);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_10$$12, "__construct", &_zephir_call_cache[3]);
		zephir_check_call_status();
		zephir_constructor_finish(&_10$$12);
		zephir_throw_exception_debug(&_10$$12, "phalcon/Mvc/Model/Query.zep", 4127);
		ZEPHIR_MM_RESTORE();
		return;
	}
	number = 0;
	ZEPHIR_INIT_VAR(&automaticJoins);
	array_init(&automaticJoins);
	ZEPHIR_INIT_NVAR(&_11);
	_12 = zephir_foreach_init(&_11, &selectedModels, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_14 = zephir_foreach_cursor_at(&_11, _12, 0);
	while (1) {
		_13 = zephir_foreach_next(&_11, &_14, 0, NULL);
		if (!_13) {
			break;
		}
		ZEPHIR_INIT_NVAR(&selectedModel);
		ZVAL_COPY_DEREF(&selectedModel, _13);
			ZEPHIR_OBS_NVAR(&qualifiedName);
			zephir_array_fetch_key(&qualifiedName, &selectedModel, ZEPHIR_INTERNED(_zephir_interned[7], "qualifiedName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4135);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&modelName);
			zephir_array_fetch_key(&modelName, &qualifiedName, ZEPHIR_INTERNED(_zephir_interned[8], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4136);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[4], &manager, &modelName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[5]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[6]);
			zephir_check_call_status();
			if (zephir_is_true(&schema)) {
				ZEPHIR_INIT_NVAR(&completeSource);
				zephir_create_array(&completeSource, 2, 0);
				zephir_array_fast_append(&completeSource, &source);
				zephir_array_fast_append(&completeSource, &schema);
			} else {
				ZEPHIR_CPY_WRT(&completeSource, &source);
			}
			ZEPHIR_OBS_NVAR(&alias);
			_15$$13 = zephir_array_isset_key_fetch(&alias, &selectedModel, ZEPHIR_INTERNED(_zephir_interned[9], "alias"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_15$$13) {
				_16$$16 = zephir_array_isset_value(&sqlAliases, &alias);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(_16$$16)) {
					ZEPHIR_INIT_NVAR(&_17$$17);
					object_init_ex(&_17$$17, phalcon_mvc_model_query_exceptions_duplicatealias_ce);
					zephir_constructor_start(&_17$$17);
					zephir_read_property_cached(&_18$$17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_17$$17, "__construct", &_zephir_call_cache[7], &alias, &_18$$17);
					zephir_check_call_status();
					zephir_constructor_finish(&_17$$17);
					zephir_throw_exception_debug(&_17$$17, "phalcon/Mvc/Model/Query.zep", 4159);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliases, &alias, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &alias, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &modelName, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &alias, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&completeSource) == IS_ARRAY) {
					zephir_array_append(&completeSource, &alias, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4171);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_19$$19);
					zephir_create_array(&_19$$19, 3, 0);
					zephir_array_fast_append(&_19$$19, &source);
					zephir_array_fast_append(&_19$$19, &__$null);
					zephir_array_fast_append(&_19$$19, &alias);
					ZEPHIR_CPY_WRT(&completeSource, &_19$$19);
				}
				zephir_array_update_zval(&models, &modelName, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CPY_WRT(&alias, &source);
				zephir_array_update_zval(&sqlAliases, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &modelName, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &modelName, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_OBS_NVAR(&with);
			_20$$13 = zephir_array_isset_key_fetch(&with, &selectedModel, ZEPHIR_INTERNED(_zephir_interned[11], "with"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_20$$13) {
				_21$$21 = zephir_array_isset_value_long(&with, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_21$$21)) {
					ZEPHIR_INIT_NVAR(&withs);
					zephir_create_array(&withs, 1, 0);
					zephir_array_fast_append(&withs, &with);
				} else {
					ZEPHIR_CPY_WRT(&withs, &with);
				}
				ZEPHIR_INIT_NVAR(&_22$$21);
				_23$$21 = zephir_foreach_init(&_22$$21, &withs, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_25$$21 = zephir_foreach_cursor_at(&_22$$21, _23$$21, 0);
				while (1) {
					_24$$21 = zephir_foreach_next(&_22$$21, &_25$$21, 0, NULL);
					if (!_24$$21) {
						break;
					}
					ZEPHIR_INIT_NVAR(&withItem);
					ZVAL_COPY_DEREF(&withItem, _24$$21);
						ZEPHIR_INIT_NVAR(&_26$$24);
						ZVAL_LONG(&_26$$24, number);
						ZEPHIR_INIT_NVAR(&_27$$24);
						ZEPHIR_CONCAT_SV(&_27$$24, "AA", &_26$$24);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CPY_WRT(&joinAlias, &_27$$24);
						ZEPHIR_OBS_NVAR(&relationModel);
						zephir_array_fetch_key(&relationModel, &withItem, ZEPHIR_INTERNED(_zephir_interned[8], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4197);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_CALL_METHOD_CACHED(&relation, &manager, "getRelationByAlias", &_zephir_call_cache[8], &modelName, &relationModel);
						zephir_check_call_status();
						if (Z_TYPE_P(&relation) == IS_OBJECT) {
							ZEPHIR_INIT_NVAR(&_28$$25);
							ZVAL_STRING(&_28$$25, "alias");
							ZEPHIR_CALL_METHOD_CACHED(&bestAlias, &relation, "getOption", &_zephir_call_cache[9], &_28$$25);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&relationModel, &relation, "getReferencedModel", &_zephir_call_cache[10]);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&eagerType, &relation, "getType", &_zephir_call_cache[11]);
							zephir_check_call_status();
						} else {
							ZEPHIR_CALL_METHOD_CACHED(&relations, &manager, "getRelationsBetween", &_zephir_call_cache[12], &modelName, &relationModel);
							zephir_check_call_status();
							if (UNEXPECTED(Z_TYPE_P(&relations) != IS_ARRAY)) {
								ZEPHIR_INIT_NVAR(&_29$$27);
								object_init_ex(&_29$$27, phalcon_mvc_model_query_exceptions_relationshipnotfound_ce);
								zephir_constructor_start(&_29$$27);
								zephir_read_property_cached(&_30$$27, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_CALL_METHOD_CACHED(NULL, &_29$$27, "__construct", &_zephir_call_cache[13], &modelName, &relationModel, &_30$$27);
								zephir_check_call_status();
								zephir_constructor_finish(&_29$$27);
								zephir_throw_exception_debug(&_29$$27, "phalcon/Mvc/Model/Query.zep", 4220);
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (UNEXPECTED(zephir_fast_count_int(&relations) != 1)) {
								ZEPHIR_INIT_NVAR(&_31$$28);
								object_init_ex(&_31$$28, phalcon_mvc_model_query_exceptions_ambiguousjoinrelation_ce);
								zephir_constructor_start(&_31$$28);
								zephir_read_property_cached(&_32$$28, this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "phql"), 1078, PH_NOISY_CC | PH_READONLY);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_CALL_METHOD_CACHED(NULL, &_31$$28, "__construct", &_zephir_call_cache[14], &modelName, &relationModel, &_32$$28);
								zephir_check_call_status();
								zephir_constructor_finish(&_31$$28);
								zephir_throw_exception_debug(&_31$$28, "phalcon/Mvc/Model/Query.zep", 4227);
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_OBS_NVAR(&relation);
							zephir_array_fetch_long(&relation, &relations, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4233);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_INIT_NVAR(&_33$$26);
							ZVAL_STRING(&_33$$26, "alias");
							ZEPHIR_CALL_METHOD_CACHED(&bestAlias, &relation, "getOption", &_zephir_call_cache[15], &_33$$26);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&relationModel, &relation, "getReferencedModel", &_zephir_call_cache[16]);
							zephir_check_call_status();
							ZEPHIR_CALL_METHOD_CACHED(&eagerType, &relation, "getType", &_zephir_call_cache[17]);
							zephir_check_call_status();
						}
						ZEPHIR_INIT_NVAR(&_34$$24);
						zephir_create_array(&_34$$24, 5, 0);
						zephir_array_add_key_long(&_34$$24, ZEPHIR_INTERNED(_zephir_interned[12], "type"), 353);
						zephir_array_update_key(&_34$$24, ZEPHIR_INTERNED(_zephir_interned[13], "column"), &joinAlias, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_34$$24, ZEPHIR_INTERNED(_zephir_interned[14], "eager"), &alias, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_34$$24, ZEPHIR_INTERNED(_zephir_interned[15], "eagerType"), &eagerType, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_34$$24, ZEPHIR_INTERNED(_zephir_interned[16], "balias"), &bestAlias, PH_COPY | PH_SEPARATE);
						zephir_array_append(&selectColumns, &_34$$24, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4246);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_35$$24);
						zephir_create_array(&_35$$24, 3, 0);
						zephir_array_add_key_long(&_35$$24, ZEPHIR_INTERNED(_zephir_interned[12], "type"), 360);
						ZEPHIR_INIT_NVAR(&_36$$24);
						zephir_create_array(&_36$$24, 2, 0);
						zephir_array_add_key_long(&_36$$24, ZEPHIR_INTERNED(_zephir_interned[12], "type"), 355);
						zephir_array_update_key(&_36$$24, ZEPHIR_INTERNED(_zephir_interned[8], "name"), &relationModel, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_35$$24, ZEPHIR_INTERNED(_zephir_interned[17], "qualified"), &_36$$24, PH_COPY | PH_SEPARATE);
						ZEPHIR_INIT_NVAR(&_36$$24);
						zephir_create_array(&_36$$24, 2, 0);
						zephir_array_add_key_long(&_36$$24, ZEPHIR_INTERNED(_zephir_interned[12], "type"), 355);
						zephir_array_update_key(&_36$$24, ZEPHIR_INTERNED(_zephir_interned[8], "name"), &joinAlias, PH_COPY | PH_SEPARATE);
						zephir_array_update_key(&_35$$24, ZEPHIR_INTERNED(_zephir_interned[9], "alias"), &_36$$24, PH_COPY | PH_SEPARATE);
						zephir_array_append(&automaticJoins, &_35$$24, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4258);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						number++;
				}
				ZEPHIR_INIT_NVAR(&_22$$21);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&sqlModels, &modelName, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4264);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&sqlTables, &completeSource, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4265);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&modelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_11);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(merge)) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "models"), 1096, &models);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "modelsInstances"), 1095, &modelsInstances);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "sqlAliases"), 1097, &sqlAliases);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "sqlAliasesModels"), 1098, &sqlAliasesModels);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "sqlModelsAliases"), 1099, &sqlModelsAliases);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "sqlAliasesModelsInstances"), 1100, &sqlAliasesModelsInstances);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_OBS_NVAR(&tempModels);
		zephir_read_property_cached(&tempModels, this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "models"), 1096, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&tempModelsInstances);
		zephir_read_property_cached(&tempModelsInstances, this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "modelsInstances"), 1095, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&tempSqlAliases);
		zephir_read_property_cached(&tempSqlAliases, this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "sqlAliases"), 1097, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&tempSqlAliasesModels);
		zephir_read_property_cached(&tempSqlAliasesModels, this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "sqlAliasesModels"), 1098, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&tempSqlModelsAliases);
		zephir_read_property_cached(&tempSqlModelsAliases, this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "sqlModelsAliases"), 1099, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&tempSqlAliasesModelsInstances);
		zephir_read_property_cached(&tempSqlAliasesModelsInstances, this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "sqlAliasesModelsInstances"), 1100, PH_NOISY_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_37$$30);
		_38$$30 = zephir_foreach_init(&_37$$30, &models, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_41$$30 = zephir_foreach_cursor_at(&_37$$30, _38$$30, 0);
		while (1) {
			_39$$30 = zephir_foreach_next(&_37$$30, &_41$$30, 0, &_40$$30);
			if (!_39$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _39$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_40$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "models"), 1096, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_37$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_42$$30);
		_43$$30 = zephir_foreach_init(&_42$$30, &modelsInstances, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_46$$30 = zephir_foreach_cursor_at(&_42$$30, _43$$30, 0);
		while (1) {
			_44$$30 = zephir_foreach_next(&_42$$30, &_46$$30, 0, &_45$$30);
			if (!_44$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _44$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_45$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "modelsInstances"), 1095, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_42$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_47$$30);
		_48$$30 = zephir_foreach_init(&_47$$30, &sqlAliases, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_51$$30 = zephir_foreach_cursor_at(&_47$$30, _48$$30, 0);
		while (1) {
			_49$$30 = zephir_foreach_next(&_47$$30, &_51$$30, 0, &_50$$30);
			if (!_49$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _49$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_50$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "sqlAliases"), 1097, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_47$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_52$$30);
		_53$$30 = zephir_foreach_init(&_52$$30, &sqlAliasesModels, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_56$$30 = zephir_foreach_cursor_at(&_52$$30, _53$$30, 0);
		while (1) {
			_54$$30 = zephir_foreach_next(&_52$$30, &_56$$30, 0, &_55$$30);
			if (!_54$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _54$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_55$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "sqlAliasesModels"), 1098, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_52$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_57$$30);
		_58$$30 = zephir_foreach_init(&_57$$30, &sqlModelsAliases, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_61$$30 = zephir_foreach_cursor_at(&_57$$30, _58$$30, 0);
		while (1) {
			_59$$30 = zephir_foreach_next(&_57$$30, &_61$$30, 0, &_60$$30);
			if (!_59$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _59$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_60$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "sqlModelsAliases"), 1099, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_57$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_62$$30);
		_63$$30 = zephir_foreach_init(&_62$$30, &sqlAliasesModelsInstances, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_66$$30 = zephir_foreach_cursor_at(&_62$$30, _63$$30, 0);
		while (1) {
			_64$$30 = zephir_foreach_next(&_62$$30, &_66$$30, 0, &_65$$30);
			if (!_64$$30) {
				break;
			}
			ZEPHIR_INIT_NVAR(&mergeValue);
			ZVAL_COPY_DEREF(&mergeValue, _64$$30);
			ZEPHIR_INIT_NVAR(&mergeKey);
			ZVAL_COPY_VALUE(&mergeKey, &_65$$30);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "sqlAliasesModelsInstances"), 1100, &mergeKey, &mergeValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_62$$30);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&joins);
	_67 = zephir_array_isset_key_fetch(&joins, &select, ZEPHIR_INTERNED(_zephir_interned[24], "joins"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(ZEPHIR_IS_EMPTY(&joins))) {
		if (!(ZEPHIR_IS_EMPTY(&automaticJoins))) {
			_68$$38 = zephir_array_isset_value_long(&joins, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_68$$38) {
				ZEPHIR_INIT_VAR(&_69$$39);
				zephir_fast_array_merge(&_69$$39, &joins, &automaticJoins);
				zephir_array_update_key(&select, ZEPHIR_INTERNED(_zephir_interned[24], "joins"), &_69$$39, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_append(&automaticJoins, &joins, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4323);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_key(&select, ZEPHIR_INTERNED(_zephir_interned[24], "joins"), &automaticJoins, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
		ZEPHIR_CALL_METHOD_CACHED(&sqlJoins, this_ptr, "getJoins", &_zephir_call_cache[18], &select);
		zephir_check_call_status();
	} else {
		if (!(ZEPHIR_IS_EMPTY(&automaticJoins))) {
			zephir_array_update_key(&select, ZEPHIR_INTERNED(_zephir_interned[24], "joins"), &automaticJoins, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&sqlJoins, this_ptr, "getJoins", &_zephir_call_cache[19], &select);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&sqlJoins);
			array_init(&sqlJoins);
		}
	}
	position = 0;
	ZEPHIR_INIT_VAR(&sqlColumnAliases);
	array_init(&sqlColumnAliases);
	ZEPHIR_INIT_NVAR(&_70);
	_71 = zephir_foreach_init(&_70, &selectColumns, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_73 = zephir_foreach_cursor_at(&_70, _71, 0);
	while (1) {
		_72 = zephir_foreach_next(&_70, &_73, 0, NULL);
		if (!_72) {
			break;
		}
		ZEPHIR_INIT_NVAR(&column);
		ZVAL_COPY_DEREF(&column, _72);
			ZEPHIR_CALL_METHOD_CACHED(&_74$$44, this_ptr, "getSelectColumn", &_zephir_call_cache[20], &column);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_75$$44);
			_76$$44 = zephir_foreach_init(&_75$$44, &_74$$44, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_78$$44 = zephir_foreach_cursor_at(&_75$$44, _76$$44, 0);
			while (1) {
				_77$$44 = zephir_foreach_next(&_75$$44, &_78$$44, 0, NULL);
				if (!_77$$44) {
					break;
				}
				ZEPHIR_INIT_NVAR(&sqlColumn);
				ZVAL_COPY_DEREF(&sqlColumn, _77$$44);
					ZEPHIR_OBS_NVAR(&alias);
					_79$$45 = zephir_array_isset_key_fetch(&alias, &column, ZEPHIR_INTERNED(_zephir_interned[9], "alias"), 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_79$$45) {
						zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[16], "balias"), &alias, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_key(&sqlColumn, ZEPHIR_INTERNED(_zephir_interned[25], "sqlAlias"), &alias, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&sqlColumns, &alias, &sqlColumn, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&sqlColumnAliases, &alias, &__$true, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_OBS_NVAR(&alias);
						_80$$47 = zephir_array_isset_key_fetch(&alias, &sqlColumn, ZEPHIR_INTERNED(_zephir_interned[16], "balias"), 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_80$$47) {
							zephir_array_update_zval(&sqlColumns, &alias, &sqlColumn, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							ZEPHIR_OBS_NVAR(&_81$$49);
							zephir_array_fetch_key(&_81$$49, &sqlColumn, ZEPHIR_INTERNED(_zephir_interned[12], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4362);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_82$$49 = ZEPHIR_IS_STRING(&_81$$49, "scalar");
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (_82$$49) {
								ZEPHIR_INIT_NVAR(&_83$$50);
								ZVAL_LONG(&_83$$50, position);
								ZEPHIR_INIT_NVAR(&_84$$50);
								ZEPHIR_CONCAT_SV(&_84$$50, "_", &_83$$50);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_zval(&sqlColumns, &_84$$50, &sqlColumn, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							} else {
								zephir_array_append(&sqlColumns, &sqlColumn, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4365);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
					}
					position++;
			}
			ZEPHIR_INIT_NVAR(&_75$$44);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_70);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_85);
	zephir_read_property_cached(&_85, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "nestingLevel"), 1101, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[26], "sqlColumnAliases"), 1102, &_85, &sqlColumnAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlSelect);
	zephir_create_array(&sqlSelect, 3, 0);
	zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[18], "models"), &sqlModels, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), &sqlTables, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[3], "columns"), &sqlColumns, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&distinct);
	_86 = zephir_array_isset_key_fetch(&distinct, &select, ZEPHIR_INTERNED(_zephir_interned[27], "distinct"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_86) {
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[27], "distinct"), &distinct, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (!(ZEPHIR_IS_EMPTY(&sqlJoins))) {
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[24], "joins"), &sqlJoins, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&where);
	_87 = zephir_array_isset_key_fetch(&where, ast, ZEPHIR_INTERNED(_zephir_interned[28], "where"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_87) {
		ZEPHIR_CALL_METHOD_CACHED(&_88$$54, this_ptr, "getExpression", &_zephir_call_cache[21], &where);
		zephir_check_call_status();
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[28], "where"), &_88$$54, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&groupBy);
	_89 = zephir_array_isset_key_fetch(&groupBy, ast, ZEPHIR_INTERNED(_zephir_interned[29], "groupBy"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_89) {
		ZEPHIR_CALL_METHOD_CACHED(&_90$$55, this_ptr, "getGroupClause", &_zephir_call_cache[22], &groupBy);
		zephir_check_call_status();
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[30], "group"), &_90$$55, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&having);
	_91 = zephir_array_isset_key_fetch(&having, ast, ZEPHIR_INTERNED(_zephir_interned[31], "having"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_91) {
		ZEPHIR_CALL_METHOD_CACHED(&_92$$56, this_ptr, "getExpression", &_zephir_call_cache[23], &having);
		zephir_check_call_status();
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[31], "having"), &_92$$56, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&order);
	_93 = zephir_array_isset_key_fetch(&order, ast, ZEPHIR_INTERNED(_zephir_interned[32], "orderBy"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_93) {
		ZEPHIR_CALL_METHOD_CACHED(&_94$$57, this_ptr, "getOrderClause", &_zephir_call_cache[24], &order);
		zephir_check_call_status();
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[33], "order"), &_94$$57, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&limit);
	_95 = zephir_array_isset_key_fetch(&limit, ast, ZEPHIR_INTERNED(_zephir_interned[34], "limit"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_95) {
		ZEPHIR_CALL_METHOD_CACHED(&_96$$58, this_ptr, "getLimitClause", &_zephir_call_cache[25], &limit);
		zephir_check_call_status();
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[34], "limit"), &_96$$58, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_97 = zephir_array_isset_value_key(ast, ZEPHIR_INTERNED(_zephir_interned[35], "forUpdate"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_97) {
		zephir_array_update_key(&sqlSelect, ZEPHIR_INTERNED(_zephir_interned[35], "forUpdate"), &__$true, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (merge) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[18], "models"), 1096, &tempModels);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[19], "modelsInstances"), 1095, &tempModelsInstances);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[20], "sqlAliases"), 1097, &tempSqlAliases);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[21], "sqlAliasesModels"), 1098, &tempSqlAliasesModels);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[22], "sqlModelsAliases"), 1099, &tempSqlModelsAliases);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[23], "sqlAliasesModelsInstances"), 1100, &tempSqlAliasesModelsInstances);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_property_incdec(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "nestingLevel"), 1101, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&sqlSelect);
}

/**
 * Analyzes an UPDATE intermediate code and produces an array to be executed
 * later
 *
 * @phpstan-return mvc_query_ir
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, prepareUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[50];
	zval _24$$16;
	zephir_foreach_cursor _11, _20;
	HashPosition _9, _18;
	zend_bool notQuoting = 0, _1, _3, _5, _7, _15, _16, _28, _31, _14$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$null, ast, update, tables, values, modelsInstances, models, sqlTables, sqlAliases, sqlAliasesModels, sqlModelsAliases, sqlAliasesModelsInstances, updateTables, completeSource, sqlModels, manager, table, qualifiedName, modelName, model, source, schema, alias, joins, sqlJoins, sqlFields, sqlValues, updateValues, updateValue, exprColumn, sqlUpdate, where, limit, _0, _8, *_10, _17, *_19, _2$$3, _4$$4, _6$$5, _12$$9, _13$$10, _21$$16, _22$$16, _23$$16, _25$$16, _26$$16, _27$$16, _29$$18, _30$$18, _32$$19;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&ast);
	ZVAL_UNDEF(&update);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&modelsInstances);
	ZVAL_UNDEF(&models);
	ZVAL_UNDEF(&sqlTables);
	ZVAL_UNDEF(&sqlAliases);
	ZVAL_UNDEF(&sqlAliasesModels);
	ZVAL_UNDEF(&sqlModelsAliases);
	ZVAL_UNDEF(&sqlAliasesModelsInstances);
	ZVAL_UNDEF(&updateTables);
	ZVAL_UNDEF(&completeSource);
	ZVAL_UNDEF(&sqlModels);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&qualifiedName);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&joins);
	ZVAL_UNDEF(&sqlJoins);
	ZVAL_UNDEF(&sqlFields);
	ZVAL_UNDEF(&sqlValues);
	ZVAL_UNDEF(&updateValues);
	ZVAL_UNDEF(&updateValue);
	ZVAL_UNDEF(&exprColumn);
	ZVAL_UNDEF(&sqlUpdate);
	ZVAL_UNDEF(&where);
	ZVAL_UNDEF(&limit);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_13$$10);
	ZVAL_UNDEF(&_21$$16);
	ZVAL_UNDEF(&_22$$16);
	ZVAL_UNDEF(&_23$$16);
	ZVAL_UNDEF(&_25$$16);
	ZVAL_UNDEF(&_26$$16);
	ZVAL_UNDEF(&_27$$16);
	ZVAL_UNDEF(&_29$$18);
	ZVAL_UNDEF(&_30$$18);
	ZVAL_UNDEF(&_32$$19);
	ZVAL_UNDEF(&_24$$16);
	ZEND_TLS zend_string *_zephir_interned[22];
	ZEND_TLS zephir_method_cache _zephir_call_cache[11];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 50, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "ast"), 1088, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&ast, &_0);
	zephir_memory_observe(&update);
	_1 = zephir_array_isset_key_fetch(&update, &ast, ZEPHIR_INTERNED(_zephir_interned[1], "update"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_model_query_exceptions_corruptedupdateast_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Mvc/Model/Query.zep", 4454);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&tables);
	_3 = zephir_array_isset_key_fetch(&tables, &update, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_3))) {
		ZEPHIR_INIT_VAR(&_4$$4);
		object_init_ex(&_4$$4, phalcon_mvc_model_query_exceptions_corruptedupdateast_ce);
		zephir_constructor_start(&_4$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[1]);
		zephir_check_call_status();
		zephir_constructor_finish(&_4$$4);
		zephir_throw_exception_debug(&_4$$4, "phalcon/Mvc/Model/Query.zep", 4458);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&values);
	_5 = zephir_array_isset_key_fetch(&values, &update, ZEPHIR_INTERNED(_zephir_interned[3], "values"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_5))) {
		ZEPHIR_INIT_VAR(&_6$$5);
		object_init_ex(&_6$$5, phalcon_mvc_model_query_exceptions_corruptedupdateast_ce);
		zephir_constructor_start(&_6$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$5, "__construct", &_zephir_call_cache[2]);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$5);
		zephir_throw_exception_debug(&_6$$5, "phalcon/Mvc/Model/Query.zep", 4462);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&models);
	array_init(&models);
	ZEPHIR_INIT_VAR(&modelsInstances);
	array_init(&modelsInstances);
	ZEPHIR_INIT_VAR(&sqlTables);
	array_init(&sqlTables);
	ZEPHIR_INIT_VAR(&sqlModels);
	array_init(&sqlModels);
	ZEPHIR_INIT_VAR(&sqlAliases);
	array_init(&sqlAliases);
	ZEPHIR_INIT_VAR(&sqlAliasesModels);
	array_init(&sqlAliasesModels);
	ZEPHIR_INIT_VAR(&sqlModelsAliases);
	array_init(&sqlModelsAliases);
	ZEPHIR_INIT_VAR(&sqlAliasesModelsInstances);
	array_init(&sqlAliasesModelsInstances);
	_7 = zephir_array_isset_value_long(&tables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_7)) {
		ZEPHIR_INIT_VAR(&updateTables);
		zephir_create_array(&updateTables, 1, 0);
		zephir_array_fast_append(&updateTables, &tables);
	} else {
		ZEPHIR_CPY_WRT(&updateTables, &tables);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_NVAR(&_8);
	_9 = zephir_foreach_init(&_8, &updateTables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_foreach_cursor_at(&_8, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_8, &_11, 0, NULL);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&table);
		ZVAL_COPY_DEREF(&table, _10);
			ZEPHIR_OBS_NVAR(&qualifiedName);
			zephir_array_fetch_key(&qualifiedName, &table, ZEPHIR_INTERNED(_zephir_interned[5], "qualifiedName"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4488);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&modelName);
			zephir_array_fetch_key(&modelName, &qualifiedName, ZEPHIR_INTERNED(_zephir_interned[6], "name"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4489);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&model, this_ptr, "loadModel", &_zephir_call_cache[3], &manager, &modelName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&source, &model, "getSource", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[5]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&completeSource);
			if (zephir_is_true(&schema)) {
				ZEPHIR_INIT_NVAR(&_12$$9);
				zephir_create_array(&_12$$9, 2, 0);
				zephir_array_fast_append(&_12$$9, &source);
				zephir_array_fast_append(&_12$$9, &schema);
				ZEPHIR_CPY_WRT(&completeSource, &_12$$9);
			} else {
				ZEPHIR_INIT_NVAR(&_13$$10);
				zephir_create_array(&_13$$10, 2, 0);
				zephir_array_fast_append(&_13$$10, &source);
				zephir_array_fast_append(&_13$$10, &__$null);
				ZEPHIR_CPY_WRT(&completeSource, &_13$$10);
			}
			ZEPHIR_OBS_NVAR(&alias);
			_14$$8 = zephir_array_isset_key_fetch(&alias, &table, ZEPHIR_INTERNED(_zephir_interned[7], "alias"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_14$$8) {
				zephir_array_update_zval(&sqlAliases, &alias, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &alias, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &modelName, &alias, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&completeSource, &alias, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4514);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&sqlTables, &completeSource, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4515);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &alias, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &alias, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_zval(&sqlAliases, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModels, &modelName, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlModelsAliases, &modelName, &modelName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&sqlAliasesModelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&sqlTables, &source, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4523);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&models, &modelName, &source, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&sqlModels, &modelName, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4527);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&modelsInstances, &modelName, &model, PH_COPY | PH_SEPARATE);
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
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "models"), 1096, &models);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[9], "modelsInstances"), 1095, &modelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[10], "sqlAliases"), 1097, &sqlAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[11], "sqlAliasesModels"), 1098, &sqlAliasesModels);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[12], "sqlModelsAliases"), 1099, &sqlModelsAliases);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[13], "sqlAliasesModelsInstances"), 1100, &sqlAliasesModelsInstances);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlJoins);
	array_init(&sqlJoins);
	zephir_memory_observe(&joins);
	_15 = zephir_array_isset_key_fetch(&joins, &update, ZEPHIR_INTERNED(_zephir_interned[14], "joins"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_15) {
		ZEPHIR_CALL_METHOD_CACHED(&sqlJoins, this_ptr, "getJoins", &_zephir_call_cache[6], &update);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&sqlFields);
	array_init(&sqlFields);
	ZEPHIR_INIT_VAR(&sqlValues);
	array_init(&sqlValues);
	_16 = zephir_array_isset_value_long(&values, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_16)) {
		ZEPHIR_INIT_VAR(&updateValues);
		zephir_create_array(&updateValues, 1, 0);
		zephir_array_fast_append(&updateValues, &values);
	} else {
		ZEPHIR_CPY_WRT(&updateValues, &values);
	}
	notQuoting = 0;
	ZEPHIR_INIT_NVAR(&_17);
	_18 = zephir_foreach_init(&_17, &updateValues, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_20 = zephir_foreach_cursor_at(&_17, _18, 0);
	while (1) {
		_19 = zephir_foreach_next(&_17, &_20, 0, NULL);
		if (!_19) {
			break;
		}
		ZEPHIR_INIT_NVAR(&updateValue);
		ZVAL_COPY_DEREF(&updateValue, _19);
			ZEPHIR_OBS_NVAR(&_22$$16);
			zephir_array_fetch_key(&_22$$16, &updateValue, ZEPHIR_INTERNED(_zephir_interned[15], "column"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4565);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (notQuoting) {
				ZVAL_BOOL(&_23$$16, 1);
			} else {
				ZVAL_BOOL(&_23$$16, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&_21$$16, this_ptr, "getExpression", &_zephir_call_cache[7], &_22$$16, &_23$$16);
			zephir_check_call_status();
			zephir_array_append(&sqlFields, &_21$$16, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4565);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_OBS_NVAR(&exprColumn);
			zephir_array_fetch_key(&exprColumn, &updateValue, ZEPHIR_INTERNED(_zephir_interned[16], "expr"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4566);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_NVAR(&_24$$16);
			zephir_create_array(&_24$$16, 2, 0);
			ZEPHIR_OBS_NVAR(&_25$$16);
			zephir_array_fetch_key(&_25$$16, &exprColumn, ZEPHIR_INTERNED(_zephir_interned[17], "type"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4568);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_24$$16, ZEPHIR_INTERNED(_zephir_interned[17], "type"), &_25$$16, PH_COPY | PH_SEPARATE);
			if (notQuoting) {
				ZVAL_BOOL(&_27$$16, 1);
			} else {
				ZVAL_BOOL(&_27$$16, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&_26$$16, this_ptr, "getExpression", &_zephir_call_cache[8], &exprColumn, &_27$$16);
			zephir_check_call_status();
			zephir_array_update_key(&_24$$16, ZEPHIR_INTERNED(_zephir_interned[18], "value"), &_26$$16, PH_COPY | PH_SEPARATE);
			zephir_array_append(&sqlValues, &_24$$16, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4570);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
	}
	ZEPHIR_INIT_NVAR(&_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&sqlUpdate);
	zephir_create_array(&sqlUpdate, 4, 0);
	zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[2], "tables"), &sqlTables, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[8], "models"), &sqlModels, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[19], "fields"), &sqlFields, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[3], "values"), &sqlValues, PH_COPY | PH_SEPARATE);
	if (!(ZEPHIR_IS_EMPTY(&sqlJoins))) {
		zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[14], "joins"), &sqlJoins, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&where);
	_28 = zephir_array_isset_key_fetch(&where, &ast, ZEPHIR_INTERNED(_zephir_interned[20], "where"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_28) {
		ZVAL_BOOL(&_30$$18, 1);
		ZEPHIR_CALL_METHOD_CACHED(&_29$$18, this_ptr, "getExpression", &_zephir_call_cache[9], &where, &_30$$18);
		zephir_check_call_status();
		zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[20], "where"), &_29$$18, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_memory_observe(&limit);
	_31 = zephir_array_isset_key_fetch(&limit, &ast, ZEPHIR_INTERNED(_zephir_interned[21], "limit"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_31) {
		ZEPHIR_CALL_METHOD_CACHED(&_32$$19, this_ptr, "getLimitClause", &_zephir_call_cache[10], &limit);
		zephir_check_call_status();
		zephir_array_update_key(&sqlUpdate, ZEPHIR_INTERNED(_zephir_interned[21], "limit"), &_32$$19, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&sqlUpdate);
}

/**
 * Returns the names of the parameters in an expression
 *
 * @phpstan-param array<array-key, mixed> $expression
 * @phpstan-return list<string>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, getPlaceholderNames)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _6;
	HashPosition _4;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *expression_param = NULL, part, type, _3, *_5, _1$$4, _2$$4, _7$$6, _8$$6;
	zval expression, names;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&names);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 0, &expression_param);
	zephir_get_arrval(&expression, expression_param);
	zephir_memory_observe(&type);
	_0 = zephir_array_isset_key_fetch(&type, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		if (ZEPHIR_IS_STRING_IDENTICAL(&type, "placeholder")) {
			zephir_create_array(return_value, 1, 0);
			zephir_memory_observe(&_1$$4);
			zephir_array_fetch_key(&_1$$4, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4608);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_2$$4);
			zephir_substr(&_2$$4, &_1$$4, 1 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
			zephir_array_fast_append(return_value, &_2$$4);
			RETURN_MM();
		}
	}
	ZEPHIR_INIT_VAR(&names);
	array_init(&names);
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &expression, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, NULL);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&part);
		ZVAL_COPY_DEREF(&part, _5);
			if (Z_TYPE_P(&part) == IS_ARRAY) {
				ZEPHIR_INIT_NVAR(&_7$$6);
				ZEPHIR_CALL_METHOD_CACHED(&_8$$6, this_ptr, "getPlaceholderNames", &_zephir_call_cache[0], &part);
				zephir_check_call_status();
				zephir_fast_array_merge(&_7$$6, &names, &_8$$6);
				if (UNEXPECTED(Z_TYPE_P(&_7$$6) != IS_ARRAY)) {
					zephir_throw_variable_type_error(&_7$$6, "names", "array");
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CPY_WRT(&names, &_7$$6);
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&names);
}

/**
 * Checks if each model of a cached statement still has the same schema and
 * source. The key of the cache is the PHQL, and a model can change them at
 * any time. They are at many places in a prepared statement, so a different
 * one means that the statement must be prepared again.
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, hasSameSources)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zephir_foreach_cursor _6;
	HashPosition _3;
	zend_bool _1, _8$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval cacheKey_zv, manager, model, modelName, schema, source, sources, table, _0, _2, *_4, _5, _7$$5, _9$$5;
	zend_string *cacheKey = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&cacheKey_zv);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&sources);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_9$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_static_property_cache _zephir_sprop_cache[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(cacheKey)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_memory_observe(&cacheKey_zv);
	ZVAL_STR_COPY(&cacheKey_zv, cacheKey);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "manager"), 1090, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	if (Z_TYPE_P(&manager) != IS_OBJECT) {
		RETURN_MM_BOOL(1);
	}
	zephir_memory_observe(&sources);
	zephir_read_static_property_cached(&_0, phalcon_mvc_model_query_ce, phalcon_mvc_model_query_ce, SL("internalPhqlSources"), &_zephir_sprop_cache[0], PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_fetch(&sources, &_0, &cacheKey_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		RETURN_MM_BOOL(1);
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &sources, 0);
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
		ZEPHIR_INIT_NVAR(&source);
		ZVAL_COPY_DEREF(&source, _4);
		ZEPHIR_INIT_NVAR(&modelName);
		ZVAL_COPY_VALUE(&modelName, &_5);
			ZEPHIR_CALL_METHOD_CACHED(&model, &manager, "load", &_zephir_call_cache[0], &modelName);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&schema, &model, "getSchema", &_zephir_call_cache[1]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&table, &model, "getSource", &_zephir_call_cache[2]);
			zephir_check_call_status();
			ZEPHIR_OBS_NVAR(&_7$$5);
			zephir_array_fetch_long(&_7$$5, &source, 0, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4648);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$5 = !ZEPHIR_IS_IDENTICAL(&_7$$5, &schema);
			if (!(_8$$5)) {
				ZEPHIR_OBS_NVAR(&_9$$5);
				zephir_array_fetch_long(&_9$$5, &source, 1, PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4648);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_8$$5 = !ZEPHIR_IS_IDENTICAL(&_9$$5, &table);
			}
			if (_8$$5) {
				RETURN_MM_BOOL(0);
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Loads a model of the statement and keeps its schema and source for the
 * cache
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, loadModel)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *modelName = NULL;
	zval *manager, manager_sub, modelName_zv, model, _1;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager_sub);
	ZVAL_UNDEF(&modelName_zv);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(manager, phalcon_mvc_model_managerinterface_ce)
		Z_PARAM_STR(modelName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	manager = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&modelName_zv);
	ZVAL_STR_COPY(&modelName_zv, modelName);
	ZEPHIR_CALL_METHOD_CACHED(&model, manager, "load", &_zephir_call_cache[0], &modelName_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_0);
	zephir_create_array(&_0, 2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, &model, "getSchema", &_zephir_call_cache[1]);
	zephir_check_call_status();
	zephir_array_fast_append(&_0, &_1);
	ZEPHIR_CALL_METHOD_CACHED(&_1, &model, "getSource", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_array_fast_append(&_0, &_1);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsSources"), 1089, &modelName_zv, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&model);
}

/**
 * Replaces each parameter in an expression with its escaped value. This
 * occurs before the dialect writes the SQL, so a value is never searched
 * for the name of a parameter. The value of `LIMIT` and `OFFSET` is an
 * integer, also if the parameter is text.
 *
 * @throws BindParameterNotInPlaceholders
 *
 * @phpstan-param array<array-key, mixed> $expression
 * @phpstan-param mvc_model_bind_params $bindParams
 * @phpstan-return array<array-key, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model_Query, replacePlaceholders)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[27];
	zval _11$$9, _13$$9, _14$$10, _16$$11;
	zephir_foreach_cursor _22, _8$$4;
	HashPosition _19, _6$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool isLimit = 0, _0, _2$$4, _9$$7, _24$$13;
	zval expression, bindParams, literals, result;
	zval *connection, connection_sub, *expression_param = NULL, *bindParams_param = NULL, *isLimit_param = NULL, item, key, name, part, type, values, _18, *_20, _21, _1$$4, _5$$4, *_7$$4, _17$$4, _3$$5, _4$$6, _10$$8, _12$$9, _15$$11, _23$$13, _25$$13;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&part);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_17$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_23$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&expression);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&literals);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_16$$11);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(expression, expression_param)
		ZEPHIR_Z_PARAM_ARRAY(bindParams, bindParams_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_BOOL(isLimit)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 27, __func__);
	zephir_fetch_params(1, 3, 1, &connection, &expression_param, &bindParams_param, &isLimit_param);
	zephir_get_arrval(&expression, expression_param);
	zephir_get_arrval(&bindParams, bindParams_param);
	zephir_memory_observe(&type);
	_0 = zephir_array_isset_key_fetch(&type, &expression, ZEPHIR_INTERNED(_zephir_interned[0], "type"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		if (ZEPHIR_IS_STRING_IDENTICAL(&type, "placeholder")) {
			zephir_memory_observe(&_1$$4);
			zephir_array_fetch_key(&_1$$4, &expression, ZEPHIR_INTERNED(_zephir_interned[1], "value"), PH_NOISY, "phalcon/Mvc/Model/Query.zep", 4694);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&name);
			zephir_substr(&name, &_1$$4, 1 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
			zephir_memory_observe(&values);
			_2$$4 = zephir_array_isset_fetch(&values, &bindParams, &name, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_2$$4))) {
				ZEPHIR_INIT_VAR(&_3$$5);
				object_init_ex(&_3$$5, phalcon_mvc_model_query_exceptions_bindparameternotinplaceholders_ce);
				zephir_constructor_start(&_3$$5);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[0], &name);
				zephir_check_call_status();
				zephir_constructor_finish(&_3$$5);
				zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model/Query.zep", 4697);
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&values) != IS_ARRAY) {
				ZEPHIR_INIT_VAR(&_4$$6);
				zephir_create_array(&_4$$6, 1, 0);
				zephir_array_fast_append(&_4$$6, &values);
				ZEPHIR_CPY_WRT(&values, &_4$$6);
			}
			ZEPHIR_INIT_VAR(&literals);
			array_init(&literals);
			ZEPHIR_INIT_NVAR(&_5$$4);
			_6$$4 = zephir_foreach_init(&_5$$4, &values, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_8$$4 = zephir_foreach_cursor_at(&_5$$4, _6$$4, 0);
			while (1) {
				_7$$4 = zephir_foreach_next(&_5$$4, &_8$$4, 0, NULL);
				if (!_7$$4) {
					break;
				}
				ZEPHIR_INIT_NVAR(&item);
				ZVAL_COPY_DEREF(&item, _7$$4);
					if (Z_TYPE_P(&item) == IS_NULL) {
						ZEPHIR_INIT_NVAR(&_10$$8);
						ZVAL_STRING(&_10$$8, "NULL");
						zephir_array_append(&literals, &_10$$8, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4708);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else if (isLimit) {
						zephir_cast_to_string(&_11$$9, &item);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_12$$9);
						ZVAL_LONG(&_12$$9, zephir_get_intval(&_11$$9));
						zephir_cast_to_string(&_13$$9, &_12$$9);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&literals, &_13$$9, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4710);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						_9$$7 = Z_TYPE_P(&item) == IS_LONG;
						if (!(_9$$7)) {
							_9$$7 = Z_TYPE_P(&item) == IS_DOUBLE;
						}
						if (_9$$7) {
							zephir_cast_to_string(&_14$$10, &item);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&literals, &_14$$10, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4712);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							ZEPHIR_RESOLVE_METHOD_CACHED(connection, "escapeString", &_zephir_call_cache[1]);
							zephir_check_call_status();
							zephir_cast_to_string(&_16$$11, &item);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CALL_METHOD_CACHED(&_15$$11, connection, "escapeString", &_zephir_call_cache[1], &_16$$11);
							zephir_check_call_status();
							zephir_array_append(&literals, &_15$$11, PH_SEPARATE, "phalcon/Mvc/Model/Query.zep", 4714);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_5$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_create_array(return_value, 2, 0);
			zephir_array_add_key_stringl(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "type"), SL("literal"));
			ZEPHIR_INIT_VAR(&_17$$4);
			zephir_fast_join_str(&_17$$4, SL(", "), &literals);
			zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "value"), &_17$$4, PH_COPY | PH_SEPARATE);
			RETURN_MM();
		}
	}
	ZEPHIR_INIT_VAR(&result);
	array_init(&result);
	ZEPHIR_INIT_NVAR(&_18);
	_19 = zephir_foreach_init(&_18, &expression, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_22 = zephir_foreach_cursor_at(&_18, _19, 0);
	while (1) {
		_20 = zephir_foreach_next(&_18, &_22, 0, &_21);
		if (!_20) {
			break;
		}
		ZEPHIR_INIT_NVAR(&part);
		ZVAL_COPY_DEREF(&part, _20);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_21);
			if (Z_TYPE_P(&part) == IS_ARRAY) {
				_24$$13 = ZEPHIR_IS_STRING_IDENTICAL(&key, "number");
				if (!(_24$$13)) {
					_24$$13 = ZEPHIR_IS_STRING_IDENTICAL(&key, "offset");
				}
				ZVAL_BOOL(&_25$$13, _24$$13);
				ZEPHIR_CALL_METHOD_CACHED(&_23$$13, this_ptr, "replacePlaceholders", &_zephir_call_cache[2], connection, &part, &bindParams, &_25$$13);
				zephir_check_call_status();
				zephir_array_update_zval(&result, &key, &_23$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_update_zval(&result, &key, &part, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_18);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&result);
}

