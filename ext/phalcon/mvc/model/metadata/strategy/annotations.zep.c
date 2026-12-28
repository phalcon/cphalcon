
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
#include "kernel/exception.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/operators.h"
#include "kernel/iterator.h"
#include "kernel/array.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * @phpstan-import-type mvc_metadata_index from MvcTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Mvc_Model_MetaData_Strategy_Annotations)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Mvc\\Model\\MetaData\\Strategy, Annotations, phalcon, mvc_model_metadata_strategy_annotations, phalcon_mvc_model_metadata_strategy_annotations_method_entry, 0);

	zend_class_implements(phalcon_mvc_model_metadata_strategy_annotations_ce, 1, phalcon_mvc_model_metadata_strategy_strategyinterface_ce);
	return SUCCESS;
}

/**
 * Read the model's column map, this can't be inferred
 *
 * @phpstan-return mvc_metadata_index
 */
PHP_METHOD(Phalcon_Mvc_Model_MetaData_Strategy_Annotations, getColumnMaps)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zephir_foreach_cursor _7;
	HashPosition _4;
	zend_bool hasReversedColumn = 0, _10$$6, _11$$6;
	zval orderedColumnMap, reversedColumnMap;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *model, model_sub, *container, container_sub, __$null, annotations, className, reflection, propertiesAnnotations, property, propAnnotations, columnAnnotation, columnName, _1, *_5, _6, _0$$3, _2$$4, _3$$5, _8$$6, _9$$6;

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&container_sub);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&annotations);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&propertiesAnnotations);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&propAnnotations);
	ZVAL_UNDEF(&columnAnnotation);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&orderedColumnMap);
	ZVAL_UNDEF(&reversedColumnMap);
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	zephir_fetch_params(1, 2, 0, &model, &container);
	if (UNEXPECTED(Z_TYPE_P(container) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_model_metadata_exceptions_invalidcontainer_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 40);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "annotations");
	ZEPHIR_CALL_METHOD_CACHED(&annotations, container, "get", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, model, 0);
	ZEPHIR_CALL_METHOD_CACHED(&reflection, &annotations, "get", &_zephir_call_cache[2], &className);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&reflection) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_model_metadata_exceptions_noannotationsforclass_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[3], &className);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 49);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&propertiesAnnotations, &reflection, "getPropertiesAnnotations", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&propertiesAnnotations))) {
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, phalcon_mvc_model_metadata_exceptions_nopropertyannotationsforclass_ce);
		zephir_constructor_start(&_3$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[5], &className);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$5);
		zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 58);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&orderedColumnMap);
	array_init(&orderedColumnMap);
	ZEPHIR_INIT_VAR(&reversedColumnMap);
	array_init(&reversedColumnMap);
	hasReversedColumn = 0;
	ZEPHIR_INIT_NVAR(&_1);
	_4 = zephir_foreach_init(&_1, &propertiesAnnotations, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_foreach_cursor_at(&_1, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_1, &_7, 0, &_6);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&propAnnotations);
		ZVAL_COPY_DEREF(&propAnnotations, _5);
		ZEPHIR_INIT_NVAR(&property);
		ZVAL_COPY_VALUE(&property, &_6);
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Column");
			ZEPHIR_CALL_METHOD_CACHED(&_8$$6, &propAnnotations, "has", &_zephir_call_cache[6], &_9$$6);
			zephir_check_call_status();
			if (!(zephir_is_true(&_8$$6))) {
				continue;
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Column");
			ZEPHIR_CALL_METHOD_CACHED(&columnAnnotation, &propAnnotations, "get", &_zephir_call_cache[7], &_9$$6);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "column");
			ZEPHIR_CALL_METHOD_CACHED(&columnName, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[8], &_9$$6);
			zephir_check_call_status();
			if (ZEPHIR_IS_EMPTY(&columnName)) {
				ZEPHIR_CPY_WRT(&columnName, &property);
			}
			zephir_array_update_zval(&orderedColumnMap, &columnName, &property, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&reversedColumnMap, &property, &columnName, PH_COPY | PH_SEPARATE);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			_10$$6 = !hasReversedColumn;
			if (_10$$6) {
				_11$$6 = !ZEPHIR_IS_EQUAL(&columnName, &property);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				_10$$6 = _11$$6;
			}
			if (_10$$6) {
				hasReversedColumn = 1;
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(hasReversedColumn)) {
		zephir_create_array(return_value, 2, 0);
		zephir_array_fast_append(return_value, &__$null);
		zephir_array_fast_append(return_value, &__$null);
		RETURN_MM();
	}
	zephir_create_array(return_value, 2, 0);
	zephir_array_fast_append(return_value, &orderedColumnMap);
	zephir_array_fast_append(return_value, &reversedColumnMap);
	RETURN_MM();
}

/**
 * The meta-data is obtained by reading the column descriptions from the database information schema
 *
 * @phpstan-return mvc_metadata_index
 */
PHP_METHOD(Phalcon_Mvc_Model_MetaData_Strategy_Annotations, getMetaData)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[96];
	zend_bool _10$$6, _11$$6, _12$$6, _13$$6, _14$$6, _15$$6, _16$$6, _17$$6, _18$$6, _19$$6, _20$$6, _21$$6, _22$$6, _23$$6, _24$$6, _25$$6, _26$$6, _27$$6, _28$$6, _29$$6, _30$$6, _31$$6, _32$$6, _33$$6, _34$$6, _35$$6, _93$$6, _96$$6, _99$$6, _103$$6;
	zephir_foreach_cursor _7;
	HashPosition _4;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *model, model_sub, *container, container_sub, __$true, annotations, className, reflection, propertiesAnnotations, property, propAnnotations, columnAnnotation, columnName, feature, fieldTypes, fieldBindTypes, numericTyped, primaryKeys, nonPrimaryKeys, identityField, notNull, attributes, defaultValues, defaultValue, emptyStringValues, skipOnInsert, skipOnUpdate, _1, *_5, _6, _0$$3, _2$$4, _3$$5, _8$$6, _9$$6, _90$$6, _91$$6, _92$$6, _94$$6, _95$$6, _97$$6, _98$$6, _100$$6, _101$$6, _104$$6, _36$$9, _37$$9, _38$$10, _39$$10, _40$$11, _41$$11, _42$$12, _43$$12, _44$$13, _45$$13, _46$$14, _47$$14, _48$$15, _49$$15, _50$$16, _51$$16, _52$$17, _53$$17, _54$$18, _55$$18, _56$$19, _57$$19, _58$$20, _59$$20, _60$$21, _61$$21, _62$$22, _63$$22, _64$$23, _65$$23, _66$$24, _67$$24, _68$$25, _69$$25, _70$$26, _71$$26, _72$$27, _73$$27, _74$$28, _75$$28, _76$$29, _77$$29, _78$$30, _79$$30, _80$$31, _81$$31, _82$$32, _83$$32, _84$$33, _85$$33, _86$$34, _87$$34, _88$$35, _89$$35, _102$$43;

	ZVAL_UNDEF(&model_sub);
	ZVAL_UNDEF(&container_sub);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&annotations);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&propertiesAnnotations);
	ZVAL_UNDEF(&property);
	ZVAL_UNDEF(&propAnnotations);
	ZVAL_UNDEF(&columnAnnotation);
	ZVAL_UNDEF(&columnName);
	ZVAL_UNDEF(&feature);
	ZVAL_UNDEF(&fieldTypes);
	ZVAL_UNDEF(&fieldBindTypes);
	ZVAL_UNDEF(&numericTyped);
	ZVAL_UNDEF(&primaryKeys);
	ZVAL_UNDEF(&nonPrimaryKeys);
	ZVAL_UNDEF(&identityField);
	ZVAL_UNDEF(&notNull);
	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&defaultValues);
	ZVAL_UNDEF(&defaultValue);
	ZVAL_UNDEF(&emptyStringValues);
	ZVAL_UNDEF(&skipOnInsert);
	ZVAL_UNDEF(&skipOnUpdate);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_0$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$5);
	ZVAL_UNDEF(&_8$$6);
	ZVAL_UNDEF(&_9$$6);
	ZVAL_UNDEF(&_90$$6);
	ZVAL_UNDEF(&_91$$6);
	ZVAL_UNDEF(&_92$$6);
	ZVAL_UNDEF(&_94$$6);
	ZVAL_UNDEF(&_95$$6);
	ZVAL_UNDEF(&_97$$6);
	ZVAL_UNDEF(&_98$$6);
	ZVAL_UNDEF(&_100$$6);
	ZVAL_UNDEF(&_101$$6);
	ZVAL_UNDEF(&_104$$6);
	ZVAL_UNDEF(&_36$$9);
	ZVAL_UNDEF(&_37$$9);
	ZVAL_UNDEF(&_38$$10);
	ZVAL_UNDEF(&_39$$10);
	ZVAL_UNDEF(&_40$$11);
	ZVAL_UNDEF(&_41$$11);
	ZVAL_UNDEF(&_42$$12);
	ZVAL_UNDEF(&_43$$12);
	ZVAL_UNDEF(&_44$$13);
	ZVAL_UNDEF(&_45$$13);
	ZVAL_UNDEF(&_46$$14);
	ZVAL_UNDEF(&_47$$14);
	ZVAL_UNDEF(&_48$$15);
	ZVAL_UNDEF(&_49$$15);
	ZVAL_UNDEF(&_50$$16);
	ZVAL_UNDEF(&_51$$16);
	ZVAL_UNDEF(&_52$$17);
	ZVAL_UNDEF(&_53$$17);
	ZVAL_UNDEF(&_54$$18);
	ZVAL_UNDEF(&_55$$18);
	ZVAL_UNDEF(&_56$$19);
	ZVAL_UNDEF(&_57$$19);
	ZVAL_UNDEF(&_58$$20);
	ZVAL_UNDEF(&_59$$20);
	ZVAL_UNDEF(&_60$$21);
	ZVAL_UNDEF(&_61$$21);
	ZVAL_UNDEF(&_62$$22);
	ZVAL_UNDEF(&_63$$22);
	ZVAL_UNDEF(&_64$$23);
	ZVAL_UNDEF(&_65$$23);
	ZVAL_UNDEF(&_66$$24);
	ZVAL_UNDEF(&_67$$24);
	ZVAL_UNDEF(&_68$$25);
	ZVAL_UNDEF(&_69$$25);
	ZVAL_UNDEF(&_70$$26);
	ZVAL_UNDEF(&_71$$26);
	ZVAL_UNDEF(&_72$$27);
	ZVAL_UNDEF(&_73$$27);
	ZVAL_UNDEF(&_74$$28);
	ZVAL_UNDEF(&_75$$28);
	ZVAL_UNDEF(&_76$$29);
	ZVAL_UNDEF(&_77$$29);
	ZVAL_UNDEF(&_78$$30);
	ZVAL_UNDEF(&_79$$30);
	ZVAL_UNDEF(&_80$$31);
	ZVAL_UNDEF(&_81$$31);
	ZVAL_UNDEF(&_82$$32);
	ZVAL_UNDEF(&_83$$32);
	ZVAL_UNDEF(&_84$$33);
	ZVAL_UNDEF(&_85$$33);
	ZVAL_UNDEF(&_86$$34);
	ZVAL_UNDEF(&_87$$34);
	ZVAL_UNDEF(&_88$$35);
	ZVAL_UNDEF(&_89$$35);
	ZVAL_UNDEF(&_102$$43);
	ZEND_TLS zephir_method_cache _zephir_call_cache[22];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(model, phalcon_mvc_modelinterface_ce)
		Z_PARAM_OBJECT_OF_CLASS(container, phalcon_di_diinterface_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 96, __func__);
	zephir_fetch_params(1, 2, 0, &model, &container);
	if (UNEXPECTED(Z_TYPE_P(container) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_0$$3);
		object_init_ex(&_0$$3, phalcon_mvc_model_metadata_exceptions_invalidcontainer_ce);
		zephir_constructor_start(&_0$$3);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0$$3, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0$$3);
		zephir_throw_exception_debug(&_0$$3, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 119);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "annotations");
	ZEPHIR_CALL_METHOD_CACHED(&annotations, container, "get", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&className);
	zephir_get_class(&className, model, 0);
	ZEPHIR_CALL_METHOD_CACHED(&reflection, &annotations, "get", &_zephir_call_cache[2], &className);
	zephir_check_call_status();
	if (UNEXPECTED(Z_TYPE_P(&reflection) != IS_OBJECT)) {
		ZEPHIR_INIT_VAR(&_2$$4);
		object_init_ex(&_2$$4, phalcon_mvc_model_metadata_exceptions_noannotationsforclass_ce);
		zephir_constructor_start(&_2$$4);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$4, "__construct", &_zephir_call_cache[3], &className);
		zephir_check_call_status();
		zephir_constructor_finish(&_2$$4);
		zephir_throw_exception_debug(&_2$$4, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 128);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&propertiesAnnotations, &reflection, "getPropertiesAnnotations", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (UNEXPECTED(ZEPHIR_IS_EMPTY(&propertiesAnnotations))) {
		ZEPHIR_INIT_VAR(&_3$$5);
		object_init_ex(&_3$$5, phalcon_mvc_model_metadata_exceptions_nopropertyannotationsforclass_ce);
		zephir_constructor_start(&_3$$5);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_3$$5, "__construct", &_zephir_call_cache[5], &className);
		zephir_check_call_status();
		zephir_constructor_finish(&_3$$5);
		zephir_throw_exception_debug(&_3$$5, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 137);
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&attributes);
	array_init(&attributes);
	ZEPHIR_INIT_VAR(&primaryKeys);
	array_init(&primaryKeys);
	ZEPHIR_INIT_VAR(&nonPrimaryKeys);
	array_init(&nonPrimaryKeys);
	ZEPHIR_INIT_VAR(&numericTyped);
	array_init(&numericTyped);
	ZEPHIR_INIT_VAR(&notNull);
	array_init(&notNull);
	ZEPHIR_INIT_VAR(&fieldTypes);
	array_init(&fieldTypes);
	ZEPHIR_INIT_VAR(&fieldBindTypes);
	array_init(&fieldBindTypes);
	ZEPHIR_INIT_VAR(&identityField);
	ZVAL_BOOL(&identityField, 0);
	ZEPHIR_INIT_VAR(&skipOnInsert);
	array_init(&skipOnInsert);
	ZEPHIR_INIT_VAR(&skipOnUpdate);
	array_init(&skipOnUpdate);
	ZEPHIR_INIT_VAR(&defaultValues);
	array_init(&defaultValues);
	ZEPHIR_INIT_VAR(&emptyStringValues);
	array_init(&emptyStringValues);
	ZEPHIR_INIT_NVAR(&_1);
	_4 = zephir_foreach_init(&_1, &propertiesAnnotations, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_7 = zephir_foreach_cursor_at(&_1, _4, 0);
	while (1) {
		_5 = zephir_foreach_next(&_1, &_7, 0, &_6);
		if (!_5) {
			break;
		}
		ZEPHIR_INIT_NVAR(&propAnnotations);
		ZVAL_COPY_DEREF(&propAnnotations, _5);
		ZEPHIR_INIT_NVAR(&property);
		ZVAL_COPY_VALUE(&property, &_6);
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Column");
			ZEPHIR_CALL_METHOD_CACHED(&_8$$6, &propAnnotations, "has", &_zephir_call_cache[6], &_9$$6);
			zephir_check_call_status();
			if (!(zephir_is_true(&_8$$6))) {
				continue;
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Column");
			ZEPHIR_CALL_METHOD_CACHED(&columnAnnotation, &propAnnotations, "get", &_zephir_call_cache[7], &_9$$6);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "column");
			ZEPHIR_CALL_METHOD_CACHED(&columnName, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[8], &_9$$6);
			zephir_check_call_status();
			if (ZEPHIR_IS_EMPTY(&columnName)) {
				ZEPHIR_CPY_WRT(&columnName, &property);
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "type");
			ZEPHIR_CALL_METHOD_CACHED(&feature, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[9], &_9$$6);
			zephir_check_call_status();
			_10$$6 = ZEPHIR_IS_STRING(&feature, "biginteger");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_10$$6) { goto zephir_switch_0_clause_0; }
			_11$$6 = ZEPHIR_IS_STRING(&feature, "bit");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_11$$6) { goto zephir_switch_0_clause_1; }
			_12$$6 = ZEPHIR_IS_STRING(&feature, "blob");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_12$$6) { goto zephir_switch_0_clause_2; }
			_13$$6 = ZEPHIR_IS_STRING(&feature, "boolean");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_13$$6) { goto zephir_switch_0_clause_3; }
			_14$$6 = ZEPHIR_IS_STRING(&feature, "char");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_14$$6) { goto zephir_switch_0_clause_4; }
			_15$$6 = ZEPHIR_IS_STRING(&feature, "date");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_15$$6) { goto zephir_switch_0_clause_5; }
			_16$$6 = ZEPHIR_IS_STRING(&feature, "datetime");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_16$$6) { goto zephir_switch_0_clause_6; }
			_17$$6 = ZEPHIR_IS_STRING(&feature, "decimal");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_17$$6) { goto zephir_switch_0_clause_7; }
			_18$$6 = ZEPHIR_IS_STRING(&feature, "double");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_18$$6) { goto zephir_switch_0_clause_8; }
			_19$$6 = ZEPHIR_IS_STRING(&feature, "enum");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_19$$6) { goto zephir_switch_0_clause_9; }
			_20$$6 = ZEPHIR_IS_STRING(&feature, "float");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_20$$6) { goto zephir_switch_0_clause_10; }
			_21$$6 = ZEPHIR_IS_STRING(&feature, "integer");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_21$$6) { goto zephir_switch_0_clause_11; }
			_22$$6 = ZEPHIR_IS_STRING(&feature, "json");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_22$$6) { goto zephir_switch_0_clause_12; }
			_23$$6 = ZEPHIR_IS_STRING(&feature, "jsonb");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_23$$6) { goto zephir_switch_0_clause_13; }
			_24$$6 = ZEPHIR_IS_STRING(&feature, "longblob");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_24$$6) { goto zephir_switch_0_clause_14; }
			_25$$6 = ZEPHIR_IS_STRING(&feature, "longtext");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_25$$6) { goto zephir_switch_0_clause_15; }
			_26$$6 = ZEPHIR_IS_STRING(&feature, "mediumblob");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_26$$6) { goto zephir_switch_0_clause_16; }
			_27$$6 = ZEPHIR_IS_STRING(&feature, "mediumint");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_27$$6) { goto zephir_switch_0_clause_17; }
			_28$$6 = ZEPHIR_IS_STRING(&feature, "mediumtext");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_28$$6) { goto zephir_switch_0_clause_18; }
			_29$$6 = ZEPHIR_IS_STRING(&feature, "smallint");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_29$$6) { goto zephir_switch_0_clause_19; }
			_30$$6 = ZEPHIR_IS_STRING(&feature, "text");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_30$$6) { goto zephir_switch_0_clause_20; }
			_31$$6 = ZEPHIR_IS_STRING(&feature, "time");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_31$$6) { goto zephir_switch_0_clause_21; }
			_32$$6 = ZEPHIR_IS_STRING(&feature, "timestamp");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_32$$6) { goto zephir_switch_0_clause_22; }
			_33$$6 = ZEPHIR_IS_STRING(&feature, "tinyblob");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_33$$6) { goto zephir_switch_0_clause_23; }
			_34$$6 = ZEPHIR_IS_STRING(&feature, "tinyint");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_34$$6) { goto zephir_switch_0_clause_24; }
			_35$$6 = ZEPHIR_IS_STRING(&feature, "tinytext");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (_35$$6) { goto zephir_switch_0_clause_25; }
			goto zephir_switch_0_clause_26;
			zephir_switch_0_clause_0: ;
				ZEPHIR_INIT_NVAR(&_36$$9);
				ZVAL_LONG(&_36$$9, 14);
				zephir_array_update_zval(&fieldTypes, &columnName, &_36$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_37$$9);
				ZVAL_LONG(&_37$$9, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_37$$9, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_1: ;
				ZEPHIR_INIT_NVAR(&_38$$10);
				ZVAL_LONG(&_38$$10, 19);
				zephir_array_update_zval(&fieldTypes, &columnName, &_38$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_39$$10);
				ZVAL_LONG(&_39$$10, 1);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_39$$10, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_2: ;
				ZEPHIR_INIT_NVAR(&_40$$11);
				ZVAL_LONG(&_40$$11, 11);
				zephir_array_update_zval(&fieldTypes, &columnName, &_40$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_41$$11);
				ZVAL_LONG(&_41$$11, 3);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_41$$11, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_3: ;
				ZEPHIR_INIT_NVAR(&_42$$12);
				ZVAL_LONG(&_42$$12, 8);
				zephir_array_update_zval(&fieldTypes, &columnName, &_42$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_43$$12);
				ZVAL_LONG(&_43$$12, 5);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_43$$12, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_4: ;
				ZEPHIR_INIT_NVAR(&_44$$13);
				ZVAL_LONG(&_44$$13, 5);
				zephir_array_update_zval(&fieldTypes, &columnName, &_44$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_45$$13);
				ZVAL_LONG(&_45$$13, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_45$$13, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_5: ;
				ZEPHIR_INIT_NVAR(&_46$$14);
				ZVAL_LONG(&_46$$14, 1);
				zephir_array_update_zval(&fieldTypes, &columnName, &_46$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_47$$14);
				ZVAL_LONG(&_47$$14, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_47$$14, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_6: ;
				ZEPHIR_INIT_NVAR(&_48$$15);
				ZVAL_LONG(&_48$$15, 4);
				zephir_array_update_zval(&fieldTypes, &columnName, &_48$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_49$$15);
				ZVAL_LONG(&_49$$15, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_49$$15, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_7: ;
				ZEPHIR_INIT_NVAR(&_50$$16);
				ZVAL_LONG(&_50$$16, 3);
				zephir_array_update_zval(&fieldTypes, &columnName, &_50$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_51$$16);
				ZVAL_LONG(&_51$$16, 32);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_51$$16, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_8: ;
				ZEPHIR_INIT_NVAR(&_52$$17);
				ZVAL_LONG(&_52$$17, 9);
				zephir_array_update_zval(&fieldTypes, &columnName, &_52$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_53$$17);
				ZVAL_LONG(&_53$$17, 32);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_53$$17, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_9: ;
				ZEPHIR_INIT_NVAR(&_54$$18);
				ZVAL_LONG(&_54$$18, 18);
				zephir_array_update_zval(&fieldTypes, &columnName, &_54$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_55$$18);
				ZVAL_LONG(&_55$$18, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_55$$18, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_10: ;
				ZEPHIR_INIT_NVAR(&_56$$19);
				ZVAL_LONG(&_56$$19, 7);
				zephir_array_update_zval(&fieldTypes, &columnName, &_56$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_57$$19);
				ZVAL_LONG(&_57$$19, 32);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_57$$19, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_11: ;
				ZEPHIR_INIT_NVAR(&_58$$20);
				ZVAL_LONG(&_58$$20, 0);
				zephir_array_update_zval(&fieldTypes, &columnName, &_58$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_59$$20);
				ZVAL_LONG(&_59$$20, 1);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_59$$20, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_12: ;
				ZEPHIR_INIT_NVAR(&_60$$21);
				ZVAL_LONG(&_60$$21, 15);
				zephir_array_update_zval(&fieldTypes, &columnName, &_60$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_61$$21);
				ZVAL_LONG(&_61$$21, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_61$$21, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_13: ;
				ZEPHIR_INIT_NVAR(&_62$$22);
				ZVAL_LONG(&_62$$22, 16);
				zephir_array_update_zval(&fieldTypes, &columnName, &_62$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_63$$22);
				ZVAL_LONG(&_63$$22, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_63$$22, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_14: ;
				ZEPHIR_INIT_NVAR(&_64$$23);
				ZVAL_LONG(&_64$$23, 13);
				zephir_array_update_zval(&fieldTypes, &columnName, &_64$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_65$$23);
				ZVAL_LONG(&_65$$23, 3);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_65$$23, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_15: ;
				ZEPHIR_INIT_NVAR(&_66$$24);
				ZVAL_LONG(&_66$$24, 24);
				zephir_array_update_zval(&fieldTypes, &columnName, &_66$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_67$$24);
				ZVAL_LONG(&_67$$24, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_67$$24, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_16: ;
				ZEPHIR_INIT_NVAR(&_68$$25);
				ZVAL_LONG(&_68$$25, 12);
				zephir_array_update_zval(&fieldTypes, &columnName, &_68$$25, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_69$$25);
				ZVAL_LONG(&_69$$25, 3);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_69$$25, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_17: ;
				ZEPHIR_INIT_NVAR(&_70$$26);
				ZVAL_LONG(&_70$$26, 21);
				zephir_array_update_zval(&fieldTypes, &columnName, &_70$$26, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_71$$26);
				ZVAL_LONG(&_71$$26, 1);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_71$$26, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_18: ;
				ZEPHIR_INIT_NVAR(&_72$$27);
				ZVAL_LONG(&_72$$27, 23);
				zephir_array_update_zval(&fieldTypes, &columnName, &_72$$27, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_73$$27);
				ZVAL_LONG(&_73$$27, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_73$$27, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_19: ;
				ZEPHIR_INIT_NVAR(&_74$$28);
				ZVAL_LONG(&_74$$28, 22);
				zephir_array_update_zval(&fieldTypes, &columnName, &_74$$28, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_75$$28);
				ZVAL_LONG(&_75$$28, 1);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_75$$28, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_20: ;
				ZEPHIR_INIT_NVAR(&_76$$29);
				ZVAL_LONG(&_76$$29, 6);
				zephir_array_update_zval(&fieldTypes, &columnName, &_76$$29, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_77$$29);
				ZVAL_LONG(&_77$$29, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_77$$29, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_21: ;
				ZEPHIR_INIT_NVAR(&_78$$30);
				ZVAL_LONG(&_78$$30, 20);
				zephir_array_update_zval(&fieldTypes, &columnName, &_78$$30, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_79$$30);
				ZVAL_LONG(&_79$$30, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_79$$30, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_22: ;
				ZEPHIR_INIT_NVAR(&_80$$31);
				ZVAL_LONG(&_80$$31, 17);
				zephir_array_update_zval(&fieldTypes, &columnName, &_80$$31, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_81$$31);
				ZVAL_LONG(&_81$$31, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_81$$31, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_23: ;
				ZEPHIR_INIT_NVAR(&_82$$32);
				ZVAL_LONG(&_82$$32, 10);
				zephir_array_update_zval(&fieldTypes, &columnName, &_82$$32, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_83$$32);
				ZVAL_LONG(&_83$$32, 3);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_83$$32, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_24: ;
				ZEPHIR_INIT_NVAR(&_84$$33);
				ZVAL_LONG(&_84$$33, 26);
				zephir_array_update_zval(&fieldTypes, &columnName, &_84$$33, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_85$$33);
				ZVAL_LONG(&_85$$33, 1);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_85$$33, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_array_update_zval(&numericTyped, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_25: ;
				ZEPHIR_INIT_NVAR(&_86$$34);
				ZVAL_LONG(&_86$$34, 25);
				zephir_array_update_zval(&fieldTypes, &columnName, &_86$$34, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_87$$34);
				ZVAL_LONG(&_87$$34, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_87$$34, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				goto zephir_switch_0_end;
			zephir_switch_0_clause_26: ;
				ZEPHIR_INIT_NVAR(&_88$$35);
				ZVAL_LONG(&_88$$35, 2);
				zephir_array_update_zval(&fieldTypes, &columnName, &_88$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_INIT_NVAR(&_89$$35);
				ZVAL_LONG(&_89$$35, 2);
				zephir_array_update_zval(&fieldBindTypes, &columnName, &_89$$35, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			zephir_switch_0_end: ;

			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Primary");
			ZEPHIR_CALL_METHOD_CACHED(&_90$$6, &propAnnotations, "has", &_zephir_call_cache[10], &_9$$6);
			zephir_check_call_status();
			if (zephir_is_true(&_90$$6)) {
				zephir_array_append(&primaryKeys, &columnName, PH_SEPARATE, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 338);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else {
				zephir_array_append(&nonPrimaryKeys, &columnName, PH_SEPARATE, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 340);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "Identity");
			ZEPHIR_CALL_METHOD_CACHED(&_91$$6, &propAnnotations, "has", &_zephir_call_cache[11], &_9$$6);
			zephir_check_call_status();
			if (zephir_is_true(&_91$$6)) {
				ZEPHIR_CPY_WRT(&identityField, &columnName);
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "skip_on_insert");
			ZEPHIR_CALL_METHOD_CACHED(&_92$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[12], &_9$$6);
			zephir_check_call_status();
			_93$$6 = zephir_is_true(&_92$$6);
			if (!(_93$$6)) {
				ZEPHIR_INIT_NVAR(&_9$$6);
				ZVAL_STRING(&_9$$6, "skipOnInsert");
				ZEPHIR_CALL_METHOD_CACHED(&_94$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[13], &_9$$6);
				zephir_check_call_status();
				_93$$6 = zephir_is_true(&_94$$6);
			}
			if (_93$$6) {
				zephir_array_update_zval(&skipOnInsert, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "skip_on_update");
			ZEPHIR_CALL_METHOD_CACHED(&_95$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[14], &_9$$6);
			zephir_check_call_status();
			_96$$6 = zephir_is_true(&_95$$6);
			if (!(_96$$6)) {
				ZEPHIR_INIT_NVAR(&_9$$6);
				ZVAL_STRING(&_9$$6, "skipOnUpdate");
				ZEPHIR_CALL_METHOD_CACHED(&_97$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[15], &_9$$6);
				zephir_check_call_status();
				_96$$6 = zephir_is_true(&_97$$6);
			}
			if (_96$$6) {
				zephir_array_update_zval(&skipOnUpdate, &columnName, &__$true, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "allow_empty_string");
			ZEPHIR_CALL_METHOD_CACHED(&_98$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[16], &_9$$6);
			zephir_check_call_status();
			_99$$6 = zephir_is_true(&_98$$6);
			if (!(_99$$6)) {
				ZEPHIR_INIT_NVAR(&_9$$6);
				ZVAL_STRING(&_9$$6, "allowEmptyString");
				ZEPHIR_CALL_METHOD_CACHED(&_100$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[17], &_9$$6);
				zephir_check_call_status();
				_99$$6 = zephir_is_true(&_100$$6);
			}
			if (_99$$6) {
				zephir_array_update_zval(&emptyStringValues, &columnName, &columnName, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "nullable");
			ZEPHIR_CALL_METHOD_CACHED(&_101$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[18], &_9$$6);
			zephir_check_call_status();
			if (!(zephir_is_true(&_101$$6))) {
				zephir_array_append(&notNull, &columnName, PH_SEPARATE, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 382);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			ZEPHIR_INIT_NVAR(&_9$$6);
			ZVAL_STRING(&_9$$6, "default");
			ZEPHIR_CALL_METHOD_CACHED(&defaultValue, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[19], &_9$$6);
			zephir_check_call_status();
			if (Z_TYPE_P(&defaultValue) == IS_NULL) {
				ZEPHIR_INIT_NVAR(&_102$$43);
				ZVAL_STRING(&_102$$43, "defaultValue");
				ZEPHIR_CALL_METHOD_CACHED(&defaultValue, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[20], &_102$$43);
				zephir_check_call_status();
			}
			_103$$6 = Z_TYPE_P(&defaultValue) != IS_NULL;
			if (!(_103$$6)) {
				ZEPHIR_INIT_NVAR(&_9$$6);
				ZVAL_STRING(&_9$$6, "nullable");
				ZEPHIR_CALL_METHOD_CACHED(&_104$$6, &columnAnnotation, "getNamedParameter", &_zephir_call_cache[21], &_9$$6);
				zephir_check_call_status();
				_103$$6 = zephir_is_true(&_104$$6);
			}
			if (_103$$6) {
				zephir_array_update_zval(&defaultValues, &columnName, &defaultValue, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
			zephir_array_append(&attributes, &columnName, PH_SEPARATE, "phalcon/Mvc/Model/MetaData/Strategy/Annotations.zep", 403);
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
	zephir_create_array(return_value, 12, 0);
	zephir_array_update_long(return_value, 0, &attributes, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 1, &primaryKeys, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 2, &nonPrimaryKeys, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 3, &notNull, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 4, &fieldTypes, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 5, &numericTyped, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 8, &identityField, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 9, &fieldBindTypes, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 10, &skipOnInsert, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 11, &skipOnUpdate, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 12, &defaultValues, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	zephir_array_update_long(return_value, 13, &emptyStringValues, PH_COPY ZEPHIR_DEBUG_PARAMS_DUMMY);
	RETURN_MM();
}

