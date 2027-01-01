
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
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/fcall.h"
#include "kernel/operators.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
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
 * Collects the runtime data for an exception (backtrace, superglobals, included
 * files, memory, variables) into an ExceptionReport. Holds no presentation
 * logic.
 *
 * @phpstan-import-type support_debug_blacklist from SupportTypes
 * @phpstan-import-type support_debug_fragment from SupportTypes
 * @phpstan-import-type support_debug_superglobal from SupportTypes
 * @phpstan-import-type support_debug_trace from SupportTypes
 * @phpstan-import-type support_debug_variables from SupportTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Debug_ReportBuilder)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support\\Debug, ReportBuilder, phalcon, support_debug_reportbuilder, phalcon_support_debug_reportbuilder_method_entry, 0);

	/**
	 * The lines of each file that the current report read
	 *
	 * @var array<string, array<int, string>>
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_debug_reportbuilder_ce, SL("fileLines"), &_zc0, ZEND_ACC_PRIVATE, MAY_BE_ARRAY, NULL, 0);
	}

	return SUCCESS;
}

/**
 * @phpstan-param support_debug_blacklist $blacklist
 * @phpstan-param support_debug_variables $data
 *
 * @return ExceptionReport
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, build)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[35];
	zephir_foreach_cursor _12;
	HashPosition _10;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *uri = NULL;
	zend_bool showBackTrace, showFiles, showFileFragment;
	zval blacklist, data, _7$$3;
	zval *exception, exception_sub, *blacklist_param = NULL, *showBackTrace_param = NULL, *showFiles_param = NULL, *showFileFragment_param = NULL, uri_zv, *data_param = NULL, _REQUEST, _SERVER, __$true, report, items, trace, item, previous, previousExceptions, _0, _1, _2, _3, _4, _5, _6, *_11, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _8$$3, _9$$3, _13$$5, _14$$5, _15$$5;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&exception_sub);
	ZVAL_UNDEF(&uri_zv);
	ZVAL_UNDEF(&_REQUEST);
	ZVAL_UNDEF(&_SERVER);
	ZVAL_BOOL(&__$true, 1);
	ZVAL_UNDEF(&report);
	ZVAL_UNDEF(&items);
	ZVAL_UNDEF(&trace);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&previous);
	ZVAL_UNDEF(&previousExceptions);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_21);
	ZVAL_UNDEF(&_22);
	ZVAL_UNDEF(&_23);
	ZVAL_UNDEF(&_24);
	ZVAL_UNDEF(&_25);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_14$$5);
	ZVAL_UNDEF(&_15$$5);
	ZVAL_UNDEF(&blacklist);
	ZVAL_UNDEF(&data);
	ZVAL_UNDEF(&_7$$3);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[23];
	ZEND_PARSE_PARAMETERS_START(7, 7)
		Z_PARAM_OBJECT_OF_CLASS(exception, zend_ce_throwable)
		ZEPHIR_Z_PARAM_ARRAY(blacklist, blacklist_param)
		Z_PARAM_BOOL(showBackTrace)
		Z_PARAM_BOOL(showFiles)
		Z_PARAM_BOOL(showFileFragment)
		Z_PARAM_STR(uri)
		ZEPHIR_Z_PARAM_ARRAY(data, data_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 35, __func__);
	zephir_get_global_fast(&_SERVER, ZEPHIR_INTERNED(_zephir_interned[6], "_SERVER"));
	zephir_get_global_fast(&_REQUEST, ZEPHIR_INTERNED(_zephir_interned[5], "_REQUEST"));
	exception = ZEND_CALL_ARG(execute_data, 1);
	blacklist_param = ZEND_CALL_ARG(execute_data, 2);
	showBackTrace_param = ZEND_CALL_ARG(execute_data, 3);
	showFiles_param = ZEND_CALL_ARG(execute_data, 4);
	showFileFragment_param = ZEND_CALL_ARG(execute_data, 5);
	data_param = ZEND_CALL_ARG(execute_data, 7);
	zephir_get_arrval(&blacklist, blacklist_param);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	zephir_get_arrval(&data, data_param);
	ZEPHIR_INIT_VAR(&_0);
	array_init(&_0);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "fileLines"), 1406, &_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, phalcon_support_debug_report_exceptionreport_ce);
	zephir_constructor_start(&_1);
	ZEPHIR_INIT_VAR(&_2);
	zephir_get_class(&_2, exception, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_3, exception, "getMessage", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_4, exception, "getFile", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_5, exception, "getLine", &_zephir_call_cache[2]);
	zephir_check_call_status();
	if (showBackTrace) {
		ZVAL_BOOL(&_6, 1);
	} else {
		ZVAL_BOOL(&_6, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[3], &_2, &_3, &_4, &_5, &_6, &uri_zv);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_CPY_WRT(&report, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_INIT_VAR(&previousExceptions);
	array_init(&previousExceptions);
	ZEPHIR_CALL_METHOD_CACHED(&previous, exception, "getPrevious", &_zephir_call_cache[4]);
	zephir_check_call_status();
	while (1) {
		if (!(Z_TYPE_P(&previous) != IS_NULL)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_7$$3);
		zephir_create_array(&_7$$3, 4, 0);
		ZEPHIR_INIT_NVAR(&_8$$3);
		zephir_get_class(&_8$$3, &previous, 0);
		zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[1], "className"), &_8$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &previous, "getMessage", &_zephir_call_cache[5]);
		zephir_check_call_status();
		zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[2], "message"), &_9$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &previous, "getFile", &_zephir_call_cache[6]);
		zephir_check_call_status();
		zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[3], "file"), &_9$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &previous, "getLine", &_zephir_call_cache[7]);
		zephir_check_call_status();
		zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[4], "line"), &_9$$3, PH_COPY | PH_SEPARATE);
		zephir_array_append(&previousExceptions, &_7$$3, PH_SEPARATE, "phalcon/Support/Debug/ReportBuilder.zep", 84);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_9$$3, &previous, "getPrevious", &_zephir_call_cache[8]);
		zephir_check_call_status();
		ZEPHIR_CPY_WRT(&previous, &_9$$3);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setPreviousExceptions", &_zephir_call_cache[9], &previousExceptions);
	zephir_check_call_status();
	if (showBackTrace != 1) {
		RETURN_CCTOR(&report);
	}
	ZEPHIR_INIT_VAR(&items);
	array_init(&items);
	ZEPHIR_CALL_METHOD_CACHED(&trace, exception, "getTrace", &_zephir_call_cache[10]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	_10 = zephir_foreach_init(&_1, &trace, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_12 = zephir_foreach_cursor_at(&_1, _10, 0);
	while (1) {
		_11 = zephir_foreach_next(&_1, &_12, 0, NULL);
		if (!_11) {
			break;
		}
		ZEPHIR_INIT_NVAR(&item);
		ZVAL_COPY_DEREF(&item, _11);
			if (showFiles) {
				ZVAL_BOOL(&_14$$5, 1);
			} else {
				ZVAL_BOOL(&_14$$5, 0);
			}
			if (showFileFragment) {
				ZVAL_BOOL(&_15$$5, 1);
			} else {
				ZVAL_BOOL(&_15$$5, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&_13$$5, this_ptr, "buildItem", &_zephir_call_cache[11], &item, &_14$$5, &_15$$5);
			zephir_check_call_status();
			zephir_array_append(&items, &_13$$5, PH_SEPARATE, "phalcon/Support/Debug/ReportBuilder.zep", 98);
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
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setBacktrace", &_zephir_call_cache[12], &items);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&report, "setRequest", &_zephir_call_cache[13]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_18);
	array_init(&_18);
	ZEPHIR_INIT_VAR(&_19);
	ZVAL_STRING(&_19, "request");
	ZEPHIR_CALL_METHOD_CACHED(&_17, this_ptr, "getArrVal", &_zephir_call_cache[14], &blacklist, &_19, &_18);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_16, this_ptr, "filter", &_zephir_call_cache[15], &_REQUEST, &_17);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setRequest", &_zephir_call_cache[13], &_16);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&report, "setServer", &_zephir_call_cache[16]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_19);
	array_init(&_19);
	ZEPHIR_INIT_VAR(&_22);
	ZVAL_STRING(&_22, "server");
	ZEPHIR_CALL_METHOD_CACHED(&_21, this_ptr, "getArrVal", &_zephir_call_cache[17], &blacklist, &_22, &_19);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_20, this_ptr, "filter", &_zephir_call_cache[18], &_SERVER, &_21);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setServer", &_zephir_call_cache[16], &_20);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&report, "setIncludedFiles", &_zephir_call_cache[19]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_23, "get_included_files", NULL, 274);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setIncludedFiles", &_zephir_call_cache[19], &_23);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&report, "setMemoryUsage", &_zephir_call_cache[20]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_24, "memory_get_usage", NULL, 251, &__$true);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setMemoryUsage", &_zephir_call_cache[20], &_24);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&report, "setPeakMemoryUsage", &_zephir_call_cache[21]);
	zephir_check_call_status();
	ZEPHIR_CALL_FUNCTION(&_25, "memory_get_peak_usage", NULL, 275, &__$true);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setPeakMemoryUsage", &_zephir_call_cache[21], &_25);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(NULL, &report, "setVariables", &_zephir_call_cache[22], &data);
	zephir_check_call_status();
	RETURN_CCTOR(&report);
}

/**
 * @phpstan-return support_debug_fragment
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, buildFragment)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[8];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_bool showFileFragment, _0$$3;
	zend_long line, ZEPHIR_LAST_CALL_STATUS;
	zval file_zv, *line_param = NULL, *showFileFragment_param = NULL, lines, numberLines, firstLine, lastLine, beforeLine, afterLine, _1;
	zend_string *file = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&file_zv);
	ZVAL_UNDEF(&lines);
	ZVAL_UNDEF(&numberLines);
	ZVAL_UNDEF(&firstLine);
	ZVAL_UNDEF(&lastLine);
	ZVAL_UNDEF(&beforeLine);
	ZVAL_UNDEF(&afterLine);
	ZVAL_UNDEF(&_1);
	ZEND_TLS zend_string *_zephir_interned[4];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(file)
		Z_PARAM_LONG(line)
		Z_PARAM_BOOL(showFileFragment)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 8, __func__);
	line_param = ZEND_CALL_ARG(execute_data, 2);
	showFileFragment_param = ZEND_CALL_ARG(execute_data, 3);
	zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	ZEPHIR_CALL_METHOD_CACHED(&lines, this_ptr, "readLines", &_zephir_call_cache[0], &file_zv);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&numberLines);
	ZVAL_LONG(&numberLines, zephir_fast_count_int(&lines));
	ZEPHIR_INIT_VAR(&firstLine);
	if (showFileFragment == 1) {
		ZEPHIR_INIT_VAR(&beforeLine);
		ZVAL_LONG(&beforeLine, (line - 7));
		if (ZEPHIR_LT_LONG(&beforeLine, 1)) {
			ZVAL_LONG(&firstLine, 1);
		} else {
			ZEPHIR_CPY_WRT(&firstLine, &beforeLine);
		}
		ZEPHIR_INIT_VAR(&afterLine);
		ZVAL_LONG(&afterLine, (line + 5));
		_0$$3 = ZEPHIR_GT(&afterLine, &numberLines);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_0$$3) {
			ZEPHIR_CPY_WRT(&lastLine, &numberLines);
		} else {
			ZEPHIR_CPY_WRT(&lastLine, &afterLine);
		}
	} else {
		ZVAL_LONG(&firstLine, 1);
		ZEPHIR_CPY_WRT(&lastLine, &numberLines);
	}
	zephir_create_array(return_value, 4, 0);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[0], "firstLine"), &firstLine, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_LONG(&_1, line);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[1], "line"), &_1, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[2], "lastLine"), &lastLine, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(return_value, ZEPHIR_INTERNED(_zephir_interned[3], "lines"), &lines, PH_COPY | PH_SEPARATE);
	RETURN_MM();
}

/**
 * @phpstan-param support_debug_trace $trace
 *
 * @param array<array-key, mixed> $trace
 * @param bool                    $showFiles
 * @param bool                    $showFileFragment
 *
 * @return BacktraceItem
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, buildItem)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[12];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_bool showFiles, showFileFragment, hasArgs = 0, _0, _2, _3, _4, _1$$3;
	zval *trace_param = NULL, *showFiles_param = NULL, *showFileFragment_param = NULL, className, classLink, type, functionLink, functionName, args, file, line, fragment, _6, _5$$8;
	zval trace;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&trace);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&classLink);
	ZVAL_UNDEF(&type);
	ZVAL_UNDEF(&functionLink);
	ZVAL_UNDEF(&functionName);
	ZVAL_UNDEF(&args);
	ZVAL_UNDEF(&file);
	ZVAL_UNDEF(&line);
	ZVAL_UNDEF(&fragment);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_5$$8);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		ZEPHIR_Z_PARAM_ARRAY(trace, trace_param)
		Z_PARAM_BOOL(showFiles)
		Z_PARAM_BOOL(showFileFragment)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 12, __func__);
	zephir_fetch_params(1, 3, 0, &trace_param, &showFiles_param, &showFileFragment_param);
	zephir_get_arrval(&trace, trace_param);
	ZEPHIR_INIT_VAR(&className);
	ZVAL_NULL(&className);
	ZEPHIR_INIT_VAR(&classLink);
	ZVAL_NULL(&classLink);
	ZEPHIR_INIT_VAR(&type);
	ZVAL_NULL(&type);
	ZEPHIR_INIT_VAR(&functionLink);
	ZVAL_NULL(&functionLink);
	ZEPHIR_INIT_VAR(&file);
	ZVAL_NULL(&file);
	ZEPHIR_INIT_VAR(&line);
	ZVAL_NULL(&line);
	ZEPHIR_INIT_VAR(&fragment);
	ZVAL_NULL(&fragment);
	ZEPHIR_INIT_VAR(&args);
	array_init(&args);
	_0 = zephir_array_isset_value_key(&trace, ZEPHIR_INTERNED(_zephir_interned[0], "class"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_0) {
		ZEPHIR_OBS_NVAR(&className);
		zephir_array_fetch_key(&className, &trace, ZEPHIR_INTERNED(_zephir_interned[0], "class"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 169);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_1$$3 = zephir_array_isset_value_key(&trace, ZEPHIR_INTERNED(_zephir_interned[1], "type"));
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_1$$3) {
			ZEPHIR_OBS_NVAR(&type);
			zephir_array_fetch_key(&type, &trace, ZEPHIR_INTERNED(_zephir_interned[1], "type"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 172);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
		ZEPHIR_CALL_METHOD_CACHED(&classLink, this_ptr, "resolveClassLink", &_zephir_call_cache[0], &className);
		zephir_check_call_status();
	}
	zephir_memory_observe(&functionName);
	zephir_array_fetch_key(&functionName, &trace, ZEPHIR_INTERNED(_zephir_interned[2], "function"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 178);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_isset_value_key(&trace, ZEPHIR_INTERNED(_zephir_interned[0], "class"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_2)) {
		ZEPHIR_CALL_METHOD_CACHED(&functionLink, this_ptr, "resolveFunctionLink", &_zephir_call_cache[1], &functionName);
		zephir_check_call_status();
	}
	_3 = zephir_array_isset_value_key(&trace, ZEPHIR_INTERNED(_zephir_interned[3], "args"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	hasArgs = _3;
	if (hasArgs) {
		ZEPHIR_OBS_NVAR(&args);
		zephir_array_fetch_key(&args, &trace, ZEPHIR_INTERNED(_zephir_interned[3], "args"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 186);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	_4 = zephir_array_isset_value_key(&trace, ZEPHIR_INTERNED(_zephir_interned[4], "file"));
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_4) {
		ZEPHIR_OBS_NVAR(&file);
		zephir_array_fetch_key(&file, &trace, ZEPHIR_INTERNED(_zephir_interned[4], "file"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 190);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&line);
		zephir_array_fetch_key(&line, &trace, ZEPHIR_INTERNED(_zephir_interned[5], "line"), PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 191);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (showFiles == 1) {
			if (showFileFragment) {
				ZVAL_BOOL(&_5$$8, 1);
			} else {
				ZVAL_BOOL(&_5$$8, 0);
			}
			ZEPHIR_CALL_METHOD_CACHED(&fragment, this_ptr, "buildFragment", &_zephir_call_cache[2], &file, &line, &_5$$8);
			zephir_check_call_status();
		}
	}
	object_init_ex(return_value, phalcon_support_debug_report_backtraceitem_ce);
	zephir_constructor_start(return_value);
	if (hasArgs) {
		ZVAL_BOOL(&_6, 1);
	} else {
		ZVAL_BOOL(&_6, 0);
	}
	ZEPHIR_CALL_METHOD_CACHED(NULL, return_value, "__construct", &_zephir_call_cache[3], &functionName, &type, &className, &classLink, &functionLink, &_6, &args, &file, &line, &fragment);
	zephir_check_call_status();
	zephir_constructor_finish(return_value);
	RETURN_MM();
}

/**
 * @phpstan-param  support_debug_superglobal $source
 * @phpstan-param  array<string, int>        $blacklist
 * @phpstan-return support_debug_superglobal
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, filter)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zend_bool _7$$3;
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zephir_fcall_cache_entry *_6 = NULL;
	zval *source_param = NULL, *blacklist_param = NULL, result, key, value, _0, *_2, _3, _5$$3, _8$$5;
	zval source, blacklist;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&blacklist);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_8$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		ZEPHIR_Z_PARAM_ARRAY(source, source_param)
		ZEPHIR_Z_PARAM_ARRAY(blacklist, blacklist_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 2, 0, &source_param, &blacklist_param);
	zephir_get_arrval(&source, source_param);
	zephir_get_arrval(&blacklist, blacklist_param);
	ZEPHIR_INIT_VAR(&result);
	array_init(&result);
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &source, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _1, 0);
	while (1) {
		_2 = zephir_foreach_next(&_0, &_4, 0, &_3);
		if (!_2) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _2);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_3);
			ZEPHIR_CALL_FUNCTION(&_5$$3, "mb_strtolower", &_6, 9, &key);
			zephir_check_call_status();
			_7$$3 = zephir_array_isset_value(&blacklist, &_5$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			if (!(_7$$3)) {
				if (Z_TYPE_P(&value) == IS_ARRAY) {
					ZEPHIR_CALL_METHOD_CACHED(&_8$$5, this_ptr, "filter", &_zephir_call_cache[0], &value, &blacklist);
					zephir_check_call_status();
					ZEPHIR_CPY_WRT(&value, &_8$$5);
				}
				zephir_array_update_zval(&result, &key, &value, PH_COPY | PH_SEPARATE);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			}
	}
	ZEPHIR_INIT_NVAR(&_0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&result);
}

/**
 * Reads each file one time for each report. It reads the file only if it
 * exists and is readable. This prevents a warning for eval()'d code.
 *
 * @return array<int, string>
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, readLines)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _1, _3$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval file_zv, lines, _0, _5, _6, _2$$3, _4$$3;
	zend_string *file = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&file_zv);
	ZVAL_UNDEF(&lines);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_4$$3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(file)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "fileLines"), 1406, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_1 = zephir_array_isset_value(&_0, &file_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (!(_1)) {
		ZEPHIR_INIT_VAR(&lines);
		ZVAL_BOOL(&lines, 0);
		ZEPHIR_CALL_FUNCTION(&_2$$3, "is_file", NULL, 117, &file_zv);
		zephir_check_call_status();
		_3$$3 = zephir_is_true(&_2$$3);
		if (_3$$3) {
			ZEPHIR_CALL_FUNCTION(&_4$$3, "is_readable", NULL, 163, &file_zv);
			zephir_check_call_status();
			_3$$3 = zephir_is_true(&_4$$3);
		}
		if (_3$$3) {
			ZEPHIR_CALL_FUNCTION(&lines, "file", NULL, 276, &file_zv);
			zephir_check_call_status();
		}
		if (ZEPHIR_IS_FALSE_IDENTICAL(&lines)) {
			ZEPHIR_INIT_NVAR(&lines);
			array_init(&lines);
		}
		zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "fileLines"), 1406, &file_zv, &lines);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	zephir_read_property_cached(&_5, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "fileLines"), 1406, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&_6);
	zephir_array_fetch(&_6, &_5, &file_zv, PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 259);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_CCTOR(&_6);
}

/**
 * @phpstan-param class-string $className
 *
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, resolveClassLink)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[19];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_10 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval className_zv, parts, reflection, prepared, version, _0, _1, _11, _2$$3, _3$$3, _4$$3, _5$$3, _6$$3, _7$$3, _8$$3, _9$$3, _12$$4, _13$$4, _14$$4;
	zend_string *className = NULL;

	ZVAL_UNDEF(&className_zv);
	ZVAL_UNDEF(&parts);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&prepared);
	ZVAL_UNDEF(&version);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_14$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(className)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 19, __func__);
	zephir_memory_observe(&className_zv);
	ZVAL_STR_COPY(&className_zv, className);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "Phalcon\\");
	ZEPHIR_CALL_FUNCTION(&_1, "str_starts_with", NULL, 172, &className_zv, &_0);
	zephir_check_call_status();
	if (zephir_is_true(&_1)) {
		ZEPHIR_INIT_VAR(&parts);
		zephir_fast_explode_str(&parts, SL("\\"), &className_zv, NULL);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_2$$3);
		object_init_ex(&_2$$3, phalcon_support_version_ce);
		if (zephir_has_constructor(&_2$$3)) {
			zephir_constructor_start(&_2$$3);
			ZEPHIR_CALL_METHOD_CACHED(NULL, &_2$$3, "__construct", &_zephir_call_cache[0]);
			zephir_check_call_status();
			zephir_constructor_finish(&_2$$3);
		}

		ZEPHIR_CPY_WRT(&version, &_2$$3);
		ZEPHIR_INIT_NVAR(&_2$$3);
		ZEPHIR_RESOLVE_METHOD_CACHED(&version, "getPart", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZVAL_LONG(&_4$$3, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_3$$3, &version, "getPart", &_zephir_call_cache[1], &_4$$3);
		zephir_check_call_status();
		ZEPHIR_RESOLVE_METHOD_CACHED(&version, "getPart", &_zephir_call_cache[2]);
		zephir_check_call_status();
		ZVAL_LONG(&_4$$3, 1);
		ZEPHIR_CALL_METHOD_CACHED(&_5$$3, &version, "getPart", &_zephir_call_cache[2], &_4$$3);
		zephir_check_call_status();
		zephir_memory_observe(&_6$$3);
		zephir_array_fetch_long(&_6$$3, &parts, 0, PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 280);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_memory_observe(&_7$$3);
		zephir_array_fetch_long(&_7$$3, &parts, 1, PH_NOISY, "phalcon/Support/Debug/ReportBuilder.zep", 280);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_8$$3);
		ZEPHIR_CONCAT_VSV(&_8$$3, &_6$$3, "_", &_7$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_FUNCTION(&_9$$3, "mb_strtolower", &_10, 9, &_8$$3);
		zephir_check_call_status();
		ZEPHIR_CONCAT_SVSVSVS(return_value, "https://docs.phalcon.io/", &_3$$3, ".", &_5$$3, "/api/", &_9$$3, "/");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	ZEPHIR_INIT_NVAR(&_0);
	object_init_ex(&_0, zephir_get_internal_ce(SL("reflectionclass")));
	zephir_constructor_start(&_0);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[3], &className_zv);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&reflection, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&_11, &reflection, "isInternal", &_zephir_call_cache[4]);
	zephir_check_call_status();
	if (ZEPHIR_IS_TRUE_IDENTICAL(&_11)) {
		ZEPHIR_CALL_FUNCTION(&_12$$4, "mb_strtolower", &_10, 9, &className_zv);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_13$$4);
		ZVAL_STRING(&_13$$4, "_");
		ZEPHIR_INIT_VAR(&_14$$4);
		ZVAL_STRING(&_14$$4, "-");
		ZEPHIR_INIT_VAR(&prepared);
		zephir_fast_str_replace(&prepared, &_13$$4, &_14$$4, &_12$$4);
		ZEPHIR_CONCAT_SVS(return_value, "https://secure.php.net/manual/en/class.", &prepared, ".php");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	RETURN_MM_NULL();
}

/**
 * @throws ReflectionException
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, resolveFunctionLink)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval functionName_zv, reflection, prepared, _0, _1, _2, _3;
	zend_string *functionName = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&functionName_zv);
	ZVAL_UNDEF(&reflection);
	ZVAL_UNDEF(&prepared);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(functionName)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_memory_observe(&functionName_zv);
	ZVAL_STR_COPY(&functionName_zv, functionName);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "phpFunctionExists", &_zephir_call_cache[0], &functionName_zv);
	zephir_check_call_status();
	if (!ZEPHIR_IS_TRUE_IDENTICAL(&_0)) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_VAR(&_1);
	object_init_ex(&_1, zephir_get_internal_ce(SL("reflectionfunction")));
	zephir_constructor_start(&_1);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_1, "__construct", &_zephir_call_cache[1], &functionName_zv);
	zephir_check_call_status();
	zephir_constructor_finish(&_1);
	ZEPHIR_CPY_WRT(&reflection, &_1);
	ZEPHIR_INIT_NVAR(&_1);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &reflection, "isInternal", &_zephir_call_cache[2]);
	zephir_check_call_status();
	if (!ZEPHIR_IS_TRUE_IDENTICAL(&_2)) {
		RETURN_MM_NULL();
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "_");
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "-");
	ZEPHIR_INIT_VAR(&prepared);
	zephir_fast_str_replace(&prepared, &_1, &_3, &functionName_zv);
	ZEPHIR_CONCAT_SVS(return_value, "https://secure.php.net/manual/en/function.", &prepared, ".php");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @param array       $collection
 * @param mixed       $index
 * @param mixed|null  $defaultValue
 * @param string|null $cast
 *
 * @return mixed|null
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, getArrVal)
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

/**
 * Find out whether an extension is loaded
 *
 * @param string $name
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.extension-loaded.php
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, phpExtensionLoaded)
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
	ZEPHIR_RETURN_CALL_FUNCTION("extension_loaded", NULL, 61, &name_zv);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Return true if the given function has been defined
 *
 * @param string $functionName
 *
 * @return bool
 *
 * @link https://php.net/manual/en/function.function-exists.php
 */
PHP_METHOD(Phalcon_Support_Debug_ReportBuilder, phpFunctionExists)
{
	zval functionName_zv;
	zend_string *functionName = NULL;

	ZVAL_UNDEF(&functionName_zv);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(functionName)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&functionName_zv, functionName);
	RETURN_BOOL((zephir_function_exists(&functionName_zv) == SUCCESS));
}

