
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
#include "ext/json/php_json.h"
#include "kernel/operators.h"
#include "kernel/fcall.h"
#include "kernel/exception.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/string.h"
#include "kernel/array.h"
#include "kernel/concat.h"
#include "kernel/iterator.h"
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
 * Phalcon\Mvc\Model connects business objects and database tables to create a
 * persistable domain model where logic and data are presented in one wrapping.
 * It‘s an implementation of the object-relational mapping (ORM).
 *
 * A model represents the information (data) of the application and the rules to
 * manipulate that data. Models are primarily used for managing the rules of
 * interaction with a corresponding database table. In most cases, each table in
 * your database will correspond to one model in your application. The bulk of
 * your application's business logic will be concentrated in the models.
 *
 * Phalcon\Mvc\Model is the first ORM written in Zephir/C languages for PHP,
 * giving to developers high performance when interacting with databases while
 * is also easy to use.
 *
 * ```php
 * $invoice = new Invoices();
 *
 * $invoice->inv_status_flag = "mechanical";
 * $invoice->inv_title = "Test Invoice";
 * $invoice->inv_total = 1952;
 *
 * if ($invoice->save() === false) {
 *     echo "Umh, We can store invoices: ";
 *
 *     $messages = $invoice->getMessages();
 *
 *     foreach ($messages as $message) {
 *         echo $message;
 *     }
 * } else {
 *     echo "Great, a new invoice was saved successfully!";
 * }
 * ```
 *
 * Magic property and method resolution:
 *
 * `__get($property)` resolves in order: a relation alias (returning unsaved
 * `dirtyRelated` records first, then a non-reusable single related model held
 * in the `related` cache - resultsets and reusable relations are never served
 * from that cache - otherwise the freshly fetched related records); then a
 * `get<Property>()` getter when one exists; otherwise it raises an
 * "undefined property" notice and returns null.
 *
 * `__call()` / `__callStatic($method, $arguments)` resolve the `findBy<Field>`,
 * `findFirstBy<Field>`, and `countBy<Field>` magic finders through
 * `invokeFinder()`. The instance `__call()` additionally tries relation getters
 * and a behavior/listener `missingMethod()` hook. An unresolved method throws
 * `Phalcon\Mvc\Model\Exceptions\MethodNotFound`.
 *
 * @template T of static
 *
 * @phpstan-import-type mvc_model_attributes from MvcTypes
 * @phpstan-import-type mvc_model_bind_params from MvcTypes
 * @phpstan-import-type mvc_model_bind_types from MvcTypes
 * @phpstan-import-type mvc_model_cache_options from MvcTypes
 * @phpstan-import-type mvc_model_data from MvcTypes
 * @phpstan-import-type mvc_model_foreign_key from MvcTypes
 * @phpstan-import-type mvc_model_messages from MvcTypes
 * @phpstan-import-type mvc_model_parameters from MvcTypes
 * @phpstan-import-type mvc_model_related from MvcTypes
 * @phpstan-import-type mvc_model_serialized from MvcTypes
 * @phpstan-import-type mvc_model_snapshot from MvcTypes
 * @phpstan-import-type mvc_model_sync_related from MvcTypes
 * @phpstan-import-type mvc_metadata_column_map from MvcTypes
 * @phpstan-import-type mvc_hydration_column_map from MvcTypes
 * @phpstan-import-type mvc_relation_fields from MvcTypes
 * @phpstan-import-type mvc_relation_options from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Mvc, Model, phalcon, mvc_model, phalcon_di_abstractinjectionaware_ce, phalcon_mvc_model_method_entry, ZEND_ACC_EXPLICIT_ABSTRACT_CLASS);

	/**
	 * @phpstan-var mvc_model_related
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("dirtyRelated"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("dirtyState"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @phpstan-var mvc_model_messages
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("errorMessages"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("modelsManager"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\Model\\ManagerInterface"));
	}

	{
		zval _zc0;
		ZVAL_NULL(&_zc0);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("modelsMetaData"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_NULL, SL("Phalcon\\Mvc\\Model\\MetaDataInterface"));
	}

	/**
	 * @phpstan-var mvc_model_snapshot
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("oldSnapshot"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_LONG(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("operationMade"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_LONG, NULL, 0);
	}

	/**
	 * @phpstan-var array<string, mixed>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("rawValues"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @phpstan-var mvc_model_related
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("related"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	{
		zval _zc0;
		ZVAL_BOOL(&_zc0, 0);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("skipped"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_BOOL, NULL, 0);
	}

	/**
	 * @phpstan-var mvc_model_snapshot
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("snapshot"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * Per-save many-to-many sync overrides, keyed by lowercased relation
	 * alias (or "*" wildcard) => bool. Cleared after each save().
	 *
	 * @phpstan-var mvc_model_sync_related
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("syncRelated"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @var TransactionInterface|null
	 */
	zend_declare_property_null(phalcon_mvc_model_ce, SL("transaction"), ZEND_ACC_PROTECTED);
	/**
	 * @var string|null
	 */
	zend_declare_property_null(phalcon_mvc_model_ce, SL("uniqueKey"), ZEND_ACC_PROTECTED);
	/**
	 * @var array
	 *
	 * @phpstan-var mvc_model_bind_params
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_property_array(phalcon_mvc_model_ce, SL("uniqueParams"), &_zc0, ZEND_ACC_PROTECTED);
	}

	/**
	 * @phpstan-var mvc_model_bind_types
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_mvc_model_ce, SL("uniqueTypes"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("DIRTY_STATE_DETACHED"), 2);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("DIRTY_STATE_PERSISTENT"), 0);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("DIRTY_STATE_TRANSIENT"), 1);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("OP_CREATE"), 1);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("OP_DELETE"), 3);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("OP_NONE"), 0);

	/**
	 * @var int
	 */
	zephir_declare_class_constant_long(phalcon_mvc_model_ce, SL("OP_UPDATE"), 2);

	/**
	 * @var string
	 */
	zephir_declare_class_constant_string(phalcon_mvc_model_ce, SL("TRANSACTION_INDEX"), "transaction");

	zend_class_implements(phalcon_mvc_model_ce, 1, phalcon_mvc_entityinterface_ce);
	zend_class_implements(phalcon_mvc_model_ce, 1, phalcon_mvc_modelinterface_ce);
	zend_class_implements(phalcon_mvc_model_ce, 1, phalcon_mvc_model_resultinterface_ce);
	zend_class_implements(phalcon_mvc_model_ce, 1, php_json_serializable_ce);
	return SUCCESS;
}

/**
 * Phalcon\Mvc\Model constructor
 */
PHP_METHOD(Phalcon_Mvc_Model, __construct)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data = NULL, data_sub, *container = NULL, container_sub, *modelsManager = NULL, modelsManager_sub, __$null, _0$$4, _1$$4, _2$$5, _3$$5, _4$$6, _5$$6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data_sub);
	ZVAL_UNDEF(&container_sub);
	ZVAL_UNDEF(&modelsManager_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_5$$6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(data)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(container, phalcon_di_diinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(modelsManager, phalcon_mvc_model_managerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 0, 3, &data, &container, &modelsManager);
	if (!data) {
		data = &data_sub;
		data = &__$null;
	}
	if (!container) {
		container = &container_sub;
		ZEPHIR_CPY_WRT(container, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(container);
	}
	if (!modelsManager) {
		modelsManager = &modelsManager_sub;
		ZEPHIR_CPY_WRT(modelsManager, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(modelsManager);
	}
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_CALL_CE_STATIC_CACHED(container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
		zephir_check_call_status();
	}
	if (Z_TYPE_P(container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_0$$4);
		object_init_ex(&_0$$4, phalcon_mvc_model_exceptions_modelormservicesunavailable_ce);
		zephir_constructor_start(&_0$$4);
		ZEPHIR_INIT_VAR(&_1$$4);
		zephir_get_class(&_1$$4, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$4, "__construct", &_zephir_call_cache[1], &_1$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$4);
		zephir_throw_exception_debug(&_0$$4, "phalcon/Mvc/Model.zep", 277);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "container"), 1019, container);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(modelsManager) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_3$$5);
		ZVAL_STRING(&_3$$5, "modelsManager");
		ZEPHIR_CALL_METHOD_CACHED(&_2$$5, container, "getShared", &_zephir_call_cache[2], &_3$$5);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(modelsManager, &_2$$5);
		if (Z_TYPE_P(modelsManager) == IS_NULL) {
			ZEPHIR_INIT_VAR(&_4$$6);
			object_init_ex(&_4$$6, phalcon_mvc_model_exceptions_invalidmodelsmanagerservice_ce);
			zephir_constructor_start(&_4$$6);
			ZEPHIR_INIT_VAR(&_5$$6);
			zephir_get_class(&_5$$6, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$6, "__construct", &_zephir_call_cache[3], &_5$$6);
			zephir_check_call_status();
			zephir_constructor_finish(&_4$$6);
			zephir_throw_exception_debug(&_4$$6, "phalcon/Mvc/Model.zep", 288);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsManager"), 1020, modelsManager);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, modelsManager, "initialize", &_zephir_call_cache[4], this_ptr);
	zephir_check_call_status();
	if ((zephir_method_exists_ex(this_ptr, ZEND_STRL("onconstruct")) == SUCCESS)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "onConstruct", &_zephir_call_cache[5], data);
		zephir_check_call_status();
	}
	if (Z_TYPE_P(data) == IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[6], data);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Handles method calls when a method is not implemented
 *
 * @return mixed
 * @throws \Phalcon\Mvc\Model\Exception If the method does not exist
 *
 * @phpstan-param list<mixed> $arguments
 */
PHP_METHOD(Phalcon_Mvc_Model, __call)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments;
	zval method_zv, *arguments_param = NULL, modelName, status, records, _0, _1;
	zend_string *method = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&method_zv);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&status);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&arguments);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(method)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	arguments_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&method_zv);
	ZVAL_STR_COPY(&method_zv, method);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_CALL_SELF_CACHED(&records, "invokeFinder", &_zephir_call_cache[0], &method_zv, &arguments);
	zephir_check_call_status();
	if (!ZEPHIR_IS_FALSE_IDENTICAL(&records)) {
		RETURN_CCTOR(&records);
	}
	ZEPHIR_INIT_VAR(&modelName);
	zephir_get_class(&modelName, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&records, this_ptr, "getRelatedRecords", &_zephir_call_cache[1], &modelName, &method_zv, &arguments);
	zephir_check_call_status();
	if (!ZEPHIR_IS_FALSE_IDENTICAL(&records)) {
		RETURN_CCTOR(&records);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&status, &_0, "missingMethod", &_zephir_call_cache[2], this_ptr, &method_zv, &arguments);
	zephir_check_call_status();
	if (Z_TYPE_P(&status) != IS_NULL) {
		RETURN_CCTOR(&status);
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, phalcon_mvc_model_exceptions_methodnotfound_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[3], &method_zv, &modelName);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	zephir_throw_exception_debug(&_1, "phalcon/Mvc/Model.zep", 357);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Handles method calls when a static method is not implemented
 *
 * @return mixed
 * @throws \Phalcon\Mvc\Model\Exception If the method does not exist
 *
 * @phpstan-param list<mixed> $arguments
 * @phpstan-return int|ResultsetInterface|Row|static|null
 */
PHP_METHOD(Phalcon_Mvc_Model, __callStatic)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments;
	zval method_zv, *arguments_param = NULL, modelName, records, _0;
	zend_string *method = NULL;

	ZVAL_UNDEF(&method_zv);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&records);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&arguments);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(method)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	arguments_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&method_zv);
	ZVAL_STR_COPY(&method_zv, method);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_CALL_SELF_CACHED(&records, "invokeFinder", &_zephir_call_cache[0], &method_zv, &arguments);
	zephir_check_call_status();
	if (!ZEPHIR_IS_FALSE_IDENTICAL(&records)) {
		RETURN_CCTOR(&records);
	}
	ZEPHIR_INIT_VAR(&modelName);
	zephir_get_called_class(&modelName);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_mvc_model_exceptions_methodnotfound_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[1], &method_zv, &modelName);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	zephir_throw_exception_debug(&_0, "phalcon/Mvc/Model.zep", 384);
	ZEPHIR_MM_RESTORE();
	return;
}

/**
 * Magic method to get related records using the relation alias as a
 * property
 *
 * @return mixed
 */
PHP_METHOD(Phalcon_Mvc_Model, __get)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zend_bool _2$$3, _6$$3, _7$$3, _9$$3, _12$$3;
	zval method;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval property_zv, modelName, manager, lowerProperty, relation, _0, _17, _18, _19, _1$$3, _5$$3, _8$$3, _10$$3, _11$$3, _13$$3, _14$$3, _3$$4, _4$$4, _15$$5, _16$$5;
	zend_string *property = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&property_zv);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&lowerProperty);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&_16$$5);
	ZVAL_UNDEF(&method);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(property)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);
	zephir_memory_observe(&property_zv);
	ZVAL_STR_COPY(&property_zv, property);
	ZEPHIR_INIT_VAR(&modelName);
	zephir_get_class(&modelName, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&lowerProperty);
	zephir_fast_strtolower(&lowerProperty, &property_zv);
	ZEPHIR_CALL_METHOD_CACHED(&_0, &manager, "getRelationByAlias", &_zephir_call_cache[1], &modelName, &lowerProperty);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&relation, &_0);
	if (Z_TYPE_P(&relation) == IS_OBJECT) {
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyRelated"), 1021, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_2$$3 = zephir_array_isset_value(&_1$$3, &lowerProperty);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_2$$3) {
			zephir_read_property_cached(&_3$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyRelated"), 1021, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_4$$4);
			zephir_array_fetch(&_4$$4, &_3$$4, &lowerProperty, PH_NOISY, "phalcon/Mvc/Model.zep", 415);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_CCTOR(&_4$$4);
		}
		zephir_read_property_cached(&_5$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_6$$3 = zephir_array_isset_value(&_5$$3, &lowerProperty);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7$$3 = _6$$3;
		if (_7$$3) {
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, &relation, "isReusable", &_zephir_call_cache[2]);
			zephir_check_call_status();
			_7$$3 = !zephir_is_true(&_8$$3);
		}
		_9$$3 = _7$$3;
		if (_9$$3) {
			zephir_read_property_cached(&_10$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_11$$3);
			zephir_array_fetch(&_11$$3, &_10$$3, &lowerProperty, PH_NOISY, "phalcon/Mvc/Model.zep", 426);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_9$$3 = Z_TYPE_P(&_11$$3) == IS_OBJECT;
		}
		_12$$3 = _9$$3;
		if (_12$$3) {
			zephir_read_property_cached(&_13$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_14$$3);
			zephir_array_fetch(&_14$$3, &_13$$3, &lowerProperty, PH_NOISY, "phalcon/Mvc/Model.zep", 427);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_12$$3 = (zephir_instance_of_ev(&_14$$3, phalcon_mvc_modelinterface_ce));
		}
		if (_12$$3) {
			zephir_read_property_cached(&_15$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_16$$5);
			zephir_array_fetch(&_16$$5, &_15$$5, &lowerProperty, PH_NOISY, "phalcon/Mvc/Model.zep", 428);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_CCTOR(&_16$$5);
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getRelated", &_zephir_call_cache[3], &lowerProperty);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_17);
	zephir_camelize(&_17, &property_zv, NULL );
	ZEPHIR_INIT_VAR(&_18);
	ZEPHIR_CONCAT_SV(&_18, "get", &_17);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_get_strval(&method, &_18);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if ((zephir_method_exists(this_ptr, &method)  == SUCCESS)) {
		ZEPHIR_RETURN_CALL_METHOD_ZVAL(this_ptr, &method, NULL, 0);
		zephir_check_call_status();
		RETURN_MM();
	}
	ZEPHIR_INIT_VAR(&_19);
	ZEPHIR_CONCAT_SVSV(&_19, "Access to undefined property ", &modelName, "::", &property_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_FUNCTION(NULL, "trigger_error", NULL, 7, &_19);
	zephir_check_call_status();
	RETURN_MM_NULL();
}

/**
 * Magic method to check if a property is a valid relation
 */
PHP_METHOD(Phalcon_Mvc_Model, __isset)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval property_zv, manager, method, modelName, relation, result, _0, _1$$4;
	zend_string *property = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&property_zv);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(property)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	zephir_memory_observe(&property_zv);
	ZVAL_STR_COPY(&property_zv, property);
	ZEPHIR_INIT_VAR(&modelName);
	zephir_get_class(&modelName, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getModelsManager", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, &manager, "getRelationByAlias", &_zephir_call_cache[1], &modelName, &property_zv);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&relation, &_0);
	if (Z_TYPE_P(&relation) == IS_OBJECT) {
		ZEPHIR_INIT_VAR(&result);
		ZVAL_BOOL(&result, 1);
	} else {
		ZEPHIR_INIT_VAR(&_1$$4);
		zephir_camelize(&_1$$4, &property_zv, NULL );
		ZEPHIR_INIT_VAR(&method);
		ZEPHIR_CONCAT_SV(&method, "get", &_1$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&result);
		ZVAL_BOOL(&result, (zephir_method_exists(this_ptr, &method)  == SUCCESS));
	}
	RETURN_CCTOR(&result);
}

/**
 * Serializes a model
 *
 * @phpstan-return mvc_model_serialized
 */
PHP_METHOD(Phalcon_Mvc_Model, __serialize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zend_bool _3, _4, _5;
	zval attributes, manager, dirtyState, snapshot, _0, _1, _2, _6$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&dirtyState);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6$$3);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);

	ZEPHIR_INIT_VAR(&snapshot);
	ZVAL_NULL(&snapshot);
	ZVAL_NULL(&_0);
	ZVAL_BOOL(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&attributes, this_ptr, "toArray", &_zephir_call_cache[0], &_0, &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&dirtyState, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "getModelsManager", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &manager, "isKeepingSnapshots", &_zephir_call_cache[2], this_ptr);
	zephir_check_call_status();
	_3 = zephir_is_true(&_2);
	if (_3) {
		zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3 = Z_TYPE_P(&_0) != IS_NULL;
	}
	_4 = _3;
	if (_4) {
		zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5 = !ZEPHIR_IS_EQUAL(&attributes, &_1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = _5;
	}
	if (_4) {
		zephir_read_property_cached(&_6$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&snapshot, &_6$$3);
	}
	zephir_create_array(return_value, 3, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "attributes"), &attributes, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), &snapshot, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), &dirtyState, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * Magic method to assign values to the the model
 *
 * @param mixed value
 */
PHP_METHOD(Phalcon_Mvc_Model, __set)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[27];
	zephir_foreach_cursor _12$$10;
	HashPosition _10$$10;
	zend_bool _0, _4$$4, _13$$10;
	zval related;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval property_zv, *value, value_sub, __$null, lowerProperty, modelName, manager, relation, referencedModel, item, dirtyState, _18, _19, _1$$3, _2$$4, _3$$4, _5$$6, _6$$7, _7$$8, _8$$9, _9$$10, *_11$$10, _14$$10, _15$$14, _16$$16, _17$$17, _20$$19, _21$$20, _22$$20;
	zend_string *property = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&property_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&lowerProperty);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&referencedModel);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&dirtyState);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$6);
	ZVAL_UNDEF(&_6$$7);
	ZVAL_UNDEF(&_7$$8);
	ZVAL_UNDEF(&_8$$9);
	ZVAL_UNDEF(&_9$$10);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_15$$14);
	ZVAL_UNDEF(&_16$$16);
	ZVAL_UNDEF(&_17$$17);
	ZVAL_UNDEF(&_20$$19);
	ZVAL_UNDEF(&_21$$20);
	ZVAL_UNDEF(&_22$$20);
	ZVAL_UNDEF(&related);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[17];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(property)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 27, __func__);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&property_zv);
	ZVAL_STR_COPY(&property_zv, property);
	_0 = Z_TYPE_P(value) == IS_OBJECT;
	if (_0) {
		_0 = zephir_instance_of_ev(value, phalcon_mvc_modelinterface_ce);
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&lowerProperty);
		zephir_fast_strtolower(&lowerProperty, &property_zv);
		ZEPHIR_INIT_VAR(&modelName);
		zephir_get_class(&modelName, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &manager, "getRelationByAlias", &_zephir_call_cache[1], &modelName, &lowerProperty);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&relation, &_1$$3);
		if (Z_TYPE_P(&relation) == IS_OBJECT) {
			zephir_read_property_cached(&_2$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CPY_WRT(&dirtyState, &_2$$4);
			ZEPHIR_CALL_METHOD_CACHED(&_3$$4, value, "getDirtyState", &_zephir_call_cache[2]);
			zephir_check_call_status();
			_4$$4 = !ZEPHIR_IS_EQUAL(&_3$$4, &dirtyState);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_4$$4) {
				ZEPHIR_INIT_NVAR(&dirtyState);
				ZVAL_LONG(&dirtyState, 1);
			}
			zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, &lowerProperty);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyRelated"), 1021, &lowerProperty, value);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, &dirtyState);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETVAL_ZVAL(value, 1, 0);
			RETURN_MM();
		}
	} else if (Z_TYPE_P(value) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&lowerProperty);
		zephir_fast_strtolower(&lowerProperty, &property_zv);
		ZEPHIR_INIT_NVAR(&modelName);
		zephir_get_class(&modelName, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[3]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_5$$6, &manager, "getRelationByAlias", &_zephir_call_cache[4], &modelName, &lowerProperty);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&relation, &_5$$6);
		if (Z_TYPE_P(&relation) == IS_OBJECT) {
			ZEPHIR_CALL_METHOD_CACHED(&_6$$7, &relation, "getType", &_zephir_call_cache[5]);
			zephir_check_call_status();
			if (ZEPHIR_IS_LONG(&_6$$7, 0)) { goto zephir_switch_0_clause_0; }
			if (ZEPHIR_IS_LONG(&_6$$7, 1)) { goto zephir_switch_0_clause_1; }
			if (ZEPHIR_IS_LONG(&_6$$7, 2)) { goto zephir_switch_0_clause_2; }
			if (ZEPHIR_IS_LONG(&_6$$7, 4)) { goto zephir_switch_0_clause_3; }
			goto zephir_switch_0_end;
			zephir_switch_0_clause_0: ;
			zephir_switch_0_clause_1: ;
				ZEPHIR_RESOLVE_METHOD_CACHED(&manager, "load", &_zephir_call_cache[6]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_7$$8, &relation, "getReferencedModel", &_zephir_call_cache[7]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&referencedModel, &manager, "load", &_zephir_call_cache[6], &_7$$8);
				zephir_check_call_status();
				if (Z_TYPE_P(&referencedModel) == IS_OBJECT) {
					ZEPHIR_CALL_METHOD_CACHED(NULL, &referencedModel, "assign", &_zephir_call_cache[8], value);
					zephir_check_call_status();
					zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, &lowerProperty);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyRelated"), 1021, &lowerProperty, &referencedModel);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZVAL_UNDEF(&_8$$9);
					ZVAL_LONG(&_8$$9, 1);
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, &_8$$9);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					RETVAL_ZVAL(value, 1, 0);
					RETURN_MM();
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_VAR(&related);
				array_init(&related);
				ZEPHIR_INIT_NVAR(&_9$$10);
				_10$$10 = zephir_foreach_init(&_9$$10, value, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_12$$10 = zephir_foreach_cursor_at(&_9$$10, _10$$10, 0);
				while (1) {
					_11$$10 = zephir_foreach_next(&_9$$10, &_12$$10, 0, NULL);
					if (!_11$$10) {
						break;
					}
					ZEPHIR_INIT_NVAR(&item);
					ZVAL_COPY_DEREF(&item, _11$$10);
						if (Z_TYPE_P(&item) == IS_OBJECT) {
							if (zephir_instance_of_ev(&item, phalcon_mvc_modelinterface_ce)) {
								zephir_array_append(&related, &item, PH_SEPARATE, "phalcon/Mvc/Model.zep", 596);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
				}
				ZEPHIR_INIT_NVAR(&_9$$10);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, &lowerProperty);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_13$$10 = !(ZEPHIR_IS_EMPTY(&related));
				if (!(_13$$10)) {
					ZEPHIR_CALL_METHOD_CACHED(&_14$$10, &relation, "getType", &_zephir_call_cache[9]);
					zephir_check_call_status();
					_13$$10 = ZEPHIR_IS_LONG_IDENTICAL(&_14$$10, 4);
				}
				if (_13$$10) {
					zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyRelated"), 1021, &lowerProperty, &related);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZVAL_UNDEF(&_15$$14);
					ZVAL_LONG(&_15$$14, 1);
					zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, &_15$$14);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyRelated"), 1021, &lowerProperty);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				RETVAL_ZVAL(value, 1, 0);
				RETURN_MM();
			zephir_switch_0_end: ;

		}
	} else if (Z_TYPE_P(value) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&lowerProperty);
		zephir_fast_strtolower(&lowerProperty, &property_zv);
		ZEPHIR_INIT_NVAR(&modelName);
		zephir_get_class(&modelName, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[10]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_16$$16, &manager, "getRelationByAlias", &_zephir_call_cache[11], &modelName, &lowerProperty);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&relation, &_16$$16);
		if (Z_TYPE_P(&relation) == IS_OBJECT) {
			zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "related"), 1022, &lowerProperty);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_unset_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyRelated"), 1021, &lowerProperty);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_zval(this_ptr, &property_zv, &__$null);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZVAL_NULL(&_17$$17);
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "possibleSetter", &_zephir_call_cache[12], &property_zv, &_17$$17);
			zephir_check_call_status();
			RETURN_MM_NULL();
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_18, this_ptr, "possibleSetter", &_zephir_call_cache[13], &property_zv, value);
	zephir_check_call_status();
	if (zephir_is_true(&_18)) {
		RETVAL_ZVAL(value, 1, 0);
		RETURN_MM();
	}
	ZEPHIR_CALL_FUNCTION(&_19, "property_exists", NULL, 6, this_ptr, &property_zv);
	zephir_check_call_status();
	if (zephir_is_true(&_19)) {
		ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[14]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_20$$19, &manager, "isVisibleModelProperty", &_zephir_call_cache[15], this_ptr, &property_zv);
		zephir_check_call_status();
		if (UNEXPECTED(!zephir_is_true(&_20$$19))) {
			ZEPHIR_INIT_VAR(&_21$$20);
			object_init_ex(&_21$$20, phalcon_mvc_model_exceptions_propertynotaccessible_ce);
			zephir_constructor_start(&_21$$20);
			ZEPHIR_INIT_VAR(&_22$$20);
			zephir_get_class(&_22$$20, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$20, "__construct", &_zephir_call_cache[16], &property_zv, &_22$$20);
			zephir_check_call_status();
			zephir_constructor_finish(&_21$$20);
			zephir_throw_exception_debug(&_21$$20, "phalcon/Mvc/Model.zep", 666);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_update_property_zval_zval(this_ptr, &property_zv, value);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETVAL_ZVAL(value, 1, 0);
	RETURN_MM();
}

/**
 * Unserializes an array to the model
 *
 * @phpstan-param array<string, mixed> $data
 */
PHP_METHOD(Phalcon_Mvc_Model, __unserialize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[18];
	zephir_foreach_cursor _13$$7;
	HashPosition _10$$7;
	zend_bool _0, _8, _14, _15$$11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, container, manager, key, value, snapshot, properties, dirtyState, _4, _5, _1$$3, _2$$4, _3$$4, _6$$5, _7$$5, _9$$7, *_11$$7, _12$$7, _16$$12;
	zval data;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&properties);
	ZVAL_UNDEF(&dirtyState);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_16$$12);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 18, __func__);
	zephir_fetch_params(1, 1, 0, &data_param);
	zephir_get_arrval(&data, data_param);
	_0 = zephir_array_isset_value_key(&data, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		zephir_create_array(&_1$$3, 1, 0);
		zephir_array_update_key(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"), &data, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&data, &_1$$3);
	}
	ZEPHIR_CALL_CE_STATIC_CACHED(&container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(&container) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_model_exceptions_modelormservicesunavailable_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_INIT_VAR(&_3$$4);
		zephir_get_class(&_3$$4, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[1], &_3$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Model.zep", 695);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "container"), 1019, &container);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_5);
	ZVAL_STRING(&_5, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(&_4, &container, "getShared", &_zephir_call_cache[2], &_5);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_4);
	if (Z_TYPE_P(&manager) == IS_NULL) {
		ZEPHIR_INIT_VAR(&_6$$5);
		object_init_ex(&_6$$5, phalcon_mvc_model_exceptions_invalidmodelsmanagerservice_ce);
		zephir_constructor_start(&_6$$5);
		ZEPHIR_INIT_VAR(&_7$$5);
		zephir_get_class(&_7$$5, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$5, "__construct", &_zephir_call_cache[3], &_7$$5);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$5);
		zephir_throw_exception_debug(&_6$$5, "phalcon/Mvc/Model.zep", 708);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsManager"), 1020, &manager);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &manager, "initialize", &_zephir_call_cache[4], this_ptr);
	zephir_check_call_status();
	if ((zephir_method_exists_ex(this_ptr, ZEND_STRL("onconstruct")) == SUCCESS)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "onConstruct", &_zephir_call_cache[5]);
		zephir_check_call_status();
	}
	zephir_memory_observe(&properties);
	_8 = zephir_array_isset_key_fetch(&properties, &data, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) {
		ZEPHIR_INIT_NVAR(&_9$$7);
		_10$$7 = zephir_foreach_init(&_9$$7, &properties, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_13$$7 = zephir_foreach_cursor_at(&_9$$7, _10$$7, 0);
		while (1) {
			_11$$7 = zephir_foreach_next(&_9$$7, &_13$$7, 0, &_12$$7);
			if (!_11$$7) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _11$$7);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_12$$7);
				zephir_update_property_zval_zval(this_ptr, &key, &value);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_9$$7);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_INIT_NVAR(&properties);
		array_init(&properties);
	}
	zephir_memory_observe(&dirtyState);
	_14 = zephir_array_isset_key_fetch(&dirtyState, &data, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_14) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 1023, &dirtyState);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_4, &manager, "isKeepingSnapshots", &_zephir_call_cache[6], this_ptr);
	zephir_check_call_status();
	if (zephir_is_true(&_4)) {
		zephir_memory_observe(&snapshot);
		_15$$11 = zephir_array_isset_key_fetch(&snapshot, &data, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_15$$11) {
			ZEPHIR_INIT_VAR(&_16$$12);
			if (Z_TYPE_P(&snapshot) != IS_NULL) {
				ZEPHIR_CPY_WRT(&_16$$12, &snapshot);
			} else {
				ZEPHIR_CPY_WRT(&_16$$12, &properties);
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 1024, &_16$$12);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 1024, &properties);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Enables/disables options in the ORM.
 *
 * The options are written to process-global `Phalcon\Support\Settings`
 * (`orm.*` flags) and therefore affect every model in the process at once.
 * Call this once during bootstrap; it is not per-model or per-container
 * configuration, and one application's `setup()` reconfigures the ORM for
 * every other user in the same process.
 *
 * @phpstan-param array<string, mixed> $options
 */
PHP_METHOD(Phalcon_Mvc_Model, setup)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zend_bool _0, _3, _6, _9, _12, _15, _18, _21, _24, _27, _30, _33, _36, _39, _42;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *options_param = NULL, disableEvents, columnRenaming, notNullValidations, exceptionOnFailedSave, exceptionOnFailedMetaDataSave, phqlLiterals, virtualForeignKeys, lateStateBinding, castOnHydrate, ignoreUnknownColumns, updateSnapshotOnSave, disableAssignSetters, caseInsensitiveColumnMap, prefetchRecords, lastInsertId, _1$$3, _2$$3, _4$$4, _5$$4, _7$$5, _8$$5, _10$$6, _11$$6, _13$$7, _14$$7, _16$$8, _17$$8, _19$$9, _20$$9, _22$$10, _23$$10, _25$$11, _26$$11, _28$$12, _29$$12, _31$$13, _32$$13, _34$$14, _35$$14, _37$$15, _38$$15, _40$$16, _41$$16, _43$$17, _44$$17;
	zval options;

	ZVAL_UNDEF(&options);
	ZVAL_UNDEF(&disableEvents);
	ZVAL_UNDEF(&columnRenaming);
	ZVAL_UNDEF(&notNullValidations);
	ZVAL_UNDEF(&exceptionOnFailedSave);
	ZVAL_UNDEF(&exceptionOnFailedMetaDataSave);
	ZVAL_UNDEF(&phqlLiterals);
	ZVAL_UNDEF(&virtualForeignKeys);
	ZVAL_UNDEF(&lateStateBinding);
	ZVAL_UNDEF(&castOnHydrate);
	ZVAL_UNDEF(&ignoreUnknownColumns);
	ZVAL_UNDEF(&updateSnapshotOnSave);
	ZVAL_UNDEF(&disableAssignSetters);
	ZVAL_UNDEF(&caseInsensitiveColumnMap);
	ZVAL_UNDEF(&prefetchRecords);
	ZVAL_UNDEF(&lastInsertId);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_17$$8);
	ZVAL_UNDEF(&_19$$9);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_22$$10);
	ZVAL_UNDEF(&_23$$10);
	ZVAL_UNDEF(&_25$$11);
	ZVAL_UNDEF(&_26$$11);
	ZVAL_UNDEF(&_28$$12);
	ZVAL_UNDEF(&_29$$12);
	ZVAL_UNDEF(&_31$$13);
	ZVAL_UNDEF(&_32$$13);
	ZVAL_UNDEF(&_34$$14);
	ZVAL_UNDEF(&_35$$14);
	ZVAL_UNDEF(&_37$$15);
	ZVAL_UNDEF(&_38$$15);
	ZVAL_UNDEF(&_40$$16);
	ZVAL_UNDEF(&_41$$16);
	ZVAL_UNDEF(&_43$$17);
	ZVAL_UNDEF(&_44$$17);
	ZEND_TLS zend_string *_zephir_interned[15];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	zephir_fetch_params(1, 1, 0, &options_param);
	zephir_get_arrval(&options, options_param);
	zephir_memory_observe(&disableEvents);
	_0 = zephir_array_isset_key_fetch(&disableEvents, &options, ZEPHIR_INTERNED(_zephir_interned[0], "events"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "orm.events");
		ZVAL_BOOL(&_2$$3, zephir_get_boolval(&disableEvents));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[0], &_1$$3, &_2$$3);
		zephir_check_call_status();
	}
	zephir_memory_observe(&virtualForeignKeys);
	_3 = zephir_array_isset_key_fetch(&virtualForeignKeys, &options, ZEPHIR_INTERNED(_zephir_interned[1], "virtualForeignKeys"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		ZEPHIR_INIT_VAR(&_4$$4);
		ZVAL_STRING(&_4$$4, "orm.virtual_foreign_keys");
		ZVAL_BOOL(&_5$$4, zephir_get_boolval(&virtualForeignKeys));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[1], &_4$$4, &_5$$4);
		zephir_check_call_status();
	}
	zephir_memory_observe(&columnRenaming);
	_6 = zephir_array_isset_key_fetch(&columnRenaming, &options, ZEPHIR_INTERNED(_zephir_interned[2], "columnRenaming"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		ZEPHIR_INIT_VAR(&_7$$5);
		ZVAL_STRING(&_7$$5, "orm.column_renaming");
		ZVAL_BOOL(&_8$$5, zephir_get_boolval(&columnRenaming));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[2], &_7$$5, &_8$$5);
		zephir_check_call_status();
	}
	zephir_memory_observe(&notNullValidations);
	_9 = zephir_array_isset_key_fetch(&notNullValidations, &options, ZEPHIR_INTERNED(_zephir_interned[3], "notNullValidations"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) {
		ZEPHIR_INIT_VAR(&_10$$6);
		ZVAL_STRING(&_10$$6, "orm.not_null_validations");
		ZVAL_BOOL(&_11$$6, zephir_get_boolval(&notNullValidations));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[3], &_10$$6, &_11$$6);
		zephir_check_call_status();
	}
	zephir_memory_observe(&exceptionOnFailedSave);
	_12 = zephir_array_isset_key_fetch(&exceptionOnFailedSave, &options, ZEPHIR_INTERNED(_zephir_interned[4], "exceptionOnFailedSave"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_12) {
		ZEPHIR_INIT_VAR(&_13$$7);
		ZVAL_STRING(&_13$$7, "orm.exception_on_failed_save");
		ZVAL_BOOL(&_14$$7, zephir_get_boolval(&exceptionOnFailedSave));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[4], &_13$$7, &_14$$7);
		zephir_check_call_status();
	}
	zephir_memory_observe(&exceptionOnFailedMetaDataSave);
	_15 = zephir_array_isset_key_fetch(&exceptionOnFailedMetaDataSave, &options, ZEPHIR_INTERNED(_zephir_interned[5], "exceptionOnFailedMetaDataSave"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_15) {
		ZEPHIR_INIT_VAR(&_16$$8);
		ZVAL_STRING(&_16$$8, "orm.exception_on_failed_metadata_save");
		ZVAL_BOOL(&_17$$8, zephir_get_boolval(&exceptionOnFailedMetaDataSave));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[5], &_16$$8, &_17$$8);
		zephir_check_call_status();
	}
	zephir_memory_observe(&phqlLiterals);
	_18 = zephir_array_isset_key_fetch(&phqlLiterals, &options, ZEPHIR_INTERNED(_zephir_interned[6], "phqlLiterals"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_18) {
		ZEPHIR_INIT_VAR(&_19$$9);
		ZVAL_STRING(&_19$$9, "orm.enable_literals");
		ZVAL_BOOL(&_20$$9, zephir_get_boolval(&phqlLiterals));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[6], &_19$$9, &_20$$9);
		zephir_check_call_status();
	}
	zephir_memory_observe(&lateStateBinding);
	_21 = zephir_array_isset_key_fetch(&lateStateBinding, &options, ZEPHIR_INTERNED(_zephir_interned[7], "lateStateBinding"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_21) {
		ZEPHIR_INIT_VAR(&_22$$10);
		ZVAL_STRING(&_22$$10, "orm.late_state_binding");
		ZVAL_BOOL(&_23$$10, zephir_get_boolval(&lateStateBinding));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[7], &_22$$10, &_23$$10);
		zephir_check_call_status();
	}
	zephir_memory_observe(&castOnHydrate);
	_24 = zephir_array_isset_key_fetch(&castOnHydrate, &options, ZEPHIR_INTERNED(_zephir_interned[8], "castOnHydrate"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_24) {
		ZEPHIR_INIT_VAR(&_25$$11);
		ZVAL_STRING(&_25$$11, "orm.cast_on_hydrate");
		ZVAL_BOOL(&_26$$11, zephir_get_boolval(&castOnHydrate));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[8], &_25$$11, &_26$$11);
		zephir_check_call_status();
	}
	zephir_memory_observe(&ignoreUnknownColumns);
	_27 = zephir_array_isset_key_fetch(&ignoreUnknownColumns, &options, ZEPHIR_INTERNED(_zephir_interned[9], "ignoreUnknownColumns"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_27) {
		ZEPHIR_INIT_VAR(&_28$$12);
		ZVAL_STRING(&_28$$12, "orm.ignore_unknown_columns");
		ZVAL_BOOL(&_29$$12, zephir_get_boolval(&ignoreUnknownColumns));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[9], &_28$$12, &_29$$12);
		zephir_check_call_status();
	}
	zephir_memory_observe(&caseInsensitiveColumnMap);
	_30 = zephir_array_isset_key_fetch(&caseInsensitiveColumnMap, &options, ZEPHIR_INTERNED(_zephir_interned[10], "caseInsensitiveColumnMap"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_30) {
		ZEPHIR_INIT_VAR(&_31$$13);
		ZVAL_STRING(&_31$$13, "orm.case_insensitive_column_map");
		ZVAL_BOOL(&_32$$13, zephir_get_boolval(&caseInsensitiveColumnMap));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[10], &_31$$13, &_32$$13);
		zephir_check_call_status();
	}
	zephir_memory_observe(&updateSnapshotOnSave);
	_33 = zephir_array_isset_key_fetch(&updateSnapshotOnSave, &options, ZEPHIR_INTERNED(_zephir_interned[11], "updateSnapshotOnSave"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_33) {
		ZEPHIR_INIT_VAR(&_34$$14);
		ZVAL_STRING(&_34$$14, "orm.update_snapshot_on_save");
		ZVAL_BOOL(&_35$$14, zephir_get_boolval(&updateSnapshotOnSave));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[11], &_34$$14, &_35$$14);
		zephir_check_call_status();
	}
	zephir_memory_observe(&disableAssignSetters);
	_36 = zephir_array_isset_key_fetch(&disableAssignSetters, &options, ZEPHIR_INTERNED(_zephir_interned[12], "disableAssignSetters"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_36) {
		ZEPHIR_INIT_VAR(&_37$$15);
		ZVAL_STRING(&_37$$15, "orm.disable_assign_setters");
		ZVAL_BOOL(&_38$$15, zephir_get_boolval(&disableAssignSetters));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[12], &_37$$15, &_38$$15);
		zephir_check_call_status();
	}
	zephir_memory_observe(&prefetchRecords);
	_39 = zephir_array_isset_key_fetch(&prefetchRecords, &options, ZEPHIR_INTERNED(_zephir_interned[13], "prefetchRecords"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_39) {
		ZEPHIR_INIT_VAR(&_40$$16);
		ZVAL_STRING(&_40$$16, "orm.resultset_prefetch_records");
		ZVAL_LONG(&_41$$16, zephir_get_intval(&prefetchRecords));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[13], &_40$$16, &_41$$16);
		zephir_check_call_status();
	}
	zephir_memory_observe(&lastInsertId);
	_42 = zephir_array_isset_key_fetch(&lastInsertId, &options, ZEPHIR_INTERNED(_zephir_interned[14], "castLastInsertIdToInt"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_42) {
		ZEPHIR_INIT_VAR(&_43$$17);
		ZVAL_STRING(&_43$$17, "orm.cast_last_insert_id_to_int");
		ZVAL_BOOL(&_44$$17, zephir_get_boolval(&lastInsertId));
		ZEPHIR_CALL_CE_STATIC_CACHED(NULL, phalcon_support_settings_ce, "set", &_zephir_call_cache[14], &_43$$17, &_44$$17);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Returns the average value on a column for a result-set of rows matching
 * the specified conditions.
 *
 * Returned value will be a float for simple queries or a ResultsetInterface
 * instance for when the GROUP condition is used. The results will
 * contain the average of each group.
 *
 * ```php
 * // What's the average price of invoices?
 * $average = Invoices::average(
 *     [
 *         "column" => "inv_total",
 *     ]
 * );
 *
 * echo "The average price is ", $average, "\n";
 *
 * // What's the average price of paid invoices?
 * $average = Invoices::average(
 *     [
 *         "inv_status_flag = 1",
 *         "column" => "inv_total",
 *     ]
 * );
 *
 * echo "The average price of paid invoices is ", $average, "\n";
 * ```
 *
 * @phpstan-param mvc_model_parameters $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, average)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters_param = NULL, result, _0, _1;
	zval parameters;

	ZVAL_UNDEF(&parameters);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(parameters, parameters_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &parameters_param);
	if (!parameters_param) {
		ZEPHIR_INIT_VAR(&parameters);
		array_init(&parameters);
	} else {
		zephir_get_arrval(&parameters, parameters_param);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "AVG");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "average");
	ZEPHIR_CALL_SELF_CACHED(&result, "groupResult", &_zephir_call_cache[0], &_0, &_1, &parameters);
	zephir_check_call_status();
	if (Z_TYPE_P(&result) == IS_STRING) {
		RETURN_MM_DOUBLE(zephir_get_doubleval(&result));
	}
	if (Z_TYPE_P(&result) == IS_NULL) {
		RETURN_MM_DOUBLE(0.0);
	}
	RETURN_CCTOR(&result);
}

/**
 * Assigns values to a model from an array returning a new model
 *
 *```php
 * $invoice = Phalcon\Mvc\Model::cloneResult(
 *     new Invoices(),
 *     [
 *         "type" => "mechanical",
 *         "name" => "Test Invoice",
 *         "year" => 1952,
 *     ]
 * );
 *```
 *
 * @phpstan-param mvc_model_data $data
 */
PHP_METHOD(Phalcon_Mvc_Model, cloneResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long dirtyState = 0, ZEPHIR_LAST_CALL_STATUS;
	zval data;
	zval *base, base_sub, *data_param = NULL, *dirtyState_param = NULL, _0;

	ZVAL_UNDEF(&base_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&data);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_OBJECT_OF_CLASS(base, phalcon_mvc_modelinterface_ce)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(dirtyState)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 2, 1, &base, &data_param, &dirtyState_param);
	zephir_get_arrval(&data, data_param);
	ZVAL_LONG(&_0, dirtyState);
	ZEPHIR_RETURN_CALL_CE_STATIC_CACHED(phalcon_mvc_model_hydration_cloneresult_ce, "cloneResult", &_zephir_call_cache[0], base, &data, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Assigns values to a model from an array, returning a new model.
 *
 *```php
 * $invoice = \Phalcon\Mvc\Model::cloneResultMap(
 *     new Invoices(),
 *     [
 *         "type" => "mechanical",
 *         "name" => "Test Invoice",
 *         "year" => 1952,
 *     ]
 * );
 *```
 *
 * @param ModelInterface|\Phalcon\Mvc\Model\Row base
 * @param mixed columnMap
 * @param int dirtyState
 * @param bool keepSnapshots
 *
 * @return ModelInterface
 *
 * @phpstan-param mvc_model_data $data
 */
PHP_METHOD(Phalcon_Mvc_Model, cloneResultMap)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zephir_foreach_cursor _7;
	HashPosition _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_38 = NULL, *_39 = NULL;
	zend_bool keepSnapshots = 0, callSetters = 0, _8$$6, _10$$13, _11$$13, _14$$16, _15$$12, _16$$4, _34$$4, _35$$4, _50$$4, _17$$22, _18$$23, _28$$30, _29$$30, _32$$33, _33$$29, _45$$51, _46$$51, _49$$54;
	zend_long dirtyState = 0, ZEPHIR_LAST_CALL_STATUS;
	zval data;
	zval *base, base_sub, *data_param = NULL, *columnMap, columnMap_sub, *dirtyState_param = NULL, *keepSnapshots_param = NULL, instance, attribute, key, value, castValue, attributeName, metaData, reverseMap, notNullAttributes, privateProperties, reflectionProperty, setter, localMethods, _0, _1, _2, _3, *_6, _4$$3, _9$$13, _12$$14, _13$$14, _19$$25, _20$$25, _21$$26, _22$$26, _23$$27, _24$$27, _25$$28, _26$$28, _27$$30, _30$$31, _31$$31, _36$$39, _37$$40, _40$$44, _41$$43, _42$$43, _43$$48, _44$$51, _47$$52, _48$$52, _51$$60, _52$$61;

	ZVAL_UNDEF(&base_sub);
	ZVAL_UNDEF(&columnMap_sub);
	ZVAL_UNDEF(&instance);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&castValue);
	ZVAL_UNDEF(&attributeName);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&reverseMap);
	ZVAL_UNDEF(&notNullAttributes);
	ZVAL_UNDEF(&privateProperties);
	ZVAL_UNDEF(&reflectionProperty);
	ZVAL_UNDEF(&setter);
	ZVAL_UNDEF(&localMethods);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_9$$13);
	ZVAL_UNDEF(&_12$$14);
	ZVAL_UNDEF(&_13$$14);
	ZVAL_UNDEF(&_19$$25);
	ZVAL_UNDEF(&_20$$25);
	ZVAL_UNDEF(&_21$$26);
	ZVAL_UNDEF(&_22$$26);
	ZVAL_UNDEF(&_23$$27);
	ZVAL_UNDEF(&_24$$27);
	ZVAL_UNDEF(&_25$$28);
	ZVAL_UNDEF(&_26$$28);
	ZVAL_UNDEF(&_27$$30);
	ZVAL_UNDEF(&_30$$31);
	ZVAL_UNDEF(&_31$$31);
	ZVAL_UNDEF(&_36$$39);
	ZVAL_UNDEF(&_37$$40);
	ZVAL_UNDEF(&_40$$44);
	ZVAL_UNDEF(&_41$$43);
	ZVAL_UNDEF(&_42$$43);
	ZVAL_UNDEF(&_43$$48);
	ZVAL_UNDEF(&_44$$51);
	ZVAL_UNDEF(&_47$$52);
	ZVAL_UNDEF(&_48$$52);
	ZVAL_UNDEF(&_51$$60);
	ZVAL_UNDEF(&_52$$61);
	ZVAL_UNDEF(&data);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[23];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(3, 5)
		Z_PARAM_ZVAL(base)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_ZVAL(columnMap)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(dirtyState)
		Z_PARAM_BOOL_OR_NULL(keepSnapshots, is_null_true)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	zephir_fetch_params(1, 3, 2, &base, &data_param, &columnMap, &dirtyState_param, &keepSnapshots_param);
	zephir_get_arrval(&data, data_param);
	ZEPHIR_INIT_VAR(&localMethods);
	ZVAL_NULL(&localMethods);
	ZEPHIR_INIT_VAR(&instance);
	if (zephir_clone(&instance, base) == FAILURE) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_get_class(&_0, &instance, 0);
	ZEPHIR_CALL_CE_STATIC_CACHED(&privateProperties, phalcon_mvc_model_hydration_getprivateproperties_ce, "getPrivateProperties", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&metaData);
	ZVAL_NULL(&metaData);
	ZEPHIR_INIT_VAR(&notNullAttributes);
	ZVAL_NULL(&notNullAttributes);
	ZVAL_LONG(&_1, dirtyState);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &instance, "setDirtyState", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "orm.call_setters_on_hydration");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_2, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_3);
	zephir_check_call_status();
	callSetters = zephir_get_boolval(&_2);
	if (callSetters) {
		ZEPHIR_INIT_VAR(&_4$$3);
		zephir_create_array(&_4$$3, 10, 0);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[0], "setConnectionService"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[1], "setDirtyState"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[2], "setEventsManager"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[3], "setReadConnectionService"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[4], "setOldSnapshotData"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[5], "setSchema"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[6], "setSnapshotData"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[7], "setSource"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[8], "setTransaction"), 1);
		zephir_array_add_key_long(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[9], "setWriteConnectionService"), 1);
		ZEPHIR_CPY_WRT(&localMethods, &_4$$3);
	}
	ZEPHIR_INIT_NVAR(&_3);
	_5 = zephir_foreach_init(&_3, &data, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_foreach_cursor_at(&_3, _5, 0);
	while (1) {
		_6 = zephir_foreach_next(&_3, &_7, 0, &_1);
		if (!_6) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _6);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_1);
			if (Z_TYPE_P(&key) != IS_STRING) {
				continue;
			}
			if (Z_TYPE_P(&value) == IS_NULL) {
				if (Z_TYPE_P(&notNullAttributes) == IS_NULL) {
					if (zephir_instance_of_ev(&instance, phalcon_mvc_model_ce)) {
						if (Z_TYPE_P(&metaData) == IS_NULL) {
							ZEPHIR_CALL_METHOD_CACHED(&metaData, &instance, "getModelsMetaData", &_zephir_call_cache[3]);
							zephir_check_call_status();
						}
						ZEPHIR_CALL_METHOD_CACHED(&notNullAttributes, &metaData, "getNotNullAttributes", &_zephir_call_cache[4], &instance);
						zephir_check_call_status();
					} else {
						ZEPHIR_INIT_NVAR(&notNullAttributes);
						array_init(&notNullAttributes);
					}
				}
				_8$$6 = zephir_fast_in_array(&key, &notNullAttributes);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_8$$6) {
					continue;
				}
			}
			if (Z_TYPE_P(columnMap) != IS_ARRAY) {
				if (callSetters) {
					ZEPHIR_INIT_NVAR(&_9$$13);
					zephir_camelize(&_9$$13, &key, NULL );
					ZEPHIR_INIT_NVAR(&setter);
					ZEPHIR_CONCAT_SV(&setter, "set", &_9$$13);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_10$$13 = (zephir_method_exists(&instance, &setter)  == SUCCESS);
					if (_10$$13) {
						_11$$13 = zephir_array_isset_value(&localMethods, &setter);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_10$$13 = !(_11$$13);
					}
					if (_10$$13) {

						/* try_start_1: */

							ZEPHIR_CALL_METHOD_ZVAL(NULL, &instance, &setter, NULL, 0, &value);
							zephir_check_call_status_or_jump(try_end_1);

						try_end_1:

						if (EG(exception)) {
							ZEPHIR_INIT_NVAR(&_12$$14);
							ZVAL_OBJ(&_12$$14, EG(exception));
							Z_ADDREF_P(&_12$$14);
							ZEPHIR_INIT_NVAR(&_13$$14);
							if (zephir_is_instance_of(&_12$$14, SL("TypeError"))) {
								zend_clear_exception();
								ZEPHIR_CPY_WRT(&_13$$14, &_12$$14);
								_14$$16 = zephir_array_isset_value(&privateProperties, &key);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (UNEXPECTED(_14$$16)) {
									ZEPHIR_OBS_NVAR(&reflectionProperty);
									zephir_array_fetch(&reflectionProperty, &privateProperties, &key, PH_NOISY, "phalcon/Mvc/Model.zep", 1055);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[5], &instance, &value);
									zephir_check_call_status();
								} else {
									zephir_update_property_zval_zval(&instance, &key, &value);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
							} else {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						continue;
					}
				}
				_15$$12 = zephir_array_isset_value(&privateProperties, &key);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(_15$$12)) {
					ZEPHIR_OBS_NVAR(&reflectionProperty);
					zephir_array_fetch(&reflectionProperty, &privateProperties, &key, PH_NOISY, "phalcon/Mvc/Model.zep", 1067);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[6], &instance, &value);
					zephir_check_call_status();
				} else {
					zephir_update_property_zval_zval(&instance, &key, &value);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				continue;
			}
			ZEPHIR_OBS_NVAR(&attribute);
			_16$$4 = zephir_array_isset_fetch(&attribute, columnMap, &key, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_16$$4)) {
				_17$$22 = Z_TYPE_P(columnMap) == IS_ARRAY;
				if (_17$$22) {
					_17$$22 = !(ZEPHIR_IS_EMPTY(columnMap));
				}
				if (_17$$22) {
					if (Z_TYPE_P(&metaData) == IS_NULL) {
						ZEPHIR_CALL_METHOD_CACHED(&metaData, &instance, "getModelsMetaData", &_zephir_call_cache[7]);
						zephir_check_call_status();
					}
					ZEPHIR_CALL_METHOD_CACHED(&reverseMap, &metaData, "getReverseColumnMap", &_zephir_call_cache[8], &instance);
					zephir_check_call_status();
					ZEPHIR_OBS_NVAR(&attribute);
					_18$$23 = zephir_array_isset_fetch(&attribute, &reverseMap, &key, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_18$$23)) {
						ZEPHIR_INIT_NVAR(&_20$$25);
						ZVAL_STRING(&_20$$25, "orm.ignore_unknown_columns");
						ZEPHIR_CALL_CE_STATIC_CACHED(&_19$$25, phalcon_support_settings_ce, "get", &_zephir_call_cache[9], &_20$$25);
						zephir_check_call_status();
						if (UNEXPECTED(!zephir_is_true(&_19$$25))) {
							ZEPHIR_INIT_NVAR(&_21$$26);
							object_init_ex(&_21$$26, phalcon_mvc_model_exceptions_columnnotinmap_ce);
							zephir_constructor_start(&_21$$26);
							ZEPHIR_INIT_NVAR(&_22$$26);
							zephir_get_class(&_22$$26, base, 0);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$26, "__construct", &_zephir_call_cache[10], &key, &_22$$26);
							zephir_check_call_status();
							zephir_constructor_finish(&_21$$26);
							zephir_throw_exception_debug(&_21$$26, "phalcon/Mvc/Model.zep", 1086);
							ZEPHIR_MM_RESTORE();
							return;
						}
						continue;
					}
				} else {
					ZEPHIR_INIT_NVAR(&_24$$27);
					ZVAL_STRING(&_24$$27, "orm.ignore_unknown_columns");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_23$$27, phalcon_support_settings_ce, "get", &_zephir_call_cache[11], &_24$$27);
					zephir_check_call_status();
					if (UNEXPECTED(!zephir_is_true(&_23$$27))) {
						ZEPHIR_INIT_NVAR(&_25$$28);
						object_init_ex(&_25$$28, phalcon_mvc_model_exceptions_columnnotinmap_ce);
						zephir_constructor_start(&_25$$28);
						ZEPHIR_INIT_NVAR(&_26$$28);
						zephir_get_class(&_26$$28, base, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_25$$28, "__construct", &_zephir_call_cache[12], &key, &_26$$28);
						zephir_check_call_status();
						zephir_constructor_finish(&_25$$28);
						zephir_throw_exception_debug(&_25$$28, "phalcon/Mvc/Model.zep", 1093);
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
			}
			if (Z_TYPE_P(&attribute) != IS_ARRAY) {
				if (callSetters) {
					ZEPHIR_INIT_NVAR(&_27$$30);
					zephir_camelize(&_27$$30, &attribute, NULL );
					ZEPHIR_INIT_NVAR(&setter);
					ZEPHIR_CONCAT_SV(&setter, "set", &_27$$30);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_28$$30 = (zephir_method_exists(&instance, &setter)  == SUCCESS);
					if (_28$$30) {
						_29$$30 = zephir_array_isset_value(&localMethods, &setter);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_28$$30 = !(_29$$30);
					}
					if (_28$$30) {

						/* try_start_2: */

							ZEPHIR_CALL_METHOD_ZVAL(NULL, &instance, &setter, NULL, 0, &value);
							zephir_check_call_status_or_jump(try_end_2);

						try_end_2:

						if (EG(exception)) {
							ZEPHIR_INIT_NVAR(&_30$$31);
							ZVAL_OBJ(&_30$$31, EG(exception));
							Z_ADDREF_P(&_30$$31);
							ZEPHIR_INIT_NVAR(&_31$$31);
							if (zephir_is_instance_of(&_30$$31, SL("TypeError"))) {
								zend_clear_exception();
								ZEPHIR_CPY_WRT(&_31$$31, &_30$$31);
								_32$$33 = zephir_array_isset_value(&privateProperties, &attribute);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (UNEXPECTED(_32$$33)) {
									ZEPHIR_OBS_NVAR(&reflectionProperty);
									zephir_array_fetch(&reflectionProperty, &privateProperties, &attribute, PH_NOISY, "phalcon/Mvc/Model.zep", 1108);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[13], &instance, &value);
									zephir_check_call_status();
								} else {
									zephir_update_property_zval_zval(&instance, &attribute, &value);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
							} else {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						continue;
					}
				}
				_33$$29 = zephir_array_isset_value(&privateProperties, &attribute);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(_33$$29)) {
					ZEPHIR_OBS_NVAR(&reflectionProperty);
					zephir_array_fetch(&reflectionProperty, &privateProperties, &attribute, PH_NOISY, "phalcon/Mvc/Model.zep", 1120);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[14], &instance, &value);
					zephir_check_call_status();
				} else {
					zephir_update_property_zval_zval(&instance, &attribute, &value);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				continue;
			}
			_34$$4 = !ZEPHIR_IS_STRING(&value, "");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_35$$4 = _34$$4;
			if (_35$$4) {
				_35$$4 = Z_TYPE_P(&value) != IS_NULL;
			}
			if (_35$$4) {
				ZEPHIR_OBS_NVAR(&_36$$39);
				zephir_array_fetch_long(&_36$$39, &attribute, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 1130);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_LONG(&_36$$39, 0)) { goto zephir_switch_0_clause_0; }
				if (ZEPHIR_IS_LONG(&_36$$39, 21)) { goto zephir_switch_0_clause_1; }
				if (ZEPHIR_IS_LONG(&_36$$39, 22)) { goto zephir_switch_0_clause_2; }
				if (ZEPHIR_IS_LONG(&_36$$39, 26)) { goto zephir_switch_0_clause_3; }
				if (ZEPHIR_IS_LONG(&_36$$39, 3)) { goto zephir_switch_0_clause_4; }
				if (ZEPHIR_IS_LONG(&_36$$39, 9)) { goto zephir_switch_0_clause_5; }
				if (ZEPHIR_IS_LONG(&_36$$39, 7)) { goto zephir_switch_0_clause_6; }
				if (ZEPHIR_IS_LONG(&_36$$39, 8)) { goto zephir_switch_0_clause_7; }
				if (ZEPHIR_IS_LONG(&_36$$39, 40)) { goto zephir_switch_0_clause_8; }
				if (ZEPHIR_IS_LONG(&_36$$39, 41)) { goto zephir_switch_0_clause_9; }
				if (ZEPHIR_IS_LONG(&_36$$39, 42)) { goto zephir_switch_0_clause_10; }
				if (ZEPHIR_IS_LONG(&_36$$39, 43)) { goto zephir_switch_0_clause_11; }
				if (ZEPHIR_IS_LONG(&_36$$39, 44)) { goto zephir_switch_0_clause_12; }
				if (ZEPHIR_IS_LONG(&_36$$39, 45)) { goto zephir_switch_0_clause_13; }
				if (ZEPHIR_IS_LONG(&_36$$39, 46)) { goto zephir_switch_0_clause_14; }
				if (ZEPHIR_IS_LONG(&_36$$39, 47)) { goto zephir_switch_0_clause_15; }
				goto zephir_switch_0_clause_16;
				zephir_switch_0_clause_0: ;
				zephir_switch_0_clause_1: ;
				zephir_switch_0_clause_2: ;
				zephir_switch_0_clause_3: ;
					ZVAL_LONG(&_37$$40, 10);
					ZEPHIR_CALL_FUNCTION(&castValue, "intval", &_38, 37, &value, &_37$$40);
					zephir_check_call_status();
					goto zephir_switch_0_end;
				zephir_switch_0_clause_4: ;
				zephir_switch_0_clause_5: ;
				zephir_switch_0_clause_6: ;
					ZEPHIR_CALL_FUNCTION(&castValue, "floatval", &_39, 21, &value);
					zephir_check_call_status();
					goto zephir_switch_0_end;
				zephir_switch_0_clause_7: ;
					ZEPHIR_INIT_NVAR(&castValue);
					ZVAL_BOOL(&castValue, zephir_get_boolval(&value));
					goto zephir_switch_0_end;
				zephir_switch_0_clause_8: ;
				zephir_switch_0_clause_9: ;
				zephir_switch_0_clause_10: ;
				zephir_switch_0_clause_11: ;
				zephir_switch_0_clause_12: ;
				zephir_switch_0_clause_13: ;
				zephir_switch_0_clause_14: ;
				zephir_switch_0_clause_15: ;

					/* try_start_3: */

						ZEPHIR_INIT_NVAR(&_40$$44);
						object_init_ex(&_40$$44, phalcon_db_geometry_wkbparser_ce);
						if (zephir_has_constructor(&_40$$44)) {
							zephir_constructor_start(&_40$$44);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_40$$44, "__construct", &_zephir_call_cache[15]);
							zephir_check_call_status_or_jump(try_end_3);
							zephir_constructor_finish(&_40$$44);
						}

						ZEPHIR_CALL_METHOD_CACHED(&castValue, &_40$$44, "parse", &_zephir_call_cache[16], &value);
						zephir_check_call_status_or_jump(try_end_3);

					try_end_3:

					if (EG(exception)) {
						ZEPHIR_INIT_NVAR(&_41$$43);
						ZVAL_OBJ(&_41$$43, EG(exception));
						Z_ADDREF_P(&_41$$43);
						ZEPHIR_INIT_NVAR(&_42$$43);
						if (zephir_instance_of_ev(&_41$$43, phalcon_db_exceptions_invalidwkb_ce)) {
							zend_clear_exception();
							ZEPHIR_CPY_WRT(&_42$$43, &_41$$43);
							ZEPHIR_CPY_WRT(&castValue, &value);
						} else {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					goto zephir_switch_0_end;
				zephir_switch_0_clause_16: ;
					ZEPHIR_CPY_WRT(&castValue, &value);
					goto zephir_switch_0_end;
				zephir_switch_0_end: ;

			} else {
				ZEPHIR_OBS_NVAR(&_43$$48);
				zephir_array_fetch_long(&_43$$48, &attribute, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 1169);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (ZEPHIR_IS_LONG(&_43$$48, 14)) { goto zephir_switch_1_clause_0; }
				if (ZEPHIR_IS_LONG(&_43$$48, 8)) { goto zephir_switch_1_clause_1; }
				if (ZEPHIR_IS_LONG(&_43$$48, 3)) { goto zephir_switch_1_clause_2; }
				if (ZEPHIR_IS_LONG(&_43$$48, 9)) { goto zephir_switch_1_clause_3; }
				if (ZEPHIR_IS_LONG(&_43$$48, 7)) { goto zephir_switch_1_clause_4; }
				if (ZEPHIR_IS_LONG(&_43$$48, 0)) { goto zephir_switch_1_clause_5; }
				if (ZEPHIR_IS_LONG(&_43$$48, 21)) { goto zephir_switch_1_clause_6; }
				if (ZEPHIR_IS_LONG(&_43$$48, 22)) { goto zephir_switch_1_clause_7; }
				if (ZEPHIR_IS_LONG(&_43$$48, 26)) { goto zephir_switch_1_clause_8; }
				goto zephir_switch_1_clause_9;
				zephir_switch_1_clause_0: ;
				zephir_switch_1_clause_1: ;
				zephir_switch_1_clause_2: ;
				zephir_switch_1_clause_3: ;
				zephir_switch_1_clause_4: ;
				zephir_switch_1_clause_5: ;
				zephir_switch_1_clause_6: ;
				zephir_switch_1_clause_7: ;
				zephir_switch_1_clause_8: ;
					ZEPHIR_INIT_NVAR(&castValue);
					ZVAL_NULL(&castValue);
					goto zephir_switch_1_end;
				zephir_switch_1_clause_9: ;
					ZEPHIR_CPY_WRT(&castValue, &value);
					goto zephir_switch_1_end;
				zephir_switch_1_end: ;

			}
			ZEPHIR_OBS_NVAR(&attributeName);
			zephir_array_fetch_long(&attributeName, &attribute, 0, PH_NOISY, "phalcon/Mvc/Model.zep", 1188);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&data, &key, &castValue, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (callSetters) {
				ZEPHIR_INIT_NVAR(&_44$$51);
				zephir_camelize(&_44$$51, &attributeName, NULL );
				ZEPHIR_INIT_NVAR(&setter);
				ZEPHIR_CONCAT_SV(&setter, "set", &_44$$51);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_45$$51 = (zephir_method_exists(&instance, &setter)  == SUCCESS);
				if (_45$$51) {
					_46$$51 = zephir_array_isset_value(&localMethods, &setter);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_45$$51 = !(_46$$51);
				}
				if (_45$$51) {

					/* try_start_4: */

						ZEPHIR_CALL_METHOD_ZVAL(NULL, &instance, &setter, NULL, 0, &castValue);
						zephir_check_call_status_or_jump(try_end_4);

					try_end_4:

					if (EG(exception)) {
						ZEPHIR_INIT_NVAR(&_47$$52);
						ZVAL_OBJ(&_47$$52, EG(exception));
						Z_ADDREF_P(&_47$$52);
						ZEPHIR_INIT_NVAR(&_48$$52);
						if (zephir_is_instance_of(&_47$$52, SL("TypeError"))) {
							zend_clear_exception();
							ZEPHIR_CPY_WRT(&_48$$52, &_47$$52);
							_49$$54 = zephir_array_isset_value(&privateProperties, &attributeName);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (UNEXPECTED(_49$$54)) {
								ZEPHIR_OBS_NVAR(&reflectionProperty);
								zephir_array_fetch(&reflectionProperty, &privateProperties, &attributeName, PH_NOISY, "phalcon/Mvc/Model.zep", 1198);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[17], &instance, &castValue);
								zephir_check_call_status();
							} else {
								zephir_update_property_zval_zval(&instance, &attributeName, &castValue);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						} else {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
					continue;
				}
			}
			_50$$4 = zephir_array_isset_value(&privateProperties, &attributeName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(_50$$4)) {
				ZEPHIR_OBS_NVAR(&reflectionProperty);
				zephir_array_fetch(&reflectionProperty, &privateProperties, &attributeName, PH_NOISY, "phalcon/Mvc/Model.zep", 1210);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, &reflectionProperty, "setValue", &_zephir_call_cache[18], &instance, &castValue);
				zephir_check_call_status();
			} else {
				zephir_update_property_zval_zval(&instance, &attributeName, &castValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (keepSnapshots) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &instance, "setSnapshotData", &_zephir_call_cache[19], &data, columnMap);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(&instance, "setOldSnapshotData", &_zephir_call_cache[20]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_51$$60, &instance, "getSnapshotData", &_zephir_call_cache[21]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(NULL, &instance, "setOldSnapshotData", &_zephir_call_cache[20], &_51$$60);
		zephir_check_call_status();
	}
	if ((zephir_method_exists_ex(&instance, ZEND_STRL("fireevent")) == SUCCESS)) {
		ZEPHIR_INIT_VAR(&_52$$61);
		ZVAL_STRING(&_52$$61, "afterFetch");
		ZEPHIR_CALL_METHOD_CACHED(NULL, &instance, "fireEvent", &_zephir_call_cache[22], &_52$$61);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&instance);
}

/**
 * Returns an hydrated result based on the data and the column map
 *
 * @param array data
 * @param mixed columnMap
 * @param int hydrationMode
 *
 * @return mixed
 *
 * @phpstan-param mvc_model_data $data
 */
PHP_METHOD(Phalcon_Mvc_Model, cloneResultMapHydrate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long hydrationMode, ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, *columnMap, columnMap_sub, *hydrationMode_param = NULL, _0, _1;
	zval data;

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&columnMap_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_ZVAL(columnMap)
		Z_PARAM_LONG(hydrationMode)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 3, 0, &data_param, &columnMap, &hydrationMode_param);
	zephir_get_arrval(&data, data_param);
	ZEPHIR_INIT_VAR(&_0);
	zephir_get_called_class(&_0);
	ZVAL_LONG(&_1, hydrationMode);
	ZEPHIR_RETURN_CALL_CE_STATIC_CACHED(phalcon_mvc_model_hydration_cloneresultmaphydrate_ce, "cloneResultMapHydrate", &_zephir_call_cache[0], &data, columnMap, &_1, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Counts how many records match the specified conditions.
 *
 * Returns an integer for simple queries or a ResultsetInterface
 * instance for when the GROUP condition is used. The results will
 * contain the count of each group.
 *
 * ```php
 * // How many invoices are there?
 * $number = Invoices::count();
 *
 * echo "There are ", $number, "\n";
 *
 * // How many paid invoices are there?
 * $number = Invoices::count("inv_status_flag = 1");
 *
 * echo "There are ", $number, " paid invoices\n";
 * ```
 *
 * @param array|string|null $parameters
 *
 * @phpstan-param mvc_model_parameters|string|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, count)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, result, _1, _2;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		ZEPHIR_CPY_WRT(parameters, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(parameters);
	}
	_0 = zephir_array_isset_value_key(parameters, ZEPHIR_INTERNED(_zephir_interned[0], "order"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		zephir_array_unset_key(parameters, ZEPHIR_INTERNED(_zephir_interned[0], "order"), PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "COUNT");
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "rowcount");
	ZEPHIR_CALL_SELF_CACHED(&result, "groupResult", &_zephir_call_cache[0], &_1, &_2, parameters);
	zephir_check_call_status();
	if (Z_TYPE_P(&result) == IS_STRING) {
		RETURN_MM_LONG(zephir_get_intval(&result));
	}
	RETURN_CCTOR(&result);
}

/**
 * Query for a set of records that match the specified conditions
 *
 * ```php
 * // How many invoices are there?
 * $invoices = Invoices::find();
 *
 * echo "There are ", count($invoices), "\n";
 *
 * // How many paid invoices are there?
 * $invoices = Invoices::find(
 *     "inv_status_flag = 1"
 * );
 *
 * echo "There are ", count($invoices), "\n";
 *
 * // Get and print virtual invoices ordered by name
 * $invoices = Invoices::find(
 *     [
 *         "type = 'virtual'",
 *         "order" => "name",
 *     ]
 * );
 *
 * foreach ($invoices as $invoice) {
 *     echo $invoice->inv_title, "\n";
 * }
 *
 * // Get first 100 virtual invoices ordered by name
 * $invoices = Invoices::find(
 *     [
 *         "type = 'virtual'",
 *         "order" => "name",
 *         "limit" => 100,
 *     ]
 * );
 *
 * foreach ($invoices as $invoice) {
 *     echo $invoice->inv_title, "\n";
 * }
 *
 * // encapsulate find it into an running transaction esp. useful for application unit-tests
 * // or complex business logic where we wanna control which transactions are used.
 *
 * $myTransaction = new Transaction(\Phalcon\Di\Di::getDefault());
 * $myTransaction->begin();
 *
 * $newInvoices = new Invoices();
 * $newInvoices->setTransaction($myTransaction);
 *
 * $newInvoices->assign(
 *     [
 *         'name' => 'test',
 *         'type' => 'mechanical',
 *         'year' => 1944,
 *     ]
 * );
 *
 * $newInvoices->save();
 *
 * $resultInsideTransaction = Invoices::find(
 *     [
 *         'name' => 'test',
 *         Model::TRANSACTION_INDEX => $myTransaction,
 *     ]
 * );
 *
 * $resultOutsideTransaction = Invoices::find(['name' => 'test']);
 *
 * foreach ($setInsideTransaction as $invoice) {
 *     echo $invoice->inv_title, "\n";
 * }
 *
 * foreach ($setOutsideTransaction as $invoice) {
 *     echo $invoice->inv_title, "\n";
 * }
 *
 * // reverts all not commited changes
 * $myTransaction->rollback();
 *
 * // creating two different transactions
 * $myTransaction1 = new Transaction(\Phalcon\Di\Di::getDefault());
 * $myTransaction1->begin();
 * $myTransaction2 = new Transaction(\Phalcon\Di\Di::getDefault());
 * $myTransaction2->begin();
 *
 *  // add a new invoices
 * $firstNewInvoices = new Invoices();
 * $firstNewInvoices->setTransaction($myTransaction1);
 * $firstNewInvoices->assign(
 *     [
 *         'name' => 'first-transaction-invoice',
 *         'type' => 'mechanical',
 *         'year' => 1944,
 *     ]
 * );
 * $firstNewInvoices->save();
 *
 * $secondNewInvoices = new Invoices();
 * $secondNewInvoices->setTransaction($myTransaction2);
 * $secondNewInvoices->assign(
 *     [
 *         'name' => 'second-transaction-invoice',
 *         'type' => 'fictional',
 *         'year' => 1984,
 *     ]
 * );
 * $secondNewInvoices->save();
 *
 * // this transaction will find the invoice.
 * $resultInFirstTransaction = Invoices::find(
 *     [
 *         'name'                   => 'first-transaction-invoice',
 *         Model::TRANSACTION_INDEX => $myTransaction1,
 *     ]
 * );
 *
 * // this transaction won't find the invoice.
 * $resultInSecondTransaction = Invoices::find(
 *     [
 *         'name'                   => 'first-transaction-invoice',
 *         Model::TRANSACTION_INDEX => $myTransaction2,
 *     ]
 * );
 *
 * // this transaction won't find the invoice.
 * $resultOutsideAnyExplicitTransaction = Invoices::find(
 *     [
 *         'name' => 'first-transaction-invoice',
 *     ]
 * );
 *
 * // this transaction won't find the invoice.
 * $resultInFirstTransaction = Invoices::find(
 *     [
 *         'name'                   => 'second-transaction-invoice',
 *         Model::TRANSACTION_INDEX => $myTransaction2,
 *     ]
 * );
 *
 * // this transaction will find the invoice.
 * $resultInSecondTransaction = Invoices::find(
 *     [
 *         'name'                   => 'second-transaction-invoice',
 *         Model::TRANSACTION_INDEX => $myTransaction1,
 *     ]
 * );
 *
 * // this transaction won't find the invoice.
 * $resultOutsideAnyExplicitTransaction = Invoices::find(
 *     [
 *         'name' => 'second-transaction-invoice',
 *     ]
 * );
 *
 * $transaction1->rollback();
 * $transaction2->rollback();
 * ```
 *
 * @param array|string|int|null parameters = [
 *     'conditions' => '',
 *     'columns' => '',
 *     'bind' => [],
 *     'bindTypes' => [],
 *     'order' => '',
 *     'limit' => 10,
 *     'offset' => 5,
 *     'group' => 'name, status',
 *     'for_update' => false,
 *     'shared_lock' => false,
 *     'cache' => [
 *         'lifetime' => 3600,
 *         'key' => 'my-find-key'
 *     ],
 *     'hydration' => null
 * ]
 * @return \Phalcon\Mvc\Model\Resultset<int, T>
 *
 * @phpstan-param mvc_model_parameters|int|string|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, find)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _0$$6, _1$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, eager, params, query, resultset, hydration;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&eager);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&resultset);
	ZVAL_UNDEF(&hydration);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	if (Z_TYPE_P(parameters) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&params);
		array_init(&params);
		if (Z_TYPE_P(parameters) != IS_NULL) {
			zephir_array_append(&params, parameters, PH_SEPARATE, "phalcon/Mvc/Model.zep", 1488);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_CPY_WRT(&params, parameters);
	}
	ZEPHIR_CALL_SELF_CACHED(&query, "getPreparedQuery", &_zephir_call_cache[0], &params);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&resultset, &query, "execute", &_zephir_call_cache[1]);
	zephir_check_call_status();
	if (Z_TYPE_P(&resultset) == IS_OBJECT) {
		zephir_memory_observe(&hydration);
		_0$$6 = zephir_array_isset_key_fetch(&hydration, &params, ZEPHIR_INTERNED(_zephir_interned[0], "hydration"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_0$$6) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &resultset, "setHydrateMode", &_zephir_call_cache[2], &hydration);
			zephir_check_call_status();
		}
		zephir_memory_observe(&eager);
		_1$$6 = zephir_array_isset_key_fetch(&eager, &params, ZEPHIR_INTERNED(_zephir_interned[1], "eager"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$6) {
			ZEPHIR_CALL_SELF_CACHED(NULL, "loadEager", &_zephir_call_cache[3], &resultset, &eager, &params);
			zephir_check_call_status();
		}
	}
	RETURN_CCTOR(&resultset);
}

/**
 * Query the first record that matches the specified conditions
 *
 * ```php
 * // What's the first invoice in invoices table?
 * $invoice = Invoices::findFirst();
 *
 * echo "The invoice name is ", $invoice->inv_title;
 *
 * // What's the first paid invoice in invoices table?
 * $invoice = Invoices::findFirst(
 *     "inv_status_flag = 1"
 * );
 *
 * echo "The first paid invoice name is ", $invoice->inv_title;
 *
 * // Get first virtual invoice ordered by name
 * $invoice = Invoices::findFirst(
 *     [
 *         "type = 'virtual'",
 *         "order" => "name",
 *     ]
 * );
 *
 * echo "The first virtual invoice name is ", $invoice->inv_title;
 *
 * // behavior with transaction
 * $myTransaction = new Transaction(\Phalcon\Di\Di::getDefault());
 * $myTransaction->begin();
 *
 * $newInvoices = new Invoices();
 * $newInvoices->setTransaction($myTransaction);
 * $newInvoices->assign(
 *     [
 *         'name' => 'test',
 *         'type' => 'mechanical',
 *         'year' => 1944,
 *     ]
 * );
 * $newInvoices->save();
 *
 * $findsAInvoices = Invoices::findFirst(
 *     [
 *         'name'                   => 'test',
 *         Model::TRANSACTION_INDEX => $myTransaction,
 *     ]
 * );
 *
 * $doesNotFindAInvoices = Invoices::findFirst(
 *     [
 *         'name' => 'test',
 *     ]
 * );
 *
 * var_dump($findAInvoices);
 * var_dump($doesNotFindAInvoices);
 *
 * $transaction->commit();
 *
 * $doesFindTheInvoicesNow = Invoices::findFirst(
 *     [
 *         'name' => 'test',
 *     ]
 * );
 * ```
 *
 * @param array|string|int|null parameters = [
 *     'conditions' => '',
 *     'columns' => '',
 *     'bind' => [],
 *     'bindTypes' => [],
 *     'order' => '',
 *     'limit' => 10,
 *     'offset' => 5,
 *     'group' => 'name, status',
 *     'for_update' => false,
 *     'shared_lock' => false,
 *     'cache' => [
 *         'lifetime' => 3600,
 *         'key' => 'my-find-key'
 *     ],
 *     'hydration' => null
 * ]
 *
 * @return T|\Phalcon\Mvc\Model\Row|null
 *
 * @phpstan-param mvc_model_parameters|scalar|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, findFirst)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _0, _5;
	zval params;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, eager, query, resultset, _4, _1$$5, _2$$6, _3$$6;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&eager);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&resultset);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_1$$5);
	ZVAL_UNDEF(&_2$$6);
	ZVAL_UNDEF(&_3$$6);
	ZVAL_UNDEF(&params);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	ZEPHIR_INIT_VAR(&params);
	array_init(&params);
	if (Z_TYPE_P(parameters) == IS_NULL) {
		ZEPHIR_INIT_NVAR(&params);
		array_init(&params);
	} else if (Z_TYPE_P(parameters) == IS_ARRAY) {
		if (UNEXPECTED(Z_TYPE_P(parameters) != IS_ARRAY)) {
			zephir_throw_variable_type_error(parameters, "params", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&params, parameters);
	} else {
		_0 = Z_TYPE_P(parameters) == IS_STRING;
		if (!(_0)) {
			_0 = zephir_is_numeric(parameters);
		}
		if (_0) {
			ZEPHIR_INIT_VAR(&_1$$5);
			zephir_create_array(&_1$$5, 1, 0);
			zephir_array_fast_append(&_1$$5, parameters);
			ZEPHIR_CPY_WRT(&params, &_1$$5);
		} else {
			ZEPHIR_INIT_VAR(&_2$$6);
			object_init_ex(&_2$$6, phalcon_mvc_model_exceptions_invalidfindparameters_ce);
			zephir_constructor_start(&_2$$6);
			ZEPHIR_INIT_VAR(&_3$$6);
			zephir_get_called_class(&_3$$6);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$6, "__construct", &_zephir_call_cache[0], &_3$$6);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$6);
			zephir_throw_exception_debug(&_2$$6, "phalcon/Mvc/Model.zep", 1622);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZVAL_LONG(&_4, 1);
	ZEPHIR_CALL_SELF_CACHED(&query, "getPreparedQuery", &_zephir_call_cache[1], &params, &_4);
	zephir_check_call_status();
	zephir_memory_observe(&eager);
	_5 = zephir_array_isset_key_fetch(&eager, &params, ZEPHIR_INTERNED(_zephir_interned[0], "eager"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		ZEPHIR_CALL_METHOD_CACHED(&resultset, &query, "execute", &_zephir_call_cache[2]);
		zephir_check_call_status();
		if (Z_TYPE_P(&resultset) == IS_OBJECT) {
			ZEPHIR_CALL_SELF_CACHED(NULL, "loadEager", &_zephir_call_cache[3], &resultset, &eager, &params);
			zephir_check_call_status();
			ZEPHIR_RETURN_CALL_METHOD_CACHED(&resultset, "getFirst", &_zephir_call_cache[4]);
			zephir_check_call_status();
			RETURN_MM();
		}
		RETURN_CCTOR(&resultset);
	}
	ZVAL_BOOL(&_4, 1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setUniqueRow", &_zephir_call_cache[5], &_4);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&query, "execute", &_zephir_call_cache[6]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the maximum value of a column for a result-set of rows that match
 * the specified conditions
 *
 * ```php
 * // What is the maximum invoice id?
 * $id = Invoices::maximum(
 *     [
 *         "column" => "id",
 *     ]
 * );
 *
 * echo "The maximum invoice id is: ", $id, "\n";
 *
 * // What is the maximum id of paid invoices?
 * $sum = Invoices::maximum(
 *     [
 *         "inv_status_flag = 1",
 *         "column" => "id",
 *     ]
 * );
 *
 * echo "The maximum invoice id of paid invoices is ", $id, "\n";
 * ```
 *
 * @param array parameters
 * @return mixed
 *
 * @phpstan-param mvc_model_parameters|string|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, maximum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, _0, _1;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "MAX");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "maximum");
	ZEPHIR_RETURN_CALL_SELF_CACHED("groupResult", &_zephir_call_cache[0], &_0, &_1, parameters);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the minimum value of a column for a result-set of rows that match
 * the specified conditions
 *
 * ```php
 * // What is the minimum invoice id?
 * $id = Invoices::minimum(
 *     [
 *         "column" => "id",
 *     ]
 * );
 *
 * echo "The minimum invoice id is: ", $id;
 *
 * // What is the minimum id of paid invoices?
 * $sum = Invoices::minimum(
 *     [
 *         "inv_status_flag = 1",
 *         "column" => "id",
 *     ]
 * );
 *
 * echo "The minimum invoice id of paid invoices is ", $id;
 * ```
 *
 * @param array parameters
 *
 * @phpstan-param mvc_model_parameters|string|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, minimum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, _0, _1;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "MIN");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "minimum");
	ZEPHIR_RETURN_CALL_SELF_CACHED("groupResult", &_zephir_call_cache[0], &_0, &_1, parameters);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Create a criteria for a specific model
 */
PHP_METHOD(Phalcon_Mvc_Model, query)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *container = NULL, container_sub, __$null, criteria, _3, _0$$4, _1$$4, _2$$5;

	ZVAL_UNDEF(&container_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&criteria);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 0, 1, &container);
	if (!container) {
		container = &container_sub;
		ZEPHIR_CPY_WRT(container, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(container);
	}
	if (Z_TYPE_P(container) != IS_OBJECT) {
		ZEPHIR_CALL_CE_STATIC_CACHED(container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_VAR(&criteria);
	if (zephir_instance_of_ev(container, phalcon_di_diinterface_ce)) {
		ZEPHIR_RESOLVE_METHOD_CACHED(container, "get", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_1$$4);
		ZVAL_STRING(&_1$$4, "Phalcon\\Mvc\\Model\\Criteria");
		ZEPHIR_CALL_METHOD_CACHED(&_0$$4, container, "get", &_zephir_call_cache[1], &_1$$4);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&criteria, &_0$$4);
	} else {
		ZEPHIR_INIT_VAR(&_2$$5);
		object_init_ex(&_2$$5, phalcon_mvc_model_criteria_ce);
		if (zephir_has_constructor(&_2$$5)) {
			zephir_constructor_start(&_2$$5);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$5);
		}

		ZEPHIR_CPY_WRT(&criteria, &_2$$5);
		ZEPHIR_INIT_NVAR(&_2$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &criteria, "setDI", &_zephir_call_cache[3], container);
		zephir_check_call_status();
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&criteria, "setModelName", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_get_called_class(&_3);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &criteria, "setModelName", &_zephir_call_cache[4], &_3);
	zephir_check_call_status();
	RETURN_CCTOR(&criteria);
}

/**
 * Calculates the sum on a column for a result-set of rows that match the
 * specified conditions
 *
 * ```php
 * // How much are all invoices?
 * $sum = Invoices::sum(
 *     [
 *         "column" => "inv_total",
 *     ]
 * );
 *
 * echo "The total price of invoices is ", $sum, "\n";
 *
 * // How much are paid invoices?
 * $sum = Invoices::sum(
 *     [
 *         "inv_status_flag = 1",
 *         "column" => "inv_total",
 *     ]
 * );
 *
 * echo "The total price of paid invoices is  ", $sum, "\n";
 * ```
 *
 * @param array parameters
 * @return double | ResultsetInterface
 *
 * @phpstan-param mvc_model_parameters|string|null $parameters
 */
PHP_METHOD(Phalcon_Mvc_Model, sum)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *parameters = NULL, parameters_sub, __$null, result, _0, _1;

	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_fetch_params(1, 0, 1, &parameters);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "SUM");
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "sumatory");
	ZEPHIR_CALL_SELF_CACHED(&result, "groupResult", &_zephir_call_cache[0], &_0, &_1, parameters);
	zephir_check_call_status();
	if (Z_TYPE_P(&result) == IS_STRING) {
		RETURN_MM_DOUBLE(zephir_get_doubleval(&result));
	}
	if (Z_TYPE_P(&result) == IS_NULL) {
		RETURN_MM_DOUBLE(0.0);
	}
	RETURN_CCTOR(&result);
}

/**
 * Generate a PHQL SELECT statement for an aggregate
 *
 * @param string functionName
 * @param string alias
 * @param array|string|null parameters
 *
 * @return int|float|string|null|ResultsetInterface
 */
PHP_METHOD(Phalcon_Mvc_Model, groupResult)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zend_bool _2, _3, _5, _6, _8, _9, _4$$8, _7$$13;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval functionName_zv, alias_zv, *parameters = NULL, parameters_sub, __$null, params, distinctColumn, groupColumn, columns, resultset, cache, firstRow, groupColumns, builder, query, container, manager, transaction, bindParams, bindTypes, _0, _1, _10;
	zend_string *functionName = NULL, *alias = NULL;

	ZVAL_UNDEF(&functionName_zv);
	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&parameters_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&distinctColumn);
	ZVAL_UNDEF(&groupColumn);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&resultset);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&firstRow);
	ZVAL_UNDEF(&groupColumns);
	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&transaction);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_10);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_STR(functionName)
		Z_PARAM_STR(alias)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(parameters)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);
	if (ZEND_NUM_ARGS() > 2) {
		parameters = ZEND_CALL_ARG(execute_data, 3);
	}
	zephir_memory_observe(&functionName_zv);
	ZVAL_STR_COPY(&functionName_zv, functionName);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	if (!parameters) {
		parameters = &parameters_sub;
		parameters = &__$null;
	}
	ZEPHIR_INIT_VAR(&bindParams);
	array_init(&bindParams);
	ZEPHIR_INIT_VAR(&bindTypes);
	array_init(&bindTypes);
	ZEPHIR_CALL_CE_STATIC_CACHED(&container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(&_0, &container, "getShared", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_0);
	if (Z_TYPE_P(parameters) != IS_ARRAY) {
		ZEPHIR_INIT_VAR(&params);
		array_init(&params);
		if (Z_TYPE_P(parameters) != IS_NULL) {
			zephir_array_append(&params, parameters, PH_SEPARATE, "phalcon/Mvc/Model.zep", 1828);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_CPY_WRT(&params, parameters);
	}
	zephir_memory_observe(&groupColumn);
	_2 = zephir_array_isset_key_fetch(&groupColumn, &params, ZEPHIR_INTERNED(_zephir_interned[0], "column"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_2)) {
		ZEPHIR_INIT_NVAR(&groupColumn);
		ZVAL_STRING(&groupColumn, "*");
	}
	zephir_memory_observe(&distinctColumn);
	_3 = zephir_array_isset_key_fetch(&distinctColumn, &params, ZEPHIR_INTERNED(_zephir_interned[1], "distinct"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		ZEPHIR_INIT_VAR(&columns);
		ZEPHIR_CONCAT_VSVSV(&columns, &functionName_zv, "(DISTINCT ", &distinctColumn, ") AS ", &alias_zv);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		zephir_memory_observe(&groupColumns);
		_4$$8 = zephir_array_isset_key_fetch(&groupColumns, &params, ZEPHIR_INTERNED(_zephir_interned[2], "group"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&columns);
		if (_4$$8) {
			ZEPHIR_CONCAT_VSVSVSV(&columns, &groupColumns, ", ", &functionName_zv, "(", &groupColumn, ") AS ", &alias_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_CONCAT_VSVSV(&columns, &functionName_zv, "(", &groupColumn, ") AS ", &alias_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, &manager, "createBuilder", &_zephir_call_cache[2], &params);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&builder, &_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "columns", &_zephir_call_cache[3], &columns);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&builder, "from", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	zephir_get_called_class(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "from", &_zephir_call_cache[4], &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, &builder, "getQuery", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&query, &_0);
	zephir_memory_observe(&transaction);
	_5 = zephir_array_isset_key_fetch(&transaction, &params, ZEPHIR_INTERNED(_zephir_interned[3], "transaction"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		if (zephir_instance_of_ev(&transaction, phalcon_mvc_model_transactioninterface_ce)) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setTransaction", &_zephir_call_cache[6], &transaction);
			zephir_check_call_status();
		}
	}
	_6 = zephir_array_isset_value_key(&params, ZEPHIR_INTERNED(_zephir_interned[4], "bind"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		ZEPHIR_OBS_NVAR(&bindParams);
		zephir_array_fetch_key(&bindParams, &params, ZEPHIR_INTERNED(_zephir_interned[4], "bind"), PH_NOISY, "phalcon/Mvc/Model.zep", 1871);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7$$13 = zephir_array_isset_value_key(&params, ZEPHIR_INTERNED(_zephir_interned[5], "bindTypes"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_7$$13) {
			ZEPHIR_OBS_NVAR(&bindTypes);
			zephir_array_fetch_key(&bindTypes, &params, ZEPHIR_INTERNED(_zephir_interned[5], "bindTypes"), PH_NOISY, "phalcon/Mvc/Model.zep", 1874);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_memory_observe(&cache);
	_8 = zephir_array_isset_key_fetch(&cache, &params, ZEPHIR_INTERNED(_zephir_interned[6], "cache"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_8) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "cache", &_zephir_call_cache[7], &cache);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&resultset, &query, "execute", &_zephir_call_cache[8], &bindParams, &bindTypes);
	zephir_check_call_status();
	_9 = zephir_array_isset_value_key(&params, ZEPHIR_INTERNED(_zephir_interned[2], "group"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_9) {
		RETURN_CCTOR(&resultset);
	}
	ZEPHIR_CALL_METHOD_CACHED(&firstRow, &resultset, "getFirst", &_zephir_call_cache[9]);
	zephir_check_call_status();
	zephir_memory_observe(&_10);
	zephir_read_property_zval(&_10, &firstRow, &alias_zv, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_10);
}

/**
 * Try to check if the query must invoke a finder
 *
 * @return ModelInterface[]|ModelInterface|bool
 *
 * @phpstan-param array<array-key, mixed> $arguments
 * @phpstan-return false|int|ResultsetInterface|Row|static|null
 */
PHP_METHOD(Phalcon_Mvc_Model, invokeFinder)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zend_class_entry *_16;
	zend_bool _1, _4, _9, _5$$10, _6$$12;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments, _12$$14;
	zval method_zv, *arguments_param = NULL, extraMethod, type, modelName, value, model, attributes, field, extraMethodFirst, metaData, params, _0, _15, _2$$7, _3$$7, _7$$13, _8$$13, _10$$14, _11$$14, _13$$15, _14$$15;
	zend_string *method = NULL;

	ZVAL_UNDEF(&method_zv);
	ZVAL_UNDEF(&extraMethod);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&modelName);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&model);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&extraMethodFirst);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&params);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_2$$7);
	ZVAL_UNDEF(&_3$$7);
	ZVAL_UNDEF(&_7$$13);
	ZVAL_UNDEF(&_8$$13);
	ZVAL_UNDEF(&_10$$14);
	ZVAL_UNDEF(&_11$$14);
	ZVAL_UNDEF(&_13$$15);
	ZVAL_UNDEF(&_14$$15);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&_12$$14);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(method)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	arguments_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&method_zv);
	ZVAL_STR_COPY(&method_zv, method);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_INIT_VAR(&extraMethod);
	ZVAL_NULL(&extraMethod);
	if (zephir_start_with_str(&method_zv, SL("findFirstBy"))) {
		ZEPHIR_INIT_VAR(&type);
		ZVAL_STRING(&type, "findFirst");
		ZEPHIR_INIT_NVAR(&extraMethod);
		zephir_substr(&extraMethod, &method_zv, 11 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
	} else if (zephir_start_with_str(&method_zv, SL("findBy"))) {
		ZEPHIR_INIT_NVAR(&type);
		ZVAL_STRING(&type, "find");
		ZEPHIR_INIT_NVAR(&extraMethod);
		zephir_substr(&extraMethod, &method_zv, 6 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
	} else if (zephir_start_with_str(&method_zv, SL("countBy"))) {
		ZEPHIR_INIT_NVAR(&type);
		ZVAL_STRING(&type, "count");
		ZEPHIR_INIT_NVAR(&extraMethod);
		zephir_substr(&extraMethod, &method_zv, 7 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
	}
	ZEPHIR_INIT_VAR(&modelName);
	zephir_get_called_class(&modelName);
	if (!(zephir_is_true(&extraMethod))) {
		RETURN_MM_BOOL(0);
	}
	ZVAL_LONG(&_0, 0);
	_1 = zephir_array_key_exists(&arguments, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_1))) {
		ZEPHIR_INIT_VAR(&_2$$7);
		object_init_ex(&_2$$7, phalcon_mvc_model_exceptions_staticmethodrequiresoneargument_ce);
		zephir_constructor_start(&_2$$7);
		ZEPHIR_INIT_VAR(&_3$$7);
		zephir_get_called_class(&_3$$7);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$7, "__construct", &_zephir_call_cache[0], &method_zv, &_3$$7);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$7);
		zephir_throw_exception_debug(&_2$$7, "phalcon/Mvc/Model.zep", 1954);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&model);
	ZEPHIR_LAST_CALL_STATUS = zephir_create_instance(&model, &modelName);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&metaData, &model, "getModelsMetaData", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&attributes, &metaData, "getReverseColumnMap", &_zephir_call_cache[2], &model);
	zephir_check_call_status();
	if (Z_TYPE_P(&attributes) != IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&attributes, &metaData, "getDataTypes", &_zephir_call_cache[3], &model);
		zephir_check_call_status();
	}
	_4 = zephir_array_isset_value(&attributes, &extraMethod);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		ZEPHIR_CPY_WRT(&field, &extraMethod);
	} else {
		ZEPHIR_CALL_FUNCTION(&extraMethodFirst, "lcfirst", NULL, 57, &extraMethod);
		zephir_check_call_status();
		_5$$10 = zephir_array_isset_value(&attributes, &extraMethodFirst);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_5$$10) {
			ZEPHIR_CPY_WRT(&field, &extraMethodFirst);
		} else {
			ZEPHIR_INIT_NVAR(&field);
			zephir_uncamelize(&field, &extraMethod, NULL );
			_6$$12 = zephir_array_isset_value(&attributes, &field);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_6$$12))) {
				ZEPHIR_INIT_VAR(&_7$$13);
				object_init_ex(&_7$$13, phalcon_mvc_model_exceptions_cannotresolveattribute_ce);
				zephir_constructor_start(&_7$$13);
				ZEPHIR_INIT_VAR(&_8$$13);
				zephir_get_called_class(&_8$$13);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$13, "__construct", &_zephir_call_cache[4], &extraMethod, &_8$$13);
				zephir_check_call_status();
				zephir_constructor_finish(&_7$$13);
				zephir_throw_exception_debug(&_7$$13, "phalcon/Mvc/Model.zep", 1989);
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	zephir_memory_observe(&value);
	_9 = zephir_array_isset_long_fetch(&value, &arguments, 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&params);
	if (Z_TYPE_P(&value) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_10$$14);
		zephir_create_array(&_10$$14, 2, 0);
		ZEPHIR_INIT_VAR(&_11$$14);
		ZEPHIR_CONCAT_SVS(&_11$$14, "[", &field, "] = ?0");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_10$$14, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), &_11$$14, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_VAR(&_12$$14);
		zephir_create_array(&_12$$14, 1, 0);
		zephir_array_fast_append(&_12$$14, &value);
		zephir_array_update_key(&_10$$14, ZEPHIR_INTERNED(_zephir_interned[1], "bind"), &_12$$14, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&params, &_10$$14);
	} else {
		ZEPHIR_INIT_VAR(&_13$$15);
		zephir_create_array(&_13$$15, 1, 0);
		ZEPHIR_INIT_VAR(&_14$$15);
		ZEPHIR_CONCAT_SVS(&_14$$15, "[", &field, "] IS NULL");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_13$$15, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), &_14$$15, PH_COPY | PH_SEPARATE);
		ZEPHIR_CPY_WRT(&params, &_13$$15);
	}
	zephir_array_unset_long(&arguments, 0, PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_unset_key(&arguments, ZEPHIR_INTERNED(_zephir_interned[0], "conditions"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_unset_key(&arguments, ZEPHIR_INTERNED(_zephir_interned[1], "bind"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_15);
	zephir_fast_array_merge(&_15, &params, &arguments);
	ZEPHIR_CPY_WRT(&params, &_15);
	_16 = zephir_fetch_class(&modelName);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_CE_STATIC_ZVAL(_16, &type, NULL, 0, &params);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * shared prepare query logic for find and findFirst method
 *
 * @phpstan-param int|null $limit
 */
PHP_METHOD(Phalcon_Mvc_Model, getPreparedQuery)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zend_bool _2, _6, _7, _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *params, params_sub, *limit = NULL, limit_sub, __$null, builder, bindParams, bindTypes, transaction, cache, manager, query, container, _0, _1, _3$$5, _5$$7;

	ZVAL_UNDEF(&params_sub);
	ZVAL_UNDEF(&limit_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&builder);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&transaction);
	ZVAL_UNDEF(&cache);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&query);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_5$$7);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_ZVAL(params)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(limit)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 1, &params, &limit);
	if (!limit) {
		limit = &limit_sub;
		limit = &__$null;
	}
	ZEPHIR_CALL_CE_STATIC_CACHED(&container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(&_0, &container, "getShared", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, &manager, "createBuilder", &_zephir_call_cache[2], params);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&builder, &_0);
	ZEPHIR_RESOLVE_METHOD_CACHED(&builder, "from", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	zephir_get_called_class(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "from", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	if (Z_TYPE_P(limit) != IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &builder, "limit", &_zephir_call_cache[4], limit);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_0, &builder, "getQuery", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&query, &_0);
	zephir_memory_observe(&bindParams);
	_2 = zephir_array_isset_key_fetch(&bindParams, params, ZEPHIR_INTERNED(_zephir_interned[0], "bind"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		if (Z_TYPE_P(&bindParams) == IS_ARRAY) {
			ZVAL_BOOL(&_3$$5, 1);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setBindParams", &_zephir_call_cache[6], &bindParams, &_3$$5);
			zephir_check_call_status();
		}
		zephir_memory_observe(&bindTypes);
		_4$$4 = zephir_array_isset_key_fetch(&bindTypes, params, ZEPHIR_INTERNED(_zephir_interned[1], "bindTypes"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_4$$4) {
			if (Z_TYPE_P(&bindTypes) == IS_ARRAY) {
				ZVAL_BOOL(&_5$$7, 1);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setBindTypes", &_zephir_call_cache[7], &bindTypes, &_5$$7);
				zephir_check_call_status();
			}
		}
	}
	zephir_memory_observe(&transaction);
	_6 = zephir_array_isset_key_fetch(&transaction, params, ZEPHIR_INTERNED(_zephir_interned[2], "transaction"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_6) {
		if (zephir_instance_of_ev(&transaction, phalcon_mvc_model_transactioninterface_ce)) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "setTransaction", &_zephir_call_cache[8], &transaction);
			zephir_check_call_status();
		}
	}
	zephir_memory_observe(&cache);
	_7 = zephir_array_isset_key_fetch(&cache, params, ZEPHIR_INTERNED(_zephir_interned[3], "cache"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_7) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &query, "cache", &_zephir_call_cache[9], &cache);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&query);
}

/**
 * shared prepare query logic for find and findFirst method
 *
 * @phpstan-param object $resultset
 * @phpstan-param mvc_model_parameters $params
 */
PHP_METHOD(Phalcon_Mvc_Model, loadEager)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[13];
	zend_bool _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval params;
	zval *resultset, resultset_sub, *eager, eager_sub, *params_param = NULL, container, hydration, loader, manager, _5, _6, _0$$3, _1$$4, _2$$4, _4$$6;

	ZVAL_UNDEF(&resultset_sub);
	ZVAL_UNDEF(&eager_sub);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&hydration);
	ZVAL_UNDEF(&loader);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&params);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_ZVAL(resultset)
		Z_PARAM_ZVAL(eager)
		ZEPHIR_Z_PARAM_ARRAY(params, params_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 13, __func__);
	zephir_fetch_params(1, 3, 0, &resultset, &eager, &params_param);
	zephir_get_arrval(&params, params_param);
	if (UNEXPECTED(Z_TYPE_P(eager) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_model_exceptions_invalideagerparameter_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/Model.zep", 2098);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!((zephir_instance_of_ev(resultset, phalcon_mvc_model_resultset_simple_ce))))) {
		ZEPHIR_INIT_VAR(&_1$$4);
		object_init_ex(&_1$$4, phalcon_mvc_model_exceptions_unsupportedeagerresultset_ce);
		zephir_constructor_start(&_1$$4);
		ZEPHIR_INIT_VAR(&_2$$4);
		zephir_get_class(&_2$$4, resultset, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$4, "__construct", &_zephir_call_cache[1], &_2$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$4);
		zephir_throw_exception_debug(&_1$$4, "phalcon/Mvc/Model.zep", 2102);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&hydration);
	_3 = zephir_array_isset_key_fetch(&hydration, &params, ZEPHIR_INTERNED(_zephir_interned[0], "hydration"), 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_3) {
		if (UNEXPECTED(!ZEPHIR_IS_LONG_IDENTICAL(&hydration, 0))) {
			ZEPHIR_INIT_VAR(&_4$$6);
			object_init_ex(&_4$$6, phalcon_mvc_model_exceptions_unsupportedeagerhydration_ce);
			zephir_constructor_start(&_4$$6);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$6, "__construct", &_zephir_call_cache[2]);
			zephir_check_call_status();
			zephir_constructor_finish(&_4$$6);
			zephir_throw_exception_debug(&_4$$6, "phalcon/Mvc/Model.zep", 2107);
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_CE_STATIC_CACHED(&container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	ZVAL_STRING(&_6, "modelsManager");
	ZEPHIR_CALL_METHOD_CACHED(&_5, &container, "getShared", &_zephir_call_cache[4], &_6);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_5);
	ZEPHIR_INIT_NVAR(&_6);
	object_init_ex(&_6, phalcon_mvc_model_eager_loader_ce);
	zephir_constructor_start(&_6);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_6, "__construct", &_zephir_call_cache[5], &manager);
	zephir_check_call_status();
	zephir_constructor_finish(&_6);
	ZEPHIR_CPY_WRT(&loader, &_6);
	ZEPHIR_INIT_NVAR(&_6);
	ZEPHIR_RESOLVE_METHOD_CACHED(&loader, "loadResultset", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_6);
	zephir_get_called_class(&_6);
	ZEPHIR_CALL_CE_STATIC_CACHED(&_5, phalcon_mvc_model_eager_pathtree_ce, "parse", &_zephir_call_cache[7], eager);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &loader, "loadResultset", &_zephir_call_cache[6], resultset, &_6, &_5);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Setups a behavior in a model
 *
 *```php
 * use Phalcon\Mvc\Model;
 * use Phalcon\Mvc\Model\Behavior\Timestampable;
 *
 * class Invoices extends Model
 * {
 *     public function initialize()
 *     {
 *         $this->addBehavior(
 *             new Timestampable(
 *                 [
 *                     "beforeCreate" => [
 *                         "field"  => "created_at",
 *                         "format" => "Y-m-d",
 *                     ],
 *                 ]
 *             )
 *         );
 *
 *         $this->addBehavior(
 *             new Timestampable(
 *                 [
 *                     "beforeUpdate" => [
 *                         "field"  => "updated_at",
 *                         "format" => "Y-m-d",
 *                     ],
 *                 ]
 *             )
 *         );
 *     }
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, addBehavior)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *behavior, behavior_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&behavior_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(behavior, phalcon_mvc_model_behaviorinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &behavior);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "addBehavior", &_zephir_call_cache[0], this_ptr, behavior);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Appends a customized message on the validation process
 *
 * ```php
 * use Phalcon\Mvc\Model;
 * use Phalcon\Messages\Message as Message;
 *
 * class Invoices extends Model
 * {
 *     public function beforeSave()
 *     {
 *         if ($this->name === "Peter") {
 *             $message = new Message(
 *                 "Sorry, but an invoice cannot be named Peter"
 *             );
 *
 *             $this->appendMessage($message);
 *         }
 *     }
 * }
 * ```
 */
PHP_METHOD(Phalcon_Mvc_Model, appendMessage)
{
	zval *message, message_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&message_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(message, phalcon_messages_messageinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &message);
	zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "errorMessages"), 1025, message);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Append messages to this model from another Model.
 */
PHP_METHOD(Phalcon_Mvc_Model, appendMessagesFrom)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zval _4$$5;
	zephir_foreach_cursor _3$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *model, model_sub, messages, message, _0$$3, *_2$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&messages);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_4$$5);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(model)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &model);
	ZEPHIR_CALL_METHOD_CACHED(&messages, model, "getMessages", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (0 == ZEPHIR_IS_EMPTY(&messages)) {
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, &messages, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_3$$3, 0, NULL);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&message);
			ZVAL_COPY_DEREF(&message, _2$$3);
				if (Z_TYPE_P(&message) == IS_OBJECT) {
					ZEPHIR_RESOLVE_METHOD_CACHED(&message, "setMetaData", &_zephir_call_cache[1]);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&_4$$5);
					zephir_create_array(&_4$$5, 1, 0);
					zephir_array_update_key(&_4$$5, ZEPHIR_INTERNED(_zephir_interned[0], "model"), model, PH_COPY | PH_SEPARATE);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &message, "setMetaData", &_zephir_call_cache[1], &_4$$5);
					zephir_check_call_status();
				}
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessage", &_zephir_call_cache[2], &message);
				zephir_check_call_status();
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Assigns values to a model from an array
 *
 * ```php
 * $invoice->assign(
 *     [
 *         "type" => "mechanical",
 *         "name" => "Test Invoice",
 *         "year" => 1952,
 *     ]
 * );
 *
 * // Assign by db row, column map needed
 * $invoice->assign(
 *     $dbRow,
 *     [
 *         "db_type" => "type",
 *         "db_name" => "name",
 *         "db_year" => "year",
 *     ]
 * );
 *
 * // Allow assign only name and year
 * $invoice->assign(
 *     $_POST,
 *     [
 *         "name",
 *         "year",
 *     ]
 * );
 *
 * // By default assign method will use setters if exist, you can disable it by using ini_set to directly use properties
 *
 * ini_set("phalcon.orm.disable_assign_setters", true);
 *
 * $invoice->assign(
 *     $_POST,
 *     [
 *         "name",
 *         "year",
 *     ]
 * );
 * ```
 *
 * @param array data
 * @param mixed whiteList
 * @param mixed dataColumnMap Array to transform keys of data to another
 *
 * @return ModelInterface
 *
 * @phpstan-param mvc_model_data $data
 */
PHP_METHOD(Phalcon_Mvc_Model, assign)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[26];
	zend_bool _6$$4, _12$$10, _13$$10, _14$$10, _23$$10, _18$$12, _24$$16, _25$$16, _26$$16, _27$$16;
	zephir_foreach_cursor _11, _5$$3;
	HashPosition _9, _2$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, *whiteList = NULL, whiteList_sub, *dataColumnMap = NULL, dataColumnMap_sub, __$null, key, keyMapped, value, attribute, attributeField, metaData, columnMap, disableAssignSetters, rawValues, _0, _7, _8, *_10, _1$$3, *_3$$3, _4$$3, _15$$10, _16$$10, _17$$11, _19$$13, _20$$13, _21$$14, _22$$14, _28$$16;
	zval data, dataMapped;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&dataMapped);
	ZVAL_UNDEF(&whiteList_sub);
	ZVAL_UNDEF(&dataColumnMap_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&keyMapped);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&disableAssignSetters);
	ZVAL_UNDEF(&rawValues);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_15$$10);
	ZVAL_UNDEF(&_16$$10);
	ZVAL_UNDEF(&_17$$11);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_21$$14);
	ZVAL_UNDEF(&_22$$14);
	ZVAL_UNDEF(&_28$$16);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 3)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(whiteList)
		Z_PARAM_ZVAL_OR_NULL(dataColumnMap)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 26, __func__);
	zephir_fetch_params(1, 1, 2, &data_param, &whiteList, &dataColumnMap);
	zephir_get_arrval(&data, data_param);
	if (!whiteList) {
		whiteList = &whiteList_sub;
		whiteList = &__$null;
	}
	if (!dataColumnMap) {
		dataColumnMap = &dataColumnMap_sub;
		dataColumnMap = &__$null;
	}
	ZEPHIR_INIT_VAR(&rawValues);
	array_init(&rawValues);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "rawValues"), 1026, &rawValues);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "orm.disable_assign_setters");
	ZEPHIR_CALL_CE_STATIC_CACHED(&disableAssignSetters, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	if (Z_TYPE_P(dataColumnMap) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&dataMapped);
		array_init(&dataMapped);
		ZEPHIR_INIT_NVAR(&_1$$3);
		_2$$3 = zephir_foreach_init(&_1$$3, &data, 0);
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
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _3$$3);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_4$$3);
				ZEPHIR_OBS_NVAR(&keyMapped);
				_6$$4 = zephir_array_isset_fetch(&keyMapped, dataColumnMap, &key, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_6$$4) {
					zephir_array_update_zval(&dataMapped, &keyMapped, &value, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_1$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		if (UNEXPECTED(Z_TYPE_P(&data) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&data, "dataMapped", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&dataMapped, &data);
	}
	if (ZEPHIR_IS_EMPTY(&dataMapped)) {
		RETURN_THIS();
	}
	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_7, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_0);
	zephir_check_call_status();
	if (zephir_is_true(&_7)) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[3], this_ptr);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&columnMap);
		ZVAL_NULL(&columnMap);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_8, &metaData, "getAttributes", &_zephir_call_cache[4], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_9 = zephir_foreach_init(&_0, &_8, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_11 = zephir_foreach_cursor_at(&_0, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_0, &_11, 0, NULL);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _10);
			_12$$10 = Z_TYPE_P(&columnMap) == IS_ARRAY;
			if (_12$$10) {
				_13$$10 = zephir_array_isset_value(&columnMap, &attribute);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_12$$10 = !(_13$$10);
			}
			_14$$10 = _12$$10;
			if (_14$$10) {
				ZEPHIR_INIT_NVAR(&_16$$10);
				ZVAL_STRING(&_16$$10, "orm.case_insensitive_column_map");
				ZEPHIR_CALL_CE_STATIC_CACHED(&_15$$10, phalcon_support_settings_ce, "get", &_zephir_call_cache[5], &_16$$10);
				zephir_check_call_status();
				_14$$10 = zephir_is_true(&_15$$10);
			}
			if (_14$$10) {
				ZEPHIR_CALL_CE_STATIC_CACHED(&_17$$11, phalcon_mvc_model_hydration_caseinsensitivecolumnmap_ce, "caseInsensitiveColumnMap", &_zephir_call_cache[6], &columnMap, &attribute);
				zephir_check_call_status();
				ZEPHIR_CPY_WRT(&attribute, &_17$$11);
			}
			if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
				ZEPHIR_OBS_NVAR(&attributeField);
				_18$$12 = zephir_array_isset_fetch(&attributeField, &columnMap, &attribute, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_18$$12)) {
					ZEPHIR_INIT_NVAR(&_20$$13);
					ZVAL_STRING(&_20$$13, "orm.ignore_unknown_columns");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_19$$13, phalcon_support_settings_ce, "get", &_zephir_call_cache[7], &_20$$13);
					zephir_check_call_status();
					if (UNEXPECTED(!zephir_is_true(&_19$$13))) {
						ZEPHIR_INIT_NVAR(&_21$$14);
						object_init_ex(&_21$$14, phalcon_mvc_model_exceptions_columnnotinmap_ce);
						zephir_constructor_start(&_21$$14);
						ZEPHIR_INIT_NVAR(&_22$$14);
						zephir_get_class(&_22$$14, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_21$$14, "__construct", &_zephir_call_cache[8], &attribute, &_22$$14);
						zephir_check_call_status();
						zephir_constructor_finish(&_21$$14);
						zephir_throw_exception_debug(&_21$$14, "phalcon/Mvc/Model.zep", 2319);
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
			} else {
				ZEPHIR_CPY_WRT(&attributeField, &attribute);
			}
			ZEPHIR_OBS_NVAR(&value);
			_23$$10 = zephir_array_isset_fetch(&value, &dataMapped, &attributeField, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_23$$10) {
				_24$$16 = Z_TYPE_P(whiteList) == IS_ARRAY;
				if (_24$$16) {
					_25$$16 = zephir_fast_in_array(&attributeField, whiteList);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_24$$16 = !(_25$$16);
				}
				if (_24$$16) {
					continue;
				}
				_26$$16 = Z_TYPE_P(&value) == IS_OBJECT;
				if (_26$$16) {
					_26$$16 = zephir_instance_of_ev(&value, phalcon_db_rawvalue_ce);
				}
				if (_26$$16) {
					zephir_array_update_zval(&rawValues, &attributeField, &value, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					_27$$16 = zephir_is_true(&disableAssignSetters);
					if (!(_27$$16)) {
						ZEPHIR_CALL_METHOD_CACHED(&_28$$16, this_ptr, "possibleSetter", &_zephir_call_cache[9], &attributeField, &value);
						zephir_check_call_status();
						_27$$16 = !zephir_is_true(&_28$$16);
					}
					if (_27$$16) {
						zephir_update_property_zval_zval(this_ptr, &attributeField, &value);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "rawValues"), 1026, &rawValues);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Inserts a model instance. If the instance already exists in the
 * persistence it will throw an exception
 * Returning true on success or false otherwise.
 *
 *```php
 * // Creating a new invoice
 * $invoice = new Invoices();
 *
 * $invoice->inv_status_flag = "mechanical";
 * $invoice->inv_title = "Test Invoice";
 * $invoice->inv_total = 1952;
 *
 * $invoice->create();
 *
 * // Passing an array to create
 * $invoice = new Invoices();
 *
 * $invoice->assign(
 *     [
 *         "type" => "mechanical",
 *         "name" => "Test Invoice",
 *         "year" => 1952,
 *     ]
 * );
 *
 * $invoice->create();
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, create)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[10];
	zval _2$$3, _4$$3;
	zval metaData, _0, _1, _3$$3, _5$$3, _6$$3, _7$$3, _8$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 10, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "has", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getWriteConnection", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "has", &_zephir_call_cache[1], &metaData, &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		ZEPHIR_INIT_VAR(&_2$$3);
		zephir_create_array(&_2$$3, 1, 0);
		ZEPHIR_INIT_VAR(&_3$$3);
		object_init_ex(&_3$$3, phalcon_messages_message_ce);
		zephir_constructor_start(&_3$$3);
		ZEPHIR_INIT_VAR(&_4$$3);
		zephir_create_array(&_4$$3, 1, 0);
		ZEPHIR_INIT_VAR(&_5$$3);
		zephir_get_class(&_5$$3, this_ptr, 0);
		zephir_array_update_key(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[0], "model"), &_5$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_5$$3);
		ZVAL_STRING(&_5$$3, "Record cannot be created because it already exists");
		ZEPHIR_INIT_VAR(&_6$$3);
		ZVAL_STRING(&_6$$3, "");
		ZEPHIR_INIT_VAR(&_7$$3);
		ZVAL_STRING(&_7$$3, "InvalidCreateAttempt");
		ZVAL_LONG(&_8$$3, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$3, "__construct", &_zephir_call_cache[3], &_5$$3, &_6$$3, &_7$$3, &_8$$3, &_4$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$3);
		zephir_array_fast_append(&_2$$3, &_3$$3);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "errorMessages"), 1025, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "save", &_zephir_call_cache[4]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Deletes a model instance. Returning true on success or false otherwise.
 *
 * ```php
 * $invoice = Invoices::findFirst("id=100");
 *
 * $invoice->delete();
 *
 * $invoices = Invoices::find("inv_status_flag = 1");
 *
 * foreach ($invoices as $invoice) {
 *     $invoice->delete();
 * }
 * ```
 */
PHP_METHOD(Phalcon_Mvc_Model, delete)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zend_bool _11$$8, _17$$8, _14$$10;
	zephir_foreach_cursor _10;
	HashPosition _8;
	zval values, bindTypes, conditions;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval __$true, __$false, metaData, writeConnection, primaryKeys, bindDataTypes, columnMap, attributeField, primaryKey, bindType, value, schema, source, table, success, _0, _1, _2, _3, _5, *_9, _22, _23, _27, _28, _30, _4$$3, _6$$7, _7$$7, _20$$8, _21$$8, _12$$9, _13$$9, _15$$11, _16$$11, _18$$13, _19$$13, _24$$14, _25$$14, _26$$14, _29$$19, _31$$22, _32$$23, _33$$23, _34$$23, _35$$23;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&writeConnection);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&bindDataTypes);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&primaryKey);
	ZVAL_UNDEF(&bindType);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&success);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_27);
	ZVAL_UNDEF(&_28);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_6$$7);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_20$$8);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_16$$11);
	ZVAL_UNDEF(&_18$$13);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_24$$14);
	ZVAL_UNDEF(&_25$$14);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_29$$19);
	ZVAL_UNDEF(&_31$$22);
	ZVAL_UNDEF(&_32$$23);
	ZVAL_UNDEF(&_33$$23);
	ZVAL_UNDEF(&_34$$23);
	ZVAL_UNDEF(&_35$$23);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&conditions);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[24];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&writeConnection, this_ptr, "getWriteConnection", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 3);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "operationMade"), 1027, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	array_init(&_1);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "errorMessages"), 1025, &_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "orm.virtual_foreign_keys");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_2, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_3);
	zephir_check_call_status();
	if (zephir_is_true(&_2)) {
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "checkForeignKeysReverseRestrict", &_zephir_call_cache[3]);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_4$$3)) {
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_VAR(&bindTypes);
	array_init(&bindTypes);
	ZEPHIR_INIT_VAR(&conditions);
	array_init(&conditions);
	ZEPHIR_CALL_METHOD_CACHED(&primaryKeys, &metaData, "getPrimaryKeyAttributes", &_zephir_call_cache[4], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&bindDataTypes, &metaData, "getBindTypes", &_zephir_call_cache[5], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_5, phalcon_support_settings_ce, "get", &_zephir_call_cache[6], &_3);
	zephir_check_call_status();
	if (zephir_is_true(&_5)) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[7], this_ptr);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&columnMap);
		ZVAL_NULL(&columnMap);
	}
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&primaryKeys))) {
		ZEPHIR_INIT_VAR(&_6$$7);
		object_init_ex(&_6$$7, phalcon_mvc_model_exceptions_primarykeyrequired_ce);
		zephir_constructor_start(&_6$$7);
		ZEPHIR_INIT_VAR(&_7$$7);
		zephir_get_class(&_7$$7, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$7, "__construct", &_zephir_call_cache[8], &_7$$7);
		zephir_check_call_status();
		zephir_constructor_finish(&_6$$7);
		zephir_throw_exception_debug(&_6$$7, "phalcon/Mvc/Model.zep", 2468);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	_8 = zephir_foreach_init(&_3, &primaryKeys, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_3, _8, 0);
	while (1) {
		_9 = zephir_foreach_next(&_3, &_10, 0, NULL);
		if (!_9) {
			break;
		}
		ZEPHIR_INIT_NVAR(&primaryKey);
		ZVAL_COPY_DEREF(&primaryKey, _9);
			ZEPHIR_OBS_NVAR(&bindType);
			_11$$8 = zephir_array_isset_fetch(&bindType, &bindDataTypes, &primaryKey, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_11$$8))) {
				ZEPHIR_INIT_NVAR(&_12$$9);
				object_init_ex(&_12$$9, phalcon_mvc_model_exceptions_bindtypenotdefined_ce);
				zephir_constructor_start(&_12$$9);
				ZEPHIR_INIT_NVAR(&_13$$9);
				zephir_get_class(&_13$$9, this_ptr, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$9, "__construct", &_zephir_call_cache[9], &primaryKey, &_13$$9);
				zephir_check_call_status();
				zephir_constructor_finish(&_12$$9);
				zephir_throw_exception_debug(&_12$$9, "phalcon/Mvc/Model.zep", 2480);
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
				ZEPHIR_OBS_NVAR(&attributeField);
				_14$$10 = zephir_array_isset_fetch(&attributeField, &columnMap, &primaryKey, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_14$$10))) {
					ZEPHIR_INIT_NVAR(&_15$$11);
					object_init_ex(&_15$$11, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
					zephir_constructor_start(&_15$$11);
					ZEPHIR_INIT_NVAR(&_16$$11);
					zephir_get_class(&_16$$11, this_ptr, 0);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$11, "__construct", &_zephir_call_cache[10], &primaryKey, &_16$$11);
					zephir_check_call_status();
					zephir_constructor_finish(&_15$$11);
					zephir_throw_exception_debug(&_15$$11, "phalcon/Mvc/Model.zep", 2488);
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CPY_WRT(&attributeField, &primaryKey);
			}
			ZEPHIR_OBS_NVAR(&value);
			_17$$8 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_17$$8))) {
				ZEPHIR_INIT_NVAR(&_18$$13);
				object_init_ex(&_18$$13, phalcon_mvc_model_exceptions_primarykeyattributenotset_ce);
				zephir_constructor_start(&_18$$13);
				ZEPHIR_INIT_NVAR(&_19$$13);
				zephir_get_class(&_19$$13, this_ptr, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_18$$13, "__construct", &_zephir_call_cache[11], &attributeField, &_19$$13);
				zephir_check_call_status();
				zephir_constructor_finish(&_18$$13);
				zephir_throw_exception_debug(&_18$$13, "phalcon/Mvc/Model.zep", 2499);
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2505);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_20$$8, &writeConnection, "escapeIdentifier", &_zephir_call_cache[12], &primaryKey);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_21$$8);
			ZEPHIR_CONCAT_VS(&_21$$8, &_20$$8, " = ?");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&conditions, &_21$$8, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2506);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2507);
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
	ZEPHIR_INIT_VAR(&_23);
	ZVAL_STRING(&_23, "orm.events");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_22, phalcon_support_settings_ce, "get", &_zephir_call_cache[13], &_23);
	zephir_check_call_status();
	if (zephir_is_true(&_22)) {
		if (0) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_INIT_VAR(&_25$$14);
		ZVAL_STRING(&_25$$14, "beforeDelete");
		ZEPHIR_CALL_METHOD_CACHED(&_24$$14, this_ptr, "fireEventCancel", &_zephir_call_cache[14], &_25$$14);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_24$$14)) {
			RETURN_MM_BOOL(0);
		}
		zephir_read_property_cached(&_26$$14, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_TRUE_IDENTICAL(&_26$$14)) {
			RETURN_MM_BOOL(1);
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&schema, this_ptr, "getSchema", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&source, this_ptr, "getSource", &_zephir_call_cache[16]);
	zephir_check_call_status();
	if (zephir_is_true(&schema)) {
		ZEPHIR_INIT_VAR(&table);
		zephir_create_array(&table, 2, 0);
		zephir_array_fast_append(&table, &schema);
		zephir_array_fast_append(&table, &source);
	} else {
		ZEPHIR_CPY_WRT(&table, &source);
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(&writeConnection, "delete", &_zephir_call_cache[17]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_23);
	zephir_fast_join_str(&_23, SL(" AND "), &conditions);
	ZEPHIR_CALL_METHOD_CACHED(&success, &writeConnection, "delete", &_zephir_call_cache[17], &table, &_23, &values, &bindTypes);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_28);
	ZVAL_STRING(&_28, "orm.virtual_foreign_keys");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_27, phalcon_support_settings_ce, "get", &_zephir_call_cache[18], &_28);
	zephir_check_call_status();
	if (zephir_is_true(&_27)) {
		ZEPHIR_CALL_METHOD_CACHED(&_29$$19, this_ptr, "checkForeignKeysReverseCascade", &_zephir_call_cache[19]);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_29$$19)) {
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_INIT_NVAR(&_28);
	ZVAL_STRING(&_28, "orm.events");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_30, phalcon_support_settings_ce, "get", &_zephir_call_cache[20], &_28);
	zephir_check_call_status();
	if (zephir_is_true(&_30)) {
		if (zephir_is_true(&success)) {
			ZEPHIR_INIT_VAR(&_31$$22);
			ZVAL_STRING(&_31$$22, "afterDelete");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[21], &_31$$22);
			zephir_check_call_status();
		}
	}
	if (zephir_is_true(&success)) {
		zephir_read_property_cached(&_32$$23, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_32$$23, "registerWrite", &_zephir_call_cache[22], this_ptr);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_33$$23);
		array_init(&_33$$23);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "related"), 1022, &_33$$23);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_34$$23);
		array_init(&_34$$23);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "dirtyRelated"), 1021, &_34$$23);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_35$$23, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_35$$23, "clearReusableObjects", &_zephir_call_cache[23]);
		zephir_check_call_status();
	}
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, 2);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "dirtyState"), 1023, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&success);
}

/**
 * Inserted or updates model instance, expects a visited list of objects.
 *
 * @param CollectionInterface $visited
 *
 * @return bool
 *
 * @phpstan-param CollectionInterface<mixed> $visited
 */
PHP_METHOD(Phalcon_Mvc_Model, doSave)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zend_bool hasRelatedToSave = 0, _15$$4, _20$$21, _27$$25;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *visited, visited_sub, e, exists, identityField, manager, metaData, objId, relatedToSave, schema, source, success, table, writeConnection, savedSnapshot, savedOldSnapshot, _0, _1, _23, _24, _2$$5, _3$$6, _4$$9, _5$$10, _6$$4, _7$$4, _14$$4, _16$$4, _17$$4, _8$$11, _9$$11, _10$$11, _11$$12, _12$$12, _13$$13, _18$$17, _19$$19, _21$$21, _22$$22, _25$$24, _26$$25, _28$$25, _29$$25, _30$$28, _31$$27, _32$$27, _33$$27;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&visited_sub);
	ZVAL_UNDEF(&e);
	ZVAL_UNDEF(&exists);
	ZVAL_UNDEF(&identityField);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&objId);
	ZVAL_UNDEF(&relatedToSave);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&success);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&writeConnection);
	ZVAL_UNDEF(&savedSnapshot);
	ZVAL_UNDEF(&savedOldSnapshot);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$6);
	ZVAL_UNDEF(&_4$$9);
	ZVAL_UNDEF(&_5$$10);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_16$$4);
	ZVAL_UNDEF(&_17$$4);
	ZVAL_UNDEF(&_8$$11);
	ZVAL_UNDEF(&_9$$11);
	ZVAL_UNDEF(&_10$$11);
	ZVAL_UNDEF(&_11$$12);
	ZVAL_UNDEF(&_12$$12);
	ZVAL_UNDEF(&_13$$13);
	ZVAL_UNDEF(&_18$$17);
	ZVAL_UNDEF(&_19$$19);
	ZVAL_UNDEF(&_21$$21);
	ZVAL_UNDEF(&_22$$22);
	ZVAL_UNDEF(&_25$$24);
	ZVAL_UNDEF(&_26$$25);
	ZVAL_UNDEF(&_28$$25);
	ZVAL_UNDEF(&_29$$25);
	ZVAL_UNDEF(&_30$$28);
	ZVAL_UNDEF(&_31$$27);
	ZVAL_UNDEF(&_32$$27);
	ZVAL_UNDEF(&_33$$27);
	ZEND_TLS zend_string *_zephir_interned[9];
	ZEND_TLS zephir_method_cache _zephir_call_cache[32];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(visited, phalcon_support_collection_collectioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	zephir_fetch_params(1, 1, 0, &visited);
	ZEPHIR_INIT_VAR(&savedSnapshot);
	array_init(&savedSnapshot);
	ZEPHIR_INIT_VAR(&savedOldSnapshot);
	array_init(&savedOldSnapshot);
	ZEPHIR_CALL_FUNCTION(&objId, "spl_object_id", NULL, 31, this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, visited, "has", &_zephir_call_cache[0], &objId);
	zephir_check_call_status();
	if (ZEPHIR_IS_TRUE_IDENTICAL(&_0)) {
		RETURN_MM_BOOL(1);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, visited, "set", &_zephir_call_cache[1], &objId, this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&writeConnection, this_ptr, "getWriteConnection", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "prepareSave");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[4], &_1);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&relatedToSave, this_ptr, "collectRelatedToSave", &_zephir_call_cache[5]);
	zephir_check_call_status();
	hasRelatedToSave = !(ZEPHIR_IS_EMPTY(&relatedToSave));

	/* try_start_1: */

		if (hasRelatedToSave) {
			ZEPHIR_CALL_METHOD_CACHED(&_2$$5, this_ptr, "preSaveRelatedRecords", &_zephir_call_cache[6], &writeConnection, &relatedToSave, visited);
			zephir_check_call_status_or_jump(try_end_1);
			if (ZEPHIR_IS_FALSE_IDENTICAL(&_2$$5)) {
				ZEPHIR_INIT_VAR(&_3$$6);
				array_init(&_3$$6);
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "syncRelated"), 1029, &_3$$6);
				if (UNEXPECTED(EG(exception))) {
					goto try_end_1;
				}
				RETURN_MM_BOOL(0);
			}
		}
		ZEPHIR_CALL_METHOD_CACHED(&schema, this_ptr, "getSchema", &_zephir_call_cache[7]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&source, this_ptr, "getSource", &_zephir_call_cache[8]);
		zephir_check_call_status_or_jump(try_end_1);
		if (zephir_is_true(&schema)) {
			ZEPHIR_INIT_VAR(&table);
			zephir_create_array(&table, 2, 0);
			zephir_array_fast_append(&table, &schema);
			zephir_array_fast_append(&table, &source);
		} else {
			ZEPHIR_CPY_WRT(&table, &source);
		}
		ZEPHIR_CALL_METHOD_CACHED(&exists, this_ptr, "has", &_zephir_call_cache[9], &metaData, &writeConnection);
		zephir_check_call_status_or_jump(try_end_1);
		if (zephir_is_true(&exists)) {
			ZVAL_UNDEF(&_4$$9);
			ZVAL_LONG(&_4$$9, 2);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "operationMade"), 1027, &_4$$9);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		} else {
			ZVAL_UNDEF(&_5$$10);
			ZVAL_LONG(&_5$$10, 1);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "operationMade"), 1027, &_5$$10);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		}
		ZEPHIR_INIT_VAR(&_6$$4);
		array_init(&_6$$4);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "errorMessages"), 1025, &_6$$4);
		if (UNEXPECTED(EG(exception))) {
			goto try_end_1;
		}
		ZEPHIR_CALL_METHOD_CACHED(&identityField, &metaData, "getIdentityField", &_zephir_call_cache[10], this_ptr);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_7$$4, this_ptr, "preSave", &_zephir_call_cache[11], &metaData, &exists, &identityField);
		zephir_check_call_status_or_jump(try_end_1);
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_7$$4)) {
			ZEPHIR_INIT_VAR(&_8$$11);
			array_init(&_8$$11);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "syncRelated"), 1029, &_8$$11);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_INIT_VAR(&_10$$11);
			ZVAL_STRING(&_10$$11, "orm.exception_on_failed_save");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_9$$11, phalcon_support_settings_ce, "get", &_zephir_call_cache[12], &_10$$11);
			zephir_check_call_status_or_jump(try_end_1);
			if (UNEXPECTED(zephir_is_true(&_9$$11))) {
				ZEPHIR_INIT_VAR(&_11$$12);
				object_init_ex(&_11$$12, phalcon_mvc_model_validationfailed_ce);
				zephir_constructor_start(&_11$$12);
				ZEPHIR_CALL_METHOD_CACHED(&_12$$12, this_ptr, "getMessages", &_zephir_call_cache[13]);
				zephir_check_call_status_or_jump(try_end_1);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_11$$12, "__construct", &_zephir_call_cache[14], this_ptr, &_12$$12);
				zephir_check_call_status_or_jump(try_end_1);
				zephir_constructor_finish(&_11$$12);
				zephir_throw_exception_debug(&_11$$12, "phalcon/Mvc/Model.zep", 2699);
				goto try_end_1;

			}
			if (hasRelatedToSave) {
				ZVAL_BOOL(&_13$$13, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &writeConnection, "rollback", &_zephir_call_cache[15], &_13$$13);
				zephir_check_call_status_or_jump(try_end_1);
			}
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_CALL_METHOD_CACHED(&manager, this_ptr, "getModelsManager", &_zephir_call_cache[16]);
		zephir_check_call_status_or_jump(try_end_1);
		ZEPHIR_CALL_METHOD_CACHED(&_14$$4, &manager, "isKeepingSnapshots", &_zephir_call_cache[17], this_ptr);
		zephir_check_call_status_or_jump(try_end_1);
		_15$$4 = zephir_is_true(&_14$$4);
		if (_15$$4) {
			ZEPHIR_INIT_VAR(&_17$$4);
			ZVAL_STRING(&_17$$4, "orm.update_snapshot_on_save");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_16$$4, phalcon_support_settings_ce, "get", &_zephir_call_cache[18], &_17$$4);
			zephir_check_call_status_or_jump(try_end_1);
			_15$$4 = zephir_is_true(&_16$$4);
		}
		if (_15$$4) {
			ZEPHIR_OBS_NVAR(&savedSnapshot);
			zephir_read_property_cached(&savedSnapshot, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "snapshot"), 1024, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
			ZEPHIR_OBS_NVAR(&savedOldSnapshot);
			zephir_read_property_cached(&savedOldSnapshot, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "oldSnapshot"), 1030, PH_NOISY_CC);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		}
		if (zephir_is_true(&exists)) {
			ZEPHIR_CALL_METHOD_CACHED(&success, this_ptr, "doLowUpdate", &_zephir_call_cache[19], &metaData, &writeConnection, &table);
			zephir_check_call_status_or_jump(try_end_1);
		} else {
			ZEPHIR_CALL_METHOD_CACHED(&success, this_ptr, "doLowInsert", &_zephir_call_cache[20], &metaData, &writeConnection, &table, &identityField);
			zephir_check_call_status_or_jump(try_end_1);
		}
		if (ZEPHIR_IS_TRUE_IDENTICAL(&success)) {
			ZVAL_UNDEF(&_18$$17);
			ZVAL_LONG(&_18$$17, 0);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "dirtyState"), 1023, &_18$$17);
			if (UNEXPECTED(EG(exception))) {
				goto try_end_1;
			}
		}
		if (hasRelatedToSave) {
			if (ZEPHIR_IS_FALSE_IDENTICAL(&success)) {
				ZVAL_BOOL(&_19$$19, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &writeConnection, "rollback", &_zephir_call_cache[21], &_19$$19);
				zephir_check_call_status_or_jump(try_end_1);
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&success, this_ptr, "postSaveRelatedRecords", &_zephir_call_cache[22], &writeConnection, &relatedToSave, visited);
				zephir_check_call_status_or_jump(try_end_1);
			}
		}

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_NVAR(&_1);
		ZVAL_OBJ(&_1, EG(exception));
		Z_ADDREF_P(&_1);
		if (zephir_is_instance_of(&_1, SL("Throwable"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&e, &_1);
			_20$$21 = hasRelatedToSave;
			if (_20$$21) {
				ZEPHIR_CALL_METHOD_CACHED(&_21$$21, &writeConnection, "isUnderTransaction", &_zephir_call_cache[23]);
				zephir_check_call_status();
				_20$$21 = zephir_is_true(&_21$$21);
			}
			if (_20$$21) {
				ZVAL_BOOL(&_22$$22, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &writeConnection, "rollback", &_zephir_call_cache[24], &_22$$22);
				zephir_check_call_status();
			}
			zephir_throw_exception_debug(&e, "phalcon/Mvc/Model.zep", 2770);
			ZEPHIR_MM_RESTORE();
			return;
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_VAR(&_24);
	ZVAL_STRING(&_24, "orm.events");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_23, phalcon_support_settings_ce, "get", &_zephir_call_cache[25], &_24);
	zephir_check_call_status();
	if (zephir_is_true(&_23)) {
		ZEPHIR_CALL_METHOD_CACHED(&_25$$24, this_ptr, "postSave", &_zephir_call_cache[26], &success, &exists);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&success, &_25$$24);
	}
	if (ZEPHIR_IS_FALSE_IDENTICAL(&success)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "cancelOperation", &_zephir_call_cache[27]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_26$$25, &manager, "isKeepingSnapshots", &_zephir_call_cache[28], this_ptr);
		zephir_check_call_status();
		_27$$25 = zephir_is_true(&_26$$25);
		if (_27$$25) {
			ZEPHIR_INIT_VAR(&_29$$25);
			ZVAL_STRING(&_29$$25, "orm.update_snapshot_on_save");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_28$$25, phalcon_support_settings_ce, "get", &_zephir_call_cache[29], &_29$$25);
			zephir_check_call_status();
			_27$$25 = zephir_is_true(&_28$$25);
		}
		if (_27$$25) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "snapshot"), 1024, &savedSnapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "oldSnapshot"), 1030, &savedOldSnapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		if (hasRelatedToSave) {
			ZEPHIR_INIT_VAR(&_30$$28);
			array_init(&_30$$28);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[6], "dirtyRelated"), 1021, &_30$$28);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_INIT_VAR(&_31$$27);
		array_init(&_31$$27);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "related"), 1022, &_31$$27);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_32$$27, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_32$$27, "clearReusableObjects", &_zephir_call_cache[30]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_33$$27);
		ZVAL_STRING(&_33$$27, "afterSave");
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[31], &_33$$27);
		zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_24);
	array_init(&_24);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "syncRelated"), 1029, &_24);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&success);
}

/**
 * Returns a simple representation of the object that can be used with
 * `var_dump()`
 *
 *```php
 * var_dump(
 *     $invoice->dump()
 * );
 *```
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model, dump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_FUNCTION("get_object_vars", NULL, 110, this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Fires an event, implicitly calls behaviors and listeners in the events
 * manager are notified
 */
PHP_METHOD(Phalcon_Mvc_Model, fireEvent)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval eventName_zv, _0;
	zend_string *eventName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&eventName_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(eventName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&eventName_zv);
	ZVAL_STR_COPY(&eventName_zv, eventName);
	if ((zephir_method_exists(this_ptr, &eventName_zv)  == SUCCESS)) {
		ZEPHIR_CALL_METHOD_ZVAL(NULL, this_ptr, &eventName_zv, NULL, 0);
		zephir_check_call_status();
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "notifyEvent", &_zephir_call_cache[0], &eventName_zv, this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Fires an event, implicitly calls behaviors and listeners in the events
 * manager are notified
 * This method stops if one of the callbacks/listeners returns bool false
 */
PHP_METHOD(Phalcon_Mvc_Model, fireEventCancel)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval eventName_zv, _0$$3, _1;
	zend_string *eventName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&eventName_zv);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(eventName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&eventName_zv);
	ZVAL_STR_COPY(&eventName_zv, eventName);
	if ((zephir_method_exists(this_ptr, &eventName_zv)  == SUCCESS)) {
		ZEPHIR_CALL_METHOD_ZVAL(&_0$$3, this_ptr, &eventName_zv, NULL, 0);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_0$$3)) {
			RETURN_MM_BOOL(0);
		}
	}
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1, "notifyEvent", &_zephir_call_cache[0], &eventName_zv, this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns a list of changed values.
 *
 * ```php
 * $invoices = Invoices::findFirst();
 * print_r($invoices->getChangedFields()); // []
 *
 * $invoices->deleted = 'Y';
 *
 * $invoices->getChangedFields();
 * print_r($invoices->getChangedFields()); // ["deleted"]
 * ```
 *
 * @phpstan-return list<string>
 */
PHP_METHOD(Phalcon_Mvc_Model, getChangedFields)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _7$$6, _8$$6;
	zephir_foreach_cursor _6;
	HashPosition _4;
	zval changed;
	zval metaData, name, snapshot, columnMap, allAttributes, value, _0, _3, *_5, _1$$3, _2$$3, _9$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&allAttributes);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&changed);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&snapshot, &_0);
	if (UNEXPECTED(Z_TYPE_P(&snapshot) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_exceptions_snapshotsdisabled_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_INIT_VAR(&_2$$3);
		zephir_get_class(&_2$$3, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &_2$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model.zep", 2896);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getReverseColumnMap", &_zephir_call_cache[2], this_ptr);
	zephir_check_call_status();
	if (Z_TYPE_P(&columnMap) != IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&allAttributes, &metaData, "getDataTypes", &_zephir_call_cache[3], this_ptr);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&allAttributes, &columnMap);
	}
	ZEPHIR_INIT_VAR(&changed);
	array_init(&changed);
	ZEPHIR_INIT_NVAR(&_3);
	_4 = zephir_foreach_init(&_3, &allAttributes, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_6 = zephir_foreach_cursor_at(&_3, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_3, &_6, 0, &_0);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_0);
			_7$$6 = zephir_array_key_exists(&snapshot, &name);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_7$$6)) {
				zephir_array_append(&changed, &name, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2932);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
			ZEPHIR_OBS_NVAR(&value);
			_8$$6 = zephir_fetch_property_zval(&value, this_ptr, &name, PH_SILENT_CC);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_8$$6)) {
				zephir_array_append(&changed, &name, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2942);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
			ZEPHIR_OBS_NVAR(&_9$$6);
			zephir_array_fetch(&_9$$6, &snapshot, &name, PH_NOISY, "phalcon/Mvc/Model.zep", 2950);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!ZEPHIR_IS_IDENTICAL(&value, &_9$$6)) {
				zephir_array_append(&changed, &name, PH_SEPARATE, "phalcon/Mvc/Model.zep", 2951);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				continue;
			}
	}
	ZEPHIR_INIT_NVAR(&_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&changed);
}

/**
 * Returns one of the DIRTY_STATE_* constants telling if the record exists
 * in the database or not
 */
PHP_METHOD(Phalcon_Mvc_Model, getDirtyState)
{

	RETURN_MEMBER_TYPED(getThis(), "dirtyState", IS_LONG);
}

/**
 * Returns the custom events manager or null if there is no custom events manager
 */
PHP_METHOD(Phalcon_Mvc_Model, getEventsManager)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getCustomEventsManager", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns array of validation messages
 *
 *```php
 * $invoice = new Invoices();
 *
 * $invoice->inv_status_flag = "mechanical";
 * $invoice->inv_title = "Test Invoice";
 * $invoice->inv_total = 1952;
 *
 * if ($invoice->save() === false) {
 *     echo "Umh, We can't store invoices right now ";
 *
 *     $messages = $invoice->getMessages();
 *
 *     foreach ($messages as $message) {
 *         echo $message;
 *     }
 * } else {
 *     echo "Great, a new invoice was saved successfully!";
 * }
 * ```
 *
 * @phpstan-return mvc_model_messages
 */
PHP_METHOD(Phalcon_Mvc_Model, getMessages)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _7$$3;
	HashPosition _5$$3;
	zend_bool _0, _1, _9$$5;
	zval filtered;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *filter = NULL, filter_sub, __$null, message, _2$$4, _3$$3, _4$$3, *_6$$3, _8$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&filter_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&filtered);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(filter)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 0, 1, &filter);
	if (!filter) {
		filter = &filter_sub;
		ZEPHIR_CPY_WRT(filter, &__$null);
	} else {
		ZEPHIR_SEPARATE_PARAM(filter);
	}
	_0 = Z_TYPE_P(filter) == IS_STRING;
	if (!(_0)) {
		_0 = Z_TYPE_P(filter) == IS_ARRAY;
	}
	_1 = _0;
	if (_1) {
		_1 = !(ZEPHIR_IS_EMPTY(filter));
	}
	if (_1) {
		ZEPHIR_INIT_VAR(&filtered);
		array_init(&filtered);
		if (Z_TYPE_P(filter) == IS_STRING) {
			ZEPHIR_INIT_VAR(&_2$$4);
			zephir_create_array(&_2$$4, 1, 0);
			zephir_array_fast_append(&_2$$4, filter);
			ZEPHIR_CPY_WRT(filter, &_2$$4);
		}
		zephir_read_property_cached(&_3$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "errorMessages"), 1025, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&_4$$3);
		_5$$3 = zephir_foreach_init(&_4$$3, &_3$$3, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7$$3 = zephir_foreach_cursor_at(&_4$$3, _5$$3, 0);
		while (1) {
			_6$$3 = zephir_foreach_next(&_4$$3, &_7$$3, 0, NULL);
			if (!_6$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&message);
			ZVAL_COPY_DEREF(&message, _6$$3);
				ZEPHIR_CALL_METHOD_CACHED(&_8$$5, &message, "getField", &_zephir_call_cache[0]);
				zephir_check_call_status();
				_9$$5 = zephir_fast_in_array(&_8$$5, filter);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_9$$5) {
					zephir_array_append(&filtered, &message, PH_SEPARATE, "phalcon/Mvc/Model.zep", 3019);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_4$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&filtered);
	}
	RETURN_MM_MEMBER_TYPED(getThis(), "errorMessages", IS_ARRAY);
}

/**
 * Returns the models manager related to the entity instance
 */
PHP_METHOD(Phalcon_Mvc_Model, getModelsManager)
{

	RETURN_MEMBER(getThis(), "modelsManager");
}

/**
 * {@inheritdoc}
 */
PHP_METHOD(Phalcon_Mvc_Model, getModelsMetaData)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zval metaData, container, _0$$3, _1$$3, _2$$3, _3$$4, _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_4$$4);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);

	zephir_memory_observe(&metaData);
	zephir_read_property_cached(&metaData, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsMetaData"), 1031, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&metaData) == IS_NULL) {
		zephir_read_property_cached(&_0$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "container"), 1019, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&container, &_0$$3);
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "modelsMetadata");
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, &container, "getShared", &_zephir_call_cache[0], &_2$$3);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&metaData, &_1$$3);
		if (UNEXPECTED(Z_TYPE_P(&metaData) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_3$$4);
			object_init_ex(&_3$$4, phalcon_mvc_model_exceptions_invalidmodelsmetadataservice_ce);
			zephir_constructor_start(&_3$$4);
			ZEPHIR_INIT_VAR(&_4$$4);
			zephir_get_class(&_4$$4, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$4, "__construct", &_zephir_call_cache[1], &_4$$4);
			zephir_check_call_status();
			zephir_constructor_finish(&_3$$4);
			zephir_throw_exception_debug(&_3$$4, "phalcon/Mvc/Model.zep", 3055);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsMetaData"), 1031, &metaData);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&metaData);
}

/**
 * Returns the internal old snapshot data
 *
 * @phpstan-return mvc_model_snapshot
 */
PHP_METHOD(Phalcon_Mvc_Model, getOldSnapshotData)
{

	RETURN_MEMBER_TYPED(getThis(), "oldSnapshot", IS_ARRAY);
}

/**
 * Returns the type of the latest operation performed by the ORM
 * Returns one of the OP_* class constants
 */
PHP_METHOD(Phalcon_Mvc_Model, getOperationMade)
{

	RETURN_MEMBER_TYPED(getThis(), "operationMade", IS_LONG);
}

/**
 * Gets the connection used to read data for the model
 */
PHP_METHOD(Phalcon_Mvc_Model, getReadConnection)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _2, _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1032, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) != IS_NULL) {
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1032, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1$$3, "getConnection", &_zephir_call_cache[0]);
		zephir_check_call_status();
		RETURN_MM();
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_2, "getReadConnection", &_zephir_call_cache[1], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the DependencyInjection connection service name used to read data
 * related the model
 */
PHP_METHOD(Phalcon_Mvc_Model, getReadConnectionService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getReadConnectionService", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns related records based on defined relations
 *
 * @param array arguments
 * @return \Phalcon\Mvc\Model\Resultset\Simple|false
 */
PHP_METHOD(Phalcon_Mvc_Model, getRelated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _4$$4, _8$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval alias_zv, *arguments = NULL, arguments_sub, __$null, relation, className, manager, result, lowerAlias, _0, _1, _2$$3, _3$$4, _7$$4, _5$$5, _6$$5, _9$$6, _10$$6;
	zend_string *alias = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&arguments_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&lowerAlias);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_5$$5);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_10$$6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_STR(alias)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(arguments)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		arguments = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	if (!arguments) {
		arguments = &arguments_sub;
		arguments = &__$null;
	}
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, this_ptr, 0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_VAR(&lowerAlias);
	zephir_fast_strtolower(&lowerAlias, &alias_zv);
	ZEPHIR_CALL_METHOD_CACHED(&_1, &manager, "getRelationByAlias", &_zephir_call_cache[0], &className, &lowerAlias);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&relation, &_1);
	if (UNEXPECTED(Z_TYPE_P(&relation) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_mvc_model_exceptions_relationnotdefined_ce);
		zephir_constructor_start(&_2$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[1], &className, &alias_zv);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$3);
		zephir_throw_exception_debug(&_2$$3, "phalcon/Mvc/Model.zep", 3130);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(arguments) == IS_NULL) {
		zephir_read_property_cached(&_3$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "dirtyRelated"), 1021, PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$4 = zephir_array_isset_value(&_3$$4, &lowerAlias);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_4$$4) {
			zephir_read_property_cached(&_5$$5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "dirtyRelated"), 1021, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_6$$5);
			zephir_array_fetch(&_6$$5, &_5$$5, &lowerAlias, PH_NOISY, "phalcon/Mvc/Model.zep", 3155);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_CCTOR(&_6$$5);
		}
		zephir_read_property_cached(&_7$$4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "related"), 1022, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_8$$4 = zephir_array_key_exists(&_7$$4, &lowerAlias);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_8$$4) {
			zephir_read_property_cached(&_9$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "related"), 1022, PH_NOISY_CC | PH_READONLY);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_memory_observe(&_10$$6);
			zephir_array_fetch(&_10$$6, &_9$$6, &lowerAlias, PH_NOISY, "phalcon/Mvc/Model.zep", 3166);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_CCTOR(&_10$$6);
		}
		ZEPHIR_CALL_METHOD_CACHED(&result, &manager, "getRelationRecords", &_zephir_call_cache[2], &relation, this_ptr, arguments);
		zephir_check_call_status();
		zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "related"), 1022, &lowerAlias, &result);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&result, &manager, "getRelationRecords", &_zephir_call_cache[3], &relation, this_ptr, arguments);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&result);
}

/**
 * Returns schema name where the mapped table is located
 */
PHP_METHOD(Phalcon_Mvc_Model, getSchema)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getModelSchema", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the internal snapshot data
 *
 * @phpstan-return mvc_model_snapshot
 */
PHP_METHOD(Phalcon_Mvc_Model, getSnapshotData)
{

	RETURN_MEMBER_TYPED(getThis(), "snapshot", IS_ARRAY);
}

/**
 * Returns the table name mapped in the model
 */
PHP_METHOD(Phalcon_Mvc_Model, getSource)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getModelSource", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Mvc_Model, getTransaction)
{

	RETURN_MEMBER(getThis(), "transaction");
}

/**
 * Returns a list of updated values.
 *
 * ```php
 * $invoices = Invoices::findFirst();
 * print_r($invoices->getChangedFields()); // []
 *
 * $invoices->deleted = 'Y';
 *
 * $invoices->getChangedFields();
 * print_r($invoices->getChangedFields()); // ["deleted"]
 * $invoices->save();
 * print_r($invoices->getChangedFields()); // []
 * print_r($invoices->getUpdatedFields()); // ["deleted"]
 * ```
 *
 * @phpstan-return list<string>
 */
PHP_METHOD(Phalcon_Mvc_Model, getUpdatedFields)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zend_bool _13$$6, _14$$6;
	zephir_foreach_cursor _12;
	HashPosition _9;
	zval updated;
	zval name, snapshot, oldSnapshot, value, _0, _1, _2, *_10, _11, _3$$3, _4$$3, _5$$4, _6$$4, _7$$5, _8$$5, _15$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&oldSnapshot);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_15$$6);
	ZVAL_UNDEF(&updated);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&snapshot, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "oldSnapshot"), 1030, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&oldSnapshot, &_0);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "orm.update_snapshot_on_save");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_1, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	if (UNEXPECTED(!zephir_is_true(&_1))) {
		ZEPHIR_INIT_VAR(&_3$$3);
		object_init_ex(&_3$$3, phalcon_mvc_model_exceptions_updatesnapshotdisabled_ce);
		zephir_constructor_start(&_3$$3);
		ZEPHIR_INIT_VAR(&_4$$3);
		zephir_get_class(&_4$$3, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$3, "__construct", &_zephir_call_cache[1], &_4$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$3);
		zephir_throw_exception_debug(&_3$$3, "phalcon/Mvc/Model.zep", 3251);
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(Z_TYPE_P(&snapshot) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_5$$4);
		object_init_ex(&_5$$4, phalcon_mvc_model_exceptions_snapshotsdisabled_ce);
		zephir_constructor_start(&_5$$4);
		ZEPHIR_INIT_VAR(&_6$$4);
		zephir_get_class(&_6$$4, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$4, "__construct", &_zephir_call_cache[2], &_6$$4);
		zephir_check_call_status();
		zephir_constructor_finish(&_5$$4);
		zephir_throw_exception_debug(&_5$$4, "phalcon/Mvc/Model.zep", 3255);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!ZEPHIR_IS_LONG(&_0, 0))) {
		ZEPHIR_INIT_VAR(&_7$$5);
		object_init_ex(&_7$$5, phalcon_mvc_model_exceptions_recordnotpersisted_ce);
		zephir_constructor_start(&_7$$5);
		ZEPHIR_INIT_VAR(&_8$$5);
		zephir_get_class(&_8$$5, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$5, "__construct", &_zephir_call_cache[3], &_8$$5);
		zephir_check_call_status();
		zephir_constructor_finish(&_7$$5);
		zephir_throw_exception_debug(&_7$$5, "phalcon/Mvc/Model.zep", 3262);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&updated);
	array_init(&updated);
	ZEPHIR_INIT_NVAR(&_2);
	_9 = zephir_foreach_init(&_2, &snapshot, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_2, _9, 0);
	while (1) {
		_10 = zephir_foreach_next(&_2, &_12, 0, &_11);
		if (!_10) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _10);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_11);
			_13$$6 = zephir_array_key_exists(&oldSnapshot, &name);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_14$$6 = !(_13$$6);
			if (!(_14$$6)) {
				ZEPHIR_OBS_NVAR(&_15$$6);
				zephir_array_fetch(&_15$$6, &oldSnapshot, &name, PH_NOISY, "phalcon/Mvc/Model.zep", 3275);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_14$$6 = !ZEPHIR_IS_IDENTICAL(&value, &_15$$6);
			}
			if (_14$$6) {
				zephir_array_append(&updated, &name, PH_SEPARATE, "phalcon/Mvc/Model.zep", 3276);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&updated);
}

/**
 * Gets the connection used to write data to the model
 */
PHP_METHOD(Phalcon_Mvc_Model, getWriteConnection)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _2, _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_1$$3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1032, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (Z_TYPE_P(&_0) != IS_NULL) {
		zephir_read_property_cached(&_1$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1032, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&_1$$3, "getConnection", &_zephir_call_cache[0]);
		zephir_check_call_status();
		RETURN_MM();
	}
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_2, "getWriteConnection", &_zephir_call_cache[1], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Returns the DependencyInjection connection service name used to write
 * data related to the model
 */
PHP_METHOD(Phalcon_Mvc_Model, getWriteConnectionService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "getWriteConnectionService", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Check if a specific attribute has changed
 * This only works if the model is keeping data snapshots
 *
 *```php
 * $invoice = new Invoices();
 *
 * $invoice->inv_status_flag = "mechanical";
 * $invoice->inv_title = "Test Invoice";
 * $invoice->inv_total = 1952;
 *
 * $invoice->create();
 *
 * $invoice->inv_status_flag = "hydraulic";
 *
 * $hasChanged = $invoice->hasChanged("type"); // returns true
 * $hasChanged = $invoice->hasChanged(["type", "name"]); // returns true
 * $hasChanged = $invoice->hasChanged(["type", "name"], true); // returns false
 *```
 *
 * @param string|array fieldName
 * @param boolean allFields
 *
 * @phpstan-param list<string>|string|null $fieldName
 */
PHP_METHOD(Phalcon_Mvc_Model, hasChanged)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool allFields = 0, _0$$3, _1$$5;
	zval *fieldName = NULL, fieldName_sub, *allFields_param = NULL, __$null, changedFields, intersect;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fieldName_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&changedFields);
	ZVAL_UNDEF(&intersect);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(fieldName)
		Z_PARAM_BOOL(allFields)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &fieldName, &allFields_param);
	if (!fieldName) {
		fieldName = &fieldName_sub;
		fieldName = &__$null;
	}
	ZEPHIR_CALL_METHOD_CACHED(&changedFields, this_ptr, "getChangedFields", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(fieldName) == IS_STRING) {
		_0$$3 = zephir_fast_in_array(fieldName, &changedFields);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(_0$$3);
	}
	if (Z_TYPE_P(fieldName) == IS_ARRAY) {
		ZEPHIR_CALL_FUNCTION(&intersect, "array_intersect", NULL, 232, fieldName, &changedFields);
		zephir_check_call_status();
		if (allFields) {
			_1$$5 = ZEPHIR_IS_EQUAL(&intersect, fieldName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM_BOOL(_1$$5);
		}
		RETURN_MM_BOOL(!(ZEPHIR_IS_EMPTY(&intersect)));
	}
	RETURN_MM_BOOL(!(ZEPHIR_IS_EMPTY(&changedFields)));
}

/**
 * Checks if the object has internal snapshot data
 */
PHP_METHOD(Phalcon_Mvc_Model, hasSnapshotData)
{
	zend_bool _0;
	zval *this_ptr = getThis();

	ZEND_TLS zend_string *_zephir_interned[1];
	_0 = zephir_isempty_property_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "snapshot"), 1024);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(!(_0));
}

/**
 * Check if a specific attribute was updated
 * This only works if the model is keeping data snapshots
 *
 * @param string|array fieldName
 */
PHP_METHOD(Phalcon_Mvc_Model, hasUpdated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool allFields = 0, _0$$3, _1$$5;
	zval *fieldName = NULL, fieldName_sub, *allFields_param = NULL, __$null, updatedFields, intersect;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fieldName_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&updatedFields);
	ZVAL_UNDEF(&intersect);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(fieldName)
		Z_PARAM_BOOL(allFields)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 0, 2, &fieldName, &allFields_param);
	if (!fieldName) {
		fieldName = &fieldName_sub;
		fieldName = &__$null;
	}
	ZEPHIR_CALL_METHOD_CACHED(&updatedFields, this_ptr, "getUpdatedFields", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(fieldName) == IS_STRING) {
		_0$$3 = zephir_fast_in_array(fieldName, &updatedFields);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(_0$$3);
	}
	if (Z_TYPE_P(fieldName) == IS_ARRAY) {
		ZEPHIR_CALL_FUNCTION(&intersect, "array_intersect", NULL, 232, fieldName, &updatedFields);
		zephir_check_call_status();
		if (allFields) {
			_1$$5 = ZEPHIR_IS_EQUAL(&intersect, fieldName);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM_BOOL(_1$$5);
		}
		RETURN_MM_BOOL(!(ZEPHIR_IS_EMPTY(&intersect)));
	}
	RETURN_MM_BOOL(!(ZEPHIR_IS_EMPTY(&updatedFields)));
}

/**
 * Checks if a setter belongs to the model itself. Such a setter changes
 * the state of the model, not the data of the record. PHP ignores the case
 * of a method name, so this method also ignores it.
 */
PHP_METHOD(Phalcon_Mvc_Model, isInternalSetter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _1;
	zval internalSetters;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval setter_zv, __$true, _0;
	zend_string *setter = NULL;

	ZVAL_UNDEF(&setter_zv);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&internalSetters);
	ZEND_TLS zend_string *_zephir_interned[14];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(setter)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&setter_zv);
	ZVAL_STR_COPY(&setter_zv, setter);
	ZEPHIR_INIT_VAR(&internalSetters);
	zephir_create_array(&internalSetters, 14, 0);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[0], "setconnectionservice"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[1], "setdi"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[2], "setdirtystate"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[3], "seteventsmanager"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[4], "setoldsnapshotdata"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[5], "setreadconnectionservice"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[6], "setrelated"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[7], "setschema"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[8], "setsnapshotdata"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[9], "setsource"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[10], "setsync"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[11], "settransaction"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[12], "setup"), &__$true, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&internalSetters, ZEPHIR_INTERNED(_zephir_interned[13], "setwriteconnectionservice"), &__$true, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_0);
	zephir_fast_strtolower(&_0, &setter_zv);
	_1 = zephir_array_isset_value(&internalSetters, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_1);
}

/**
 * Checks if saved related records have already been loaded.
 *
 * Only returns true if the records were previously fetched
 * through the model without any additional parameters.
 *
 * ```php
 * $invoice = Invoices::findFirst();
 * var_dump($invoice->isRelationshipLoaded('ordersProducts')); // false
 *
 * $invoicesParts = $invoice->getOrdersProducts(['id > 0']);
 * var_dump($invoice->isRelationshipLoaded('ordersProducts')); // false
 *
 * $invoicesParts = $invoice->getOrdersProducts(); // or $invoice->ordersProducts
 * var_dump($invoice->isRelationshipLoaded('ordersProducts')); // true
 *
 * $invoice->ordersProducts = [new OrdersProducts()];
 * var_dump($invoice->isRelationshipLoaded('ordersProducts')); // false
 * ```
 */
PHP_METHOD(Phalcon_Mvc_Model, isRelationshipLoaded)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval relationshipAlias_zv, _0, _1;
	zend_string *relationshipAlias = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&relationshipAlias_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(relationshipAlias)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_memory_observe(&relationshipAlias_zv);
	ZVAL_STR_COPY(&relationshipAlias_zv, relationshipAlias);
	ZEPHIR_INIT_VAR(&_0);
	zephir_fast_strtolower(&_0, &relationshipAlias_zv);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "related"), 1022, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_key_exists(&_1, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(_2);
}

/**
 * Serializes the object for json_encode
 *
 *```php
 * echo json_encode($invoice);
 *```
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model, jsonSerialize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toArray", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Reads an attribute value by its name
 *
 * ```php
 * echo $invoice->readAttribute("name");
 * ```
 */
PHP_METHOD(Phalcon_Mvc_Model, readAttribute)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval attribute_zv, _1;
	zend_string *attribute = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attribute_zv);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(attribute)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&attribute_zv);
	ZVAL_STR_COPY(&attribute_zv, attribute);
	_0 = zephir_isset_property_value_zval(this_ptr, &attribute_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_0)) {
		RETURN_MM_NULL();
	}
	zephir_memory_observe(&_1);
	zephir_read_property_zval(&_1, this_ptr, &attribute_zv, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_1);
}

/**
 * Refreshes the model attributes re-querying the record from the database
 */
PHP_METHOD(Phalcon_Mvc_Model, refresh)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[33];
	zephir_foreach_cursor _14;
	HashPosition _12;
	zval fields, _16, _15$$9;
	zval metaData, readConnection, schema, source, table, uniqueKey, tables, uniqueParams, dialect, row, attribute, manager, columnMap, _0, _3, _10, _11, *_13, _17, _18, _21, _1$$3, _2$$3, _4$$6, _7$$6, _5$$7, _6$$7, _8$$8, _9$$8, _19$$10, _20$$10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&readConnection);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&uniqueKey);
	ZVAL_UNDEF(&tables);
	ZVAL_UNDEF(&uniqueParams);
	ZVAL_UNDEF(&dialect);
	ZVAL_UNDEF(&row);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$6);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_5$$7);
	ZVAL_UNDEF(&_6$$7);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_19$$10);
	ZVAL_UNDEF(&_20$$10);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_15$$9);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_method_cache _zephir_call_cache[19];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 33, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!ZEPHIR_IS_LONG(&_0, 0))) {
		ZEPHIR_INIT_VAR(&_1$$3);
		object_init_ex(&_1$$3, phalcon_mvc_model_exceptions_recordcannotrefresh_ce);
		zephir_constructor_start(&_1$$3);
		ZEPHIR_INIT_VAR(&_2$$3);
		zephir_get_class(&_2$$3, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_1$$3, "__construct", &_zephir_call_cache[0], &_2$$3);
		zephir_check_call_status();
		zephir_constructor_finish(&_1$$3);
		zephir_throw_exception_debug(&_1$$3, "phalcon/Mvc/Model.zep", 3488);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&readConnection, this_ptr, "getReadConnection", &_zephir_call_cache[2]);
	zephir_check_call_status();
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_3);
	ZEPHIR_CALL_METHOD_CACHED(&schema, this_ptr, "getSchema", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&source, this_ptr, "getSource", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (zephir_is_true(&schema)) {
		ZEPHIR_INIT_VAR(&table);
		zephir_create_array(&table, 2, 0);
		zephir_array_fast_append(&table, &schema);
		zephir_array_fast_append(&table, &source);
	} else {
		ZEPHIR_CPY_WRT(&table, &source);
	}
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "uniqueKey"), 1033, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueKey, &_3);
	if (!(zephir_is_true(&uniqueKey))) {
		ZEPHIR_CALL_METHOD_CACHED(&_4$$6, this_ptr, "has", &_zephir_call_cache[5], &metaData, &readConnection);
		zephir_check_call_status();
		if (UNEXPECTED(!zephir_is_true(&_4$$6))) {
			ZEPHIR_INIT_VAR(&_5$$7);
			object_init_ex(&_5$$7, phalcon_mvc_model_exceptions_recordcannotrefresh_ce);
			zephir_constructor_start(&_5$$7);
			ZEPHIR_INIT_VAR(&_6$$7);
			zephir_get_class(&_6$$7, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$7, "__construct", &_zephir_call_cache[6], &_6$$7);
			zephir_check_call_status();
			zephir_constructor_finish(&_5$$7);
			zephir_throw_exception_debug(&_5$$7, "phalcon/Mvc/Model.zep", 3511);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_read_property_cached(&_7$$6, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "uniqueKey"), 1033, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&uniqueKey, &_7$$6);
	}
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "uniqueParams"), 1034, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueParams, &_3);
	if (UNEXPECTED(Z_TYPE_P(&uniqueParams) != IS_ARRAY)) {
		ZEPHIR_INIT_VAR(&_8$$8);
		object_init_ex(&_8$$8, phalcon_mvc_model_exceptions_recordcannotrefresh_ce);
		zephir_constructor_start(&_8$$8);
		ZEPHIR_INIT_VAR(&_9$$8);
		zephir_get_class(&_9$$8, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$8, "__construct", &_zephir_call_cache[7], &_9$$8);
		zephir_check_call_status();
		zephir_constructor_finish(&_8$$8);
		zephir_throw_exception_debug(&_8$$8, "phalcon/Mvc/Model.zep", 3520);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&fields);
	array_init(&fields);
	ZEPHIR_CALL_METHOD_CACHED(&_10, &metaData, "getAttributes", &_zephir_call_cache[8], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_11);
	_12 = zephir_foreach_init(&_11, &_10, 0);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _13);
			ZEPHIR_INIT_NVAR(&_15$$9);
			zephir_create_array(&_15$$9, 1, 0);
			zephir_array_fast_append(&_15$$9, &attribute);
			zephir_array_append(&fields, &_15$$9, PH_SEPARATE, "phalcon/Mvc/Model.zep", 3529);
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
	ZEPHIR_CALL_METHOD_CACHED(&dialect, &readConnection, "getDialect", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&dialect, "select", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_16);
	zephir_create_array(&_16, 3, 0);
	zephir_array_update_key(&_16, ZEPHIR_INTERNED(_zephir_interned[4], "columns"), &fields, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_17, &readConnection, "escapeIdentifier", &_zephir_call_cache[11], &table);
	zephir_check_call_status();
	zephir_array_update_key(&_16, ZEPHIR_INTERNED(_zephir_interned[5], "tables"), &_17, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_16, ZEPHIR_INTERNED(_zephir_interned[6], "where"), &uniqueKey, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&tables, &dialect, "select", &_zephir_call_cache[10], &_16);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&readConnection, "fetchOne", &_zephir_call_cache[12]);
	zephir_check_call_status();
	zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[7], "uniqueTypes"), 1035, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_18, 2);
	ZEPHIR_CALL_METHOD_CACHED(&row, &readConnection, "fetchOne", &_zephir_call_cache[12], &tables, &_18, &uniqueParams, &_3);
	zephir_check_call_status();
	if (Z_TYPE_P(&row) == IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[13], this_ptr);
		zephir_check_call_status();
		ZVAL_NULL(&_19$$10);
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "assign", &_zephir_call_cache[14], &row, &_19$$10, &columnMap);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_20$$10, &manager, "isKeepingSnapshots", &_zephir_call_cache[15], this_ptr);
		zephir_check_call_status();
		if (zephir_is_true(&_20$$10)) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setSnapshotData", &_zephir_call_cache[16], &row, &columnMap);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "setOldSnapshotData", &_zephir_call_cache[17], &row, &columnMap);
			zephir_check_call_status();
		}
	}
	ZEPHIR_INIT_VAR(&_21);
	ZVAL_STRING(&_21, "afterFetch");
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[18], &_21);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Inserts or updates a model instance. Returning true on success or false
 * otherwise.
 *
 *```php
 * // Creating a new invoice
 * $invoice = new Invoices();
 *
 * $invoice->inv_status_flag = "mechanical";
 * $invoice->inv_title = "Test Invoice";
 * $invoice->inv_total = 1952;
 *
 * $invoice->save();
 *
 * // Updating an invoice name
 * $invoice = Invoices::findFirst("id = 100");
 *
 * $invoice->inv_title = "Biomass";
 *
 * $invoice->save();
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, save)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zval visited, _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&visited);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_support_collection_ce);
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&visited, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "doSave", &_zephir_call_cache[1], &visited);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Serializes the object ignoring connections, services, related objects or
 * static properties
 */
PHP_METHOD(Phalcon_Mvc_Model, serialize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _7;
	zend_bool _3, _4, _5;
	zval attributes, manager, dirtyState, snapshot, _0, _1, _2, _6$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&dirtyState);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&snapshot);
	ZVAL_NULL(&snapshot);
	ZVAL_NULL(&_0);
	ZVAL_BOOL(&_1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&attributes, this_ptr, "toArray", &_zephir_call_cache[0], &_0, &_1);
	zephir_check_call_status();
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&dirtyState, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "getModelsManager", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_2);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &manager, "isKeepingSnapshots", &_zephir_call_cache[2], this_ptr);
	zephir_check_call_status();
	_3 = zephir_is_true(&_2);
	if (_3) {
		zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_3 = Z_TYPE_P(&_0) != IS_NULL;
	}
	_4 = _3;
	if (_4) {
		zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5 = !ZEPHIR_IS_EQUAL(&attributes, &_1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4 = _5;
	}
	if (_4) {
		zephir_read_property_cached(&_6$$3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&snapshot, &_6$$3);
	}
	ZEPHIR_INIT_VAR(&_7);
	zephir_create_array(&_7, 3, 0);
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[2], "attributes"), &attributes, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[1], "snapshot"), &snapshot, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_7, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), &dirtyState, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_FUNCTION("serialize", NULL, 12, &_7);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets the DependencyInjection connection service name
 */
PHP_METHOD(Phalcon_Mvc_Model, setConnectionService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval connectionService_zv, _0;
	zend_string *connectionService = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connectionService_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(connectionService)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&connectionService_zv);
	ZVAL_STR_COPY(&connectionService_zv, connectionService);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setConnectionService", &_zephir_call_cache[0], this_ptr, &connectionService_zv);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the dirty state of the object using one of the DIRTY_STATE_* constants
 */
PHP_METHOD(Phalcon_Mvc_Model, setDirtyState)
{
	zval *dirtyState_param = NULL, _0;
	zend_long dirtyState;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(dirtyState)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &dirtyState_param);
	ZVAL_UNDEF(&_0);
	ZVAL_LONG(&_0, dirtyState);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, &_0);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets a custom events manager
 */
PHP_METHOD(Phalcon_Mvc_Model, setEventsManager)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *eventsManager, eventsManager_sub, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&eventsManager_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(eventsManager, phalcon_events_managerinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &eventsManager);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setCustomEventsManager", &_zephir_call_cache[0], this_ptr, eventsManager);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the record's old snapshot data.
 * This method is used internally to set old snapshot data when the model
 * was set up to keep snapshot data
 *
 * @param array data
 * @param array columnMap
 *
 * @phpstan-param array<string, mixed> $data
 * @phpstan-param mvc_hydration_column_map|null $columnMap
 */
PHP_METHOD(Phalcon_Mvc_Model, setOldSnapshotData)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[17];
	zend_bool _5$$4, _11$$8;
	zephir_foreach_cursor _4$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, *columnMap = NULL, columnMap_sub, __$null, key, value, attribute, _0$$3, *_2$$3, _3$$3, _6$$6, _7$$6, _8$$7, _9$$7, _10$$8, _12$$9, _13$$9, _14$$10, _15$$10;
	zval data, snapshot;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&columnMap_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_9$$7);
	ZVAL_UNDEF(&_10$$8);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&_14$$10);
	ZVAL_UNDEF(&_15$$10);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(columnMap)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 17, __func__);
	zephir_fetch_params(1, 1, 1, &data_param, &columnMap);
	zephir_get_arrval(&data, data_param);
	if (!columnMap) {
		columnMap = &columnMap_sub;
		columnMap = &__$null;
	}
	if (Z_TYPE_P(columnMap) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&snapshot);
		array_init(&snapshot);
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, &data, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_4$$3, 0, &_3$$3);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _2$$3);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_3$$3);
				if (Z_TYPE_P(&key) != IS_STRING) {
					continue;
				}
				ZEPHIR_OBS_NVAR(&attribute);
				_5$$4 = zephir_array_isset_fetch(&attribute, columnMap, &key, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_5$$4)) {
					ZEPHIR_INIT_NVAR(&_7$$6);
					ZVAL_STRING(&_7$$6, "orm.ignore_unknown_columns");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_6$$6, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_7$$6);
					zephir_check_call_status();
					if (UNEXPECTED(!zephir_is_true(&_6$$6))) {
						ZEPHIR_INIT_NVAR(&_8$$7);
						object_init_ex(&_8$$7, phalcon_mvc_model_exceptions_columnnotinmap_ce);
						zephir_constructor_start(&_8$$7);
						ZEPHIR_INIT_NVAR(&_9$$7);
						zephir_get_class(&_9$$7, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$7, "__construct", &_zephir_call_cache[1], &key, &_9$$7);
						zephir_check_call_status();
						zephir_constructor_finish(&_8$$7);
						zephir_throw_exception_debug(&_8$$7, "phalcon/Mvc/Model.zep", 3692);
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
				if (Z_TYPE_P(&attribute) == IS_ARRAY) {
					ZEPHIR_OBS_NVAR(&_10$$8);
					_11$$8 = zephir_array_isset_long_fetch(&_10$$8, &attribute, 0, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&attribute, &_10$$8);
					if (!(_11$$8)) {
						ZEPHIR_INIT_NVAR(&_13$$9);
						ZVAL_STRING(&_13$$9, "orm.ignore_unknown_columns");
						ZEPHIR_CALL_CE_STATIC_CACHED(&_12$$9, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_13$$9);
						zephir_check_call_status();
						if (UNEXPECTED(!zephir_is_true(&_12$$9))) {
							ZEPHIR_INIT_NVAR(&_14$$10);
							object_init_ex(&_14$$10, phalcon_mvc_model_exceptions_columnnotinmap_ce);
							zephir_constructor_start(&_14$$10);
							ZEPHIR_INIT_NVAR(&_15$$10);
							zephir_get_class(&_15$$10, this_ptr, 0);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$10, "__construct", &_zephir_call_cache[3], &key, &_15$$10);
							zephir_check_call_status();
							zephir_constructor_finish(&_14$$10);
							zephir_throw_exception_debug(&_14$$10, "phalcon/Mvc/Model.zep", 3701);
							ZEPHIR_MM_RESTORE();
							return;
						}
						continue;
					}
				}
				zephir_array_update_zval(&snapshot, &attribute, &value, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		if (UNEXPECTED(Z_TYPE_P(&data) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&data, "snapshot", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&snapshot, &data);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "oldSnapshot"), 1030, &snapshot);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets the DependencyInjection connection service name used to read data
 */
PHP_METHOD(Phalcon_Mvc_Model, setReadConnectionService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval connectionService_zv, _0;
	zend_string *connectionService = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connectionService_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(connectionService)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&connectionService_zv);
	ZVAL_STR_COPY(&connectionService_zv, connectionService);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setReadConnectionService", &_zephir_call_cache[0], this_ptr, &connectionService_zv);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Stores related records in the relation cache, so that a subsequent
 * getRelated() or property access returns them without querying.
 *
 * This is the write side of the cache getRelated() already reads. The value
 * lands in `related`, never in `dirtyRelated`.
 *
 * That is not the same as leaving save() untouched. collectRelatedToSave()
 * promotes a `related` entry into `dirtyRelated` when the entry is a single
 * ModelInterface that is new or has changed, so passing such a record here
 * does cascade on the next save(). Arrays, resultsets, and unchanged
 * records carrying snapshot data are skipped - which is why eager loading,
 * the caller this exists for, never triggers a cascade.
 *
 * @param mixed $records ModelInterface, Row, ResultsetInterface or null
 */
PHP_METHOD(Phalcon_Mvc_Model, setRelated)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval alias_zv, *records, records_sub, _0;
	zend_string *alias = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&alias_zv);
	ZVAL_UNDEF(&records_sub);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(alias)
		Z_PARAM_ZVAL(records)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	records = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&alias_zv);
	ZVAL_STR_COPY(&alias_zv, alias);
	ZEPHIR_INIT_VAR(&_0);
	zephir_fast_strtolower(&_0, &alias_zv);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "related"), 1022, &_0, records);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Sets the record's snapshot data.
 * This method is used internally to set snapshot data when the model was
 * set up to keep snapshot data
 *
 * @param array columnMap
 *
 * @phpstan-param mvc_model_data $data
 */
PHP_METHOD(Phalcon_Mvc_Model, setSnapshotData)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[20];
	zend_bool _5$$4, _6$$4, _7$$4, _11$$4, _17$$9;
	zephir_foreach_cursor _4$$3;
	HashPosition _1$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *data_param = NULL, *columnMap = NULL, columnMap_sub, __$null, key, value, attribute, _0$$3, *_2$$3, _3$$3, _8$$4, _9$$4, _10$$6, _12$$7, _13$$7, _14$$8, _15$$8, _16$$9, _18$$10, _19$$10, _20$$11, _21$$11;
	zval data, snapshot;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&columnMap_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_16$$9);
	ZVAL_UNDEF(&_18$$10);
	ZVAL_UNDEF(&_19$$10);
	ZVAL_UNDEF(&_20$$11);
	ZVAL_UNDEF(&_21$$11);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(columnMap)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 20, __func__);
	zephir_fetch_params(1, 1, 1, &data_param, &columnMap);
	zephir_get_arrval(&data, data_param);
	if (!columnMap) {
		columnMap = &columnMap_sub;
		columnMap = &__$null;
	}
	if (Z_TYPE_P(columnMap) == IS_ARRAY) {
		ZEPHIR_INIT_VAR(&snapshot);
		array_init(&snapshot);
		ZEPHIR_INIT_NVAR(&_0$$3);
		_1$$3 = zephir_foreach_init(&_0$$3, &data, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$3 = zephir_foreach_cursor_at(&_0$$3, _1$$3, 0);
		while (1) {
			_2$$3 = zephir_foreach_next(&_0$$3, &_4$$3, 0, &_3$$3);
			if (!_2$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&value);
			ZVAL_COPY_DEREF(&value, _2$$3);
			ZEPHIR_INIT_NVAR(&key);
			ZVAL_COPY_VALUE(&key, &_3$$3);
				if (Z_TYPE_P(&key) != IS_STRING) {
					continue;
				}
				_5$$4 = Z_TYPE_P(columnMap) == IS_ARRAY;
				if (_5$$4) {
					_6$$4 = zephir_array_isset_value(columnMap, &key);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_5$$4 = !(_6$$4);
				}
				_7$$4 = _5$$4;
				if (_7$$4) {
					ZEPHIR_INIT_NVAR(&_9$$4);
					ZVAL_STRING(&_9$$4, "orm.case_insensitive_column_map");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_8$$4, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_9$$4);
					zephir_check_call_status();
					_7$$4 = zephir_is_true(&_8$$4);
				}
				if (_7$$4) {
					ZEPHIR_CALL_CE_STATIC_CACHED(&_10$$6, phalcon_mvc_model_hydration_caseinsensitivecolumnmap_ce, "caseInsensitiveColumnMap", &_zephir_call_cache[1], columnMap, &key);
					zephir_check_call_status();
					ZEPHIR_CPY_WRT(&key, &_10$$6);
				}
				ZEPHIR_OBS_NVAR(&attribute);
				_11$$4 = zephir_array_isset_fetch(&attribute, columnMap, &key, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_11$$4)) {
					ZEPHIR_INIT_NVAR(&_13$$7);
					ZVAL_STRING(&_13$$7, "orm.ignore_unknown_columns");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_12$$7, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_13$$7);
					zephir_check_call_status();
					if (UNEXPECTED(!zephir_is_true(&_12$$7))) {
						ZEPHIR_INIT_NVAR(&_14$$8);
						object_init_ex(&_14$$8, phalcon_mvc_model_exceptions_columnnotinmap_ce);
						zephir_constructor_start(&_14$$8);
						ZEPHIR_INIT_NVAR(&_15$$8);
						zephir_get_class(&_15$$8, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_14$$8, "__construct", &_zephir_call_cache[3], &key, &_15$$8);
						zephir_check_call_status();
						zephir_constructor_finish(&_14$$8);
						zephir_throw_exception_debug(&_14$$8, "phalcon/Mvc/Model.zep", 3791);
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
				if (Z_TYPE_P(&attribute) == IS_ARRAY) {
					ZEPHIR_OBS_NVAR(&_16$$9);
					_17$$9 = zephir_array_isset_long_fetch(&_16$$9, &attribute, 0, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CPY_WRT(&attribute, &_16$$9);
					if (!(_17$$9)) {
						ZEPHIR_INIT_NVAR(&_19$$10);
						ZVAL_STRING(&_19$$10, "orm.ignore_unknown_columns");
						ZEPHIR_CALL_CE_STATIC_CACHED(&_18$$10, phalcon_support_settings_ce, "get", &_zephir_call_cache[4], &_19$$10);
						zephir_check_call_status();
						if (UNEXPECTED(!zephir_is_true(&_18$$10))) {
							ZEPHIR_INIT_NVAR(&_20$$11);
							object_init_ex(&_20$$11, phalcon_mvc_model_exceptions_columnnotinmap_ce);
							zephir_constructor_start(&_20$$11);
							ZEPHIR_INIT_NVAR(&_21$$11);
							zephir_get_class(&_21$$11, this_ptr, 0);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_20$$11, "__construct", &_zephir_call_cache[5], &key, &_21$$11);
							zephir_check_call_status();
							zephir_constructor_finish(&_20$$11);
							zephir_throw_exception_debug(&_20$$11, "phalcon/Mvc/Model.zep", 3800);
							ZEPHIR_MM_RESTORE();
							return;
						}
						continue;
					}
				}
				zephir_array_update_zval(&snapshot, &attribute, &value, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_0$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		if (UNEXPECTED(Z_TYPE_P(&data) != IS_ARRAY)) {
			zephir_throw_variable_type_error(&data, "snapshot", "array");
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&snapshot, &data);
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "snapshot"), 1024, &snapshot);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Marks one or more many-to-many relationships to be synchronized (or not)
 * on the next save() call, overriding the relation's `sync` option for that
 * save only. The flag is cleared after save().
 *
 * When syncing is enabled, intermediate rows for related records no longer
 * present in the assigned array are deleted.
 *
 *```php
 * // Sync only the "tags" relationship on this save
 * $post->setSync("tags")->save();
 *
 * // Sync every many-to-many relationship on this save
 * $post->setSync()->save();
 *
 * // Disable syncing for every relationship on this save
 * $post->setSync("*", false)->save();
 *
 * // Disable syncing for specific relationships on this save
 * $post->setSync(["tags", "categories"], false)->save();
 *```
 *
 * @param array|string|null $elements
 *
 * @phpstan-param array<array-key, mixed> $elements
 */
PHP_METHOD(Phalcon_Mvc_Model, setSync)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _6$$4;
	HashPosition _4$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool enabled = 1, _0;
	zval *elements = NULL, elements_sub, *enabled_param = NULL, __$null, alias, _9, _10, _1$$3, _2$$3, _3$$4, *_5$$4, _7$$5, _8$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&elements_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zend_string *_zephir_interned[2];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(elements)
		Z_PARAM_BOOL(enabled)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 0, 2, &elements, &enabled_param);
	if (!elements) {
		elements = &elements_sub;
		elements = &__$null;
	}
	_0 = Z_TYPE_P(elements) == IS_NULL;
	if (!(_0)) {
		_0 = ZEPHIR_IS_STRING_IDENTICAL(elements, "*");
	}
	if (_0) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_INTERNED_STR(&_1$$3, ZEPHIR_INTERNED(_zephir_interned[0], "*"));
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_BOOL(&_2$$3, enabled);
		zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "syncRelated"), 1029, &_1$$3, &_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_THIS();
	}
	if (Z_TYPE_P(elements) == IS_ARRAY) {
		ZEPHIR_INIT_NVAR(&_3$$4);
		_4$$4 = zephir_foreach_init(&_3$$4, elements, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_6$$4 = zephir_foreach_cursor_at(&_3$$4, _4$$4, 0);
		while (1) {
			_5$$4 = zephir_foreach_next(&_3$$4, &_6$$4, 0, NULL);
			if (!_5$$4) {
				break;
			}
			ZEPHIR_INIT_NVAR(&alias);
			ZVAL_COPY_DEREF(&alias, _5$$4);
				ZEPHIR_INIT_NVAR(&_7$$5);
				zephir_fast_strtolower(&_7$$5, &alias);
				ZEPHIR_INIT_NVAR(&_8$$5);
				ZVAL_BOOL(&_8$$5, enabled);
				zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "syncRelated"), 1029, &_7$$5, &_8$$5);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_3$$4);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_THIS();
	}
	ZEPHIR_INIT_VAR(&_9);
	zephir_fast_strtolower(&_9, elements);
	ZEPHIR_INIT_VAR(&_10);
	ZVAL_BOOL(&_10, enabled);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "syncRelated"), 1029, &_9, &_10);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_THIS();
}

/**
 * Sets a transaction related to the Model instance
 *
 *```php
 * use Phalcon\Mvc\Model\Transaction\Manager as TxManager;
 * use Phalcon\Mvc\Model\Transaction\Failed as TxFailed;
 *
 * try {
 *     $txManager = new TxManager();
 *
 *     $transaction = $txManager->get();
 *
 *     $invoice = new Invoices();
 *
 *     $invoice->setTransaction($transaction);
 *
 *     $invoice->inv_title       = "WALL·E";
 *     $invoice->created_at = date("Y-m-d");
 *
 *     if ($invoice->save() === false) {
 *         $transaction->rollback("Can't save invoice");
 *     }
 *
 *     $invoicePart = new OrdersProducts();
 *
 *     $invoicePart->setTransaction($transaction);
 *
 *     $invoicePart->type = "head";
 *
 *     if ($invoicePart->save() === false) {
 *         $transaction->rollback("Invoices part cannot be saved");
 *     }
 *
 *     $transaction->commit();
 * } catch (TxFailed $e) {
 *     echo "Failed, reason: ", $e->getMessage();
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, setTransaction)
{
	zval *transaction, transaction_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&transaction_sub);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(transaction, phalcon_mvc_model_transactioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &transaction);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "transaction"), 1032, transaction);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

/**
 * Sets the DependencyInjection connection service name used to write data
 */
PHP_METHOD(Phalcon_Mvc_Model, setWriteConnectionService)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval connectionService_zv, _0;
	zend_string *connectionService = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connectionService_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(connectionService)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&connectionService_zv);
	ZVAL_STR_COPY(&connectionService_zv, connectionService);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setWriteConnectionService", &_zephir_call_cache[0], this_ptr, &connectionService_zv);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Skips the current operation forcing a success state
 */
PHP_METHOD(Phalcon_Mvc_Model, skipOperation)
{
	zval *skip_param = NULL, __$true, __$false;
	zend_bool skip;
	zval *this_ptr = getThis();

	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(skip)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(1, 0, &skip_param);
	if (skip) {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "skipped"), 1028, &__$true);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	} else {
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "skipped"), 1028, &__$false);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
}

/**
 * Returns the instance as an array representation
 *
 *```php
 * print_r(
 *     $invoice->toArray()
 * );
 *```
 *
 * @param array $columns
 *
 * @phpstan-return array<string, mixed>
 */
PHP_METHOD(Phalcon_Mvc_Model, toArray)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zend_bool _5$$4, _6$$4, _10$$4, _15$$9, _17$$3, _19$$3, _20$$3;
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval data;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *columns = NULL, columns_sub, *useGetter = NULL, useGetter_sub, __$null, __$true, attribute, attributeField, columnMap, metaData, method, _0, _1, *_3, _7$$4, _8$$4, _9$$5, _11$$6, _12$$6, _13$$7, _14$$7, _16$$3, _18$$3, _21$$12, _22$$11, _23$$11, _24$$15;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&columns_sub);
	ZVAL_UNDEF(&useGetter_sub);
	ZVAL_NULL(&__$null);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$5);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_12$$6);
	ZVAL_UNDEF(&_13$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_18$$3);
	ZVAL_UNDEF(&_21$$12);
	ZVAL_UNDEF(&_22$$11);
	ZVAL_UNDEF(&_23$$11);
	ZVAL_UNDEF(&_24$$15);
	ZVAL_UNDEF(&data);
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 2)
		Z_PARAM_OPTIONAL
		Z_PARAM_ZVAL_OR_NULL(columns)
		Z_PARAM_ZVAL(useGetter)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	zephir_fetch_params(1, 0, 2, &columns, &useGetter);
	if (!columns) {
		columns = &columns_sub;
		columns = &__$null;
	}
	if (!useGetter) {
		useGetter = &useGetter_sub;
		useGetter = &__$true;
	}
	ZEPHIR_INIT_VAR(&data);
	array_init(&data);
	ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&columnMap, &metaData, "getColumnMap", &_zephir_call_cache[1], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_0, &metaData, "getAttributes", &_zephir_call_cache[2], this_ptr);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _3);
			if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
				_5$$4 = zephir_array_isset_value(&columnMap, &attribute);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_6$$4 = !(_5$$4);
				if (_6$$4) {
					ZEPHIR_INIT_NVAR(&_8$$4);
					ZVAL_STRING(&_8$$4, "orm.case_insensitive_column_map");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_7$$4, phalcon_support_settings_ce, "get", &_zephir_call_cache[3], &_8$$4);
					zephir_check_call_status();
					_6$$4 = zephir_is_true(&_7$$4);
				}
				if (_6$$4) {
					ZEPHIR_CALL_CE_STATIC_CACHED(&_9$$5, phalcon_mvc_model_hydration_caseinsensitivecolumnmap_ce, "caseInsensitiveColumnMap", &_zephir_call_cache[4], &columnMap, &attribute);
					zephir_check_call_status();
					ZEPHIR_CPY_WRT(&attribute, &_9$$5);
				}
				ZEPHIR_OBS_NVAR(&attributeField);
				_10$$4 = zephir_array_isset_fetch(&attributeField, &columnMap, &attribute, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_10$$4)) {
					ZEPHIR_INIT_NVAR(&_12$$6);
					ZVAL_STRING(&_12$$6, "orm.ignore_unknown_columns");
					ZEPHIR_CALL_CE_STATIC_CACHED(&_11$$6, phalcon_support_settings_ce, "get", &_zephir_call_cache[5], &_12$$6);
					zephir_check_call_status();
					if (UNEXPECTED(!zephir_is_true(&_11$$6))) {
						ZEPHIR_INIT_NVAR(&_13$$7);
						object_init_ex(&_13$$7, phalcon_mvc_model_exceptions_columnnotinmap_ce);
						zephir_constructor_start(&_13$$7);
						ZEPHIR_INIT_NVAR(&_14$$7);
						zephir_get_class(&_14$$7, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_13$$7, "__construct", &_zephir_call_cache[6], &attribute, &_14$$7);
						zephir_check_call_status();
						zephir_constructor_finish(&_13$$7);
						zephir_throw_exception_debug(&_13$$7, "phalcon/Mvc/Model.zep", 3968);
						ZEPHIR_MM_RESTORE();
						return;
					}
					continue;
				}
			} else {
				ZEPHIR_CPY_WRT(&attributeField, &attribute);
			}
			if (Z_TYPE_P(columns) == IS_ARRAY) {
				_15$$9 = zephir_fast_in_array(&attributeField, columns);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_15$$9)) {
					continue;
				}
			}
			ZEPHIR_INIT_NVAR(&_16$$3);
			zephir_camelize(&_16$$3, &attributeField, NULL );
			ZEPHIR_INIT_NVAR(&method);
			ZEPHIR_CONCAT_SV(&method, "get", &_16$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_17$$3 = ZEPHIR_IS_TRUE_IDENTICAL(useGetter);
			if (_17$$3) {
				ZEPHIR_INIT_NVAR(&_18$$3);
				ZVAL_STRING(&_18$$3, "getSource");
				_17$$3 = !ZEPHIR_IS_IDENTICAL(&_18$$3, &method);
			}
			_19$$3 = _17$$3;
			if (_19$$3) {
				_19$$3 = (zephir_method_exists(this_ptr, &method)  == SUCCESS);
			}
			if (_19$$3) {

				/* try_start_1: */

					ZEPHIR_CALL_METHOD_ZVAL(&_21$$12, this_ptr, &method, NULL, 0);
					zephir_check_call_status_or_jump(try_end_1);
					zephir_array_update_zval(&data, &attributeField, &_21$$12, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						goto try_end_1;
					}

				try_end_1:

				if (EG(exception)) {
					ZEPHIR_INIT_NVAR(&_22$$11);
					ZVAL_OBJ(&_22$$11, EG(exception));
					Z_ADDREF_P(&_22$$11);
					ZEPHIR_INIT_NVAR(&_23$$11);
					if (zephir_is_instance_of(&_22$$11, SL("Error"))) {
						zend_clear_exception();
						ZEPHIR_CPY_WRT(&_23$$11, &_22$$11);
						zephir_array_update_zval(&data, &attributeField, &__$null, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				_20$$3 = zephir_isset_property_value_zval(this_ptr, &attributeField);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_20$$3) {
					ZEPHIR_OBS_NVAR(&_24$$15);
					zephir_read_property_zval(&_24$$15, this_ptr, &attributeField, PH_NOISY_CC);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_zval(&data, &attributeField, &_24$$15, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_update_zval(&data, &attributeField, &__$null, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CTOR(&data);
}

/**
 * Unserializes the object from a serialized string
 */
PHP_METHOD(Phalcon_Mvc_Model, unserialize)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zephir_foreach_cursor _13$$8;
	HashPosition _10$$8;
	zend_bool _0$$3, _8$$3, _16$$3, _17$$15;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval data_zv, attributes, container, manager, key, value, snapshot, properties, dirtyState, _4$$3, _5$$3, _1$$4, _2$$5, _3$$5, _6$$6, _7$$6, _9$$8, *_11$$8, _12$$8, _14$$9, _15$$9, _18$$16;
	zend_string *data = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&data_zv);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&container);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&properties);
	ZVAL_UNDEF(&dirtyState);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$5);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_6$$6);
	ZVAL_UNDEF(&_7$$6);
	ZVAL_UNDEF(&_9$$8);
	ZVAL_UNDEF(&_12$$8);
	ZVAL_UNDEF(&_14$$9);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_18$$16);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[7];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(data)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);
	zephir_memory_observe(&data_zv);
	ZVAL_STR_COPY(&data_zv, data);
	ZEPHIR_CALL_FUNCTION(&attributes, "unserialize", NULL, 16, &data_zv);
	zephir_check_call_status();
	if (Z_TYPE_P(&attributes) == IS_ARRAY) {
		_0$$3 = zephir_array_isset_value_key(&attributes, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_0$$3)) {
			ZEPHIR_INIT_VAR(&_1$$4);
			zephir_create_array(&_1$$4, 1, 0);
			zephir_array_update_key(&_1$$4, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"), &attributes, PH_COPY | PH_SEPARATE);
			ZEPHIR_CPY_WRT(&attributes, &_1$$4);
		}
		ZEPHIR_CALL_CE_STATIC_CACHED(&container, phalcon_di_di_ce, "getDefault", &_zephir_call_cache[0]);
		zephir_check_call_status();
		if (Z_TYPE_P(&container) == IS_NULL) {
			ZEPHIR_INIT_VAR(&_2$$5);
			object_init_ex(&_2$$5, phalcon_mvc_model_exceptions_modelormservicesunavailable_ce);
			zephir_constructor_start(&_2$$5);
			ZEPHIR_INIT_VAR(&_3$$5);
			zephir_get_class(&_3$$5, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$5, "__construct", &_zephir_call_cache[1], &_3$$5);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$5);
			zephir_throw_exception_debug(&_2$$5, "phalcon/Mvc/Model.zep", 4034);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "container"), 1019, &container);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_5$$3);
		ZVAL_STRING(&_5$$3, "modelsManager");
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, &container, "getShared", &_zephir_call_cache[2], &_5$$3);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&manager, &_4$$3);
		if (UNEXPECTED(Z_TYPE_P(&manager) != IS_OBJECT)) {
			ZEPHIR_INIT_VAR(&_6$$6);
			object_init_ex(&_6$$6, phalcon_mvc_model_exceptions_invalidmodelsmanagerservice_ce);
			zephir_constructor_start(&_6$$6);
			ZEPHIR_INIT_VAR(&_7$$6);
			zephir_get_class(&_7$$6, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_6$$6, "__construct", &_zephir_call_cache[3], &_7$$6);
			zephir_check_call_status();
			zephir_constructor_finish(&_6$$6);
			zephir_throw_exception_debug(&_6$$6, "phalcon/Mvc/Model.zep", 4048);
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "modelsManager"), 1020, &manager);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(NULL, &manager, "initialize", &_zephir_call_cache[4], this_ptr);
		zephir_check_call_status();
		if ((zephir_method_exists_ex(this_ptr, ZEND_STRL("onconstruct")) == SUCCESS)) {
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "onConstruct", &_zephir_call_cache[5]);
			zephir_check_call_status();
		}
		zephir_memory_observe(&properties);
		_8$$3 = zephir_array_isset_key_fetch(&properties, &attributes, ZEPHIR_INTERNED(_zephir_interned[0], "attributes"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_8$$3) {
			ZEPHIR_INIT_NVAR(&_9$$8);
			_10$$8 = zephir_foreach_init(&_9$$8, &properties, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_13$$8 = zephir_foreach_cursor_at(&_9$$8, _10$$8, 0);
			while (1) {
				_11$$8 = zephir_foreach_next(&_9$$8, &_13$$8, 0, &_12$$8);
				if (!_11$$8) {
					break;
				}
				ZEPHIR_INIT_NVAR(&value);
				ZVAL_COPY_DEREF(&value, _11$$8);
				ZEPHIR_INIT_NVAR(&key);
				ZVAL_COPY_VALUE(&key, &_12$$8);

					/* try_start_1: */

						zephir_update_property_zval_zval(this_ptr, &key, &value);
						if (UNEXPECTED(EG(exception))) {
							goto try_end_1;
						}

					try_end_1:

					if (EG(exception)) {
						ZEPHIR_INIT_NVAR(&_14$$9);
						ZVAL_OBJ(&_14$$9, EG(exception));
						Z_ADDREF_P(&_14$$9);
						ZEPHIR_INIT_NVAR(&_15$$9);
						if (zephir_is_instance_of(&_14$$9, SL("TypeError"))) {
							zend_clear_exception();
							ZEPHIR_CPY_WRT(&_15$$9, &_14$$9);
						} else {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_9$$8);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_NVAR(&properties);
			array_init(&properties);
		}
		zephir_memory_observe(&dirtyState);
		_16$$3 = zephir_array_isset_key_fetch(&dirtyState, &attributes, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_16$$3) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 1023, &dirtyState);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, &manager, "isKeepingSnapshots", &_zephir_call_cache[6], this_ptr);
		zephir_check_call_status();
		if (zephir_is_true(&_4$$3)) {
			zephir_memory_observe(&snapshot);
			_17$$15 = zephir_array_isset_key_fetch(&snapshot, &attributes, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_17$$15) {
				ZEPHIR_INIT_VAR(&_18$$16);
				if (Z_TYPE_P(&snapshot) != IS_NULL) {
					ZEPHIR_CPY_WRT(&_18$$16, &snapshot);
				} else {
					ZEPHIR_CPY_WRT(&_18$$16, &properties);
				}
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 1024, &_18$$16);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 1024, &properties);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Updates a model instance. If the instance does not exist in the
 * persistence it will throw an exception. Returning `true` on success or
 * `false` otherwise.
 *
 * ```php
 * <?php
 *
 * use MyApp\Models\Invoices;
 *
 * $invoice = Invoices::findFirst('inv_id = 4');
 *
 * $invoice->inv_total = 120;
 *
 * $invoice->update();
 * ```
 *
 * !!! warning "NOTE"
 *
 *     When retrieving the record with `findFirst()`, you need to get the full
 *     object back (no `columns` definition) but also retrieve it using the
 *     primary key. If not, the ORM will issue an `INSERT` instead of `UPDATE`.
 */
PHP_METHOD(Phalcon_Mvc_Model, update)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zval _3$$4, _5$$4;
	zval metaData, _0, _1$$3, _2$$3, _4$$4, _6$$4, _7$$4, _8$$4, _9$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_5$$4);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(&metaData, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "has", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "getWriteConnection", &_zephir_call_cache[2]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, this_ptr, "has", &_zephir_call_cache[1], &metaData, &_2$$3);
		zephir_check_call_status();
		if (!(zephir_is_true(&_1$$3))) {
			ZEPHIR_INIT_VAR(&_3$$4);
			zephir_create_array(&_3$$4, 1, 0);
			ZEPHIR_INIT_VAR(&_4$$4);
			object_init_ex(&_4$$4, phalcon_messages_message_ce);
			zephir_constructor_start(&_4$$4);
			ZEPHIR_INIT_VAR(&_5$$4);
			zephir_create_array(&_5$$4, 1, 0);
			ZEPHIR_INIT_VAR(&_6$$4);
			zephir_get_class(&_6$$4, this_ptr, 0);
			zephir_array_update_key(&_5$$4, ZEPHIR_INTERNED(_zephir_interned[1], "model"), &_6$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_INIT_NVAR(&_6$$4);
			ZVAL_STRING(&_6$$4, "Record cannot be updated because it does not exist");
			ZEPHIR_INIT_VAR(&_7$$4);
			ZVAL_STRING(&_7$$4, "");
			ZEPHIR_INIT_VAR(&_8$$4);
			ZVAL_STRING(&_8$$4, "InvalidUpdateAttempt");
			ZVAL_LONG(&_9$$4, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_4$$4, "__construct", &_zephir_call_cache[3], &_6$$4, &_7$$4, &_8$$4, &_9$$4, &_5$$4);
			zephir_check_call_status();
			zephir_constructor_finish(&_4$$4);
			zephir_array_fast_append(&_3$$4, &_4$$4);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "errorMessages"), 1025, &_3$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "save", &_zephir_call_cache[4]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Check whether validation process has generated any messages
 *
 *```php
 * use Phalcon\Mvc\Model;
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\ExclusionIn;
 *
 * class Subscriptors extends Model
 * {
 *     public function validation()
 *     {
 *         $validator = new Validation();
 *
 *         $validator->validate(
 *             "status",
 *             new ExclusionIn(
 *                 [
 *                     "domain" => [
 *                         "A",
 *                         "I",
 *                     ],
 *                 ]
 *             )
 *         );
 *
 *         return $this->validate($validator);
 *     }
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, validationHasFailed)
{
	zend_bool _0;
	zval *this_ptr = getThis();

	ZEND_TLS zend_string *_zephir_interned[1];
	_0 = zephir_isempty_property_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "errorMessages"), 1025);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_BOOL(!(_0));
}

/**
 * Writes an attribute value by its name
 *
 *```php
 * $invoice->writeAttribute("name", "Rosey");
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, writeAttribute)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval attribute_zv, *value, value_sub, _0, _1;
	zend_string *attribute = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attribute_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(attribute)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&attribute_zv);
	ZVAL_STR_COPY(&attribute_zv, attribute);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Phalcon\\Mvc\\Model");
	ZEPHIR_CALL_FUNCTION(&_1, "property_exists", NULL, 6, &_0, &attribute_zv);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		RETURN_MM_NULL();
	}
	zephir_update_property_zval_zval(this_ptr, &attribute_zv, value);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets a list of attributes that must be skipped from the
 * generated UPDATE statement
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->allowEmptyStringValues(
 *             [
 *                 "name",
 *             ]
 *         );
 *     }
 * }
 *```
 *
 * @phpstan-param mvc_model_attributes $attributes
 */
PHP_METHOD(Phalcon_Mvc_Model, allowEmptyStringValues)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *attributes_param = NULL, __$true, keysAttributes, attribute, _0, *_2, _4;
	zval attributes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&keysAttributes);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &attributes_param);
	zephir_get_arrval(&attributes, attributes_param);
	ZEPHIR_INIT_VAR(&keysAttributes);
	array_init(&keysAttributes);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &attributes, 0);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _2);
			zephir_array_update_zval(&keysAttributes, &attribute, &__$true, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "setEmptyStringAttributes", &_zephir_call_cache[1], this_ptr, &keysAttributes);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Setup a reverse 1-1 or n-1 relation between two models
 *
 *```php
 * class OrdersProducts extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->belongsTo(
 *             "oxp_ord_id",
 *             Invoices::class,
 *             "id"
 *         );
 *     }
 * }
 *```
 *
 * @param array $options = [
 *     'reusable' => false,
 *     'alias' => 'someAlias',
 *     'foreignKey' => [
 *         'message' => null,
 *         'allowNulls' => false,
 *         'action' => null
 *     ],
 *     'params' => [
 *         'conditions' => '',
 *         'columns' => '',
 *         'bind' => [],
 *         'bindTypes' => [],
 *         'order' => '',
 *         'limit' => 10,
 *         'offset' => 5,
 *         'group' => 'name, status',
 *         'for_update' => false,
 *         'shared_lock' => false,
 *         'cache' => [
 *             'lifetime' => 3600,
 *             'key' => 'my-find-key'
 *         ],
 *         'hydration' => null
 *     ]
 * ]
 *
 * @phpstan-param mvc_relation_options $options
 */
PHP_METHOD(Phalcon_Mvc_Model, belongsTo)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zend_string *referenceModel = NULL;
	zval *fields, fields_sub, referenceModel_zv, *referencedFields, referencedFields_sub, *options_param = NULL, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fields_sub);
	ZVAL_UNDEF(&referenceModel_zv);
	ZVAL_UNDEF(&referencedFields_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_ZVAL(fields)
		Z_PARAM_STR(referenceModel)
		Z_PARAM_ZVAL(referencedFields)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	fields = ZEND_CALL_ARG(execute_data, 1);
	referencedFields = ZEND_CALL_ARG(execute_data, 3);
	if (ZEND_NUM_ARGS() > 3) {
		options_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&referenceModel_zv);
	ZVAL_STR_COPY(&referenceModel_zv, referenceModel);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "addBelongsTo", &_zephir_call_cache[0], this_ptr, fields, &referenceModel_zv, referencedFields, &options);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Cancel the current operation
 */
PHP_METHOD(Phalcon_Mvc_Model, cancelOperation)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1$$3, _2$$4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$4);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "operationMade"), 1027, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (ZEPHIR_IS_LONG(&_0, 3)) {
		ZEPHIR_INIT_VAR(&_1$$3);
		ZVAL_STRING(&_1$$3, "notDeleted");
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[0], &_1$$3);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_VAR(&_2$$4);
		ZVAL_STRING(&_2$$4, "notSaved");
		ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[1], &_2$$4);
		zephir_check_call_status();
	}
	ZEPHIR_MM_RESTORE();
}

/**
 * Reads "belongs to" relations and check the virtual foreign keys when
 * inserting or updating records to verify that inserted/updated values are
 * present in the related entity
 */
PHP_METHOD(Phalcon_Mvc_Model, checkForeignKeysRestrict)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[37];
	zephir_foreach_cursor _4, _12$$7;
	HashPosition _2, _9$$7;
	zend_bool error = 0, validateWithNulls = 0, _5$$3, _18$$3, _20$$3, _13$$8, _16$$10, _19$$13, _24$$16;
	zval conditions, _22$$3, _27$$16;
	zval manager, belongsTo, foreignKey, relation, position, bindParams, extraConditions, message, messageField, fields, referencedFields, field, referencedModel, value, allowNulls, _0, _1, *_3, _7$$3, _21$$3, _23$$3, _6$$5, _8$$7, *_10$$7, _11$$7, _14$$8, _15$$8, _17$$10, _26$$16, _28$$16, _29$$16, _30$$16, _25$$18, _31$$22, _32$$22, _33$$23;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, action = 0, numberNull = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&belongsTo);
	ZVAL_UNDEF(&foreignKey);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&position);
	ZVAL_UNDEF(&bindParams);
	ZVAL_UNDEF(&extraConditions);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&messageField);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&referencedModel);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&allowNulls);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_21$$3);
	ZVAL_UNDEF(&_23$$3);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_14$$8);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_17$$10);
	ZVAL_UNDEF(&_26$$16);
	ZVAL_UNDEF(&_28$$16);
	ZVAL_UNDEF(&_29$$16);
	ZVAL_UNDEF(&_30$$16);
	ZVAL_UNDEF(&_25$$18);
	ZVAL_UNDEF(&_31$$22);
	ZVAL_UNDEF(&_32$$22);
	ZVAL_UNDEF(&_33$$23);
	ZVAL_UNDEF(&conditions);
	ZVAL_UNDEF(&_22$$3);
	ZVAL_UNDEF(&_27$$16);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_method_cache _zephir_call_cache[13];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 37, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&belongsTo, &manager, "getBelongsTo", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	error = 0;
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &belongsTo, 0);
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
		ZEPHIR_INIT_NVAR(&relation);
		ZVAL_COPY_DEREF(&relation, _3);
			validateWithNulls = 0;
			ZEPHIR_CALL_METHOD_CACHED(&foreignKey, &relation, "getForeignKey", &_zephir_call_cache[1]);
			zephir_check_call_status();
			if (ZEPHIR_IS_FALSE_IDENTICAL(&foreignKey)) {
				continue;
			}
			action = 1;
			_5$$3 = zephir_array_isset_value_key(&foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"));
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_5$$3) {
				ZEPHIR_OBS_NVAR(&_6$$5);
				zephir_array_fetch_key(&_6$$5, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"), PH_NOISY, "phalcon/Mvc/Model.zep", 4374);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				action = zephir_get_intval(&_6$$5);
			}
			if (action != 1) {
				continue;
			}
			ZEPHIR_RESOLVE_METHOD_CACHED(&manager, "load", &_zephir_call_cache[2]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &relation, "getReferencedModel", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&referencedModel, &manager, "load", &_zephir_call_cache[2], &_7$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&conditions);
			array_init(&conditions);
			ZEPHIR_INIT_NVAR(&bindParams);
			array_init(&bindParams);
			numberNull = 0;
			ZEPHIR_CALL_METHOD_CACHED(&fields, &relation, "getFields", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&referencedFields, &relation, "getReferencedFields", &_zephir_call_cache[5]);
			zephir_check_call_status();
			if (Z_TYPE_P(&fields) == IS_ARRAY) {
				ZEPHIR_INIT_NVAR(&_8$$7);
				_9$$7 = zephir_foreach_init(&_8$$7, &fields, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_12$$7 = zephir_foreach_cursor_at(&_8$$7, _9$$7, 0);
				while (1) {
					_10$$7 = zephir_foreach_next(&_8$$7, &_12$$7, 0, &_11$$7);
					if (!_10$$7) {
						break;
					}
					ZEPHIR_INIT_NVAR(&field);
					ZVAL_COPY_DEREF(&field, _10$$7);
					ZEPHIR_INIT_NVAR(&position);
					ZVAL_COPY_VALUE(&position, &_11$$7);
						ZEPHIR_OBS_NVAR(&value);
						_13$$8 = zephir_fetch_property_zval(&value, this_ptr, &field, PH_SILENT_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_OBS_NVAR(&_14$$8);
						zephir_array_fetch(&_14$$8, &referencedFields, &position, PH_NOISY, "phalcon/Mvc/Model.zep", 4409);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_INIT_NVAR(&_15$$8);
						ZEPHIR_CONCAT_SVSV(&_15$$8, "[", &_14$$8, "] = ?", &position);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&conditions, &_15$$8, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4409);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&bindParams, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4410);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (Z_TYPE_P(&value) == IS_NULL) {
							numberNull++;
						}
				}
				ZEPHIR_INIT_NVAR(&_8$$7);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				validateWithNulls = numberNull == zephir_fast_count_int(&fields);
			} else {
				ZEPHIR_OBS_NVAR(&value);
				_16$$10 = zephir_fetch_property_zval(&value, this_ptr, &fields, PH_SILENT_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_17$$10);
				ZEPHIR_CONCAT_SVS(&_17$$10, "[", &referencedFields, "] = ?0");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&conditions, &_17$$10, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4421);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&bindParams, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4422);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (Z_TYPE_P(&value) == IS_NULL) {
					validateWithNulls = 1;
				}
			}
			ZEPHIR_OBS_NVAR(&extraConditions);
			_18$$3 = zephir_array_isset_key_fetch(&extraConditions, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[2], "conditions"), 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_18$$3) {
				zephir_array_append(&conditions, &extraConditions, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4433);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			if (validateWithNulls) {
				ZEPHIR_OBS_NVAR(&allowNulls);
				_19$$13 = zephir_array_isset_key_fetch(&allowNulls, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[3], "allowNulls"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_19$$13) {
					validateWithNulls = zephir_get_boolval(&allowNulls);
				} else {
					validateWithNulls = 0;
				}
			}
			_20$$3 = !validateWithNulls;
			if (_20$$3) {
				ZEPHIR_RESOLVE_METHOD_CACHED(&referencedModel, "count", &_zephir_call_cache[6]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_22$$3);
				zephir_create_array(&_22$$3, 2, 0);
				ZEPHIR_INIT_NVAR(&_23$$3);
				zephir_fast_join_str(&_23$$3, SL(" AND "), &conditions);
				zephir_array_fast_append(&_22$$3, &_23$$3);
				zephir_array_update_key(&_22$$3, ZEPHIR_INTERNED(_zephir_interned[4], "bind"), &bindParams, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_21$$3, &referencedModel, "count", &_zephir_call_cache[6], &_22$$3);
				zephir_check_call_status();
				_20$$3 = !zephir_is_true(&_21$$3);
			}
			if (_20$$3) {
				ZEPHIR_OBS_NVAR(&message);
				_24$$16 = zephir_array_isset_key_fetch(&message, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[5], "message"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_24$$16)) {
					ZEPHIR_INIT_NVAR(&message);
					if (Z_TYPE_P(&fields) == IS_ARRAY) {
						ZEPHIR_INIT_NVAR(&_25$$18);
						zephir_fast_join_str(&_25$$18, SL(", "), &fields);
						ZEPHIR_CONCAT_SVS(&message, "Value of fields \"", &_25$$18, "\" does not exist on referenced table");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_CONCAT_SVS(&message, "Value of field \"", &fields, "\" does not exist on referenced table");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
				if (Z_TYPE_P(&fields) == IS_ARRAY) {
					ZEPHIR_INIT_NVAR(&messageField);
					zephir_fast_join_str(&messageField, SL(", "), &fields);
				} else {
					ZEPHIR_CPY_WRT(&messageField, &fields);
				}
				ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "appendMessage", &_zephir_call_cache[7]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_26$$16);
				object_init_ex(&_26$$16, phalcon_messages_message_ce);
				zephir_constructor_start(&_26$$16);
				ZEPHIR_INIT_NVAR(&_27$$16);
				zephir_create_array(&_27$$16, 2, 0);
				ZEPHIR_INIT_NVAR(&_28$$16);
				zephir_get_class(&_28$$16, this_ptr, 0);
				zephir_array_update_key(&_27$$16, ZEPHIR_INTERNED(_zephir_interned[6], "model"), &_28$$16, PH_COPY | PH_SEPARATE);
				ZEPHIR_CALL_METHOD_CACHED(&_29$$16, &relation, "getReferencedModel", &_zephir_call_cache[8]);
				zephir_check_call_status();
				zephir_array_update_key(&_27$$16, ZEPHIR_INTERNED(_zephir_interned[7], "referenceModel"), &_29$$16, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_28$$16);
				ZVAL_STRING(&_28$$16, "ConstraintViolation");
				ZVAL_LONG(&_30$$16, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_26$$16, "__construct", &_zephir_call_cache[9], &message, &messageField, &_28$$16, &_30$$16, &_27$$16);
				zephir_check_call_status();
				zephir_constructor_finish(&_26$$16);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessage", &_zephir_call_cache[7], &_26$$16);
				zephir_check_call_status();
				error = 1;
				break;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (error) {
		ZEPHIR_INIT_VAR(&_32$$22);
		ZVAL_STRING(&_32$$22, "orm.events");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_31$$22, phalcon_support_settings_ce, "get", &_zephir_call_cache[10], &_32$$22);
		zephir_check_call_status();
		if (zephir_is_true(&_31$$22)) {
			ZEPHIR_INIT_VAR(&_33$$23);
			ZVAL_STRING(&_33$$23, "onValidationFails");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[11], &_33$$23);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "cancelOperation", &_zephir_call_cache[12]);
			zephir_check_call_status();
		}
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Reads both "hasMany" and "hasOne" relations and checks the virtual
 * foreign keys (cascade) when deleting records
 */
PHP_METHOD(Phalcon_Mvc_Model, checkForeignKeysReverseCascade)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _5$$3, _6$$3, _8$$3;
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval manager, relations, relation, foreignKey, related, _0, _1, *_3, _9$$3, _7$$5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, action = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&relations);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&foreignKey);
	ZVAL_UNDEF(&related);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_7$$5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&relations, &manager, "getHasOneAndHasMany", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &relations, 0);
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
		ZEPHIR_INIT_NVAR(&relation);
		ZVAL_COPY_DEREF(&relation, _3);
			ZEPHIR_CALL_METHOD_CACHED(&foreignKey, &relation, "getForeignKey", &_zephir_call_cache[1]);
			zephir_check_call_status();
			if (ZEPHIR_IS_FALSE_IDENTICAL(&foreignKey)) {
				continue;
			}
			action = 0;
			_5$$3 = Z_TYPE_P(&foreignKey) == IS_ARRAY;
			if (_5$$3) {
				_6$$3 = zephir_array_isset_value_key(&foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_5$$3 = _6$$3;
			}
			if (_5$$3) {
				ZEPHIR_OBS_NVAR(&_7$$5);
				zephir_array_fetch_key(&_7$$5, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"), PH_NOISY, "phalcon/Mvc/Model.zep", 4547);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				action = zephir_get_intval(&_7$$5);
			}
			if (action != 2) {
				continue;
			}
			ZEPHIR_CALL_METHOD_CACHED(&related, &manager, "getRelationRecords", &_zephir_call_cache[2], &relation, this_ptr);
			zephir_check_call_status();
			_8$$3 = zephir_is_true(&related);
			if (_8$$3) {
				ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &related, "delete", &_zephir_call_cache[3]);
				zephir_check_call_status();
				_8$$3 = ZEPHIR_IS_FALSE_IDENTICAL(&_9$$3);
			}
			if (_8$$3) {
				RETURN_MM_BOOL(0);
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(1);
}

/**
 * Reads both "hasMany" and "hasOne" relations and checks the virtual
 * foreign keys (restrict) when deleting records
 */
PHP_METHOD(Phalcon_Mvc_Model, checkForeignKeysReverseRestrict)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zval _13$$7;
	zephir_foreach_cursor _4;
	HashPosition _2;
	zval manager, relations, foreignKey, relation, relationClass, fields, message, messageField, _0, _1, *_3, _8$$3, _9$$3, _10$$3, _7$$5, _12$$7, _14$$7, _15$$7, _16$$11, _17$$11, _18$$12;
	zend_bool error = 0, _5$$3, _6$$3, _11$$7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, action = 0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&relations);
	ZVAL_UNDEF(&foreignKey);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&relationClass);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&messageField);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_12$$7);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_16$$11);
	ZVAL_UNDEF(&_17$$11);
	ZVAL_UNDEF(&_18$$12);
	ZVAL_UNDEF(&_13$$7);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&relations, &manager, "getHasOneAndHasMany", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	error = 0;
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &relations, 0);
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
		ZEPHIR_INIT_NVAR(&relation);
		ZVAL_COPY_DEREF(&relation, _3);
			ZEPHIR_CALL_METHOD_CACHED(&foreignKey, &relation, "getForeignKey", &_zephir_call_cache[1]);
			zephir_check_call_status();
			if (ZEPHIR_IS_FALSE_IDENTICAL(&foreignKey)) {
				continue;
			}
			action = 1;
			_5$$3 = Z_TYPE_P(&foreignKey) == IS_ARRAY;
			if (_5$$3) {
				_6$$3 = zephir_array_isset_value_key(&foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"));
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_5$$3 = _6$$3;
			}
			if (_5$$3) {
				ZEPHIR_OBS_NVAR(&_7$$5);
				zephir_array_fetch_key(&_7$$5, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[1], "action"), PH_NOISY, "phalcon/Mvc/Model.zep", 4616);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				action = zephir_get_intval(&_7$$5);
			}
			if (action != 1) {
				continue;
			}
			ZEPHIR_CALL_METHOD_CACHED(&relationClass, &relation, "getReferencedModel", &_zephir_call_cache[2]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&fields, &relation, "getFields", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZVAL_NULL(&_9$$3);
			ZEPHIR_INIT_NVAR(&_10$$3);
			ZVAL_STRING(&_10$$3, "count");
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, &manager, "getRelationRecords", &_zephir_call_cache[4], &relation, this_ptr, &_9$$3, &_10$$3);
			zephir_check_call_status();
			if (zephir_is_true(&_8$$3)) {
				ZEPHIR_OBS_NVAR(&message);
				_11$$7 = zephir_array_isset_key_fetch(&message, &foreignKey, ZEPHIR_INTERNED(_zephir_interned[2], "message"), 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (!(_11$$7)) {
					ZEPHIR_INIT_NVAR(&message);
					ZEPHIR_CONCAT_SV(&message, "Record is referenced by model ", &relationClass);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				if (Z_TYPE_P(&fields) == IS_ARRAY) {
					ZEPHIR_INIT_NVAR(&messageField);
					zephir_fast_join_str(&messageField, SL(", "), &fields);
				} else {
					ZEPHIR_CPY_WRT(&messageField, &fields);
				}
				ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "appendMessage", &_zephir_call_cache[5]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_12$$7);
				object_init_ex(&_12$$7, phalcon_messages_message_ce);
				zephir_constructor_start(&_12$$7);
				ZEPHIR_INIT_NVAR(&_13$$7);
				zephir_create_array(&_13$$7, 2, 0);
				ZEPHIR_INIT_NVAR(&_14$$7);
				zephir_get_class(&_14$$7, this_ptr, 0);
				zephir_array_update_key(&_13$$7, ZEPHIR_INTERNED(_zephir_interned[3], "model"), &_14$$7, PH_COPY | PH_SEPARATE);
				zephir_array_update_key(&_13$$7, ZEPHIR_INTERNED(_zephir_interned[4], "referenceModel"), &relationClass, PH_COPY | PH_SEPARATE);
				ZEPHIR_INIT_NVAR(&_14$$7);
				ZVAL_STRING(&_14$$7, "ConstraintViolation");
				ZVAL_LONG(&_15$$7, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$7, "__construct", &_zephir_call_cache[6], &message, &messageField, &_14$$7, &_15$$7, &_13$$7);
				zephir_check_call_status();
				zephir_constructor_finish(&_12$$7);
				ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessage", &_zephir_call_cache[5], &_12$$7);
				zephir_check_call_status();
				error = 1;
				break;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (error) {
		ZEPHIR_INIT_VAR(&_17$$11);
		ZVAL_STRING(&_17$$11, "orm.events");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_16$$11, phalcon_support_settings_ce, "get", &_zephir_call_cache[7], &_17$$11);
		zephir_check_call_status();
		if (zephir_is_true(&_16$$11)) {
			ZEPHIR_INIT_VAR(&_18$$12);
			ZVAL_STRING(&_18$$12, "onValidationFails");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[8], &_18$$12);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "cancelOperation", &_zephir_call_cache[9]);
			zephir_check_call_status();
		}
		RETURN_MM_BOOL(0);
	}
	RETURN_MM_BOOL(1);
}

/**
 * Collects previously queried (belongs-to, has-one and has-one-through)
 * related records along with freshly added one
 *
 * @return array Related records that should be saved
 *
 * @phpstan-return mvc_model_related
 */
PHP_METHOD(Phalcon_Mvc_Model, collectRelatedToSave)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zend_bool _7$$3, _8$$3, _10$$3;
	zephir_foreach_cursor _6;
	HashPosition _3;
	zval related, dirtyRelated;
	zval name, record, _0, _1, _2, *_4, _5, _9$$3, _11$$3, _12$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&related);
	ZVAL_UNDEF(&dirtyRelated);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "related"), 1022, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(Z_TYPE_P(&_0) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_0, "related", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&related, &_0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "dirtyRelated"), 1021, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(Z_TYPE_P(&_1) != IS_ARRAY)) {
		zephir_throw_variable_type_error(&_1, "dirtyRelated", "array");
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&dirtyRelated, &_1);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &related, 0);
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
		ZEPHIR_INIT_NVAR(&record);
		ZVAL_COPY_DEREF(&record, _4);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_5);
			_7$$3 = zephir_array_isset_value(&dirtyRelated, &name);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_7$$3) {
				continue;
			}
			_8$$3 = Z_TYPE_P(&record) != IS_OBJECT;
			if (!(_8$$3)) {
				_8$$3 = !((zephir_instance_of_ev(&record, phalcon_mvc_modelinterface_ce)));
			}
			if (_8$$3) {
				continue;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &record, "hasSnapshotData", &_zephir_call_cache[0]);
			zephir_check_call_status();
			_10$$3 = zephir_is_true(&_9$$3);
			if (_10$$3) {
				ZEPHIR_CALL_METHOD_CACHED(&_11$$3, &record, "hasChanged", &_zephir_call_cache[1]);
				zephir_check_call_status();
				_10$$3 = !zephir_is_true(&_11$$3);
			}
			if (_10$$3) {
				continue;
			}
			ZEPHIR_RESOLVE_METHOD_CACHED(&record, "setDirtyState", &_zephir_call_cache[2]);
			zephir_check_call_status();
			ZVAL_LONG(&_12$$3, 1);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &record, "setDirtyState", &_zephir_call_cache[2], &_12$$3);
			zephir_check_call_status();
			zephir_array_update_zval(&dirtyRelated, &name, &record, PH_COPY | PH_SEPARATE);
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
	RETURN_CTOR(&dirtyRelated);
}

/**
 * Sends a pre-build INSERT SQL statement to the relational database system
 *
 * @param string|array table
 * @param bool|string identityField
 */
PHP_METHOD(Phalcon_Mvc_Model, doLowInsert)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[61];
	zephir_foreach_cursor _5, _55$$46;
	HashPosition _3, _52$$46;
	zend_bool useExplicitIdentity = 0, useSequences = 0, _42, _6$$6, _9$$5, _10$$5, _11$$5, _12$$9, _13$$9, _14$$10, _17$$12, _18$$12, _22$$12, _25$$17, _34$$21, _31$$23, _35$$26, _36$$30, _44$$37, _45$$37, _46$$37, _47$$37, _57$$46;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *metaData, metaData_sub, *connection, connection_sub, *table = NULL, table_sub, *identityField, identityField_sub, __$null, attributes, automaticAttributes, bindDataTypes, bindSkip, bindType, columnMap, defaultValue, defaultValues, field, lastInsertedId, manager, rawValue, rawValues, sequenceName, schema, source, success, attributeField, bindTypes, fields, snapshot, unsetDefaultValues, value, values, _0, _1, _2, *_4, _7$$7, _8$$7, _15$$11, _16$$11, _19$$13, _20$$13, _21$$13, _23$$16, _24$$16, _26$$18, _27$$18, _28$$18, _29$$18, _30$$21, _32$$24, _33$$24, _37$$32, _38$$32, _39$$36, _40$$36, _41$$36, _43$$37, _48$$37, _49$$45, _50$$45, _51$$46, *_53$$46, _54$$46, _56$$46, _58$$46, _59$$46;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData_sub);
	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&table_sub);
	ZVAL_UNDEF(&identityField_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&automaticAttributes);
	ZVAL_UNDEF(&bindDataTypes);
	ZVAL_UNDEF(&bindSkip);
	ZVAL_UNDEF(&bindType);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&defaultValue);
	ZVAL_UNDEF(&defaultValues);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&lastInsertedId);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&rawValue);
	ZVAL_UNDEF(&rawValues);
	ZVAL_UNDEF(&sequenceName);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&success);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&unsetDefaultValues);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_7$$7);
	ZVAL_UNDEF(&_8$$7);
	ZVAL_UNDEF(&_15$$11);
	ZVAL_UNDEF(&_16$$11);
	ZVAL_UNDEF(&_19$$13);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_21$$13);
	ZVAL_UNDEF(&_23$$16);
	ZVAL_UNDEF(&_24$$16);
	ZVAL_UNDEF(&_26$$18);
	ZVAL_UNDEF(&_27$$18);
	ZVAL_UNDEF(&_28$$18);
	ZVAL_UNDEF(&_29$$18);
	ZVAL_UNDEF(&_30$$21);
	ZVAL_UNDEF(&_32$$24);
	ZVAL_UNDEF(&_33$$24);
	ZVAL_UNDEF(&_37$$32);
	ZVAL_UNDEF(&_38$$32);
	ZVAL_UNDEF(&_39$$36);
	ZVAL_UNDEF(&_40$$36);
	ZVAL_UNDEF(&_41$$36);
	ZVAL_UNDEF(&_43$$37);
	ZVAL_UNDEF(&_48$$37);
	ZVAL_UNDEF(&_49$$45);
	ZVAL_UNDEF(&_50$$45);
	ZVAL_UNDEF(&_51$$46);
	ZVAL_UNDEF(&_54$$46);
	ZVAL_UNDEF(&_56$$46);
	ZVAL_UNDEF(&_58$$46);
	ZVAL_UNDEF(&_59$$46);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[27];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(metaData, phalcon_mvc_model_metadatainterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
		Z_PARAM_ZVAL(table)
		Z_PARAM_ZVAL(identityField)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 61, __func__);
	zephir_fetch_params(1, 4, 0, &metaData, &connection, &table, &identityField);
	ZEPHIR_SEPARATE_PARAM(table);
	ZEPHIR_INIT_VAR(&attributeField);
	ZVAL_NULL(&attributeField);
	ZEPHIR_INIT_VAR(&bindTypes);
	array_init(&bindTypes);
	ZEPHIR_INIT_VAR(&fields);
	array_init(&fields);
	ZEPHIR_INIT_VAR(&snapshot);
	array_init(&snapshot);
	ZEPHIR_INIT_VAR(&unsetDefaultValues);
	array_init(&unsetDefaultValues);
	ZEPHIR_INIT_VAR(&value);
	ZVAL_NULL(&value);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_VAR(&bindSkip);
	ZVAL_LONG(&bindSkip, 1024);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "rawValues"), 1026, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&rawValues, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&attributes, metaData, "getAttributes", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&bindDataTypes, metaData, "getBindTypes", &_zephir_call_cache[1], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&automaticAttributes, metaData, "getAutomaticCreateAttributes", &_zephir_call_cache[2], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&defaultValues, metaData, "getDefaultValues", &_zephir_call_cache[3], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_1, phalcon_support_settings_ce, "get", &_zephir_call_cache[4], &_2);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, metaData, "getColumnMap", &_zephir_call_cache[5], this_ptr);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&columnMap);
		ZVAL_NULL(&columnMap);
	}
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &attributes, 0);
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
		ZEPHIR_INIT_NVAR(&field);
		ZVAL_COPY_DEREF(&field, _4);
			if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
				ZEPHIR_OBS_NVAR(&attributeField);
				_6$$6 = zephir_array_isset_fetch(&attributeField, &columnMap, &field, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_6$$6))) {
					ZEPHIR_INIT_NVAR(&_7$$7);
					object_init_ex(&_7$$7, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
					zephir_constructor_start(&_7$$7);
					ZEPHIR_INIT_NVAR(&_8$$7);
					zephir_get_class(&_8$$7, this_ptr, 0);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$7, "__construct", &_zephir_call_cache[6], &field, &_8$$7);
					zephir_check_call_status();
					zephir_constructor_finish(&_7$$7);
					zephir_throw_exception_debug(&_7$$7, "phalcon/Mvc/Model.zep", 4773);
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				ZEPHIR_CPY_WRT(&attributeField, &field);
			}
			_9$$5 = zephir_array_key_exists(&automaticAttributes, &attributeField);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_10$$5 = !(_9$$5);
			if (_10$$5) {
				_11$$5 = !ZEPHIR_IS_EQUAL(&field, identityField);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_10$$5 = _11$$5;
			}
			if (_10$$5) {
				ZEPHIR_OBS_NVAR(&rawValue);
				_12$$9 = zephir_array_isset_fetch(&rawValue, &rawValues, &attributeField, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_12$$9) {
					ZEPHIR_OBS_NVAR(&bindType);
					_14$$10 = zephir_array_isset_fetch(&bindType, &bindDataTypes, &field, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(!(_14$$10))) {
						ZEPHIR_INIT_NVAR(&_15$$11);
						object_init_ex(&_15$$11, phalcon_mvc_model_exceptions_bindtypenotdefined_ce);
						zephir_constructor_start(&_15$$11);
						ZEPHIR_INIT_NVAR(&_16$$11);
						zephir_get_class(&_16$$11, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_15$$11, "__construct", &_zephir_call_cache[7], &field, &_16$$11);
						zephir_check_call_status();
						zephir_constructor_finish(&_15$$11);
						zephir_throw_exception_debug(&_15$$11, "phalcon/Mvc/Model.zep", 4790);
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4793);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&values, &rawValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4794);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4795);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_update_zval(&snapshot, &attributeField, &rawValue, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_OBS_NVAR(&value);
					_13$$9 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_13$$9) {
						_17$$12 = Z_TYPE_P(&value) == IS_NULL;
						if (_17$$12) {
							_18$$12 = zephir_array_key_exists(&defaultValues, &field);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							_17$$12 = _18$$12;
						}
						if (_17$$12) {
							ZEPHIR_OBS_NVAR(&_19$$13);
							zephir_array_fetch(&_19$$13, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 4799);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&snapshot, &attributeField, &_19$$13, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_OBS_NVAR(&_20$$13);
							zephir_array_fetch(&_20$$13, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 4800);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&unsetDefaultValues, &attributeField, &_20$$13, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CALL_METHOD_CACHED(&_21$$13, connection, "supportsDefaultValue", &_zephir_call_cache[8]);
							zephir_check_call_status();
							if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&_21$$13))) {
								continue;
							}
							ZEPHIR_CALL_METHOD_CACHED(&value, connection, "getDefaultValue", &_zephir_call_cache[9]);
							zephir_check_call_status();
						} else {
							zephir_array_update_zval(&snapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						ZEPHIR_OBS_NVAR(&bindType);
						_22$$12 = zephir_array_isset_fetch(&bindType, &bindDataTypes, &field, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (UNEXPECTED(!(_22$$12))) {
							ZEPHIR_INIT_NVAR(&_23$$16);
							object_init_ex(&_23$$16, phalcon_mvc_model_exceptions_bindtypenotdefined_ce);
							zephir_constructor_start(&_23$$16);
							ZEPHIR_INIT_NVAR(&_24$$16);
							zephir_get_class(&_24$$16, this_ptr, 0);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_23$$16, "__construct", &_zephir_call_cache[10], &field, &_24$$16);
							zephir_check_call_status();
							zephir_constructor_finish(&_23$$16);
							zephir_throw_exception_debug(&_23$$16, "phalcon/Mvc/Model.zep", 4815);
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4818);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4819);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4820);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						_25$$17 = zephir_array_key_exists(&defaultValues, &field);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_25$$17) {
							ZEPHIR_OBS_NVAR(&_26$$18);
							zephir_array_fetch(&_26$$18, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 4823);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&snapshot, &attributeField, &_26$$18, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_OBS_NVAR(&_27$$18);
							zephir_array_fetch(&_27$$18, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 4824);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&unsetDefaultValues, &attributeField, &_27$$18, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CALL_METHOD_CACHED(&_28$$18, connection, "supportsDefaultValue", &_zephir_call_cache[11]);
							zephir_check_call_status();
							if (UNEXPECTED(ZEPHIR_IS_FALSE_IDENTICAL(&_28$$18))) {
								continue;
							}
							ZEPHIR_CALL_METHOD_CACHED(&_29$$18, connection, "getDefaultValue", &_zephir_call_cache[12]);
							zephir_check_call_status();
							zephir_array_append(&values, &_29$$18, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4830);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4832);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&snapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
						zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4836);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4837);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!ZEPHIR_IS_FALSE_IDENTICAL(identityField)) {
		ZEPHIR_CALL_METHOD_CACHED(&defaultValue, connection, "getDefaultIdValue", &_zephir_call_cache[13]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_30$$21, connection, "useExplicitIdValue", &_zephir_call_cache[14]);
		zephir_check_call_status();
		useExplicitIdentity = zephir_get_boolval(&_30$$21);
		if (useExplicitIdentity) {
			zephir_array_append(&fields, identityField, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4855);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
			ZEPHIR_OBS_NVAR(&attributeField);
			_31$$23 = zephir_array_isset_fetch(&attributeField, &columnMap, identityField, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (UNEXPECTED(!(_31$$23))) {
				ZEPHIR_INIT_VAR(&_32$$24);
				object_init_ex(&_32$$24, phalcon_mvc_model_exceptions_identitynotincolumnmap_ce);
				zephir_constructor_start(&_32$$24);
				ZEPHIR_INIT_VAR(&_33$$24);
				zephir_get_class(&_33$$24, this_ptr, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_32$$24, "__construct", &_zephir_call_cache[15], identityField, &_33$$24);
				zephir_check_call_status();
				zephir_constructor_finish(&_32$$24);
				zephir_throw_exception_debug(&_32$$24, "phalcon/Mvc/Model.zep", 4863);
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_CPY_WRT(&attributeField, identityField);
		}
		ZEPHIR_OBS_NVAR(&value);
		_34$$21 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_34$$21) {
			_35$$26 = Z_TYPE_P(&value) == IS_NULL;
			if (!(_35$$26)) {
				_35$$26 = ZEPHIR_IS_STRING_IDENTICAL(&value, "");
			}
			if (_35$$26) {
				if (useExplicitIdentity) {
					zephir_array_append(&values, &defaultValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4875);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4875);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else if (ZEPHIR_IS_EMPTY(&values)) {
					zephir_array_append(&fields, identityField, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4882);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&values, &defaultValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4883);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4884);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			} else {
				if (!(useExplicitIdentity)) {
					zephir_array_append(&fields, identityField, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4892);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
				ZEPHIR_OBS_NVAR(&bindType);
				_36$$30 = zephir_array_isset_fetch(&bindType, &bindDataTypes, identityField, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_36$$30))) {
					ZEPHIR_INIT_VAR(&_37$$32);
					object_init_ex(&_37$$32, phalcon_mvc_model_exceptions_identitynotintablecolumns_ce);
					zephir_constructor_start(&_37$$32);
					ZEPHIR_INIT_VAR(&_38$$32);
					zephir_get_class(&_38$$32, this_ptr, 0);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_37$$32, "__construct", &_zephir_call_cache[16], identityField, &_38$$32);
					zephir_check_call_status();
					zephir_constructor_finish(&_37$$32);
					zephir_throw_exception_debug(&_37$$32, "phalcon/Mvc/Model.zep", 4899);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4902);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4903);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		} else {
			if (useExplicitIdentity) {
				zephir_array_append(&values, &defaultValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4907);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4908);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (ZEPHIR_IS_EMPTY(&values)) {
				zephir_array_append(&fields, identityField, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4915);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&values, &defaultValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4916);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 4917);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
		}
	}
	if (Z_TYPE_P(table) == IS_ARRAY) {
		zephir_memory_observe(&_39$$36);
		zephir_array_fetch_long(&_39$$36, table, 0, PH_NOISY, "phalcon/Mvc/Model.zep", 4926);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_40$$36);
		zephir_array_fetch_long(&_40$$36, table, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 4926);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_41$$36);
		ZEPHIR_CONCAT_VSV(&_41$$36, &_39$$36, ".", &_40$$36);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(table, &_41$$36);
	}
	ZEPHIR_CALL_METHOD_CACHED(&success, connection, "insert", &_zephir_call_cache[17], table, &values, &fields, &bindTypes);
	zephir_check_call_status();
	_42 = zephir_is_true(&success);
	if (_42) {
		_42 = !ZEPHIR_IS_FALSE_IDENTICAL(identityField);
	}
	if (_42) {
		ZEPHIR_INIT_VAR(&sequenceName);
		ZVAL_NULL(&sequenceName);
		ZEPHIR_CALL_METHOD_CACHED(&_43$$37, connection, "supportSequences", &_zephir_call_cache[18]);
		zephir_check_call_status();
		useSequences = zephir_get_boolval(&_43$$37);
		if (useSequences) {
			if ((zephir_method_exists_ex(this_ptr, ZEND_STRL("getsequencename")) == SUCCESS)) {
				ZEPHIR_CALL_METHOD_CACHED(&sequenceName, this_ptr, "getSequenceName", &_zephir_call_cache[19]);
				zephir_check_call_status();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&source, this_ptr, "getSource", &_zephir_call_cache[20]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&schema, this_ptr, "getSchema", &_zephir_call_cache[21]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&sequenceName);
				if (ZEPHIR_IS_EMPTY(&schema)) {
					ZEPHIR_CONCAT_VSVS(&sequenceName, &source, "_", identityField, "_seq");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_CONCAT_VSVSVS(&sequenceName, &schema, ".", &source, "_", identityField, "_seq");
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
			}
		}
		ZEPHIR_OBS_NVAR(&value);
		_44$$37 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_45$$37 = Z_TYPE_P(&value) != IS_NULL;
		if (_45$$37) {
			_45$$37 = !ZEPHIR_IS_STRING_IDENTICAL(&value, "");
		}
		_46$$37 = _45$$37;
		if (_46$$37) {
			_47$$37 = useSequences;
			if (!(_47$$37)) {
				_47$$37 = !ZEPHIR_IS_LONG(&value, 0);
			}
			_46$$37 = _47$$37;
		}
		if (_46$$37) {
			ZEPHIR_CPY_WRT(&lastInsertedId, &value);
		} else {
			ZEPHIR_CALL_METHOD_CACHED(&lastInsertedId, connection, "lastInsertId", &_zephir_call_cache[22], &sequenceName);
			zephir_check_call_status();
		}
		ZEPHIR_INIT_VAR(&_48$$37);
		ZVAL_STRING(&_48$$37, "orm.cast_last_insert_id_to_int");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_43$$37, phalcon_support_settings_ce, "get", &_zephir_call_cache[23], &_48$$37);
		zephir_check_call_status();
		if (UNEXPECTED(zephir_is_true(&_43$$37))) {
			ZVAL_LONG(&_49$$45, 10);
			ZEPHIR_CALL_FUNCTION(&_50$$45, "intval", NULL, 37, &lastInsertedId, &_49$$45);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&lastInsertedId, &_50$$45);
		}
		zephir_update_property_zval_zval(this_ptr, &attributeField, &lastInsertedId);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_zval(&snapshot, &attributeField, &lastInsertedId, PH_COPY | PH_SEPARATE);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "uniqueKey"), 1033, &__$null);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "uniqueParams"), 1034, &__$null);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (zephir_is_true(&success)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &manager, "registerWrite", &_zephir_call_cache[24], this_ptr);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_51$$46);
		_52$$46 = zephir_foreach_init(&_51$$46, &unsetDefaultValues, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_55$$46 = zephir_foreach_cursor_at(&_51$$46, _52$$46, 0);
		while (1) {
			_53$$46 = zephir_foreach_next(&_51$$46, &_55$$46, 0, &_54$$46);
			if (!_53$$46) {
				break;
			}
			ZEPHIR_INIT_NVAR(&defaultValue);
			ZVAL_COPY_DEREF(&defaultValue, _53$$46);
			ZEPHIR_INIT_NVAR(&attributeField);
			ZVAL_COPY_VALUE(&attributeField, &_54$$46);
				zephir_update_property_zval_zval(this_ptr, &attributeField, &defaultValue);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_51$$46);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_56$$46, &manager, "isKeepingSnapshots", &_zephir_call_cache[25], this_ptr);
		zephir_check_call_status();
		_57$$46 = zephir_is_true(&_56$$46);
		if (_57$$46) {
			ZEPHIR_INIT_VAR(&_59$$46);
			ZVAL_STRING(&_59$$46, "orm.update_snapshot_on_save");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_58$$46, phalcon_support_settings_ce, "get", &_zephir_call_cache[26], &_59$$46);
			zephir_check_call_status();
			_57$$46 = zephir_is_true(&_58$$46);
		}
		if (_57$$46) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "snapshot"), 1024, &snapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_CCTOR(&success);
}

/**
 * Sends a pre-build UPDATE SQL statement to the relational database system
 *
 * @param string|array table
 */
PHP_METHOD(Phalcon_Mvc_Model, doLowUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[57];
	zval _21$$21, _22$$21;
	zephir_foreach_cursor _7$$5, _27$$26, _40$$34;
	HashPosition _5$$5, _25$$26, _38$$34;
	zval _48;
	zend_bool changed = 0, useDynamicUpdate = 0, _3, _50, _52, _8$$7, _9$$7, _10$$9, _11$$15, _14$$15, _16$$15, _17$$19, _23$$22, _28$$28, _29$$28, _30$$30, _31$$30, _32$$30, _34$$30, _41$$37, _44$$36;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_19 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *metaData, metaData_sub, *connection, connection_sub, *table = NULL, table_sub, __$null, automaticAttributes, attributeField, bindSkip, bindDataTypes, bindType, bindTypes, columnMap, dataType, dataTypes, defaultValues, field, fields, manager, nonPrimary, newSnapshot, rawValue, rawValues, success, primaryKeys, snapshot, snapshotValue, uniqueKey, uniqueParams, updateColumn, value, values, updateValue, _0, _1, _2, _49, _51, _53, _4$$5, *_6$$5, _12$$16, _13$$16, _15$$17, _18$$20, _20$$20, _24$$26, *_26$$26, _33$$30, _35$$35, _36$$35, _37$$34, *_39$$34, _42$$38, _43$$38, _45$$42, _46$$42, _47$$42, _54$$45, _55$$46;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData_sub);
	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&table_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&automaticAttributes);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&bindSkip);
	ZVAL_UNDEF(&bindDataTypes);
	ZVAL_UNDEF(&bindType);
	ZVAL_UNDEF(&bindTypes);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&dataType);
	ZVAL_UNDEF(&dataTypes);
	ZVAL_UNDEF(&defaultValues);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&fields);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&nonPrimary);
	ZVAL_UNDEF(&newSnapshot);
	ZVAL_UNDEF(&rawValue);
	ZVAL_UNDEF(&rawValues);
	ZVAL_UNDEF(&success);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&snapshot);
	ZVAL_UNDEF(&snapshotValue);
	ZVAL_UNDEF(&uniqueKey);
	ZVAL_UNDEF(&uniqueParams);
	ZVAL_UNDEF(&updateColumn);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&values);
	ZVAL_UNDEF(&updateValue);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_49);
	ZVAL_UNDEF(&_51);
	ZVAL_UNDEF(&_53);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_12$$16);
	ZVAL_UNDEF(&_13$$16);
	ZVAL_UNDEF(&_15$$17);
	ZVAL_UNDEF(&_18$$20);
	ZVAL_UNDEF(&_20$$20);
	ZVAL_UNDEF(&_24$$26);
	ZVAL_UNDEF(&_33$$30);
	ZVAL_UNDEF(&_35$$35);
	ZVAL_UNDEF(&_36$$35);
	ZVAL_UNDEF(&_37$$34);
	ZVAL_UNDEF(&_42$$38);
	ZVAL_UNDEF(&_43$$38);
	ZVAL_UNDEF(&_45$$42);
	ZVAL_UNDEF(&_46$$42);
	ZVAL_UNDEF(&_47$$42);
	ZVAL_UNDEF(&_54$$45);
	ZVAL_UNDEF(&_55$$46);
	ZVAL_UNDEF(&_48);
	ZVAL_UNDEF(&_21$$21);
	ZVAL_UNDEF(&_22$$21);
	ZEND_TLS zend_string *_zephir_interned[10];
	ZEND_TLS zephir_method_cache _zephir_call_cache[20];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(metaData, phalcon_mvc_model_metadatainterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
		Z_PARAM_ZVAL(table)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 57, __func__);
	zephir_fetch_params(1, 3, 0, &metaData, &connection, &table);
	ZEPHIR_SEPARATE_PARAM(table);
	ZEPHIR_INIT_VAR(&bindSkip);
	ZVAL_LONG(&bindSkip, 1024);
	ZEPHIR_INIT_VAR(&fields);
	array_init(&fields);
	ZEPHIR_INIT_VAR(&values);
	array_init(&values);
	ZEPHIR_INIT_VAR(&bindTypes);
	array_init(&bindTypes);
	ZEPHIR_INIT_VAR(&newSnapshot);
	array_init(&newSnapshot);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "rawValues"), 1026, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&rawValues, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, &manager, "isUsingDynamicUpdate", &_zephir_call_cache[0], this_ptr);
	zephir_check_call_status();
	useDynamicUpdate = zephir_get_boolval(&_1);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "snapshot"), 1024, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&snapshot, &_0);
	ZEPHIR_CALL_METHOD_CACHED(&dataTypes, metaData, "getDataTypes", &_zephir_call_cache[1], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&bindDataTypes, metaData, "getBindTypes", &_zephir_call_cache[2], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&defaultValues, metaData, "getDefaultValues", &_zephir_call_cache[3], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&nonPrimary, metaData, "getNonPrimaryKeyAttributes", &_zephir_call_cache[4], this_ptr);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&automaticAttributes, metaData, "getAutomaticUpdateAttributes", &_zephir_call_cache[5], this_ptr);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "orm.column_renaming");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_1, phalcon_support_settings_ce, "get", &_zephir_call_cache[6], &_2);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		ZEPHIR_CALL_METHOD_CACHED(&columnMap, metaData, "getColumnMap", &_zephir_call_cache[7], this_ptr);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&columnMap);
		ZVAL_NULL(&columnMap);
	}
	_3 = useDynamicUpdate;
	if (_3) {
		_3 = Z_TYPE_P(&snapshot) == IS_ARRAY;
	}
	if (EXPECTED(_3)) {
		ZEPHIR_INIT_NVAR(&_4$$5);
		_5$$5 = zephir_foreach_init(&_4$$5, &nonPrimary, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_7$$5 = zephir_foreach_cursor_at(&_4$$5, _5$$5, 0);
		while (1) {
			_6$$5 = zephir_foreach_next(&_4$$5, &_7$$5, 0, NULL);
			if (!_6$$5) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _6$$5);
				ZEPHIR_CALL_METHOD_CACHED(&updateColumn, this_ptr, "getUpdateColumn", &_zephir_call_cache[8], &field, &columnMap, &automaticAttributes, &bindDataTypes);
				zephir_check_call_status();
				if (Z_TYPE_P(&updateColumn) != IS_NULL) {
					ZEPHIR_OBS_NVAR(&attributeField);
					zephir_array_fetch_long(&attributeField, &updateColumn, 0, PH_NOISY, "phalcon/Mvc/Model.zep", 5061);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&bindType);
					zephir_array_fetch_long(&bindType, &updateColumn, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 5062);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					changed = 0;
					ZEPHIR_OBS_NVAR(&rawValue);
					_8$$7 = zephir_array_isset_fetch(&rawValue, &rawValues, &attributeField, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_8$$7) {
						zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5070);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&values, &rawValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5071);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5072);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&newSnapshot, &attributeField, &rawValue, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_OBS_NVAR(&value);
						_9$$7 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_9$$7) {
							ZEPHIR_OBS_NVAR(&snapshotValue);
							_10$$9 = zephir_array_isset_fetch(&snapshotValue, &snapshot, &attributeField, 0);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							if (!(_10$$9)) {
								changed = 1;
							} else {
								if (Z_TYPE_P(&value) == IS_NULL) {
									changed = Z_TYPE_P(&snapshotValue) != IS_NULL;
								} else {
									if (Z_TYPE_P(&snapshotValue) == IS_NULL) {
										changed = 1;
									} else {
										ZEPHIR_OBS_NVAR(&dataType);
										_11$$15 = zephir_array_isset_fetch(&dataType, &dataTypes, &field, 0);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										if (UNEXPECTED(!(_11$$15))) {
											ZEPHIR_INIT_NVAR(&_12$$16);
											object_init_ex(&_12$$16, phalcon_mvc_model_exceptions_datatypenotdefined_ce);
											zephir_constructor_start(&_12$$16);
											ZEPHIR_INIT_NVAR(&_13$$16);
											zephir_get_class(&_13$$16, this_ptr, 0);
											ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$16, "__construct", &_zephir_call_cache[9], &field, &_13$$16);
											zephir_check_call_status();
											zephir_constructor_finish(&_12$$16);
											zephir_throw_exception_debug(&_12$$16, "phalcon/Mvc/Model.zep", 5096);
											ZEPHIR_MM_RESTORE();
											return;
										}
										_14$$15 = (Z_TYPE_P(&snapshotValue) == IS_OBJECT);
										if (_14$$15) {
											_14$$15 = zephir_instance_of_ev(&snapshotValue, phalcon_db_rawvalue_ce);
										}
										if (_14$$15) {
											ZEPHIR_CALL_METHOD_CACHED(&_15$$17, &snapshotValue, "getValue", &_zephir_call_cache[10]);
											zephir_check_call_status();
											ZEPHIR_CPY_WRT(&snapshotValue, &_15$$17);
										}
										ZEPHIR_CPY_WRT(&updateValue, &value);
										_16$$15 = (Z_TYPE_P(&value) == IS_OBJECT);
										if (_16$$15) {
											_16$$15 = zephir_instance_of_ev(&value, phalcon_db_rawvalue_ce);
										}
										if (_16$$15) {
											ZEPHIR_CALL_METHOD_CACHED(&updateValue, &value, "getValue", &_zephir_call_cache[11]);
											zephir_check_call_status();
										}
										if (ZEPHIR_IS_LONG(&dataType, 8)) { goto zephir_switch_0_clause_0; }
										if (ZEPHIR_IS_LONG(&dataType, 3)) { goto zephir_switch_0_clause_1; }
										if (ZEPHIR_IS_LONG(&dataType, 7)) { goto zephir_switch_0_clause_2; }
										if (ZEPHIR_IS_LONG(&dataType, 0)) { goto zephir_switch_0_clause_3; }
										if (ZEPHIR_IS_LONG(&dataType, 1)) { goto zephir_switch_0_clause_4; }
										if (ZEPHIR_IS_LONG(&dataType, 4)) { goto zephir_switch_0_clause_5; }
										if (ZEPHIR_IS_LONG(&dataType, 5)) { goto zephir_switch_0_clause_6; }
										if (ZEPHIR_IS_LONG(&dataType, 6)) { goto zephir_switch_0_clause_7; }
										if (ZEPHIR_IS_LONG(&dataType, 2)) { goto zephir_switch_0_clause_8; }
										if (ZEPHIR_IS_LONG(&dataType, 14)) { goto zephir_switch_0_clause_9; }
										goto zephir_switch_0_clause_10;
										zephir_switch_0_clause_0: ;
											_17$$19 = zephir_get_boolval(&snapshotValue);
											changed = _17$$19 != zephir_get_boolval(&updateValue);
											goto zephir_switch_0_end;
										zephir_switch_0_clause_1: ;
										zephir_switch_0_clause_2: ;
											ZEPHIR_CALL_FUNCTION(&_18$$20, "floatval", &_19, 21, &snapshotValue);
											zephir_check_call_status();
											ZEPHIR_CALL_FUNCTION(&_20$$20, "floatval", &_19, 21, &updateValue);
											zephir_check_call_status();
											changed = !ZEPHIR_IS_IDENTICAL(&_18$$20, &_20$$20);
											goto zephir_switch_0_end;
										zephir_switch_0_clause_3: ;
										zephir_switch_0_clause_4: ;
										zephir_switch_0_clause_5: ;
										zephir_switch_0_clause_6: ;
										zephir_switch_0_clause_7: ;
										zephir_switch_0_clause_8: ;
										zephir_switch_0_clause_9: ;
											zephir_cast_to_string(&_21$$21, &snapshotValue);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_cast_to_string(&_22$$21, &updateValue);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											changed = !ZEPHIR_IS_IDENTICAL(&_21$$21, &_22$$21);
											goto zephir_switch_0_end;
										zephir_switch_0_clause_10: ;
											_23$$22 = !ZEPHIR_IS_EQUAL(&updateValue, &snapshotValue);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											changed = _23$$22;
										zephir_switch_0_end: ;

									}
								}
							}
							if (changed) {
								zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5145);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5146);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5147);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
							zephir_array_update_zval(&newSnapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							zephir_array_update_zval(&newSnapshot, &attributeField, &__$null, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_4$$5);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_EMPTY(&fields)) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "oldSnapshot"), 1030, &snapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM_BOOL(1);
		}
	} else {
		ZEPHIR_INIT_NVAR(&_24$$26);
		_25$$26 = zephir_foreach_init(&_24$$26, &nonPrimary, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_27$$26 = zephir_foreach_cursor_at(&_24$$26, _25$$26, 0);
		while (1) {
			_26$$26 = zephir_foreach_next(&_24$$26, &_27$$26, 0, NULL);
			if (!_26$$26) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _26$$26);
				ZEPHIR_CALL_METHOD_CACHED(&updateColumn, this_ptr, "getUpdateColumn", &_zephir_call_cache[12], &field, &columnMap, &automaticAttributes, &bindDataTypes);
				zephir_check_call_status();
				if (Z_TYPE_P(&updateColumn) != IS_NULL) {
					ZEPHIR_OBS_NVAR(&attributeField);
					zephir_array_fetch_long(&attributeField, &updateColumn, 0, PH_NOISY, "phalcon/Mvc/Model.zep", 5171);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&bindType);
					zephir_array_fetch_long(&bindType, &updateColumn, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 5172);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_OBS_NVAR(&rawValue);
					_28$$28 = zephir_array_isset_fetch(&rawValue, &rawValues, &attributeField, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_28$$28) {
						zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5179);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&values, &rawValue, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5180);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5181);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_zval(&newSnapshot, &attributeField, &rawValue, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_OBS_NVAR(&value);
						_29$$28 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_29$$28) {
							_30$$30 = Z_TYPE_P(&value) == IS_STRING;
							if (_30$$30) {
								_31$$30 = zephir_array_isset_value(&defaultValues, &field);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_30$$30 = _31$$30;
							}
							_32$$30 = _30$$30;
							if (_32$$30) {
								ZEPHIR_OBS_NVAR(&_33$$30);
								zephir_array_fetch(&_33$$30, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 5190);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_32$$30 = ZEPHIR_IS_IDENTICAL(&value, &_33$$30);
							}
							_34$$30 = _32$$30;
							if (_34$$30) {
								_34$$30 = zephir_memnstr_str(&value, SL("("), "phalcon/Mvc/Model.zep", 5190);
							}
							if (_34$$30) {
								zephir_array_update_zval(&newSnapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								continue;
							}
							zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5196);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&values, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5197);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&bindTypes, &bindType, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5198);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_update_zval(&newSnapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						} else {
							zephir_array_update_zval(&newSnapshot, &attributeField, &__$null, PH_COPY | PH_SEPARATE);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&fields, &field, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5202);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&values, &__$null, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5203);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							zephir_array_append(&bindTypes, &bindSkip, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5204);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_24$$26);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (ZEPHIR_IS_EMPTY(&fields)) {
		RETURN_MM_BOOL(1);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[4], "uniqueKey"), 1033, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueKey, &_0);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[5], "uniqueParams"), 1034, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueParams, &_0);
	if (Z_TYPE_P(&uniqueParams) != IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&primaryKeys, metaData, "getPrimaryKeyAttributes", &_zephir_call_cache[13], this_ptr);
		zephir_check_call_status();
		if (UNEXPECTED(ZEPHIR_IS_EMPTY(&primaryKeys))) {
			ZEPHIR_INIT_VAR(&_35$$35);
			object_init_ex(&_35$$35, phalcon_mvc_model_exceptions_primarykeyrequired_ce);
			zephir_constructor_start(&_35$$35);
			ZEPHIR_INIT_VAR(&_36$$35);
			zephir_get_class(&_36$$35, this_ptr, 0);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_35$$35, "__construct", &_zephir_call_cache[14], &_36$$35);
			zephir_check_call_status();
			zephir_constructor_finish(&_35$$35);
			zephir_throw_exception_debug(&_35$$35, "phalcon/Mvc/Model.zep", 5229);
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_NVAR(&uniqueParams);
		array_init(&uniqueParams);
		ZEPHIR_INIT_NVAR(&_37$$34);
		_38$$34 = zephir_foreach_init(&_37$$34, &primaryKeys, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_40$$34 = zephir_foreach_cursor_at(&_37$$34, _38$$34, 0);
		while (1) {
			_39$$34 = zephir_foreach_next(&_37$$34, &_40$$34, 0, NULL);
			if (!_39$$34) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _39$$34);
				if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
					ZEPHIR_OBS_NVAR(&attributeField);
					_41$$37 = zephir_array_isset_fetch(&attributeField, &columnMap, &field, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(!(_41$$37))) {
						ZEPHIR_INIT_NVAR(&_42$$38);
						object_init_ex(&_42$$38, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
						zephir_constructor_start(&_42$$38);
						ZEPHIR_INIT_NVAR(&_43$$38);
						zephir_get_class(&_43$$38, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_42$$38, "__construct", &_zephir_call_cache[15], &field, &_43$$38);
						zephir_check_call_status();
						zephir_constructor_finish(&_42$$38);
						zephir_throw_exception_debug(&_42$$38, "phalcon/Mvc/Model.zep", 5240);
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_CPY_WRT(&attributeField, &field);
				}
				ZEPHIR_OBS_NVAR(&value);
				_44$$36 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_44$$36) {
					zephir_array_update_zval(&newSnapshot, &attributeField, &value, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&uniqueParams, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5248);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_update_zval(&newSnapshot, &attributeField, &__$null, PH_COPY | PH_SEPARATE);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					zephir_array_append(&uniqueParams, &__$null, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5251);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				}
		}
		ZEPHIR_INIT_NVAR(&_37$$34);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	if (Z_TYPE_P(table) == IS_ARRAY) {
		zephir_memory_observe(&_45$$42);
		zephir_array_fetch_long(&_45$$42, table, 0, PH_NOISY, "phalcon/Mvc/Model.zep", 5260);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_46$$42);
		zephir_array_fetch_long(&_46$$42, table, 1, PH_NOISY, "phalcon/Mvc/Model.zep", 5260);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_47$$42);
		ZEPHIR_CONCAT_VSV(&_47$$42, &_45$$42, ".", &_46$$42);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(table, &_47$$42);
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(connection, "update", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_48);
	zephir_create_array(&_48, 3, 0);
	zephir_array_update_key(&_48, ZEPHIR_INTERNED(_zephir_interned[6], "conditions"), &uniqueKey, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_48, ZEPHIR_INTERNED(_zephir_interned[7], "bind"), &uniqueParams, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&_49);
	zephir_read_property_cached(&_49, this_ptr, ZEPHIR_INTERNED(_zephir_interned[8], "uniqueTypes"), 1035, PH_NOISY_CC);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_48, ZEPHIR_INTERNED(_zephir_interned[9], "bindTypes"), &_49, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&success, connection, "update", &_zephir_call_cache[16], table, &fields, &values, &_48, &bindTypes);
	zephir_check_call_status();
	if (zephir_is_true(&success)) {
		ZEPHIR_CALL_METHOD_CACHED(NULL, &manager, "registerWrite", &_zephir_call_cache[17], this_ptr);
		zephir_check_call_status();
	}
	_50 = zephir_is_true(&success);
	if (_50) {
		ZEPHIR_CALL_METHOD_CACHED(&_51, &manager, "isKeepingSnapshots", &_zephir_call_cache[18], this_ptr);
		zephir_check_call_status();
		_50 = zephir_is_true(&_51);
	}
	_52 = _50;
	if (_52) {
		ZEPHIR_INIT_NVAR(&_2);
		ZVAL_STRING(&_2, "orm.update_snapshot_on_save");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_53, phalcon_support_settings_ce, "get", &_zephir_call_cache[19], &_2);
		zephir_check_call_status();
		_52 = zephir_is_true(&_53);
	}
	if (_52) {
		if (Z_TYPE_P(&snapshot) == IS_ARRAY) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "oldSnapshot"), 1030, &snapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_INIT_VAR(&_54$$45);
			zephir_fast_array_merge(&_54$$45, &snapshot, &newSnapshot);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "snapshot"), 1024, &_54$$45);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_VAR(&_55$$46);
			array_init(&_55$$46);
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "oldSnapshot"), 1030, &_55$$46);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "snapshot"), 1024, &newSnapshot);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	RETURN_CCTOR(&success);
}

/**
 * Returns related records defined relations depending on the method name.
 * Returns false if the relation is non-existent.
 *
 * @param string modelName
 * @param string method
 * @param array  arguments
 *
 * @return ResultsetInterface|ModelInterface|bool|null
 *
 * @phpstan-param list<mixed> $arguments
 */
PHP_METHOD(Phalcon_Mvc_Model, getRelatedRecords)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval arguments;
	zval modelName_zv, method_zv, *arguments_param = NULL, manager, relation, queryMethod, extraArgs, alias, _0, _2$$3, _3$$5, _4$$5;
	zend_string *modelName = NULL, *method = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&modelName_zv);
	ZVAL_UNDEF(&method_zv);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&queryMethod);
	ZVAL_UNDEF(&extraArgs);
	ZVAL_UNDEF(&alias);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&arguments);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(modelName)
		Z_PARAM_STR(method)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	arguments_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&modelName_zv);
	ZVAL_STR_COPY(&modelName_zv, modelName);
	zephir_memory_observe(&method_zv);
	ZVAL_STR_COPY(&method_zv, method);
	zephir_get_arrval(&arguments, arguments_param);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_VAR(&relation);
	ZVAL_BOOL(&relation, 0);
	ZEPHIR_INIT_VAR(&queryMethod);
	ZVAL_NULL(&queryMethod);
	zephir_memory_observe(&extraArgs);
	_1 = zephir_array_isset_long_fetch(&extraArgs, &arguments, 0, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_start_with_str(&method_zv, SL("get"))) {
		ZEPHIR_INIT_VAR(&alias);
		zephir_substr(&alias, &method_zv, 3 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, &manager, "getRelationByAlias", &_zephir_call_cache[0], &modelName_zv, &alias);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&relation, &_2$$3);
		if (Z_TYPE_P(&relation) != IS_OBJECT) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "getRelated", &_zephir_call_cache[1], &alias, &extraArgs);
		zephir_check_call_status();
		RETURN_MM();
	}
	if (zephir_start_with_str(&method_zv, SL("count"))) {
		ZEPHIR_INIT_NVAR(&queryMethod);
		ZVAL_STRING(&queryMethod, "count");
		ZEPHIR_RESOLVE_METHOD_CACHED(&manager, "getRelationByAlias", &_zephir_call_cache[2]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_4$$5);
		zephir_substr(&_4$$5, &method_zv, 5 , 0, ZEPHIR_SUBSTR_NO_LENGTH);
		ZEPHIR_CALL_METHOD_CACHED(&_3$$5, &manager, "getRelationByAlias", &_zephir_call_cache[2], &modelName_zv, &_4$$5);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&relation, &_3$$5);
		if (Z_TYPE_P(&relation) != IS_OBJECT) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_RETURN_CALL_METHOD_CACHED(&manager, "getRelationRecords", &_zephir_call_cache[3], &relation, this_ptr, &extraArgs, &queryMethod);
		zephir_check_call_status();
		RETURN_MM();
	}
	RETURN_MM_BOOL(0);
}

/**
 * Checks whether the current record already exists
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_Model, has)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[36];
	zend_bool _6$$8, _9$$7, _11$$7, _10$$11;
	zephir_foreach_cursor _5$$3;
	HashPosition _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, numberEmpty = 0, numberPrimary = 0;
	zval *metaData, metaData_sub, *connection, connection_sub, __$null, attributeField, bindDataTypes, columnMap, field, joinWhere, num, primaryKeys, schema, source, table, type, uniqueKey, uniqueParams, uniqueTypes, value, wherePk, _0, _19, _20, _21, _22, _1$$3, _2$$3, *_4$$3, _7$$9, _8$$9, _14$$7, _15$$7, _12$$14, _13$$14, _16$$17, _17$$18, _18$$19, _23$$22, _24$$23;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData_sub);
	ZVAL_UNDEF(&connection_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&bindDataTypes);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&joinWhere);
	ZVAL_UNDEF(&num);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&schema);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&table);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&uniqueKey);
	ZVAL_UNDEF(&uniqueParams);
	ZVAL_UNDEF(&uniqueTypes);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&wherePk);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_7$$9);
	ZVAL_UNDEF(&_8$$9);
	ZVAL_UNDEF(&_14$$7);
	ZVAL_UNDEF(&_15$$7);
	ZVAL_UNDEF(&_12$$14);
	ZVAL_UNDEF(&_13$$14);
	ZVAL_UNDEF(&_16$$17);
	ZVAL_UNDEF(&_17$$18);
	ZVAL_UNDEF(&_18$$19);
	ZVAL_UNDEF(&_23$$22);
	ZVAL_UNDEF(&_24$$23);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[11];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(metaData, phalcon_mvc_model_metadatainterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 36, __func__);
	zephir_fetch_params(1, 2, 0, &metaData, &connection);
	ZEPHIR_INIT_VAR(&uniqueParams);
	ZVAL_NULL(&uniqueParams);
	ZEPHIR_INIT_VAR(&uniqueTypes);
	ZVAL_NULL(&uniqueTypes);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueKey"), 1033, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CPY_WRT(&uniqueKey, &_0);
	if (Z_TYPE_P(&uniqueKey) == IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(&primaryKeys, metaData, "getPrimaryKeyAttributes", &_zephir_call_cache[0], this_ptr);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&bindDataTypes, metaData, "getBindTypes", &_zephir_call_cache[1], this_ptr);
		zephir_check_call_status();
		numberPrimary = zephir_fast_count_int(&primaryKeys);
		if (!(numberPrimary)) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_INIT_VAR(&_2$$3);
		ZVAL_STRING(&_2$$3, "orm.column_renaming");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_1$$3, phalcon_support_settings_ce, "get", &_zephir_call_cache[2], &_2$$3);
		zephir_check_call_status();
		if (zephir_is_true(&_1$$3)) {
			ZEPHIR_CALL_METHOD_CACHED(&columnMap, metaData, "getColumnMap", &_zephir_call_cache[3], this_ptr);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_NVAR(&columnMap);
			ZVAL_NULL(&columnMap);
		}
		numberEmpty = 0;
		ZEPHIR_INIT_VAR(&wherePk);
		array_init(&wherePk);
		ZEPHIR_INIT_NVAR(&uniqueParams);
		array_init(&uniqueParams);
		ZEPHIR_INIT_NVAR(&uniqueTypes);
		array_init(&uniqueTypes);
		ZEPHIR_INIT_NVAR(&_2$$3);
		_3$$3 = zephir_foreach_init(&_2$$3, &primaryKeys, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_5$$3 = zephir_foreach_cursor_at(&_2$$3, _3$$3, 0);
		while (1) {
			_4$$3 = zephir_foreach_next(&_2$$3, &_5$$3, 0, NULL);
			if (!_4$$3) {
				break;
			}
			ZEPHIR_INIT_NVAR(&field);
			ZVAL_COPY_DEREF(&field, _4$$3);
				if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
					ZEPHIR_OBS_NVAR(&attributeField);
					_6$$8 = zephir_array_isset_fetch(&attributeField, &columnMap, &field, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (UNEXPECTED(!(_6$$8))) {
						ZEPHIR_INIT_NVAR(&_7$$9);
						object_init_ex(&_7$$9, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
						zephir_constructor_start(&_7$$9);
						ZEPHIR_INIT_NVAR(&_8$$9);
						zephir_get_class(&_8$$9, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$9, "__construct", &_zephir_call_cache[4], &field, &_8$$9);
						zephir_check_call_status();
						zephir_constructor_finish(&_7$$9);
						zephir_throw_exception_debug(&_7$$9, "phalcon/Mvc/Model.zep", 5422);
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					ZEPHIR_CPY_WRT(&attributeField, &field);
				}
				ZEPHIR_INIT_NVAR(&value);
				ZVAL_NULL(&value);
				ZEPHIR_OBS_NVAR(&value);
				_9$$7 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (_9$$7) {
					_10$$11 = Z_TYPE_P(&value) == IS_NULL;
					if (!(_10$$11)) {
						_10$$11 = ZEPHIR_IS_STRING_IDENTICAL(&value, "");
					}
					if (_10$$11) {
						numberEmpty++;
					}
					zephir_array_append(&uniqueParams, &value, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5443);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
				} else {
					zephir_array_append(&uniqueParams, &__$null, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5445);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					numberEmpty++;
				}
				ZEPHIR_OBS_NVAR(&type);
				_11$$7 = zephir_array_isset_fetch(&type, &bindDataTypes, &field, 0);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				if (UNEXPECTED(!(_11$$7))) {
					ZEPHIR_INIT_NVAR(&_12$$14);
					object_init_ex(&_12$$14, phalcon_mvc_model_exceptions_columnnotintablecolumns_ce);
					zephir_constructor_start(&_12$$14);
					ZEPHIR_INIT_NVAR(&_13$$14);
					zephir_get_class(&_13$$14, this_ptr, 0);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_12$$14, "__construct", &_zephir_call_cache[5], &field, &_13$$14);
					zephir_check_call_status();
					zephir_constructor_finish(&_12$$14);
					zephir_throw_exception_debug(&_12$$14, "phalcon/Mvc/Model.zep", 5450);
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&uniqueTypes, &type, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5453);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&_14$$7, connection, "escapeIdentifier", &_zephir_call_cache[6], &field);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_15$$7);
				ZEPHIR_CONCAT_VS(&_15$$7, &_14$$7, " = ?");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_append(&wherePk, &_15$$7, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5454);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_2$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (numberPrimary == numberEmpty) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_INIT_VAR(&joinWhere);
		zephir_fast_join_str(&joinWhere, SL(" AND "), &wherePk);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueKey"), 1033, &joinWhere);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "uniqueParams"), 1034, &uniqueParams);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "uniqueTypes"), 1035, &uniqueTypes);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&uniqueKey, &joinWhere);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 1023, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(zephir_is_true(&_0))) {
		RETURN_MM_BOOL(1);
	}
	if (Z_TYPE_P(&uniqueKey) == IS_NULL) {
		zephir_read_property_cached(&_16$$17, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "uniqueKey"), 1033, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&uniqueKey, &_16$$17);
	}
	if (Z_TYPE_P(&uniqueParams) == IS_NULL) {
		zephir_read_property_cached(&_17$$18, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "uniqueParams"), 1034, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&uniqueParams, &_17$$18);
	}
	if (Z_TYPE_P(&uniqueTypes) == IS_NULL) {
		zephir_read_property_cached(&_18$$19, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "uniqueTypes"), 1035, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CPY_WRT(&uniqueTypes, &_18$$19);
	}
	ZEPHIR_CALL_METHOD_CACHED(&schema, this_ptr, "getSchema", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&source, this_ptr, "getSource", &_zephir_call_cache[8]);
	zephir_check_call_status();
	if (zephir_is_true(&schema)) {
		ZEPHIR_INIT_VAR(&table);
		zephir_create_array(&table, 2, 0);
		zephir_array_fast_append(&table, &schema);
		zephir_array_fast_append(&table, &source);
	} else {
		ZEPHIR_CPY_WRT(&table, &source);
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(connection, "fetchOne", &_zephir_call_cache[9]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_19, connection, "escapeIdentifier", &_zephir_call_cache[10], &table);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_20);
	ZEPHIR_CONCAT_SVSV(&_20, "SELECT COUNT(*) \"rowcount\" FROM ", &_19, " WHERE ", &uniqueKey);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_NULL(&_21);
	ZEPHIR_CALL_METHOD_CACHED(&num, connection, "fetchOne", &_zephir_call_cache[9], &_20, &_21, &uniqueParams, &uniqueTypes);
	zephir_check_call_status();
	zephir_memory_observe(&_22);
	zephir_array_fetch_key(&_22, &num, ZEPHIR_INTERNED(_zephir_interned[4], "rowcount"), PH_NOISY, "phalcon/Mvc/Model.zep", 5515);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (zephir_is_true(&_22)) {
		ZVAL_UNDEF(&_23$$22);
		ZVAL_LONG(&_23$$22, 0);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 1023, &_23$$22);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM_BOOL(1);
	} else {
		ZVAL_UNDEF(&_24$$23);
		ZVAL_LONG(&_24$$23, 1);
		zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[3], "dirtyState"), 1023, &_24$$23);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_BOOL(0);
}

/**
 * Setup a 1-n relation between two models
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->hasMany(
 *             "id",
 *             OrdersProducts::class,
 *             "oxp_ord_id"
 *         );
 *     }
 * }
 *```
 *
 * @param array $options = [
 *     'reusable' => false,
 *     'alias' => 'someAlias',
 *     'foreignKey' => [
 *         'message' => null,
 *         'allowNulls' => false,
 *         'action' => null
 *     ],
 *     'params' => [
 *         'conditions' => '',
 *         'columns' => '',
 *         'bind' => [],
 *         'bindTypes' => [],
 *         'order' => '',
 *         'limit' => 10,
 *         'offset' => 5,
 *         'group' => 'name, status',
 *         'for_update' => false,
 *         'shared_lock' => false,
 *         'cache' => [
 *             'lifetime' => 3600,
 *             'key' => 'my-find-key'
 *         ],
 *         'hydration' => null
 *     ]
 * ]
 *
 * @phpstan-param mvc_relation_options $options
 * @phpstan-param mvc_relation_fields $referencedFields
 */
PHP_METHOD(Phalcon_Mvc_Model, hasMany)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zend_string *referenceModel = NULL;
	zval *fields, fields_sub, referenceModel_zv, *referencedFields, referencedFields_sub, *options_param = NULL, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fields_sub);
	ZVAL_UNDEF(&referenceModel_zv);
	ZVAL_UNDEF(&referencedFields_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_ZVAL(fields)
		Z_PARAM_STR(referenceModel)
		Z_PARAM_ZVAL(referencedFields)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	fields = ZEND_CALL_ARG(execute_data, 1);
	referencedFields = ZEND_CALL_ARG(execute_data, 3);
	if (ZEND_NUM_ARGS() > 3) {
		options_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&referenceModel_zv);
	ZVAL_STR_COPY(&referenceModel_zv, referenceModel);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "addHasMany", &_zephir_call_cache[0], this_ptr, fields, &referenceModel_zv, referencedFields, &options);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Setup an n-n relation between two models, through an intermediate
 * relation
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         // Setup a many-to-many relation to Parts through OrdersProducts
 *         $this->hasManyToMany(
 *             "id",
 *             OrdersProducts::class,
 *             "oxp_ord_id",
 *             "oxp_prd_id",
 *             Products::class,
 *             "id",
 *         );
 *     }
 * }
 *```
 *
 * @param string|array fields
 * @param string intermediateModel
 * @param string|array intermediateFields
 * @param string|array intermediateReferencedFields
 * @param string referenceModel
 * @param string|array referencedFields
 * @param array $options = [
 *     'reusable' => false,
 *     'alias' => 'someAlias',
 *     'foreignKey' => [
 *         'message' => null,
 *         'allowNulls' => false,
 *         'action' => null
 *     ],
 *     'params' => [
 *         'conditions' => '',
 *         'columns' => '',
 *         'bind' => [],
 *         'bindTypes' => [],
 *         'order' => '',
 *         'limit' => 10,
 *         'offset' => 5,
 *         'group' => 'name, status',
 *         'for_update' => false,
 *         'shared_lock' => false,
 *         'cache' => [
 *             'lifetime' => 3600,
 *             'key' => 'my-find-key'
 *         ],
 *         'hydration' => null
 *     ]
 * ]
 *
 * @phpstan-param mvc_relation_options $options
 * @phpstan-param mvc_relation_fields $intermediateFields
 * @phpstan-param mvc_relation_fields $intermediateReferencedFields
 */
PHP_METHOD(Phalcon_Mvc_Model, hasManyToMany)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zend_string *intermediateModel = NULL, *referenceModel = NULL;
	zval *fields, fields_sub, intermediateModel_zv, *intermediateFields, intermediateFields_sub, *intermediateReferencedFields, intermediateReferencedFields_sub, referenceModel_zv, *referencedFields, referencedFields_sub, *options_param = NULL, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fields_sub);
	ZVAL_UNDEF(&intermediateModel_zv);
	ZVAL_UNDEF(&intermediateFields_sub);
	ZVAL_UNDEF(&intermediateReferencedFields_sub);
	ZVAL_UNDEF(&referenceModel_zv);
	ZVAL_UNDEF(&referencedFields_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(6, 7)
		Z_PARAM_ZVAL(fields)
		Z_PARAM_STR(intermediateModel)
		Z_PARAM_ZVAL(intermediateFields)
		Z_PARAM_ZVAL(intermediateReferencedFields)
		Z_PARAM_STR(referenceModel)
		Z_PARAM_ZVAL(referencedFields)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	fields = ZEND_CALL_ARG(execute_data, 1);
	intermediateFields = ZEND_CALL_ARG(execute_data, 3);
	intermediateReferencedFields = ZEND_CALL_ARG(execute_data, 4);
	referencedFields = ZEND_CALL_ARG(execute_data, 6);
	if (ZEND_NUM_ARGS() > 6) {
		options_param = ZEND_CALL_ARG(execute_data, 7);
	}
	zephir_memory_observe(&intermediateModel_zv);
	ZVAL_STR_COPY(&intermediateModel_zv, intermediateModel);
	zephir_memory_observe(&referenceModel_zv);
	ZVAL_STR_COPY(&referenceModel_zv, referenceModel);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "addHasManyToMany", &_zephir_call_cache[0], this_ptr, fields, &intermediateModel_zv, intermediateFields, intermediateReferencedFields, &referenceModel_zv, referencedFields, &options);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Setup a 1-1 relation between two models
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->hasOne(
 *             "id",
 *             InvoicesDescription::class,
 *             "oxp_ord_id"
 *         );
 *     }
 * }
 *```
 *
 * @param array $options = [
 *     'reusable' => false,
 *     'alias' => 'someAlias',
 *     'foreignKey' => [
 *         'message' => null,
 *         'allowNulls' => false,
 *         'action' => null
 *     ],
 *     'params' => [
 *         'conditions' => '',
 *         'columns' => '',
 *         'bind' => [],
 *         'bindTypes' => [],
 *         'order' => '',
 *         'limit' => 10,
 *         'offset' => 5,
 *         'group' => 'name, status',
 *         'for_update' => false,
 *         'shared_lock' => false,
 *         'cache' => [
 *             'lifetime' => 3600,
 *             'key' => 'my-find-key'
 *         ],
 *         'hydration' => null
 *     ]
 * ]
 *
 * @phpstan-param mvc_relation_options $options
 */
PHP_METHOD(Phalcon_Mvc_Model, hasOne)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zend_string *referenceModel = NULL;
	zval *fields, fields_sub, referenceModel_zv, *referencedFields, referencedFields_sub, *options_param = NULL, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fields_sub);
	ZVAL_UNDEF(&referenceModel_zv);
	ZVAL_UNDEF(&referencedFields_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 4)
		Z_PARAM_ZVAL(fields)
		Z_PARAM_STR(referenceModel)
		Z_PARAM_ZVAL(referencedFields)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	fields = ZEND_CALL_ARG(execute_data, 1);
	referencedFields = ZEND_CALL_ARG(execute_data, 3);
	if (ZEND_NUM_ARGS() > 3) {
		options_param = ZEND_CALL_ARG(execute_data, 4);
	}
	zephir_memory_observe(&referenceModel_zv);
	ZVAL_STR_COPY(&referenceModel_zv, referenceModel);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "addHasOne", &_zephir_call_cache[0], this_ptr, fields, &referenceModel_zv, referencedFields, &options);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Setup a 1-1 relation between two models, through an intermediate
 * relation
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         // Setup a 1-1 relation to one item from Parts through OrdersProducts
 *         $this->hasOneThrough(
 *             "id",
 *             OrdersProducts::class,
 *             "oxp_ord_id",
 *             "oxp_prd_id",
 *             Products::class,
 *             "id",
 *         );
 *     }
 * }
 *```
 *
 * @param    string|array $fields
 * @param    string|array $intermediateFields
 * @param    string|array $intermediateReferencedFields
 * @param    string|array $referencedFields
 * @param    array $options
 *
 * @phpstan-param mvc_relation_options $options
 * @phpstan-param mvc_relation_fields $intermediateFields
 * @phpstan-param mvc_relation_fields $intermediateReferencedFields
 */
PHP_METHOD(Phalcon_Mvc_Model, hasOneThrough)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval options;
	zend_string *intermediateModel = NULL, *referenceModel = NULL;
	zval *fields, fields_sub, intermediateModel_zv, *intermediateFields, intermediateFields_sub, *intermediateReferencedFields, intermediateReferencedFields_sub, referenceModel_zv, *referencedFields, referencedFields_sub, *options_param = NULL, _0;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fields_sub);
	ZVAL_UNDEF(&intermediateModel_zv);
	ZVAL_UNDEF(&intermediateFields_sub);
	ZVAL_UNDEF(&intermediateReferencedFields_sub);
	ZVAL_UNDEF(&referenceModel_zv);
	ZVAL_UNDEF(&referencedFields_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&options);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(6, 7)
		Z_PARAM_ZVAL(fields)
		Z_PARAM_STR(intermediateModel)
		Z_PARAM_ZVAL(intermediateFields)
		Z_PARAM_ZVAL(intermediateReferencedFields)
		Z_PARAM_STR(referenceModel)
		Z_PARAM_ZVAL(referencedFields)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(options, options_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	fields = ZEND_CALL_ARG(execute_data, 1);
	intermediateFields = ZEND_CALL_ARG(execute_data, 3);
	intermediateReferencedFields = ZEND_CALL_ARG(execute_data, 4);
	referencedFields = ZEND_CALL_ARG(execute_data, 6);
	if (ZEND_NUM_ARGS() > 6) {
		options_param = ZEND_CALL_ARG(execute_data, 7);
	}
	zephir_memory_observe(&intermediateModel_zv);
	ZVAL_STR_COPY(&intermediateModel_zv, intermediateModel);
	zephir_memory_observe(&referenceModel_zv);
	ZVAL_STR_COPY(&referenceModel_zv, referenceModel);
	if (!options_param) {
		ZEPHIR_INIT_VAR(&options);
		array_init(&options);
	} else {
		zephir_get_arrval(&options, options_param);
	}
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(&_0, "addHasOneThrough", &_zephir_call_cache[0], this_ptr, fields, &intermediateModel_zv, intermediateFields, intermediateReferencedFields, &referenceModel_zv, referencedFields, &options);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Sets if the model must keep the original record snapshot in memory
 *
 *```php
 * use Phalcon\Mvc\Model;
 *
 * class Invoices extends Model
 * {
 *     public function initialize()
 *     {
 *         $this->keepSnapshots(true);
 *     }
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, keepSnapshots)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *keepSnapshot_param = NULL, _0, _1;
	zend_bool keepSnapshot;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(keepSnapshot)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &keepSnapshot_param);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (keepSnapshot) {
		ZVAL_BOOL(&_1, 1);
	} else {
		ZVAL_BOOL(&_1, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "keepSnapshots", &_zephir_call_cache[0], this_ptr, &_1);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Check for, and attempt to use, possible setter.
 */
PHP_METHOD(Phalcon_Mvc_Model, possibleSetter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval property_zv, *value, value_sub, possibleSetter, _0, _1, _2, _3;
	zend_string *property = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&property_zv);
	ZVAL_UNDEF(&value_sub);
	ZVAL_UNDEF(&possibleSetter);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(property)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	value = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&property_zv);
	ZVAL_STR_COPY(&property_zv, property);
	ZEPHIR_INIT_VAR(&_0);
	zephir_camelize(&_0, &property_zv, NULL );
	ZEPHIR_INIT_VAR(&possibleSetter);
	ZEPHIR_CONCAT_SV(&possibleSetter, "set", &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!((zephir_method_exists(this_ptr, &possibleSetter)  == SUCCESS))) {
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "isInternalSetter", &_zephir_call_cache[0], &possibleSetter);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		RETURN_MM_BOOL(0);
	}

	/* try_start_1: */

		ZEPHIR_CALL_METHOD_ZVAL(NULL, this_ptr, &possibleSetter, NULL, 0, value);
		zephir_check_call_status_or_jump(try_end_1);

	try_end_1:

	if (EG(exception)) {
		ZEPHIR_INIT_VAR(&_2);
		ZVAL_OBJ(&_2, EG(exception));
		Z_ADDREF_P(&_2);
		ZEPHIR_INIT_VAR(&_3);
		if (zephir_is_instance_of(&_2, SL("TypeError"))) {
			zend_clear_exception();
			ZEPHIR_CPY_WRT(&_3, &_2);
			zephir_update_property_zval_zval(this_ptr, &property_zv, value);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_MM_BOOL(1);
}

/**
 * Executes internal events after save a record
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_Model, postSave)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *success_param = NULL, *exists_param = NULL, _0$$4, _1$$5;
	zend_bool success, exists;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0$$4);
	ZVAL_UNDEF(&_1$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_BOOL(success)
		Z_PARAM_BOOL(exists)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 2, 0, &success_param, &exists_param);
	if (success) {
		if (exists) {
			ZEPHIR_INIT_VAR(&_0$$4);
			ZVAL_STRING(&_0$$4, "afterUpdate");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[0], &_0$$4);
			zephir_check_call_status();
		} else {
			ZEPHIR_INIT_VAR(&_1$$5);
			ZVAL_STRING(&_1$$5, "afterCreate");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[1], &_1$$5);
			zephir_check_call_status();
		}
	}
	RETURN_MM_BOOL(success);
}

/**
 * Save the related records assigned in the has-one/has-many relations
 *
 * @param ModelInterface[] related
 * @param CollectionInterface visited
 * @return bool
 *
 * @phpstan-param CollectionInterface<mixed> $visited
 */
PHP_METHOD(Phalcon_Mvc_Model, postSaveRelatedRecords)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[96];
	zval _24$$13, _41$$19, _46$$20, _71$$33, _86$$38;
	zephir_foreach_cursor _5, _30$$9, _67$$31, _78$$34, _82$$36, _94$$41, _104$$45;
	HashPosition _2, _28$$9, _65$$31, _76$$34, _80$$36, _92$$41, _102$$45;
	zval conditions, placeholders, loopConditions, loopPlaceholders, keptKeys, _49$$15, _74$$34;
	zend_bool nesting = 0, isThrough = 0, doSync = 0, _8$$4, _14$$9, _16$$9, _72$$9, _17$$12, _51$$15, _34$$18, _52$$23, _57$$26, _87$$35, _88$$35, _95$$42;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, referencedFieldsCount = 0, i = 0, j = 0, t = 0, h = 0, columnCount, _18$$12, _19$$12, _35$$18, _36$$18, _53$$23, _54$$23, _58$$26, _59$$26, _96$$42, _97$$42;
	zval *connection, connection_sub, *related, related_sub, *visited, visited_sub, __$true, className, manager, relation, name, record, columns, referencedModel, referencedFields, relatedRecords, recordAfter, intermediateModel, intermediateFields, intermediateModelName, intermediateReferencedFields, existingIntermediateModel, columnA, columnB, existingRecords, existingRecord, keepKey, override, _0, _1, *_3, _4, _109, _6$$3, _7$$4, _10$$4, _9$$6, _11$$9, _12$$9, _13$$9, _15$$9, *_29$$9, _20$$13, _21$$13, _22$$13, _23$$13, _25$$13, _26$$14, _27$$14, _31$$15, _33$$15, _48$$15, _50$$15, _62$$15, _32$$16, _37$$19, _38$$19, _39$$19, _40$$19, _42$$19, _43$$20, _44$$20, _45$$20, _47$$20, _55$$24, _56$$25, _60$$27, _61$$28, _63$$29, _64$$31, *_66$$31, _68$$32, _69$$32, _70$$33, _73$$34, _75$$34, *_77$$34, _79$$36, *_81$$36, _83$$37, _84$$37, _85$$38, _89$$35, _90$$39, _91$$41, *_93$$41, _99$$42, _98$$43, _100$$44, _101$$45, *_103$$45, _105$$46, _106$$46, _107$$47, _108$$49;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&related_sub);
	ZVAL_UNDEF(&visited_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&referencedModel);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&relatedRecords);
	ZVAL_UNDEF(&recordAfter);
	ZVAL_UNDEF(&intermediateModel);
	ZVAL_UNDEF(&intermediateFields);
	ZVAL_UNDEF(&intermediateModelName);
	ZVAL_UNDEF(&intermediateReferencedFields);
	ZVAL_UNDEF(&existingIntermediateModel);
	ZVAL_UNDEF(&columnA);
	ZVAL_UNDEF(&columnB);
	ZVAL_UNDEF(&existingRecords);
	ZVAL_UNDEF(&existingRecord);
	ZVAL_UNDEF(&keepKey);
	ZVAL_UNDEF(&override);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_109);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_11$$9);
	ZVAL_UNDEF(&_12$$9);
	ZVAL_UNDEF(&_13$$9);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_20$$13);
	ZVAL_UNDEF(&_21$$13);
	ZVAL_UNDEF(&_22$$13);
	ZVAL_UNDEF(&_23$$13);
	ZVAL_UNDEF(&_25$$13);
	ZVAL_UNDEF(&_26$$14);
	ZVAL_UNDEF(&_27$$14);
	ZVAL_UNDEF(&_31$$15);
	ZVAL_UNDEF(&_33$$15);
	ZVAL_UNDEF(&_48$$15);
	ZVAL_UNDEF(&_50$$15);
	ZVAL_UNDEF(&_62$$15);
	ZVAL_UNDEF(&_32$$16);
	ZVAL_UNDEF(&_37$$19);
	ZVAL_UNDEF(&_38$$19);
	ZVAL_UNDEF(&_39$$19);
	ZVAL_UNDEF(&_40$$19);
	ZVAL_UNDEF(&_42$$19);
	ZVAL_UNDEF(&_43$$20);
	ZVAL_UNDEF(&_44$$20);
	ZVAL_UNDEF(&_45$$20);
	ZVAL_UNDEF(&_47$$20);
	ZVAL_UNDEF(&_55$$24);
	ZVAL_UNDEF(&_56$$25);
	ZVAL_UNDEF(&_60$$27);
	ZVAL_UNDEF(&_61$$28);
	ZVAL_UNDEF(&_63$$29);
	ZVAL_UNDEF(&_64$$31);
	ZVAL_UNDEF(&_68$$32);
	ZVAL_UNDEF(&_69$$32);
	ZVAL_UNDEF(&_70$$33);
	ZVAL_UNDEF(&_73$$34);
	ZVAL_UNDEF(&_75$$34);
	ZVAL_UNDEF(&_79$$36);
	ZVAL_UNDEF(&_83$$37);
	ZVAL_UNDEF(&_84$$37);
	ZVAL_UNDEF(&_85$$38);
	ZVAL_UNDEF(&_89$$35);
	ZVAL_UNDEF(&_90$$39);
	ZVAL_UNDEF(&_91$$41);
	ZVAL_UNDEF(&_99$$42);
	ZVAL_UNDEF(&_98$$43);
	ZVAL_UNDEF(&_100$$44);
	ZVAL_UNDEF(&_101$$45);
	ZVAL_UNDEF(&_105$$46);
	ZVAL_UNDEF(&_106$$46);
	ZVAL_UNDEF(&_107$$47);
	ZVAL_UNDEF(&_108$$49);
	ZVAL_UNDEF(&conditions);
	ZVAL_UNDEF(&placeholders);
	ZVAL_UNDEF(&loopConditions);
	ZVAL_UNDEF(&loopPlaceholders);
	ZVAL_UNDEF(&keptKeys);
	ZVAL_UNDEF(&_49$$15);
	ZVAL_UNDEF(&_74$$34);
	ZVAL_UNDEF(&_24$$13);
	ZVAL_UNDEF(&_41$$19);
	ZVAL_UNDEF(&_46$$20);
	ZVAL_UNDEF(&_71$$33);
	ZVAL_UNDEF(&_86$$38);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[36];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
		Z_PARAM_ZVAL(related)
		Z_PARAM_OBJECT_OF_CLASS(visited, phalcon_support_collection_collectioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 96, __func__);
	zephir_fetch_params(1, 3, 0, &connection, &related, &visited);
	columnCount = 0;
	nesting = 0;
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getModelsManager", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_0);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, related, 0);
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
		ZEPHIR_INIT_NVAR(&record);
		ZVAL_COPY_DEREF(&record, _3);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_4);
			ZEPHIR_CALL_METHOD_CACHED(&_6$$3, &manager, "getRelationByAlias", &_zephir_call_cache[1], &className, &name);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&relation, &_6$$3);
			if (Z_TYPE_P(&relation) == IS_OBJECT) {
				ZEPHIR_CALL_METHOD_CACHED(&_7$$4, &relation, "getType", &_zephir_call_cache[2]);
				zephir_check_call_status();
				if (ZEPHIR_IS_LONG(&_7$$4, 0)) {
					continue;
				}
				_8$$4 = Z_TYPE_P(&record) != IS_OBJECT;
				if (_8$$4) {
					_8$$4 = Z_TYPE_P(&record) != IS_ARRAY;
				}
				if (UNEXPECTED(_8$$4)) {
					ZEPHIR_INIT_NVAR(&_9$$6);
					object_init_ex(&_9$$6, phalcon_mvc_model_exceptions_relationrequiresobjectorarray_ce);
					zephir_constructor_start(&_9$$6);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_9$$6, "__construct", &_zephir_call_cache[3], &className, &name);
					zephir_check_call_status();
					zephir_constructor_finish(&_9$$6);
					zephir_throw_exception_debug(&_9$$6, "phalcon/Mvc/Model.zep", 5882);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&columns, &relation, "getFields", &_zephir_call_cache[4]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&referencedModel, &relation, "getReferencedModel", &_zephir_call_cache[5]);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&referencedFields, &relation, "getReferencedFields", &_zephir_call_cache[6]);
				zephir_check_call_status();
				if (Z_TYPE_P(&record) == IS_OBJECT) {
					ZEPHIR_INIT_NVAR(&relatedRecords);
					zephir_create_array(&relatedRecords, 1, 0);
					zephir_array_fast_append(&relatedRecords, &record);
				} else {
					ZEPHIR_CPY_WRT(&relatedRecords, &record);
				}
				ZEPHIR_CALL_METHOD_CACHED(&_10$$4, &relation, "isThrough", &_zephir_call_cache[7]);
				zephir_check_call_status();
				isThrough = zephir_get_boolval(&_10$$4);
				if (isThrough) {
					ZEPHIR_CALL_METHOD_CACHED(&intermediateModelName, &relation, "getIntermediateModel", &_zephir_call_cache[8]);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&intermediateFields, &relation, "getIntermediateFields", &_zephir_call_cache[9]);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&intermediateReferencedFields, &relation, "getIntermediateReferencedFields", &_zephir_call_cache[10]);
					zephir_check_call_status();
					ZEPHIR_INIT_NVAR(&placeholders);
					array_init(&placeholders);
					ZEPHIR_INIT_NVAR(&conditions);
					array_init(&conditions);
					ZEPHIR_INIT_NVAR(&keptKeys);
					array_init(&keptKeys);
					ZEPHIR_INIT_NVAR(&_12$$9);
					ZVAL_STRING(&_12$$9, "sync");
					ZEPHIR_CALL_METHOD_CACHED(&_11$$9, &relation, "getOption", &_zephir_call_cache[11], &_12$$9);
					zephir_check_call_status();
					doSync = zephir_get_boolval(&_11$$9);
					ZEPHIR_OBS_NVAR(&override);
					zephir_read_property_cached(&_13$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "syncRelated"), 1029, PH_READONLY);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_14$$9 = zephir_array_isset_fetch(&override, &_13$$9, &name, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (_14$$9) {
						doSync = zephir_get_boolval(&override);
					} else {
						ZEPHIR_OBS_NVAR(&override);
						zephir_read_property_cached(&_15$$9, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "syncRelated"), 1029, PH_READONLY);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_16$$9 = zephir_array_isset_key_fetch(&override, &_15$$9, ZEPHIR_INTERNED(_zephir_interned[1], "*"), 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_16$$9) {
							doSync = zephir_get_boolval(&override);
						}
					}
					if (UNEXPECTED(Z_TYPE_P(&columns) == IS_ARRAY)) {
						columnCount = (zephir_fast_count_int(&columns) - 1);
						_19$$12 = columnCount;
						_18$$12 = 0;
						_17$$12 = 0;
						if (_18$$12 <= _19$$12) {
							while (1) {
								if (_17$$12) {
									_18$$12++;
									if (!(_18$$12 <= _19$$12)) {
										break;
									}
								} else {
									_17$$12 = 1;
								}
								i = _18$$12;
								ZEPHIR_OBS_NVAR(&columnA);
								zephir_array_fetch_long(&columnA, &columns, i, PH_NOISY, "phalcon/Mvc/Model.zep", 5929);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_OBS_NVAR(&_20$$13);
								zephir_array_fetch_long(&_20$$13, &intermediateFields, i, PH_NOISY, "phalcon/Mvc/Model.zep", 5930);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_INIT_NVAR(&_21$$13);
								ZVAL_LONG(&_21$$13, i);
								ZEPHIR_INIT_NVAR(&_22$$13);
								ZEPHIR_CONCAT_SVSVS(&_22$$13, "[", &_20$$13, "] = :APR", &_21$$13, ":");
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_append(&conditions, &_22$$13, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5930);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_INIT_NVAR(&_23$$13);
								ZVAL_LONG(&_23$$13, i);
								ZEPHIR_INIT_NVAR(&_24$$13);
								ZEPHIR_CONCAT_SV(&_24$$13, "APR", &_23$$13);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_OBS_NVAR(&_25$$13);
								zephir_read_property_zval(&_25$$13, this_ptr, &columnA, PH_NOISY_CC);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_array_update_zval(&placeholders, &_24$$13, &_25$$13, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
						i = (columnCount + 1);
					} else {
						ZEPHIR_INIT_NVAR(&_26$$14);
						ZEPHIR_CONCAT_SVS(&_26$$14, "[", &intermediateFields, "] = :APR0:");
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_append(&conditions, &_26$$14, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5935);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						ZEPHIR_OBS_NVAR(&_27$$14);
						zephir_read_property_zval(&_27$$14, this_ptr, &columns, PH_NOISY_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_array_update_key(&placeholders, ZEPHIR_INTERNED(_zephir_interned[2], "APR0"), &_27$$14, PH_COPY | PH_SEPARATE);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						i = 1;
					}
					ZEPHIR_INIT_NVAR(&_12$$9);
					_28$$9 = zephir_foreach_init(&_12$$9, &relatedRecords, 0);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_30$$9 = zephir_foreach_cursor_at(&_12$$9, _28$$9, 0);
					while (1) {
						_29$$9 = zephir_foreach_next(&_12$$9, &_30$$9, 0, NULL);
						if (!_29$$9) {
							break;
						}
						ZEPHIR_INIT_NVAR(&recordAfter);
						ZVAL_COPY_DEREF(&recordAfter, _29$$9);
							ZEPHIR_CALL_METHOD_CACHED(&_31$$15, &recordAfter, "doSave", &_zephir_call_cache[12], visited);
							zephir_check_call_status();
							if (!(zephir_is_true(&_31$$15))) {
								ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[13], &recordAfter);
								zephir_check_call_status();
								if (nesting) {
									ZVAL_BOOL(&_32$$16, 1);
								} else {
									ZVAL_BOOL(&_32$$16, 0);
								}
								ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[14], &_32$$16);
								zephir_check_call_status();
								RETURN_MM_BOOL(0);
							}
							if (UNEXPECTED(Z_TYPE_P(&conditions) != IS_ARRAY)) {
								zephir_throw_variable_type_error(&conditions, "loopConditions", "array");
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CPY_WRT(&loopConditions, &conditions);
							if (UNEXPECTED(Z_TYPE_P(&placeholders) != IS_ARRAY)) {
								zephir_throw_variable_type_error(&placeholders, "loopPlaceholders", "array");
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_CPY_WRT(&loopPlaceholders, &placeholders);
							ZEPHIR_CALL_METHOD_CACHED(&_33$$15, &relation, "getType", &_zephir_call_cache[15]);
							zephir_check_call_status();
							if (ZEPHIR_IS_LONG_IDENTICAL(&_33$$15, 4)) {
								if (UNEXPECTED(Z_TYPE_P(&referencedFields) == IS_ARRAY)) {
									referencedFieldsCount = (zephir_fast_count_int(&referencedFields) - 1);
									_36$$18 = referencedFieldsCount;
									_35$$18 = 0;
									_34$$18 = 0;
									if (_35$$18 <= _36$$18) {
										while (1) {
											if (_34$$18) {
												_35$$18++;
												if (!(_35$$18 <= _36$$18)) {
													break;
												}
											} else {
												_34$$18 = 1;
											}
											j = _35$$18;
											ZEPHIR_OBS_NVAR(&columnA);
											zephir_array_fetch_long(&columnA, &referencedFields, j, PH_NOISY, "phalcon/Mvc/Model.zep", 5970);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											t = (j + i);
											ZEPHIR_OBS_NVAR(&_37$$19);
											zephir_array_fetch_long(&_37$$19, &intermediateReferencedFields, j, PH_NOISY, "phalcon/Mvc/Model.zep", 5972);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_INIT_NVAR(&_38$$19);
											ZVAL_LONG(&_38$$19, t);
											ZEPHIR_INIT_NVAR(&_39$$19);
											ZEPHIR_CONCAT_SVSVS(&_39$$19, "[", &_37$$19, "] = :APR", &_38$$19, ":");
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_array_append(&loopConditions, &_39$$19, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5972);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_INIT_NVAR(&_40$$19);
											ZVAL_LONG(&_40$$19, t);
											ZEPHIR_INIT_NVAR(&_41$$19);
											ZEPHIR_CONCAT_SV(&_41$$19, "APR", &_40$$19);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_OBS_NVAR(&_42$$19);
											zephir_read_property_zval(&_42$$19, &recordAfter, &columnA, PH_NOISY_CC);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_array_update_zval(&loopPlaceholders, &_41$$19, &_42$$19, PH_COPY | PH_SEPARATE);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
										}
									}
								} else {
									ZEPHIR_INIT_NVAR(&_43$$20);
									ZVAL_LONG(&_43$$20, i);
									ZEPHIR_INIT_NVAR(&_44$$20);
									ZEPHIR_CONCAT_SVSVS(&_44$$20, "[", &intermediateReferencedFields, "] = :APR", &_43$$20, ":");
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_append(&loopConditions, &_44$$20, PH_SEPARATE, "phalcon/Mvc/Model.zep", 5976);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_INIT_NVAR(&_45$$20);
									ZVAL_LONG(&_45$$20, i);
									ZEPHIR_INIT_NVAR(&_46$$20);
									ZEPHIR_CONCAT_SV(&_46$$20, "APR", &_45$$20);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_OBS_NVAR(&_47$$20);
									zephir_read_property_zval(&_47$$20, &recordAfter, &referencedFields, PH_NOISY_CC);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_array_update_zval(&loopPlaceholders, &_46$$20, &_47$$20, PH_COPY | PH_SEPARATE);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
							}
							ZEPHIR_CALL_METHOD_CACHED(&_48$$15, &manager, "load", &_zephir_call_cache[16], &intermediateModelName);
							zephir_check_call_status();
							ZEPHIR_CPY_WRT(&intermediateModel, &_48$$15);
							ZEPHIR_RESOLVE_METHOD_CACHED(&intermediateModel, "findFirst", &_zephir_call_cache[17]);
							zephir_check_call_status();
							ZEPHIR_INIT_NVAR(&_49$$15);
							zephir_create_array(&_49$$15, 2, 0);
							ZEPHIR_INIT_NVAR(&_50$$15);
							zephir_fast_join_str(&_50$$15, SL(" AND "), &loopConditions);
							zephir_array_fast_append(&_49$$15, &_50$$15);
							zephir_array_update_key(&_49$$15, ZEPHIR_INTERNED(_zephir_interned[3], "bind"), &loopPlaceholders, PH_COPY | PH_SEPARATE);
							ZEPHIR_CALL_METHOD_CACHED(&existingIntermediateModel, &intermediateModel, "findFirst", &_zephir_call_cache[17], &_49$$15);
							zephir_check_call_status();
							if (zephir_is_true(&existingIntermediateModel)) {
								ZEPHIR_CPY_WRT(&intermediateModel, &existingIntermediateModel);
							}
							_51$$15 = !zephir_is_true(&existingIntermediateModel);
							if (!(_51$$15)) {
								ZEPHIR_CALL_METHOD_CACHED(&_48$$15, &relation, "getType", &_zephir_call_cache[18]);
								zephir_check_call_status();
								_51$$15 = ZEPHIR_IS_LONG_IDENTICAL(&_48$$15, 3);
							}
							if (_51$$15) {
								if (UNEXPECTED(Z_TYPE_P(&columns) == IS_ARRAY)) {
									_54$$23 = columnCount;
									_53$$23 = 0;
									_52$$23 = 0;
									if (_53$$23 <= _54$$23) {
										while (1) {
											if (_52$$23) {
												_53$$23++;
												if (!(_53$$23 <= _54$$23)) {
													break;
												}
											} else {
												_52$$23 = 1;
											}
											h = _53$$23;
											ZEPHIR_OBS_NVAR(&columnA);
											zephir_array_fetch_long(&columnA, &columns, h, PH_NOISY, "phalcon/Mvc/Model.zep", 6007);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_OBS_NVAR(&columnB);
											zephir_array_fetch_long(&columnB, &intermediateFields, h, PH_NOISY, "phalcon/Mvc/Model.zep", 6008);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_OBS_NVAR(&_55$$24);
											zephir_read_property_zval(&_55$$24, this_ptr, &columnA, PH_NOISY_CC);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_update_property_zval_zval(&intermediateModel, &columnB, &_55$$24);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
										}
									}
								} else {
									ZEPHIR_OBS_NVAR(&_56$$25);
									zephir_read_property_zval(&_56$$25, this_ptr, &columns, PH_NOISY_CC);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_update_property_zval_zval(&intermediateModel, &intermediateFields, &_56$$25);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
								if (UNEXPECTED(Z_TYPE_P(&referencedFields) == IS_ARRAY)) {
									referencedFieldsCount = (zephir_fast_count_int(&referencedFields) - 1);
									_59$$26 = referencedFieldsCount;
									_58$$26 = 0;
									_57$$26 = 0;
									if (_58$$26 <= _59$$26) {
										while (1) {
											if (_57$$26) {
												_58$$26++;
												if (!(_58$$26 <= _59$$26)) {
													break;
												}
											} else {
												_57$$26 = 1;
											}
											h = _58$$26;
											ZEPHIR_OBS_NVAR(&columnA);
											zephir_array_fetch_long(&columnA, &referencedFields, h, PH_NOISY, "phalcon/Mvc/Model.zep", 6017);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_OBS_NVAR(&columnB);
											zephir_array_fetch_long(&columnB, &intermediateReferencedFields, h, PH_NOISY, "phalcon/Mvc/Model.zep", 6018);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_OBS_NVAR(&_60$$27);
											zephir_read_property_zval(&_60$$27, &recordAfter, &columnA, PH_NOISY_CC);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_update_property_zval_zval(&intermediateModel, &columnB, &_60$$27);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
										}
									}
								} else {
									ZEPHIR_OBS_NVAR(&_61$$28);
									zephir_read_property_zval(&_61$$28, &recordAfter, &referencedFields, PH_NOISY_CC);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_update_property_zval_zval(&intermediateModel, &intermediateReferencedFields, &_61$$28);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								}
							}
							ZEPHIR_CALL_METHOD_CACHED(&_62$$15, &intermediateModel, "doSave", &_zephir_call_cache[19], visited);
							zephir_check_call_status();
							if (!(zephir_is_true(&_62$$15))) {
								ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[20], &intermediateModel);
								zephir_check_call_status();
								if (nesting) {
									ZVAL_BOOL(&_63$$29, 1);
								} else {
									ZVAL_BOOL(&_63$$29, 0);
								}
								ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[21], &_63$$29);
								zephir_check_call_status();
								RETURN_MM_BOOL(0);
							}
							if (doSync) {
								ZEPHIR_INIT_NVAR(&keepKey);
								if (UNEXPECTED(Z_TYPE_P(&referencedFields) == IS_ARRAY)) {
									ZVAL_STRING(&keepKey, "");
									ZEPHIR_INIT_NVAR(&_64$$31);
									_65$$31 = zephir_foreach_init(&_64$$31, &referencedFields, 0);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									_67$$31 = zephir_foreach_cursor_at(&_64$$31, _65$$31, 0);
									while (1) {
										_66$$31 = zephir_foreach_next(&_64$$31, &_67$$31, 0, NULL);
										if (!_66$$31) {
											break;
										}
										ZEPHIR_INIT_NVAR(&columnA);
										ZVAL_COPY_DEREF(&columnA, _66$$31);
											ZEPHIR_OBS_NVAR(&_68$$32);
											zephir_read_property_zval(&_68$$32, &recordAfter, &columnA, PH_NOISY_CC);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_INIT_NVAR(&_69$$32);
											ZEPHIR_CONCAT_VS(&_69$$32, &_68$$32, "|");
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_concat_self(&keepKey, &_69$$32);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
									}
									ZEPHIR_INIT_NVAR(&_64$$31);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									ZEPHIR_OBS_NVAR(&_70$$33);
									zephir_read_property_zval(&_70$$33, &recordAfter, &referencedFields, PH_NOISY_CC);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_cast_to_string(&_71$$33, &_70$$33);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_CPY_WRT(&keepKey, &_71$$33);
								}
								zephir_array_update_zval(&keptKeys, &keepKey, &__$true, PH_COPY | PH_SEPARATE);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
					}
					ZEPHIR_INIT_NVAR(&_12$$9);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					_72$$9 = doSync;
					if (_72$$9) {
						ZEPHIR_CALL_METHOD_CACHED(&_11$$9, &relation, "getType", &_zephir_call_cache[22]);
						zephir_check_call_status();
						_72$$9 = ZEPHIR_IS_LONG_IDENTICAL(&_11$$9, 4);
					}
					if (_72$$9) {
						ZEPHIR_CALL_METHOD_CACHED(&_73$$34, &manager, "load", &_zephir_call_cache[23], &intermediateModelName);
						zephir_check_call_status();
						ZEPHIR_CPY_WRT(&intermediateModel, &_73$$34);
						ZEPHIR_RESOLVE_METHOD_CACHED(&intermediateModel, "find", &_zephir_call_cache[24]);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_74$$34);
						zephir_create_array(&_74$$34, 2, 0);
						ZEPHIR_INIT_NVAR(&_75$$34);
						zephir_fast_join_str(&_75$$34, SL(" AND "), &conditions);
						zephir_array_fast_append(&_74$$34, &_75$$34);
						zephir_array_update_key(&_74$$34, ZEPHIR_INTERNED(_zephir_interned[3], "bind"), &placeholders, PH_COPY | PH_SEPARATE);
						ZEPHIR_CALL_METHOD_CACHED(&existingRecords, &intermediateModel, "find", &_zephir_call_cache[24], &_74$$34);
						zephir_check_call_status();
						ZEPHIR_INIT_NVAR(&_75$$34);
						_76$$34 = zephir_foreach_init(&_75$$34, &existingRecords, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_78$$34 = zephir_foreach_cursor_at(&_75$$34, _76$$34, 0);
						while (1) {
							_77$$34 = zephir_foreach_next(&_75$$34, &_78$$34, 0, NULL);
							if (!_77$$34) {
								break;
							}
							ZEPHIR_INIT_NVAR(&existingRecord);
							ZVAL_COPY_DEREF(&existingRecord, _77$$34);
								if (UNEXPECTED(Z_TYPE_P(&intermediateReferencedFields) == IS_ARRAY)) {
									ZVAL_STRING(&keepKey, "");
									ZEPHIR_INIT_NVAR(&_79$$36);
									_80$$36 = zephir_foreach_init(&_79$$36, &intermediateReferencedFields, 0);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									_82$$36 = zephir_foreach_cursor_at(&_79$$36, _80$$36, 0);
									while (1) {
										_81$$36 = zephir_foreach_next(&_79$$36, &_82$$36, 0, NULL);
										if (!_81$$36) {
											break;
										}
										ZEPHIR_INIT_NVAR(&columnB);
										ZVAL_COPY_DEREF(&columnB, _81$$36);
											ZEPHIR_OBS_NVAR(&_83$$37);
											zephir_read_property_zval(&_83$$37, &existingRecord, &columnB, PH_NOISY_CC);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											ZEPHIR_INIT_NVAR(&_84$$37);
											ZEPHIR_CONCAT_VS(&_84$$37, &_83$$37, "|");
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
											zephir_concat_self(&keepKey, &_84$$37);
											if (UNEXPECTED(EG(exception))) {
												ZEPHIR_MM_RESTORE();
												return;
											}
									}
									ZEPHIR_INIT_NVAR(&_79$$36);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
								} else {
									ZEPHIR_OBS_NVAR(&_85$$38);
									zephir_read_property_zval(&_85$$38, &existingRecord, &intermediateReferencedFields, PH_NOISY_CC);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									zephir_cast_to_string(&_86$$38, &_85$$38);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									ZEPHIR_CPY_WRT(&keepKey, &_86$$38);
								}
								_87$$35 = zephir_array_isset_value(&keptKeys, &keepKey);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								_88$$35 = !(_87$$35);
								if (_88$$35) {
									ZEPHIR_CALL_METHOD_CACHED(&_89$$35, &existingRecord, "delete", &_zephir_call_cache[25]);
									zephir_check_call_status();
									_88$$35 = !zephir_is_true(&_89$$35);
								}
								if (_88$$35) {
									ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[26], &existingRecord);
									zephir_check_call_status();
									if (nesting) {
										ZVAL_BOOL(&_90$$39, 1);
									} else {
										ZVAL_BOOL(&_90$$39, 0);
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[27], &_90$$39);
									zephir_check_call_status();
									RETURN_MM_BOOL(0);
								}
						}
						ZEPHIR_INIT_NVAR(&_75$$34);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				} else {
					if (UNEXPECTED(Z_TYPE_P(&columns) == IS_ARRAY)) {
						columnCount = (zephir_fast_count_int(&columns) - 1);
						ZEPHIR_INIT_NVAR(&_91$$41);
						_92$$41 = zephir_foreach_init(&_91$$41, &relatedRecords, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_94$$41 = zephir_foreach_cursor_at(&_91$$41, _92$$41, 0);
						while (1) {
							_93$$41 = zephir_foreach_next(&_91$$41, &_94$$41, 0, NULL);
							if (!_93$$41) {
								break;
							}
							ZEPHIR_INIT_NVAR(&recordAfter);
							ZVAL_COPY_DEREF(&recordAfter, _93$$41);
								_97$$42 = columnCount;
								_96$$42 = 0;
								_95$$42 = 0;
								if (_96$$42 <= _97$$42) {
									while (1) {
										if (_95$$42) {
											_96$$42++;
											if (!(_96$$42 <= _97$$42)) {
												break;
											}
										} else {
											_95$$42 = 1;
										}
										i = _96$$42;
										ZEPHIR_OBS_NVAR(&columnA);
										zephir_array_fetch_long(&columnA, &columns, i, PH_NOISY, "phalcon/Mvc/Model.zep", 6101);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										ZEPHIR_OBS_NVAR(&columnB);
										zephir_array_fetch_long(&columnB, &referencedFields, i, PH_NOISY, "phalcon/Mvc/Model.zep", 6102);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										ZEPHIR_OBS_NVAR(&_98$$43);
										zephir_read_property_zval(&_98$$43, this_ptr, &columnA, PH_NOISY_CC);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
										zephir_update_property_zval_zval(&recordAfter, &columnB, &_98$$43);
										if (UNEXPECTED(EG(exception))) {
											ZEPHIR_MM_RESTORE();
											return;
										}
									}
								}
								ZEPHIR_CALL_METHOD_CACHED(&_99$$42, &recordAfter, "doSave", &_zephir_call_cache[28], visited);
								zephir_check_call_status();
								if (!(zephir_is_true(&_99$$42))) {
									ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[29], &recordAfter);
									zephir_check_call_status();
									if (nesting) {
										ZVAL_BOOL(&_100$$44, 1);
									} else {
										ZVAL_BOOL(&_100$$44, 0);
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[30], &_100$$44);
									zephir_check_call_status();
									RETURN_MM_BOOL(0);
								}
						}
						ZEPHIR_INIT_NVAR(&_91$$41);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					} else {
						ZEPHIR_INIT_NVAR(&_101$$45);
						_102$$45 = zephir_foreach_init(&_101$$45, &relatedRecords, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						_104$$45 = zephir_foreach_cursor_at(&_101$$45, _102$$45, 0);
						while (1) {
							_103$$45 = zephir_foreach_next(&_101$$45, &_104$$45, 0, NULL);
							if (!_103$$45) {
								break;
							}
							ZEPHIR_INIT_NVAR(&recordAfter);
							ZVAL_COPY_DEREF(&recordAfter, _103$$45);
								ZEPHIR_OBS_NVAR(&_105$$46);
								zephir_read_property_zval(&_105$$46, this_ptr, &columns, PH_NOISY_CC);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_update_property_zval_zval(&recordAfter, &referencedFields, &_105$$46);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_CALL_METHOD_CACHED(&_106$$46, &recordAfter, "doSave", &_zephir_call_cache[31], visited);
								zephir_check_call_status();
								if (!(zephir_is_true(&_106$$46))) {
									ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[32], &recordAfter);
									zephir_check_call_status();
									if (nesting) {
										ZVAL_BOOL(&_107$$47, 1);
									} else {
										ZVAL_BOOL(&_107$$47, 0);
									}
									ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[33], &_107$$47);
									zephir_check_call_status();
									RETURN_MM_BOOL(0);
								}
						}
						ZEPHIR_INIT_NVAR(&_101$$45);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
			} else {
				if (UNEXPECTED(Z_TYPE_P(&record) != IS_ARRAY)) {
					ZEPHIR_INIT_NVAR(&_108$$49);
					object_init_ex(&_108$$49, phalcon_mvc_model_exceptions_relationnotdefined_ce);
					zephir_constructor_start(&_108$$49);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_108$$49, "__construct", &_zephir_call_cache[34], &className, &name);
					zephir_check_call_status();
					zephir_constructor_finish(&_108$$49);
					zephir_throw_exception_debug(&_108$$49, "phalcon/Mvc/Model.zep", 6155);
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
	if (nesting) {
		ZVAL_BOOL(&_109, 1);
	} else {
		ZVAL_BOOL(&_109, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "commit", &_zephir_call_cache[35], &_109);
	zephir_check_call_status();
	RETURN_MM_BOOL(1);
}

/**
 * Executes internal hooks before save a record
 *
 * @return bool
 */
PHP_METHOD(Phalcon_Mvc_Model, preSave)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[46];
	zval _31$$32;
	zephir_foreach_cursor _12$$11;
	HashPosition _10$$11;
	zval eventName;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool exists, error = 0, isNull = 0, _13$$17, _18$$16, _19$$21, _20$$23, _21$$24, _22$$27, _23$$27, _24$$27, _25$$27, _27$$33, _28$$33;
	zval *metaData, metaData_sub, *exists_param = NULL, *identityField, identityField_sub, __$true, __$false, notNull, columnMap, dataTypeNumeric, automaticAttributes, defaultValues, field, attributeField, value, emptyStringValues, _0, _1, _5, _7, _37, _41, _2$$3, _3$$3, _4$$3, _6$$8, _8$$11, _9$$11, *_11$$11, _14$$18, _15$$18, _16$$19, _17$$19, _26$$27, _29$$32, _30$$32, _32$$32, _33$$32, _34$$36, _35$$36, _36$$37, _38$$38, _39$$38, _40$$39, _42$$40, _43$$40, _44$$40, _45$$40, _46$$40, _47$$40;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&metaData_sub);
	ZVAL_UNDEF(&identityField_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_BOOL(&__$false, 0);
	ZVAL_UNDEF(&notNull);
	ZVAL_UNDEF(&columnMap);
	ZVAL_UNDEF(&dataTypeNumeric);
	ZVAL_UNDEF(&automaticAttributes);
	ZVAL_UNDEF(&defaultValues);
	ZVAL_UNDEF(&field);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&emptyStringValues);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_37);
	ZVAL_UNDEF(&_41);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_6$$8);
	ZVAL_UNDEF(&_8$$11);
	ZVAL_UNDEF(&_9$$11);
	ZVAL_UNDEF(&_14$$18);
	ZVAL_UNDEF(&_15$$18);
	ZVAL_UNDEF(&_16$$19);
	ZVAL_UNDEF(&_17$$19);
	ZVAL_UNDEF(&_26$$27);
	ZVAL_UNDEF(&_29$$32);
	ZVAL_UNDEF(&_30$$32);
	ZVAL_UNDEF(&_32$$32);
	ZVAL_UNDEF(&_33$$32);
	ZVAL_UNDEF(&_34$$36);
	ZVAL_UNDEF(&_35$$36);
	ZVAL_UNDEF(&_36$$37);
	ZVAL_UNDEF(&_38$$38);
	ZVAL_UNDEF(&_39$$38);
	ZVAL_UNDEF(&_40$$39);
	ZVAL_UNDEF(&_42$$40);
	ZVAL_UNDEF(&_43$$40);
	ZVAL_UNDEF(&_44$$40);
	ZVAL_UNDEF(&_45$$40);
	ZVAL_UNDEF(&_46$$40);
	ZVAL_UNDEF(&_47$$40);
	ZVAL_UNDEF(&eventName);
	ZVAL_UNDEF(&_31$$32);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[28];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(metaData, phalcon_mvc_model_metadatainterface_ce)
		Z_PARAM_BOOL(exists)
		Z_PARAM_ZVAL(identityField)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 46, __func__);
	zephir_fetch_params(1, 3, 0, &metaData, &exists_param, &identityField);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "orm.events");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_0, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		ZEPHIR_INIT_VAR(&_3$$3);
		ZVAL_STRING(&_3$$3, "beforeValidation");
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "fireEventCancel", &_zephir_call_cache[1], &_3$$3);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_2$$3)) {
			RETURN_MM_BOOL(0);
		}
		if (exists) {
			ZEPHIR_INIT_VAR(&eventName);
			ZVAL_STRING(&eventName, "beforeValidationOnUpdate");
		} else {
			ZEPHIR_INIT_NVAR(&eventName);
			ZVAL_STRING(&eventName, "beforeValidationOnCreate");
		}
		ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "fireEventCancel", &_zephir_call_cache[2], &eventName);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_4$$3)) {
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "orm.virtual_foreign_keys");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_5, phalcon_support_settings_ce, "get", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_5)) {
		ZEPHIR_CALL_METHOD_CACHED(&_6$$8, this_ptr, "checkForeignKeysRestrict", &_zephir_call_cache[4]);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_6$$8)) {
			RETURN_MM_BOOL(0);
		}
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "orm.not_null_validations");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_7, phalcon_support_settings_ce, "get", &_zephir_call_cache[5], &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_7)) {
		ZEPHIR_CALL_METHOD_CACHED(&notNull, metaData, "getNotNullAttributes", &_zephir_call_cache[6], this_ptr);
		zephir_check_call_status();
		if (Z_TYPE_P(&notNull) == IS_ARRAY) {
			ZEPHIR_CALL_METHOD_CACHED(&dataTypeNumeric, metaData, "getDataTypesNumeric", &_zephir_call_cache[7], this_ptr);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_9$$11);
			ZVAL_STRING(&_9$$11, "orm.column_renaming");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_8$$11, phalcon_support_settings_ce, "get", &_zephir_call_cache[8], &_9$$11);
			zephir_check_call_status();
			if (zephir_is_true(&_8$$11)) {
				ZEPHIR_CALL_METHOD_CACHED(&columnMap, metaData, "getColumnMap", &_zephir_call_cache[9], this_ptr);
				zephir_check_call_status();
			} else {
				ZEPHIR_INIT_NVAR(&columnMap);
				ZVAL_NULL(&columnMap);
			}
			if (exists) {
				ZEPHIR_CALL_METHOD_CACHED(&automaticAttributes, metaData, "getAutomaticUpdateAttributes", &_zephir_call_cache[10], this_ptr);
				zephir_check_call_status();
			} else {
				ZEPHIR_CALL_METHOD_CACHED(&automaticAttributes, metaData, "getAutomaticCreateAttributes", &_zephir_call_cache[11], this_ptr);
				zephir_check_call_status();
			}
			ZEPHIR_CALL_METHOD_CACHED(&defaultValues, metaData, "getDefaultValues", &_zephir_call_cache[12], this_ptr);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&emptyStringValues, metaData, "getEmptyStringAttributes", &_zephir_call_cache[13], this_ptr);
			zephir_check_call_status();
			error = 0;
			ZEPHIR_INIT_NVAR(&_9$$11);
			_10$$11 = zephir_foreach_init(&_9$$11, &notNull, 0);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_12$$11 = zephir_foreach_cursor_at(&_9$$11, _10$$11, 0);
			while (1) {
				_11$$11 = zephir_foreach_next(&_9$$11, &_12$$11, 0, NULL);
				if (!_11$$11) {
					break;
				}
				ZEPHIR_INIT_NVAR(&field);
				ZVAL_COPY_DEREF(&field, _11$$11);
					if (Z_TYPE_P(&columnMap) == IS_ARRAY) {
						ZEPHIR_OBS_NVAR(&attributeField);
						_13$$17 = zephir_array_isset_fetch(&attributeField, &columnMap, &field, 0);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (UNEXPECTED(!(_13$$17))) {
							ZEPHIR_INIT_NVAR(&_15$$18);
							ZVAL_STRING(&_15$$18, "orm.ignore_unknown_columns");
							ZEPHIR_CALL_CE_STATIC_CACHED(&_14$$18, phalcon_support_settings_ce, "get", &_zephir_call_cache[14], &_15$$18);
							zephir_check_call_status();
							if (UNEXPECTED(!zephir_is_true(&_14$$18))) {
								ZEPHIR_INIT_NVAR(&_16$$19);
								object_init_ex(&_16$$19, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
								zephir_constructor_start(&_16$$19);
								ZEPHIR_INIT_NVAR(&_17$$19);
								zephir_get_class(&_17$$19, this_ptr, 0);
								ZEPHIR_CALL_METHOD_CACHED(NULL, &_16$$19, "__construct", &_zephir_call_cache[15], &field, &_17$$19);
								zephir_check_call_status();
								zephir_constructor_finish(&_16$$19);
								zephir_throw_exception_debug(&_16$$19, "phalcon/Mvc/Model.zep", 6255);
								ZEPHIR_MM_RESTORE();
								return;
							}
						}
					} else {
						ZEPHIR_CPY_WRT(&attributeField, &field);
					}
					_18$$16 = zephir_array_key_exists(&automaticAttributes, &attributeField);
					if (UNEXPECTED(EG(exception))) {
						ZEPHIR_MM_RESTORE();
						return;
					}
					if (!(_18$$16)) {
						isNull = 0;
						ZEPHIR_OBS_NVAR(&value);
						_19$$21 = zephir_fetch_property_zval(&value, this_ptr, &attributeField, PH_SILENT_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						if (_19$$21) {
							if (Z_TYPE_P(&value) != IS_OBJECT) {
								_20$$23 = zephir_array_isset_value(&dataTypeNumeric, &field);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (!(_20$$23)) {
									_21$$24 = zephir_array_isset_value(&emptyStringValues, &field);
									if (UNEXPECTED(EG(exception))) {
										ZEPHIR_MM_RESTORE();
										return;
									}
									if (_21$$24) {
										if (Z_TYPE_P(&value) == IS_NULL) {
											isNull = 1;
										}
									} else {
										_22$$27 = Z_TYPE_P(&value) == IS_NULL;
										if (!(_22$$27)) {
											_23$$27 = ZEPHIR_IS_STRING_IDENTICAL(&value, "");
											if (_23$$27) {
												_24$$27 = zephir_array_isset_value(&defaultValues, &field);
												if (UNEXPECTED(EG(exception))) {
													ZEPHIR_MM_RESTORE();
													return;
												}
												_25$$27 = !(_24$$27);
												if (!(_25$$27)) {
													ZEPHIR_OBS_NVAR(&_26$$27);
													zephir_array_fetch(&_26$$27, &defaultValues, &field, PH_NOISY, "phalcon/Mvc/Model.zep", 6285);
													if (UNEXPECTED(EG(exception))) {
														ZEPHIR_MM_RESTORE();
														return;
													}
													_25$$27 = !ZEPHIR_IS_IDENTICAL(&value, &_26$$27);
												}
												_23$$27 = _25$$27;
											}
											_22$$27 = _23$$27;
										}
										if (_22$$27) {
											isNull = 1;
										}
									}
								} else {
									if (!(zephir_is_numeric(&value))) {
										isNull = 1;
									}
								}
							}
						} else {
							isNull = 1;
						}
						if (isNull) {
							if (!(exists)) {
								_27$$33 = ZEPHIR_IS_EQUAL(&field, identityField);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (_27$$33) {
									continue;
								}
								_28$$33 = zephir_array_isset_value(&defaultValues, &field);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								if (_28$$33) {
									continue;
								}
							}
							ZEPHIR_INIT_NVAR(&_29$$32);
							object_init_ex(&_29$$32, phalcon_messages_message_ce);
							zephir_constructor_start(&_29$$32);
							ZEPHIR_INIT_NVAR(&_30$$32);
							ZEPHIR_CONCAT_VS(&_30$$32, &attributeField, " is required");
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							ZEPHIR_INIT_NVAR(&_31$$32);
							zephir_create_array(&_31$$32, 1, 0);
							ZEPHIR_INIT_NVAR(&_32$$32);
							zephir_get_class(&_32$$32, this_ptr, 0);
							zephir_array_update_key(&_31$$32, ZEPHIR_INTERNED(_zephir_interned[0], "model"), &_32$$32, PH_COPY | PH_SEPARATE);
							ZEPHIR_INIT_NVAR(&_32$$32);
							ZVAL_STRING(&_32$$32, "PresenceOf");
							ZVAL_LONG(&_33$$32, 0);
							ZEPHIR_CALL_METHOD_CACHED(NULL, &_29$$32, "__construct", &_zephir_call_cache[16], &_30$$32, &attributeField, &_32$$32, &_33$$32, &_31$$32);
							zephir_check_call_status();
							zephir_constructor_finish(&_29$$32);
							zephir_update_property_array_append_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "errorMessages"), 1025, &_29$$32);
							if (UNEXPECTED(EG(exception))) {
								ZEPHIR_MM_RESTORE();
								return;
							}
							error = 1;
						}
					}
			}
			ZEPHIR_INIT_NVAR(&_9$$11);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (error) {
				ZEPHIR_INIT_VAR(&_35$$36);
				ZVAL_STRING(&_35$$36, "orm.events");
				ZEPHIR_CALL_CE_STATIC_CACHED(&_34$$36, phalcon_support_settings_ce, "get", &_zephir_call_cache[17], &_35$$36);
				zephir_check_call_status();
				if (zephir_is_true(&_34$$36)) {
					ZEPHIR_INIT_VAR(&_36$$37);
					ZVAL_STRING(&_36$$37, "onValidationFails");
					ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[18], &_36$$37);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "cancelOperation", &_zephir_call_cache[19]);
					zephir_check_call_status();
				}
				RETURN_MM_BOOL(0);
			}
		}
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "validation");
	ZEPHIR_CALL_METHOD_CACHED(&_37, this_ptr, "fireEventCancel", &_zephir_call_cache[20], &_1);
	zephir_check_call_status();
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_37)) {
		ZEPHIR_INIT_VAR(&_39$$38);
		ZVAL_STRING(&_39$$38, "orm.events");
		ZEPHIR_CALL_CE_STATIC_CACHED(&_38$$38, phalcon_support_settings_ce, "get", &_zephir_call_cache[21], &_39$$38);
		zephir_check_call_status();
		if (zephir_is_true(&_38$$38)) {
			ZEPHIR_INIT_VAR(&_40$$39);
			ZVAL_STRING(&_40$$39, "onValidationFails");
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "fireEvent", &_zephir_call_cache[22], &_40$$39);
			zephir_check_call_status();
		}
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "orm.events");
	ZEPHIR_CALL_CE_STATIC_CACHED(&_41, phalcon_support_settings_ce, "get", &_zephir_call_cache[23], &_1);
	zephir_check_call_status();
	if (zephir_is_true(&_41)) {
		if (exists) {
			ZEPHIR_INIT_NVAR(&eventName);
			ZVAL_STRING(&eventName, "afterValidationOnUpdate");
		} else {
			ZEPHIR_INIT_NVAR(&eventName);
			ZVAL_STRING(&eventName, "afterValidationOnCreate");
		}
		ZEPHIR_CALL_METHOD_CACHED(&_42$$40, this_ptr, "fireEventCancel", &_zephir_call_cache[24], &eventName);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_42$$40)) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_INIT_VAR(&_44$$40);
		ZVAL_STRING(&_44$$40, "afterValidation");
		ZEPHIR_CALL_METHOD_CACHED(&_43$$40, this_ptr, "fireEventCancel", &_zephir_call_cache[25], &_44$$40);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_43$$40)) {
			RETURN_MM_BOOL(0);
		}
		ZEPHIR_INIT_NVAR(&_44$$40);
		ZVAL_STRING(&_44$$40, "beforeSave");
		ZEPHIR_CALL_METHOD_CACHED(&_45$$40, this_ptr, "fireEventCancel", &_zephir_call_cache[26], &_44$$40);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_45$$40)) {
			RETURN_MM_BOOL(0);
		}
		if (0) {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, &__$true);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, &__$false);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		if (exists) {
			ZEPHIR_INIT_NVAR(&eventName);
			ZVAL_STRING(&eventName, "beforeUpdate");
		} else {
			ZEPHIR_INIT_NVAR(&eventName);
			ZVAL_STRING(&eventName, "beforeCreate");
		}
		ZEPHIR_CALL_METHOD_CACHED(&_46$$40, this_ptr, "fireEventCancel", &_zephir_call_cache[27], &eventName);
		zephir_check_call_status();
		if (ZEPHIR_IS_FALSE_IDENTICAL(&_46$$40)) {
			RETURN_MM_BOOL(0);
		}
		zephir_read_property_cached(&_47$$40, this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "skipped"), 1028, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (ZEPHIR_IS_TRUE_IDENTICAL(&_47$$40)) {
			RETURN_MM_BOOL(1);
		}
	}
	RETURN_MM_BOOL(1);
}

/**
 * Saves related records that must be stored prior to save the master record
 *
 * @param ModelInterface[] related
 * @param CollectionInterface visited
 * @return bool
 *
 * @phpstan-param CollectionInterface<mixed> $visited
 */
PHP_METHOD(Phalcon_Mvc_Model, preSaveRelatedRecords)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[24];
	zephir_foreach_cursor _6;
	HashPosition _3;
	zend_bool nesting = 0, _12$$8;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS, columnCount = 0, i = 0, _13$$8, _14$$8;
	zval *connection, connection_sub, *related, related_sub, *visited, visited_sub, className, manager, type, relation, columns, referencedFields, name, record, columnA, columnB, _0, _1, _2, *_4, _5, _7$$3, _8$$6, _9$$6, _10$$5, _11$$7, _15$$9, _16$$10;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&connection_sub);
	ZVAL_UNDEF(&related_sub);
	ZVAL_UNDEF(&visited_sub);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&manager);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&relation);
	ZVAL_UNDEF(&columns);
	ZVAL_UNDEF(&referencedFields);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&record);
	ZVAL_UNDEF(&columnA);
	ZVAL_UNDEF(&columnB);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_10$$5);
	ZVAL_UNDEF(&_11$$7);
	ZVAL_UNDEF(&_15$$9);
	ZVAL_UNDEF(&_16$$10);
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(connection, phalcon_db_adapter_adapterinterface_ce)
		Z_PARAM_ZVAL(related)
		Z_PARAM_OBJECT_OF_CLASS(visited, phalcon_support_collection_collectioninterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 24, __func__);
	zephir_fetch_params(1, 3, 0, &connection, &related, &visited);
	nesting = 0;
	if (nesting) {
		ZVAL_BOOL(&_0, 1);
	} else {
		ZVAL_BOOL(&_0, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "begin", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, this_ptr, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getModelsManager", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&manager, &_1);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, related, 0);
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
		ZEPHIR_INIT_NVAR(&record);
		ZVAL_COPY_DEREF(&record, _4);
		ZEPHIR_INIT_NVAR(&name);
		ZVAL_COPY_VALUE(&name, &_5);
			ZEPHIR_CALL_METHOD_CACHED(&_7$$3, &manager, "getRelationByAlias", &_zephir_call_cache[2], &className, &name);
			zephir_check_call_status();
			ZEPHIR_CPY_WRT(&relation, &_7$$3);
			if (Z_TYPE_P(&relation) == IS_OBJECT) {
				ZEPHIR_CALL_METHOD_CACHED(&type, &relation, "getType", &_zephir_call_cache[3]);
				zephir_check_call_status();
				if (ZEPHIR_IS_LONG(&type, 0)) {
					if (UNEXPECTED(Z_TYPE_P(&record) != IS_OBJECT)) {
						ZEPHIR_INIT_NVAR(&_8$$6);
						object_init_ex(&_8$$6, phalcon_mvc_model_exceptions_belongstorequiresobject_ce);
						zephir_constructor_start(&_8$$6);
						ZEPHIR_INIT_NVAR(&_9$$6);
						zephir_get_class(&_9$$6, this_ptr, 0);
						ZEPHIR_CALL_METHOD_CACHED(NULL, &_8$$6, "__construct", &_zephir_call_cache[4], &_9$$6, &name);
						zephir_check_call_status();
						zephir_constructor_finish(&_8$$6);
						zephir_throw_exception_debug(&_8$$6, "phalcon/Mvc/Model.zep", 6458);
						ZEPHIR_MM_RESTORE();
						return;
					}
					ZEPHIR_CALL_METHOD_CACHED(&_10$$5, &record, "doSave", &_zephir_call_cache[5], visited);
					zephir_check_call_status();
					if (!(zephir_is_true(&_10$$5))) {
						ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessagesFrom", &_zephir_call_cache[6], &record);
						zephir_check_call_status();
						if (nesting) {
							ZVAL_BOOL(&_11$$7, 1);
						} else {
							ZVAL_BOOL(&_11$$7, 0);
						}
						ZEPHIR_CALL_METHOD_CACHED(NULL, connection, "rollback", &_zephir_call_cache[7], &_11$$7);
						zephir_check_call_status();
						RETURN_MM_BOOL(0);
					}
					ZEPHIR_CALL_METHOD_CACHED(&columns, &relation, "getFields", &_zephir_call_cache[8]);
					zephir_check_call_status();
					ZEPHIR_CALL_METHOD_CACHED(&referencedFields, &relation, "getReferencedFields", &_zephir_call_cache[9]);
					zephir_check_call_status();
					if (UNEXPECTED(Z_TYPE_P(&columns) == IS_ARRAY)) {
						columnCount = (zephir_fast_count_int(&columns) - 1);
						_14$$8 = columnCount;
						_13$$8 = 0;
						_12$$8 = 0;
						if (_13$$8 <= _14$$8) {
							while (1) {
								if (_12$$8) {
									_13$$8++;
									if (!(_13$$8 <= _14$$8)) {
										break;
									}
								} else {
									_12$$8 = 1;
								}
								i = _13$$8;
								ZEPHIR_OBS_NVAR(&columnA);
								zephir_array_fetch_long(&columnA, &columns, i, PH_NOISY, "phalcon/Mvc/Model.zep", 6490);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_OBS_NVAR(&columnB);
								zephir_array_fetch_long(&columnB, &referencedFields, i, PH_NOISY, "phalcon/Mvc/Model.zep", 6491);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								ZEPHIR_OBS_NVAR(&_15$$9);
								zephir_read_property_zval(&_15$$9, &record, &columnB, PH_NOISY_CC);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
								zephir_update_property_zval_zval(this_ptr, &columnA, &_15$$9);
								if (UNEXPECTED(EG(exception))) {
									ZEPHIR_MM_RESTORE();
									return;
								}
							}
						}
					} else {
						ZEPHIR_OBS_NVAR(&_16$$10);
						zephir_read_property_zval(&_16$$10, &record, &referencedFields, PH_NOISY_CC);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
						zephir_update_property_zval_zval(this_ptr, &columns, &_16$$10);
						if (UNEXPECTED(EG(exception))) {
							ZEPHIR_MM_RESTORE();
							return;
						}
					}
				}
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
 * Sets schema name where the mapped table is located
 */
PHP_METHOD(Phalcon_Mvc_Model, setSchema)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval schema_zv, _0;
	zend_string *schema = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&schema_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(schema)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&schema_zv);
	ZVAL_STR_COPY(&schema_zv, schema);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setModelSchema", &_zephir_call_cache[0], this_ptr, &schema_zv);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Sets the table name to which model should be mapped
 */
PHP_METHOD(Phalcon_Mvc_Model, setSource)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval source_zv, _0;
	zend_string *source = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&source_zv);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(source)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_memory_observe(&source_zv);
	ZVAL_STR_COPY(&source_zv, source);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "setModelSource", &_zephir_call_cache[0], this_ptr, &source_zv);
	zephir_check_call_status();
	RETURN_THIS();
}

/**
 * Sets a list of attributes that must be skipped from the
 * generated INSERT/UPDATE statement
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->skipAttributes(
 *             [
 *                 "price",
 *             ]
 *         );
 *     }
 * }
 *```
 *
 * @phpstan-param mvc_model_attributes $attributes
 */
PHP_METHOD(Phalcon_Mvc_Model, skipAttributes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *attributes_param = NULL;
	zval attributes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);
	zephir_fetch_params(1, 1, 0, &attributes_param);
	zephir_get_arrval(&attributes, attributes_param);
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "skipAttributesOnCreate", &_zephir_call_cache[0], &attributes);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "skipAttributesOnUpdate", &_zephir_call_cache[1], &attributes);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets a list of attributes that must be skipped from the
 * generated INSERT statement
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->skipAttributesOnCreate(
 *             [
 *                 "created_at",
 *             ]
 *         );
 *     }
 * }
 *```
 *
 * @phpstan-param mvc_model_attributes $attributes
 */
PHP_METHOD(Phalcon_Mvc_Model, skipAttributesOnCreate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *attributes_param = NULL, __$null, attribute, _0, *_2, _4;
	zval attributes, keysAttributes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&keysAttributes);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &attributes_param);
	zephir_get_arrval(&attributes, attributes_param);
	ZEPHIR_INIT_VAR(&keysAttributes);
	array_init(&keysAttributes);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &attributes, 0);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _2);
			zephir_array_update_zval(&keysAttributes, &attribute, &__$null, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "setAutomaticCreateAttributes", &_zephir_call_cache[1], this_ptr, &keysAttributes);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets a list of attributes that must be skipped from the
 * generated UPDATE statement
 *
 *```php
 * class Invoices extends \Phalcon\Mvc\Model
 * {
 *     public function initialize()
 *     {
 *         $this->skipAttributesOnUpdate(
 *             [
 *                 "modified_in",
 *             ]
 *         );
 *     }
 * }
 *```
 *
 * @phpstan-param mvc_model_attributes $attributes
 */
PHP_METHOD(Phalcon_Mvc_Model, skipAttributesOnUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *attributes_param = NULL, __$null, attribute, _0, *_2, _4;
	zval attributes, keysAttributes;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&keysAttributes);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&attribute);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	zephir_fetch_params(1, 1, 0, &attributes_param);
	zephir_get_arrval(&attributes, attributes_param);
	ZEPHIR_INIT_VAR(&keysAttributes);
	array_init(&keysAttributes);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &attributes, 0);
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
		ZEPHIR_INIT_NVAR(&attribute);
		ZVAL_COPY_DEREF(&attribute, _2);
			zephir_array_update_zval(&keysAttributes, &attribute, &__$null, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "getModelsMetaData", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_4, "setAutomaticUpdateAttributes", &_zephir_call_cache[1], this_ptr, &keysAttributes);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Sets if a model must use dynamic update instead of the all-field update
 *
 *```php
 * use Phalcon\Mvc\Model;
 *
 * class Invoices extends Model
 * {
 *     public function initialize()
 *     {
 *         $this->useDynamicUpdate(true);
 *     }
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, useDynamicUpdate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *dynamicUpdate_param = NULL, _0, _1;
	zend_bool dynamicUpdate;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_BOOL(dynamicUpdate)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &dynamicUpdate_param);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "modelsManager"), 1020, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (dynamicUpdate) {
		ZVAL_BOOL(&_1, 1);
	} else {
		ZVAL_BOOL(&_1, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "useDynamicUpdate", &_zephir_call_cache[0], this_ptr, &_1);
	zephir_check_call_status();
	ZEPHIR_MM_RESTORE();
}

/**
 * Executes validators on every validation call
 *
 *```php
 * use Phalcon\Mvc\Model;
 * use Phalcon\Filter\Validation;
 * use Phalcon\Filter\Validation\Validator\ExclusionIn;
 *
 * class Subscriptors extends Model
 * {
 *     public function validation()
 *     {
 *         $validator = new Validation();
 *
 *         $validator->add(
 *             "status",
 *             new ExclusionIn(
 *                 [
 *                     "domain" => [
 *                         "A",
 *                         "I",
 *                     ],
 *                 ]
 *             )
 *         );
 *
 *         return $this->validate($validator);
 *     }
 * }
 *```
 */
PHP_METHOD(Phalcon_Mvc_Model, validate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validator, validator_sub, messages, message, _0, _1, *_3, _5$$4, _6$$4, _7$$4, _8$$4, _9$$4, _10$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&validator_sub);
	ZVAL_UNDEF(&messages);
	ZVAL_UNDEF(&message);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_5$$4);
	ZVAL_UNDEF(&_6$$4);
	ZVAL_UNDEF(&_7$$4);
	ZVAL_UNDEF(&_8$$4);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(validator, phalcon_filter_validation_validationinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 1, 0, &validator);
	ZVAL_NULL(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&messages, validator, "validate", &_zephir_call_cache[0], &_0, this_ptr);
	zephir_check_call_status();
	if (((Z_TYPE_P(&messages) == IS_TRUE || Z_TYPE_P(&messages) == IS_FALSE) == 1)) {
		RETURN_CCTOR(&messages);
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &messages, ZEPHIR_FOREACH_TRAVERSABLE);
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
		ZEPHIR_INIT_NVAR(&message);
		ZVAL_COPY_DEREF(&message, _3);
			ZEPHIR_RESOLVE_METHOD_CACHED(this_ptr, "appendMessage", &_zephir_call_cache[1]);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_5$$4);
			object_init_ex(&_5$$4, phalcon_messages_message_ce);
			zephir_constructor_start(&_5$$4);
			ZEPHIR_CALL_METHOD_CACHED(&_6$$4, &message, "getMessage", &_zephir_call_cache[2]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_7$$4, &message, "getField", &_zephir_call_cache[3]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_8$$4, &message, "getType", &_zephir_call_cache[4]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_9$$4, &message, "getCode", &_zephir_call_cache[5]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(&_10$$4, &message, "getMetaData", &_zephir_call_cache[6]);
			zephir_check_call_status();
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_5$$4, "__construct", &_zephir_call_cache[7], &_6$$4, &_7$$4, &_8$$4, &_9$$4, &_10$$4);
			zephir_check_call_status();
			zephir_constructor_finish(&_5$$4);
			ZEPHIR_CALL_METHOD_CACHED(NULL, this_ptr, "appendMessage", &_zephir_call_cache[1], &_5$$4);
			zephir_check_call_status();
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM_BOOL(!(zephir_fast_count_int(&messages)));
}

/**
 * Returns the attribute name and the bind type of a column to update.
 * Returns null when the column is an automatic attribute.
 */
PHP_METHOD(Phalcon_Mvc_Model, getUpdateColumn)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zend_bool _5, _6, _0$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval automaticAttributes, bindDataTypes;
	zval field_zv, *columnMap, columnMap_sub, *automaticAttributes_param = NULL, *bindDataTypes_param = NULL, attributeField, bindType, _1$$4, _2$$4, _3$$5, _4$$5, _7$$8, _8$$8;
	zend_string *field = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&field_zv);
	ZVAL_UNDEF(&columnMap_sub);
	ZVAL_UNDEF(&attributeField);
	ZVAL_UNDEF(&bindType);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_4$$5);
	ZVAL_UNDEF(&_7$$8);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&automaticAttributes);
	ZVAL_UNDEF(&bindDataTypes);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(field)
		Z_PARAM_ZVAL(columnMap)
		ZEPHIR_Z_PARAM_ARRAY(automaticAttributes, automaticAttributes_param)
		ZEPHIR_Z_PARAM_ARRAY(bindDataTypes, bindDataTypes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	columnMap = ZEND_CALL_ARG(execute_data, 2);
	automaticAttributes_param = ZEND_CALL_ARG(execute_data, 3);
	bindDataTypes_param = ZEND_CALL_ARG(execute_data, 4);
	zephir_memory_observe(&field_zv);
	ZVAL_STR_COPY(&field_zv, field);
	zephir_get_arrval(&automaticAttributes, automaticAttributes_param);
	zephir_get_arrval(&bindDataTypes, bindDataTypes_param);
	if (Z_TYPE_P(columnMap) == IS_ARRAY) {
		zephir_memory_observe(&attributeField);
		_0$$3 = zephir_array_isset_fetch(&attributeField, columnMap, &field_zv, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (UNEXPECTED(!(_0$$3))) {
			ZEPHIR_INIT_VAR(&_2$$4);
			ZVAL_STRING(&_2$$4, "orm.ignore_unknown_columns");
			ZEPHIR_CALL_CE_STATIC_CACHED(&_1$$4, phalcon_support_settings_ce, "get", &_zephir_call_cache[0], &_2$$4);
			zephir_check_call_status();
			if (UNEXPECTED(!zephir_is_true(&_1$$4))) {
				ZEPHIR_INIT_VAR(&_3$$5);
				object_init_ex(&_3$$5, phalcon_mvc_model_exceptions_columnnotintablemap_ce);
				zephir_constructor_start(&_3$$5);
				ZEPHIR_INIT_VAR(&_4$$5);
				zephir_get_class(&_4$$5, this_ptr, 0);
				ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[1], &field_zv, &_4$$5);
				zephir_check_call_status();
				zephir_constructor_finish(&_3$$5);
				zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model.zep", 6723);
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	} else {
		ZEPHIR_CPY_WRT(&attributeField, &field_zv);
	}
	_5 = zephir_array_key_exists(&automaticAttributes, &attributeField);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_5) {
		RETURN_MM_NULL();
	}
	zephir_memory_observe(&bindType);
	_6 = zephir_array_isset_fetch(&bindType, &bindDataTypes, &field_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (UNEXPECTED(!(_6))) {
		ZEPHIR_INIT_VAR(&_7$$8);
		object_init_ex(&_7$$8, phalcon_mvc_model_exceptions_bindtypenotdefined_ce);
		zephir_constructor_start(&_7$$8);
		ZEPHIR_INIT_VAR(&_8$$8);
		zephir_get_class(&_8$$8, this_ptr, 0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$8, "__construct", &_zephir_call_cache[2], &field_zv, &_8$$8);
		zephir_check_call_status();
		zephir_constructor_finish(&_7$$8);
		zephir_throw_exception_debug(&_7$$8, "phalcon/Mvc/Model.zep", 6738);
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &attributeField);
	zephir_array_fast_append(return_value, &bindType);
	RETURN_MM();
}

