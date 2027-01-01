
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
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/object.h"
#include "kernel/concat.h"
#include "kernel/operators.h"
#include "kernel/string.h"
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
 * Renders an ExceptionReport as the HTML debug page using embedded, overridable
 * template strings filled by the interpolator. All styling and interactivity
 * (theme, tabs, syntax highlighting, copy/editor links) are provided by the
 * external debug.css / debug.js assets.
 *
 * @phpstan-import-type support_debug_args from SupportTypes
 * @phpstan-import-type support_debug_fragment from SupportTypes
 * @phpstan-import-type support_debug_included_files from SupportTypes
 * @phpstan-import-type support_debug_previous from SupportTypes
 * @phpstan-import-type support_debug_superglobal from SupportTypes
 * @phpstan-import-type support_debug_variables from SupportTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Support_Debug_Renderer_HtmlRenderer)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Support\\Debug\\Renderer, HtmlRenderer, phalcon, support_debug_renderer_htmlrenderer, phalcon_support_debug_renderer_htmlrenderer_method_entry, 0);

	/**
	 * @phpstan-var support_debug_templates
	 */
	{
		zval _zc0;
		array_init_size(&_zc0, 1);
		zephir_declare_typed_property(phalcon_support_debug_renderer_htmlrenderer_ce, SL("templates"), &_zc0, ZEND_ACC_PROTECTED, MAY_BE_ARRAY, NULL, 0);
	}

	zend_class_implements(phalcon_support_debug_renderer_htmlrenderer_ce, 1, phalcon_contracts_support_debug_renderer_ce);
	return SUCCESS;
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getCssSources)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval uri_zv, _0, _1;
	zend_string *uri = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "cssLink");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getTemplate", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "uri"), &uri_zv, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "path"), SL("debug.css"));
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[1], &_0, &_2);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getJsSources)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval uri_zv, _0, _1;
	zend_string *uri = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&uri_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uri)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&uri_zv);
	ZVAL_STR_COPY(&uri_zv, uri);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "jsLink");
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getTemplate", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_2);
	zephir_create_array(&_2, 2, 0);
	zephir_array_update_key(&_2, ZEPHIR_INTERNED(_zephir_interned[0], "uri"), &uri_zv, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&_2, ZEPHIR_INTERNED(_zephir_interned[1], "path"), SL("debug.js"));
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[1], &_0, &_2);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getVersion)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zval _5;
	zval version, link, _0, _1, _2, _3, _4, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&version);
	ZVAL_UNDEF(&link);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_5);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);

	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_support_version_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	ZEPHIR_CPY_WRT(&version, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_RESOLVE_METHOD_CACHED(&version, "getPart", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZVAL_LONG(&_2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_1, &version, "getPart", &_zephir_call_cache[1], &_2);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&version, "getPart", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZVAL_LONG(&_2, 1);
	ZEPHIR_CALL_METHOD_CACHED(&_3, &version, "getPart", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&link);
	ZEPHIR_CONCAT_SVSVS(&link, "https://docs.phalcon.io/", &_1, ".", &_3, "/");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "version");
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "getTemplate", &_zephir_call_cache[3], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_5);
	zephir_create_array(&_5, 2, 0);
	zephir_array_update_key(&_5, ZEPHIR_INTERNED(_zephir_interned[0], "link"), &link, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_6, &version, "get", &_zephir_call_cache[4]);
	zephir_check_call_status();
	zephir_array_update_key(&_5, ZEPHIR_INTERNED(_zephir_interned[1], "version"), &_6, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[5], &_4, &_5);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, render)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[38];
	zval _14;
	zval _4, _8, _11;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *report, report_sub, className, escapedMessage, html, _0, _1, _2, _3, _5, _6, _7, _9, _10, _12, _13, _15, _16, _30, _31, _32, _33, _17$$3, _18$$3, _19$$3, _20$$3, _21$$3, _22$$3, _23$$3, _24$$3, _25$$3, _26$$3, _27$$3, _28$$3, _29$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&report_sub);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&escapedMessage);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_30);
	ZVAL_UNDEF(&_31);
	ZVAL_UNDEF(&_32);
	ZVAL_UNDEF(&_33);
	ZVAL_UNDEF(&_17$$3);
	ZVAL_UNDEF(&_18$$3);
	ZVAL_UNDEF(&_19$$3);
	ZVAL_UNDEF(&_20$$3);
	ZVAL_UNDEF(&_21$$3);
	ZVAL_UNDEF(&_22$$3);
	ZVAL_UNDEF(&_23$$3);
	ZVAL_UNDEF(&_24$$3);
	ZVAL_UNDEF(&_25$$3);
	ZVAL_UNDEF(&_26$$3);
	ZVAL_UNDEF(&_27$$3);
	ZVAL_UNDEF(&_28$$3);
	ZVAL_UNDEF(&_29$$3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_14);
	ZEND_TLS zend_string *_zephir_interned[8];
	ZEND_TLS zephir_method_cache _zephir_call_cache[35];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(report, phalcon_support_debug_report_exceptionreport_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 38, __func__);
	zephir_fetch_params(1, 1, 0, &report);
	ZEPHIR_CALL_METHOD_CACHED(&_0, report, "getClassName", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&className, this_ptr, "escapeString", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, report, "getMessage", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&escapedMessage, this_ptr, "escapeString", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "document");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "getTemplate", &_zephir_call_cache[4], &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_4);
	zephir_create_array(&_4, 3, 0);
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[0], "className"), &className, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[1], "escapedMessage"), &escapedMessage, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_6, report, "getUri", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getCssSources", &_zephir_call_cache[6], &_6);
	zephir_check_call_status();
	zephir_array_update_key(&_4, ZEPHIR_INTERNED(_zephir_interned[2], "cssSources"), &_5, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&html, this_ptr, "toInterpolate", &_zephir_call_cache[7], &_2, &_4);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "masthead");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "getTemplate", &_zephir_call_cache[8], &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_8);
	zephir_create_array(&_8, 1, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "getVersion", &_zephir_call_cache[9]);
	zephir_check_call_status();
	zephir_array_update_key(&_8, ZEPHIR_INTERNED(_zephir_interned[3], "version"), &_9, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "toInterpolate", &_zephir_call_cache[10], &_7, &_8);
	zephir_check_call_status();
	zephir_concat_self(&html, &_5);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "errorMain");
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "getTemplate", &_zephir_call_cache[11], &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_11);
	zephir_create_array(&_11, 6, 0);
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[0], "className"), &className, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[1], "escapedMessage"), &escapedMessage, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_13, report, "getFile", &_zephir_call_cache[12]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_12, this_ptr, "escapeString", &_zephir_call_cache[13], &_13);
	zephir_check_call_status();
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[4], "file"), &_12, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_12, report, "getLine", &_zephir_call_cache[14]);
	zephir_check_call_status();
	zephir_cast_to_string(&_14, &_12);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[5], "line"), &_14, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_3);
	ZEPHIR_GET_CONSTANT(&_3, "PHP_VERSION");
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[6], "phpVersion"), &_3, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_16, report, "getPreviousExceptions", &_zephir_call_cache[15]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_15, this_ptr, "renderPreviousExceptions", &_zephir_call_cache[16], &_16);
	zephir_check_call_status();
	zephir_array_update_key(&_11, ZEPHIR_INTERNED(_zephir_interned[7], "previous"), &_15, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_9, this_ptr, "toInterpolate", &_zephir_call_cache[17], &_10, &_11);
	zephir_check_call_status();
	zephir_concat_self(&html, &_9);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_15, report, "isShowBackTrace", &_zephir_call_cache[18]);
	zephir_check_call_status();
	if (ZEPHIR_IS_TRUE_IDENTICAL(&_15)) {
		ZEPHIR_CALL_METHOD_CACHED(&_17$$3, this_ptr, "renderTabs", &_zephir_call_cache[19], report);
		zephir_check_call_status();
		zephir_concat_self(&html, &_17$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_19$$3, report, "getBacktrace", &_zephir_call_cache[20]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_18$$3, this_ptr, "renderBacktrace", &_zephir_call_cache[21], &_19$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_18$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_21$$3, report, "getRequest", &_zephir_call_cache[22]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_22$$3);
		ZVAL_STRING(&_22$$3, "request");
		ZEPHIR_CALL_METHOD_CACHED(&_20$$3, this_ptr, "renderSuperglobal", &_zephir_call_cache[23], &_22$$3, &_21$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_20$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_24$$3, report, "getServer", &_zephir_call_cache[24]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_22$$3);
		ZVAL_STRING(&_22$$3, "server");
		ZEPHIR_CALL_METHOD_CACHED(&_23$$3, this_ptr, "renderSuperglobal", &_zephir_call_cache[25], &_22$$3, &_24$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_23$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_26$$3, report, "getIncludedFiles", &_zephir_call_cache[26]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_25$$3, this_ptr, "renderIncludedFiles", &_zephir_call_cache[27], &_26$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_25$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_27$$3, this_ptr, "renderMemory", &_zephir_call_cache[28], report);
		zephir_check_call_status();
		zephir_concat_self(&html, &_27$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_29$$3, report, "getVariables", &_zephir_call_cache[29]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_28$$3, this_ptr, "renderVariables", &_zephir_call_cache[30], &_29$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_28$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "wrapClose");
	ZEPHIR_CALL_METHOD_CACHED(&_30, this_ptr, "getTemplate", &_zephir_call_cache[31], &_3);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_32, report, "getUri", &_zephir_call_cache[32]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_31, this_ptr, "getJsSources", &_zephir_call_cache[33], &_32);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_3);
	ZVAL_STRING(&_3, "documentClose");
	ZEPHIR_CALL_METHOD_CACHED(&_33, this_ptr, "getTemplate", &_zephir_call_cache[34], &_3);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VVVV(return_value, &html, &_30, &_31, &_33);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Returns the embedded default template for the given name.
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, defaultTemplate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _1;
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval name_zv, defaults, template;
	zend_string *name = NULL;

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&defaults);
	ZVAL_UNDEF(&template);
	ZVAL_UNDEF(&_0);
	ZEND_TLS zend_string *_zephir_interned[26];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&defaults);
	zephir_create_array(&defaults, 26, 0);
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[0], "cssLink"), SL("\n    <link href='%uri%%path%'\n          rel='stylesheet'\n          type='text/css' />"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[1], "jsLink"), SL("\n    <script src='%uri%%path%'></script>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[2], "version"), SL("<a class='version-badge' href='%link%' target='_new'><b>v%version%</b></a>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[3], "document"), SL("<!DOCTYPE html>\n<html lang='en' data-theme='light'>\n<head>\n    <meta charset='utf-8'>\n    <meta name='viewport' content='width=device-width, initial-scale=1'>\n    <title>%className%:%escapedMessage%</title>%cssSources%\n</head>\n<body>\n<div class='wrap'>"));
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_CONCAT_SSS(&_0, "\n    <div class='masthead'>\n        <div class='brand'><img class='logo'", " src='https://assets.phalcon.io/phalcon/images/svg/logo--tablet.svg'", " alt='Phalcon' /><span>Phalcon Debug</span></div>\n        <div class='actions-top'>\n            <button class='btn' data-action='copy-trace'>Copy trace</button>\n            <button class='btn' data-action='toggle-theme' title='Toggle theme'>Theme</button>\n            %version%\n        </div>\n    </div>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&defaults, ZEPHIR_INTERNED(_zephir_interned[4], "masthead"), &_0, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[5], "errorMain"), SL("\n    <div class='error-card'>\n        <span class='error-type'>%className%</span>\n        <h1 class='error-message'>%escapedMessage%</h1>\n        <div class='meta'>\n            <span class='item'><code>%file%</code> : <code>%line%</code></span>\n            <span class='sep'>|</span><span class='item'>PHP <code>%phpVersion%</code></span>\n        </div>%previous%\n    </div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[6], "previousException"), SL("\n        <div class='meta'>\n            <span class='item'>Previous: <code>%className%</code> %escapedMessage%</span>\n            <span class='sep'>|</span><span class='item'><code>%file%</code> : <code>%line%</code></span>\n        </div>"));
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_SS(&_0, "\n    <div class='tabs' role='tablist'>\n        <button class='tab is-active' data-tab='backtrace'>Backtrace ", "<span class='count'>%backtraceCount%</span></button>\n        <button class='tab' data-tab='request'>Request <span class='count'>%requestCount%</span></button>\n        <button class='tab' data-tab='server'>Server <span class='count'>%serverCount%</span></button>\n        <button class='tab' data-tab='files'>Included Files <span class='count'>%filesCount%</span></button>\n        <button class='tab' data-tab='memory'>Memory</button>%variablesTab%\n    </div>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&defaults, ZEPHIR_INTERNED(_zephir_interned[7], "tabs"), &_0, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[8], "variablesTab"), SL("\n        <button class='tab' data-tab='variables'>Variables <span class='count'>%variablesCount%</span></button>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[9], "backtracePanel"), SL("\n    <div class='panel is-active' id='backtrace'>\n        <div class='bt-tools'>\n            <button class='btn' data-action='expand-all'>Expand all</button>\n            <button class='btn' data-action='collapse-all'>Collapse all</button>\n        </div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[10], "panelOpen"), SL("\n    <div class='panel' id='%id%'>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[11], "panelClose"), SL("\n    </div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[12], "wrapClose"), SL("\n</div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[13], "documentClose"), SL("\n</body>\n</html>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[14], "frameOpen"), SL("\n        <details class='frame %appClass%'%open%>\n            <summary><div class='frame-head'>\n                <span class='frame-num'>#%num%</span>\n                <span class='frame-call'>%signature%</span>%appTag%\n                <span class='chev'>&#9656;</span>\n            </div></summary>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[15], "appTag"), SL("<span class='tag-app'>app</span>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[16], "frameFile"), SL("\n            <div class='frame-file' data-file='%file%' data-line='%line%'>\n                <span class='path'><b>%file%</b> : %line%</span>\n            </div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[17], "frameClose"), SL("\n        </details>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[18], "codeOpen"), SL("\n            <div class='code'><table>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[19], "codeRow"), SL("<tr%hlClass%><td class='ln'>%num%</td><td class='src'>%src%</td></tr>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[20], "codeClose"), SL("</table></div>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[21], "link"), SL("<a href='%url%' target='_new'>%name%</a>"));
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_SS(&_0, "<table class='grid'><thead><tr><th>%headerOne%</th><th>%headerTwo%</th></tr>", "</thead><tbody>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&defaults, ZEPHIR_INTERNED(_zephir_interned[22], "tableOpen"), &_0, PH_COPY | PH_SEPARATE);
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[23], "gridRow"), SL("<tr><td class='k'>%key%</td><td class='v'>%value%</td></tr>"));
	zephir_array_add_key_stringl(&defaults, ZEPHIR_INTERNED(_zephir_interned[24], "tableClose"), SL("</tbody></table>"));
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CONCAT_SSS(&_0, "\n        <div class='stats'>\n            <div class='stat'><div class='label'>Memory usage (real)</div>", "<div class='value'>%memory% <small>MB</small></div></div>\n            <div class='stat'><div class='label'>Peak usage</div>", "<div class='value'>%peak% <small>MB</small></div></div>\n        </div>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&defaults, ZEPHIR_INTERNED(_zephir_interned[25], "memory"), &_0, PH_COPY | PH_SEPARATE);
	zephir_memory_observe(&template);
	_1 = zephir_array_isset_fetch(&template, &defaults, &name_zv, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_1) {
		RETURN_CCTOR(&template);
	}
	RETURN_MM_STRING("");
}

/**
 * Escapes a string with htmlentities
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, escapeString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval value_zv, _0, _1, _2, _3, _4;
	zend_string *value = NULL;

	ZVAL_UNDEF(&value_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(value)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_memory_observe(&value_zv);
	ZVAL_STR_COPY(&value_zv, value);
	ZEPHIR_INIT_VAR(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "\n");
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "\\n");
	zephir_fast_str_replace(&_0, &_1, &_2, &value_zv);
	ZVAL_LONG(&_3, (3 | 8));
	ZEPHIR_INIT_VAR(&_4);
	ZVAL_STRING(&_4, "utf-8");
	ZEPHIR_RETURN_CALL_FUNCTION("htmlentities", NULL, 271, &_0, &_3, &_4);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Produces a recursive representation of an array
 *
 * @phpstan-param support_debug_args $arguments
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getArrayDump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[16];
	zval _1$$4, _12$$5;
	zephir_foreach_cursor _6;
	HashPosition _3;
	zend_bool _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long number = 0, ZEPHIR_LAST_CALL_STATUS;
	zval *arguments_param = NULL, *number_param = NULL, numberArguments, dump, varDump, key, value, _2, *_4, _5, _7$$8, _8$$8, _9$$9, _10$$9, _11$$5, _13$$5;
	zval arguments;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&numberArguments);
	ZVAL_UNDEF(&dump);
	ZVAL_UNDEF(&varDump);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7$$8);
	ZVAL_UNDEF(&_8$$8);
	ZVAL_UNDEF(&_9$$9);
	ZVAL_UNDEF(&_10$$9);
	ZVAL_UNDEF(&_11$$5);
	ZVAL_UNDEF(&_13$$5);
	ZVAL_UNDEF(&_1$$4);
	ZVAL_UNDEF(&_12$$5);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 2)
		ZEPHIR_Z_PARAM_ARRAY(arguments, arguments_param)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(number)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 16, __func__);
	zephir_fetch_params(1, 1, 1, &arguments_param, &number_param);
	zephir_get_arrval(&arguments, arguments_param);
	ZEPHIR_INIT_VAR(&numberArguments);
	ZVAL_LONG(&numberArguments, zephir_fast_count_int(&arguments));
	_0 = number >= 3;
	if (!(_0)) {
		_0 = ZEPHIR_IS_LONG(&numberArguments, 0);
	}
	if (_0) {
		RETURN_MM_NULL();
	}
	if (ZEPHIR_GE_LONG(&numberArguments, 10)) {
		zephir_cast_to_string(&_1$$4, &numberArguments);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&_1$$4);
	}
	ZEPHIR_INIT_VAR(&dump);
	array_init(&dump);
	ZEPHIR_INIT_NVAR(&_2);
	_3 = zephir_foreach_init(&_2, &arguments, 0);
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
			if (ZEPHIR_IS_STRING_IDENTICAL(&value, "")) {
				ZEPHIR_INIT_NVAR(&varDump);
				ZVAL_STRING(&varDump, "(empty string)");
			} else if (zephir_is_scalar(&value)) {
				ZEPHIR_CALL_METHOD_CACHED(&varDump, this_ptr, "escapeString", &_zephir_call_cache[0], &value);
				zephir_check_call_status();
			} else if (Z_TYPE_P(&value) == IS_ARRAY) {
				ZVAL_LONG(&_8$$8, (number + 1));
				ZEPHIR_CALL_METHOD_CACHED(&_7$$8, this_ptr, "getArrayDump", &_zephir_call_cache[1], &value, &_8$$8);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&varDump);
				ZEPHIR_CONCAT_SVS(&varDump, "Array(", &_7$$8, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (Z_TYPE_P(&value) == IS_OBJECT) {
				ZEPHIR_INIT_NVAR(&_10$$9);
				zephir_get_class(&_10$$9, &value, 0);
				ZEPHIR_CALL_METHOD_CACHED(&_9$$9, this_ptr, "escapeString", &_zephir_call_cache[2], &_10$$9);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&varDump);
				ZEPHIR_CONCAT_SVS(&varDump, "Object(", &_9$$9, ")");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
			} else if (Z_TYPE_P(&value) == IS_NULL) {
				ZEPHIR_INIT_NVAR(&varDump);
				ZVAL_STRING(&varDump, "null");
			} else {
				ZEPHIR_CPY_WRT(&varDump, &value);
			}
			zephir_cast_to_string(&_12$$5, &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_11$$5, this_ptr, "escapeString", &_zephir_call_cache[3], &_12$$5);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_13$$5);
			ZEPHIR_CONCAT_SVSV(&_13$$5, "[", &_11$$5, "] =&gt; ", &varDump);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_append(&dump, &_13$$5, PH_SEPARATE, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 219);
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
	zephir_fast_join_str(return_value, SL(", "), &dump);
	RETURN_MM();
}

/**
 * Produces a string representation of a variable
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getVarDump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0$$6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *variable, variable_sub, _1$$8;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&_1$$8);
	ZVAL_UNDEF(&_0$$6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ZVAL(variable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);
	zephir_fetch_params(1, 1, 0, &variable);
	if (ZEPHIR_IS_TRUE_IDENTICAL(variable)) {
		RETURN_MM_STRING("true");
	}
	if (ZEPHIR_IS_FALSE_IDENTICAL(variable)) {
		RETURN_MM_STRING("false");
	}
	if (Z_TYPE_P(variable) == IS_STRING) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "escapeString", &_zephir_call_cache[0], variable);
		zephir_check_call_status();
		RETURN_MM();
	}
	if (zephir_is_scalar(variable)) {
		zephir_cast_to_string(&_0$$6, variable);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_CTOR(&_0$$6);
	}
	if (Z_TYPE_P(variable) == IS_OBJECT) {
		ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "dumpObject", &_zephir_call_cache[1], variable);
		zephir_check_call_status();
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_ARRAY) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$8, this_ptr, "getArrayDump", &_zephir_call_cache[2], variable);
		zephir_check_call_status();
		ZEPHIR_CONCAT_SVS(return_value, "Array(", &_1$$8, ")");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		RETURN_MM();
	}
	if (Z_TYPE_P(variable) == IS_NULL) {
		RETURN_MM_STRING("null");
	}
	zephir_gettype(return_value, variable);
	RETURN_MM();
}

/**
 * Returns true when the dump() method of the object is public, is not
 * static, and has no required parameters
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, canCallDump)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zend_bool _3, _5;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *variable, variable_sub, method, _0, _1, _2, _4, _6;

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT(variable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &variable);
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, zephir_get_internal_ce(SL("reflectionmethod")));
	zephir_constructor_start(&_0);
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "dump");
	ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0], variable, &_1);
	zephir_check_call_status();
	zephir_constructor_finish(&_0);
	ZEPHIR_CPY_WRT(&method, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_CALL_METHOD_CACHED(&_2, &method, "isPublic", &_zephir_call_cache[1]);
	zephir_check_call_status();
	_3 = ZEPHIR_IS_TRUE_IDENTICAL(&_2);
	if (_3) {
		ZEPHIR_CALL_METHOD_CACHED(&_4, &method, "isStatic", &_zephir_call_cache[2]);
		zephir_check_call_status();
		_3 = !ZEPHIR_IS_TRUE_IDENTICAL(&_4);
	}
	_5 = _3;
	if (_5) {
		ZEPHIR_CALL_METHOD_CACHED(&_6, &method, "getNumberOfRequiredParameters", &_zephir_call_cache[3]);
		zephir_check_call_status();
		_5 = ZEPHIR_IS_LONG_IDENTICAL(&_6, 0);
	}
	RETURN_MM_BOOL(_5);
}

/**
 * Uses the result of dump() only if it is an array
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, dumpObject)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[6];
	zend_bool _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *variable, variable_sub, className, dumpedObject, _0, _2, _3$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variable_sub);
	ZVAL_UNDEF(&className);
	ZVAL_UNDEF(&dumpedObject);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3$$4);
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT(variable)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 6, __func__);
	zephir_fetch_params(1, 1, 0, &variable);
	ZEPHIR_INIT_VAR(&_0);
	zephir_get_class(&_0, variable, 0);
	ZEPHIR_CALL_METHOD_CACHED(&className, this_ptr, "escapeString", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	_1 = (zephir_method_exists_ex(variable, ZEND_STRL("dump")) == SUCCESS);
	if (_1) {
		ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "canCallDump", &_zephir_call_cache[1], variable);
		zephir_check_call_status();
		_1 = zephir_is_true(&_2);
	}
	if (_1) {
		ZEPHIR_CALL_METHOD_CACHED(&dumpedObject, variable, "dump", &_zephir_call_cache[2]);
		zephir_check_call_status();
		if (Z_TYPE_P(&dumpedObject) == IS_ARRAY) {
			ZEPHIR_CALL_METHOD_CACHED(&_3$$4, this_ptr, "getArrayDump", &_zephir_call_cache[3], &dumpedObject);
			zephir_check_call_status();
			ZEPHIR_CONCAT_SVSVS(return_value, "Object(", &className, ": ", &_3$$4, ")");
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			RETURN_MM();
		}
	}
	ZEPHIR_CONCAT_SVS(return_value, "Object(", &className, ")");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, formatBytes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[2];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *bytes_param = NULL, amount, _0;
	zend_long bytes, ZEPHIR_LAST_CALL_STATUS;

	ZVAL_UNDEF(&amount);
	ZVAL_UNDEF(&_0);
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(bytes)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 2, __func__);
	zephir_fetch_params(1, 1, 0, &bytes_param);
	ZEPHIR_INIT_VAR(&amount);
	zephir_div_long_long(&amount, bytes, 1048576);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZVAL_LONG(&_0, 1);
	ZEPHIR_RETURN_CALL_FUNCTION("number_format", NULL, 273, &amount, &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Frames whose file lives outside a vendor directory are application code.
 * The check also finds the Windows form, `\vendor\`.
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, isApp)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[5];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval file_zv, _0, _1, _3, _4;
	zend_string *file = NULL;

	ZVAL_UNDEF(&file_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	bool is_null_true = 1;
	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_STR_OR_NULL(file)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 5, __func__);
	if (!file) {
		ZVAL_NULL(&file_zv);
	} else {
		zephir_memory_observe(&file_zv);
	ZVAL_STR_COPY(&file_zv, file);
	}
	if (Z_TYPE_P(&file_zv) == IS_NULL) {
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "/vendor/");
	ZEPHIR_INIT_VAR(&_1);
	zephir_fast_strpos(&_1, &file_zv, &_0, 0 );
	_2 = ZEPHIR_IS_FALSE_IDENTICAL(&_1);
	if (_2) {
		ZEPHIR_INIT_VAR(&_3);
		ZVAL_STRING(&_3, "\\vendor\\");
		ZEPHIR_INIT_VAR(&_4);
		zephir_fast_strpos(&_4, &file_zv, &_3, 0 );
		_2 = ZEPHIR_IS_FALSE_IDENTICAL(&_4);
	}
	RETURN_MM_BOOL(_2);
}

/**
 * @param BacktraceItem[] $backtrace
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderBacktrace)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_foreach_cursor _4;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *backtrace_param = NULL, html, index, item, _0, *_2, _3, _6, _7, _5$$3;
	zval backtrace;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&backtrace);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&index);
	ZVAL_UNDEF(&item);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_5$$3);
	ZEND_TLS zephir_method_cache _zephir_call_cache[3];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(backtrace, backtrace_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	zephir_fetch_params(1, 1, 0, &backtrace_param);
	zephir_get_arrval(&backtrace, backtrace_param);
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "backtracePanel");
	ZEPHIR_CALL_METHOD_CACHED(&html, this_ptr, "getTemplate", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &backtrace, 0);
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
		ZEPHIR_INIT_NVAR(&item);
		ZVAL_COPY_DEREF(&item, _2);
		ZEPHIR_INIT_NVAR(&index);
		ZVAL_COPY_VALUE(&index, &_3);
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "renderTraceItem", &_zephir_call_cache[1], &index, &item);
			zephir_check_call_status();
			zephir_concat_self(&html, &_5$$3);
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
	ZEPHIR_INIT_VAR(&_7);
	ZVAL_STRING(&_7, "panelClose");
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "getTemplate", &_zephir_call_cache[2], &_7);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &html, &_6);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @phpstan-param support_debug_fragment $fragment
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderFragment)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[25];
	zval _12$$3;
	zend_bool _1, _4$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_18 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *fragment_param = NULL, firstLine, lastLine, line, lines, html, counter, currentLine, _0, _19, _2$$3, _3$$3, _5$$3, _6$$3, _7$$3, _8$$3, _9$$3, _11$$3, _13$$3, _14$$3, _15$$3, _16$$3, _17$$3;
	zval fragment, _10$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&fragment);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&firstLine);
	ZVAL_UNDEF(&lastLine);
	ZVAL_UNDEF(&line);
	ZVAL_UNDEF(&lines);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&counter);
	ZVAL_UNDEF(&currentLine);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_17$$3);
	ZVAL_UNDEF(&_12$$3);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[4];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(fragment, fragment_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 25, __func__);
	zephir_fetch_params(1, 1, 0, &fragment_param);
	zephir_get_arrval(&fragment, fragment_param);
	zephir_memory_observe(&firstLine);
	zephir_array_fetch_key(&firstLine, &fragment, ZEPHIR_INTERNED(_zephir_interned[0], "firstLine"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 342);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&lastLine);
	zephir_array_fetch_key(&lastLine, &fragment, ZEPHIR_INTERNED(_zephir_interned[1], "lastLine"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 343);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&line);
	zephir_array_fetch_key(&line, &fragment, ZEPHIR_INTERNED(_zephir_interned[2], "line"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 344);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_memory_observe(&lines);
	zephir_array_fetch_key(&lines, &fragment, ZEPHIR_INTERNED(_zephir_interned[3], "lines"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 345);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	ZVAL_STRING(&_0, "codeOpen");
	ZEPHIR_CALL_METHOD_CACHED(&html, this_ptr, "getTemplate", &_zephir_call_cache[0], &_0);
	zephir_check_call_status();
	ZEPHIR_CPY_WRT(&counter, &firstLine);
	while (1) {
		_1 = ZEPHIR_LE(&counter, &lastLine);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (!(_1)) {
			break;
		}
		ZEPHIR_INIT_NVAR(&_2$$3);
		ZEPHIR_INIT_NVAR(&_3$$3);
		zephir_sub_zval_long(&_3$$3, &counter, 1);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_4$$3 = zephir_array_isset_value(&lines, &_3$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		if (_4$$3) {
			ZEPHIR_OBS_NVAR(&_2$$3);
			ZEPHIR_INIT_NVAR(&_5$$3);
			zephir_sub_zval_long(&_5$$3, &counter, 1);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_fetch(&_2$$3, &lines, &_5$$3, PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 351);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		} else {
			ZEPHIR_INIT_NVAR(&_2$$3);
			ZVAL_STRING(&_2$$3, "");
		}
		ZEPHIR_INIT_NVAR(&_6$$3);
		ZVAL_STRING(&_6$$3, "\r\n");
		ZEPHIR_INIT_NVAR(&currentLine);
		zephir_fast_trim(&currentLine, &_2$$3, &_6$$3, ZEPHIR_TRIM_RIGHT);
		ZEPHIR_INIT_NVAR(&_9$$3);
		ZVAL_STRING(&_9$$3, "codeRow");
		ZEPHIR_CALL_METHOD_CACHED(&_8$$3, this_ptr, "getTemplate", &_zephir_call_cache[1], &_9$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_10$$3);
		zephir_create_array(&_10$$3, 3, 0);
		ZEPHIR_INIT_NVAR(&_11$$3);
		if (ZEPHIR_IS_IDENTICAL(&counter, &line)) {
			ZEPHIR_INIT_NVAR(&_11$$3);
			ZVAL_STRING(&_11$$3, " class='hl'");
		} else {
			ZEPHIR_INIT_NVAR(&_11$$3);
			ZVAL_STRING(&_11$$3, "");
		}
		zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[4], "hlClass"), &_11$$3, PH_COPY | PH_SEPARATE);
		zephir_cast_to_string(&_12$$3, &counter);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[5], "num"), &_12$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_INIT_NVAR(&_9$$3);
		ZEPHIR_INIT_NVAR(&_13$$3);
		ZVAL_STRING(&_13$$3, "\t");
		ZEPHIR_INIT_NVAR(&_14$$3);
		ZVAL_STRING(&_14$$3, "  ");
		zephir_fast_str_replace(&_9$$3, &_13$$3, &_14$$3, &currentLine);
		ZVAL_LONG(&_15$$3, (3 | 8));
		ZEPHIR_INIT_NVAR(&_16$$3);
		ZVAL_STRING(&_16$$3, "UTF-8");
		ZEPHIR_CALL_FUNCTION(&_17$$3, "htmlentities", &_18, 271, &_9$$3, &_15$$3, &_16$$3);
		zephir_check_call_status();
		zephir_array_update_key(&_10$$3, ZEPHIR_INTERNED(_zephir_interned[6], "src"), &_17$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_7$$3, this_ptr, "toInterpolate", &_zephir_call_cache[2], &_8$$3, &_10$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_7$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		SEPARATE_ZVAL(&counter);
		zephir_increment(&counter);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_INIT_NVAR(&_0);
	ZVAL_STRING(&_0, "codeClose");
	ZEPHIR_CALL_METHOD_CACHED(&_19, this_ptr, "getTemplate", &_zephir_call_cache[3], &_0);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &html, &_19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @phpstan-param support_debug_included_files $files
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderIncludedFiles)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[21];
	zval _15$$3;
	zephir_foreach_cursor _10;
	HashPosition _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *files_param = NULL, html, key, value, _0, _1, _2, _4, _5, *_8, _9, _17, _18, _19, _11$$3, _12$$3, _13$$3, _16$$3;
	zval files, _3, _6, _14$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&files);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_16$$3);
	ZVAL_UNDEF(&_15$$3);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(files, files_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 21, __func__);
	zephir_fetch_params(1, 1, 0, &files_param);
	zephir_get_arrval(&files, files_param);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "panelOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getTemplate", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_array_add_key_stringl(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "id"), SL("files"));
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "toInterpolate", &_zephir_call_cache[1], &_1, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "tableOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getTemplate", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "headerOne"), SL("#"));
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "headerTwo"), SL("Path"));
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "toInterpolate", &_zephir_call_cache[3], &_5, &_6);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&html);
	ZEPHIR_CONCAT_VV(&html, &_0, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	_7 = zephir_foreach_init(&_2, &files, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_2, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_2, &_10, 0, &_9);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _8);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_9);
			ZEPHIR_INIT_NVAR(&_13$$3);
			ZVAL_STRING(&_13$$3, "gridRow");
			ZEPHIR_CALL_METHOD_CACHED(&_12$$3, this_ptr, "getTemplate", &_zephir_call_cache[4], &_13$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_14$$3);
			zephir_create_array(&_14$$3, 2, 0);
			zephir_cast_to_string(&_15$$3, &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_14$$3, ZEPHIR_INTERNED(_zephir_interned[3], "key"), &_15$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_16$$3, this_ptr, "escapeString", &_zephir_call_cache[5], &value);
			zephir_check_call_status();
			zephir_array_update_key(&_14$$3, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_16$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_11$$3, this_ptr, "toInterpolate", &_zephir_call_cache[6], &_12$$3, &_14$$3);
			zephir_check_call_status();
			zephir_concat_self(&html, &_11$$3);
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
	ZEPHIR_INIT_VAR(&_18);
	ZVAL_STRING(&_18, "tableClose");
	ZEPHIR_CALL_METHOD_CACHED(&_17, this_ptr, "getTemplate", &_zephir_call_cache[7], &_18);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_18);
	ZVAL_STRING(&_18, "panelClose");
	ZEPHIR_CALL_METHOD_CACHED(&_19, this_ptr, "getTemplate", &_zephir_call_cache[8], &_18);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VVV(return_value, &html, &_17, &_19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderMemory)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zval _3, _6;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *report, report_sub, _0, _1, _2, _4, _5, _7, _8, _9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&report_sub);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_TLS zephir_method_cache _zephir_call_cache[9];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(report, phalcon_support_debug_report_exceptionreport_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	zephir_fetch_params(1, 1, 0, &report);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "panelOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getTemplate", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_array_add_key_stringl(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "id"), SL("memory"));
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "toInterpolate", &_zephir_call_cache[1], &_1, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "memory");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getTemplate", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	ZEPHIR_CALL_METHOD_CACHED(&_8, report, "getMemoryUsage", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "formatBytes", &_zephir_call_cache[4], &_8);
	zephir_check_call_status();
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "memory"), &_7, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_9, report, "getPeakMemoryUsage", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "formatBytes", &_zephir_call_cache[6], &_9);
	zephir_check_call_status();
	zephir_array_update_key(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "peak"), &_7, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "toInterpolate", &_zephir_call_cache[7], &_5, &_6);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "panelClose");
	ZEPHIR_CALL_METHOD_CACHED(&_7, this_ptr, "getTemplate", &_zephir_call_cache[8], &_2);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VVV(return_value, &_0, &_4, &_7);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @phpstan-param list<support_debug_previous> $previousExceptions
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderPreviousExceptions)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[14];
	zval _13$$3;
	zephir_foreach_cursor _3;
	HashPosition _1;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *previousExceptions_param = NULL, html, previous, _0, *_2, _4$$3, _5$$3, _6$$3, _8$$3, _9$$3, _10$$3, _11$$3, _12$$3;
	zval previousExceptions, _7$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&previousExceptions);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&previous);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(previousExceptions, previousExceptions_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 14, __func__);
	zephir_fetch_params(1, 1, 0, &previousExceptions_param);
	zephir_get_arrval(&previousExceptions, previousExceptions_param);
	ZEPHIR_INIT_VAR(&html);
	ZVAL_STRING(&html, "");
	ZEPHIR_INIT_NVAR(&_0);
	_1 = zephir_foreach_init(&_0, &previousExceptions, 0);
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
		ZEPHIR_INIT_NVAR(&previous);
		ZVAL_COPY_DEREF(&previous, _2);
			ZEPHIR_INIT_NVAR(&_6$$3);
			ZVAL_STRING(&_6$$3, "previousException");
			ZEPHIR_CALL_METHOD_CACHED(&_5$$3, this_ptr, "getTemplate", &_zephir_call_cache[0], &_6$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_7$$3);
			zephir_create_array(&_7$$3, 4, 0);
			ZEPHIR_OBS_NVAR(&_9$$3);
			zephir_array_fetch_key(&_9$$3, &previous, ZEPHIR_INTERNED(_zephir_interned[0], "className"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 423);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, this_ptr, "escapeString", &_zephir_call_cache[1], &_9$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[0], "className"), &_8$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_10$$3);
			zephir_array_fetch_key(&_10$$3, &previous, ZEPHIR_INTERNED(_zephir_interned[1], "message"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 424);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, this_ptr, "escapeString", &_zephir_call_cache[2], &_10$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[2], "escapedMessage"), &_8$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_11$$3);
			zephir_array_fetch_key(&_11$$3, &previous, ZEPHIR_INTERNED(_zephir_interned[3], "file"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 425);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_8$$3, this_ptr, "escapeString", &_zephir_call_cache[3], &_11$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[3], "file"), &_8$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_12$$3);
			zephir_array_fetch_key(&_12$$3, &previous, ZEPHIR_INTERNED(_zephir_interned[4], "line"), PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 427);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_cast_to_string(&_13$$3, &_12$$3);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_key(&_7$$3, ZEPHIR_INTERNED(_zephir_interned[4], "line"), &_13$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_4$$3, this_ptr, "toInterpolate", &_zephir_call_cache[4], &_5$$3, &_7$$3);
			zephir_check_call_status();
			zephir_concat_self(&html, &_4$$3);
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
	RETURN_CCTOR(&html);
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderSignature)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[30];
	zephir_foreach_cursor _19$$8;
	HashPosition _17$$8;
	zval _4$$4, _12$$6;
	zval _7$$3, _8$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *item, item_sub, html, name, link, classHtml, fnName, fnLink, functionHtml, arguments, argument, _0, _9, _13, _14, _1$$3, _5$$3, _6$$3, _2$$4, _3$$4, _10$$6, _11$$6, _15$$8, _16$$8, *_18$$8, _21$$8, _22$$8, _20$$9;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&item_sub);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&name);
	ZVAL_UNDEF(&link);
	ZVAL_UNDEF(&classHtml);
	ZVAL_UNDEF(&fnName);
	ZVAL_UNDEF(&fnLink);
	ZVAL_UNDEF(&functionHtml);
	ZVAL_UNDEF(&arguments);
	ZVAL_UNDEF(&argument);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_5$$3);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_2$$4);
	ZVAL_UNDEF(&_3$$4);
	ZVAL_UNDEF(&_10$$6);
	ZVAL_UNDEF(&_11$$6);
	ZVAL_UNDEF(&_15$$8);
	ZVAL_UNDEF(&_16$$8);
	ZVAL_UNDEF(&_21$$8);
	ZVAL_UNDEF(&_22$$8);
	ZVAL_UNDEF(&_20$$9);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_4$$4);
	ZVAL_UNDEF(&_12$$6);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(item, phalcon_support_debug_report_backtraceitem_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 30, __func__);
	zephir_fetch_params(1, 1, 0, &item);
	ZEPHIR_INIT_VAR(&html);
	ZVAL_STRING(&html, "");
	ZEPHIR_CALL_METHOD_CACHED(&_0, item, "getClassName", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (Z_TYPE_P(&_0) != IS_NULL) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, item, "getClassName", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&name, this_ptr, "escapeString", &_zephir_call_cache[2], &_1$$3);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&link, item, "getClassLink", &_zephir_call_cache[3]);
		zephir_check_call_status();
		if (Z_TYPE_P(&link) != IS_NULL) {
			ZEPHIR_INIT_VAR(&_3$$4);
			ZVAL_STRING(&_3$$4, "link");
			ZEPHIR_CALL_METHOD_CACHED(&_2$$4, this_ptr, "getTemplate", &_zephir_call_cache[4], &_3$$4);
			zephir_check_call_status();
			ZEPHIR_INIT_VAR(&_4$$4);
			zephir_create_array(&_4$$4, 2, 0);
			zephir_array_update_key(&_4$$4, ZEPHIR_INTERNED(_zephir_interned[0], "url"), &link, PH_COPY | PH_SEPARATE);
			zephir_array_update_key(&_4$$4, ZEPHIR_INTERNED(_zephir_interned[1], "name"), &name, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&classHtml, this_ptr, "toInterpolate", &_zephir_call_cache[5], &_2$$4, &_4$$4);
			zephir_check_call_status();
		} else {
			ZEPHIR_CPY_WRT(&classHtml, &name);
		}
		ZEPHIR_INIT_VAR(&_5$$3);
		ZEPHIR_CONCAT_SVS(&_5$$3, "<span class='cls'>", &classHtml, "</span>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&html, &_5$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&_6$$3, item, "getType", &_zephir_call_cache[6]);
		zephir_check_call_status();
		zephir_cast_to_string(&_7$$3, &_6$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_8$$3);
		ZEPHIR_CONCAT_SVS(&_8$$3, "<span class='op'>", &_7$$3, "</span>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&html, &_8$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	ZEPHIR_CALL_METHOD_CACHED(&_9, item, "getFunctionName", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&fnName, this_ptr, "escapeString", &_zephir_call_cache[8], &_9);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&fnLink, item, "getFunctionLink", &_zephir_call_cache[9]);
	zephir_check_call_status();
	if (Z_TYPE_P(&fnLink) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_11$$6);
		ZVAL_STRING(&_11$$6, "link");
		ZEPHIR_CALL_METHOD_CACHED(&_10$$6, this_ptr, "getTemplate", &_zephir_call_cache[10], &_11$$6);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_12$$6);
		zephir_create_array(&_12$$6, 2, 0);
		zephir_array_update_key(&_12$$6, ZEPHIR_INTERNED(_zephir_interned[0], "url"), &fnLink, PH_COPY | PH_SEPARATE);
		zephir_array_update_key(&_12$$6, ZEPHIR_INTERNED(_zephir_interned[1], "name"), &fnName, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&functionHtml, this_ptr, "toInterpolate", &_zephir_call_cache[11], &_10$$6, &_12$$6);
		zephir_check_call_status();
	} else {
		ZEPHIR_CPY_WRT(&functionHtml, &fnName);
	}
	ZEPHIR_INIT_VAR(&_13);
	ZEPHIR_CONCAT_SVS(&_13, "<span class='fn'>", &functionHtml, "</span>");
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_concat_self(&html, &_13);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_14, item, "hasArgs", &_zephir_call_cache[12]);
	zephir_check_call_status();
	if (ZEPHIR_IS_TRUE_IDENTICAL(&_14)) {
		ZEPHIR_INIT_VAR(&arguments);
		array_init(&arguments);
		ZEPHIR_CALL_METHOD_CACHED(&_15$$8, item, "getArgs", &_zephir_call_cache[13]);
		zephir_check_call_status();
		ZEPHIR_INIT_NVAR(&_16$$8);
		_17$$8 = zephir_foreach_init(&_16$$8, &_15$$8, 0);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		_19$$8 = zephir_foreach_cursor_at(&_16$$8, _17$$8, 0);
		while (1) {
			_18$$8 = zephir_foreach_next(&_16$$8, &_19$$8, 0, NULL);
			if (!_18$$8) {
				break;
			}
			ZEPHIR_INIT_NVAR(&argument);
			ZVAL_COPY_DEREF(&argument, _18$$8);
				ZEPHIR_CALL_METHOD_CACHED(&_20$$9, this_ptr, "getVarDump", &_zephir_call_cache[14], &argument);
				zephir_check_call_status();
				zephir_array_append(&arguments, &_20$$9, PH_SEPARATE, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 475);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
		}
		ZEPHIR_INIT_NVAR(&_16$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_INIT_VAR(&_21$$8);
		zephir_fast_join_str(&_21$$8, SL(", "), &arguments);
		ZEPHIR_INIT_VAR(&_22$$8);
		ZEPHIR_CONCAT_SVS(&_22$$8, "<span class='op'>(</span>", &_21$$8, "<span class='op'>)</span>");
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_concat_self(&html, &_22$$8);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	}
	RETURN_CCTOR(&html);
}

/**
 * @phpstan-param support_debug_superglobal $source
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderSuperglobal)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[22];
	zval _16$$3;
	zephir_foreach_cursor _10;
	HashPosition _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval source, _3, _6, _14$$3;
	zval div_zv, *source_param = NULL, html, key, value, _0, _1, _2, _4, _5, *_8, _9, _17, _18, _19, _11$$3, _12$$3, _13$$3, _15$$3;
	zend_string *div = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&div_zv);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_17);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_12$$3);
	ZVAL_UNDEF(&_13$$3);
	ZVAL_UNDEF(&_15$$3);
	ZVAL_UNDEF(&source);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_14$$3);
	ZVAL_UNDEF(&_16$$3);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(div)
		ZEPHIR_Z_PARAM_ARRAY(source, source_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 22, __func__);
	source_param = ZEND_CALL_ARG(execute_data, 2);
	zephir_memory_observe(&div_zv);
	ZVAL_STR_COPY(&div_zv, div);
	zephir_get_arrval(&source, source_param);
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "panelOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getTemplate", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "id"), &div_zv, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "toInterpolate", &_zephir_call_cache[1], &_1, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "tableOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getTemplate", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "headerOne"), SL("Key"));
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "headerTwo"), SL("Value"));
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "toInterpolate", &_zephir_call_cache[3], &_5, &_6);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&html);
	ZEPHIR_CONCAT_VV(&html, &_0, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	_7 = zephir_foreach_init(&_2, &source, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_2, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_2, &_10, 0, &_9);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _8);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_9);
			ZEPHIR_INIT_NVAR(&_13$$3);
			ZVAL_STRING(&_13$$3, "gridRow");
			ZEPHIR_CALL_METHOD_CACHED(&_12$$3, this_ptr, "getTemplate", &_zephir_call_cache[4], &_13$$3);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_14$$3);
			zephir_create_array(&_14$$3, 2, 0);
			zephir_cast_to_string(&_16$$3, &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_15$$3, this_ptr, "escapeString", &_zephir_call_cache[5], &_16$$3);
			zephir_check_call_status();
			zephir_array_update_key(&_14$$3, ZEPHIR_INTERNED(_zephir_interned[3], "key"), &_15$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_15$$3, this_ptr, "getVarDump", &_zephir_call_cache[6], &value);
			zephir_check_call_status();
			zephir_array_update_key(&_14$$3, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_15$$3, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_11$$3, this_ptr, "toInterpolate", &_zephir_call_cache[7], &_12$$3, &_14$$3);
			zephir_check_call_status();
			zephir_concat_self(&html, &_11$$3);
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
	ZEPHIR_INIT_VAR(&_18);
	ZVAL_STRING(&_18, "tableClose");
	ZEPHIR_CALL_METHOD_CACHED(&_17, this_ptr, "getTemplate", &_zephir_call_cache[8], &_18);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_18);
	ZVAL_STRING(&_18, "panelClose");
	ZEPHIR_CALL_METHOD_CACHED(&_19, this_ptr, "getTemplate", &_zephir_call_cache[9], &_18);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VVV(return_value, &html, &_17, &_19);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderTabs)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[24];
	zval _13, _14, _15, _16, _5$$3;
	zval _12, _4$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *report, report_sub, variablesTab, variablesCount, backtraceCount, requestCount, serverCount, filesCount, _0, _6, _7, _8, _9, _10, _11, _1$$3, _2$$3, _3$$3;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&report_sub);
	ZVAL_UNDEF(&variablesTab);
	ZVAL_UNDEF(&variablesCount);
	ZVAL_UNDEF(&backtraceCount);
	ZVAL_UNDEF(&requestCount);
	ZVAL_UNDEF(&serverCount);
	ZVAL_UNDEF(&filesCount);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_7);
	ZVAL_UNDEF(&_8);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_10);
	ZVAL_UNDEF(&_11);
	ZVAL_UNDEF(&_1$$3);
	ZVAL_UNDEF(&_2$$3);
	ZVAL_UNDEF(&_3$$3);
	ZVAL_UNDEF(&_12);
	ZVAL_UNDEF(&_4$$3);
	ZVAL_UNDEF(&_13);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_15);
	ZVAL_UNDEF(&_16);
	ZVAL_UNDEF(&_5$$3);
	ZEND_TLS zend_string *_zephir_interned[6];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(report, phalcon_support_debug_report_exceptionreport_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 24, __func__);
	zephir_fetch_params(1, 1, 0, &report);
	ZEPHIR_INIT_VAR(&variablesTab);
	ZVAL_STRING(&variablesTab, "");
	ZEPHIR_CALL_METHOD_CACHED(&_0, report, "hasVariables", &_zephir_call_cache[0]);
	zephir_check_call_status();
	if (zephir_is_true(&_0)) {
		ZEPHIR_CALL_METHOD_CACHED(&_1$$3, report, "getVariables", &_zephir_call_cache[1]);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&variablesCount);
		ZVAL_LONG(&variablesCount, zephir_fast_count_int(&_1$$3));
		ZEPHIR_INIT_VAR(&_3$$3);
		ZVAL_STRING(&_3$$3, "variablesTab");
		ZEPHIR_CALL_METHOD_CACHED(&_2$$3, this_ptr, "getTemplate", &_zephir_call_cache[2], &_3$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_4$$3);
		zephir_create_array(&_4$$3, 1, 0);
		zephir_cast_to_string(&_5$$3, &variablesCount);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_4$$3, ZEPHIR_INTERNED(_zephir_interned[0], "variablesCount"), &_5$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&variablesTab, this_ptr, "toInterpolate", &_zephir_call_cache[3], &_2$$3, &_4$$3);
		zephir_check_call_status();
	}
	ZEPHIR_CALL_METHOD_CACHED(&_6, report, "getBacktrace", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&backtraceCount);
	ZVAL_LONG(&backtraceCount, zephir_fast_count_int(&_6));
	ZEPHIR_CALL_METHOD_CACHED(&_7, report, "getRequest", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&requestCount);
	ZVAL_LONG(&requestCount, zephir_fast_count_int(&_7));
	ZEPHIR_CALL_METHOD_CACHED(&_8, report, "getServer", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&serverCount);
	ZVAL_LONG(&serverCount, zephir_fast_count_int(&_8));
	ZEPHIR_CALL_METHOD_CACHED(&_9, report, "getIncludedFiles", &_zephir_call_cache[7]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&filesCount);
	ZVAL_LONG(&filesCount, zephir_fast_count_int(&_9));
	ZEPHIR_INIT_VAR(&_11);
	ZVAL_STRING(&_11, "tabs");
	ZEPHIR_CALL_METHOD_CACHED(&_10, this_ptr, "getTemplate", &_zephir_call_cache[8], &_11);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_12);
	zephir_create_array(&_12, 5, 0);
	zephir_cast_to_string(&_13, &backtraceCount);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[1], "backtraceCount"), &_13, PH_COPY | PH_SEPARATE);
	zephir_cast_to_string(&_14, &requestCount);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[2], "requestCount"), &_14, PH_COPY | PH_SEPARATE);
	zephir_cast_to_string(&_15, &serverCount);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[3], "serverCount"), &_15, PH_COPY | PH_SEPARATE);
	zephir_cast_to_string(&_16, &filesCount);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[4], "filesCount"), &_16, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_12, ZEPHIR_INTERNED(_zephir_interned[5], "variablesTab"), &variablesTab, PH_COPY | PH_SEPARATE);
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "toInterpolate", &_zephir_call_cache[9], &_10, &_12);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderTraceItem)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[23];
	zval _4, _12$$3;
	zval _3, _9$$3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zval *index_param = NULL, *item, item_sub, html, isApp, appClass, openAttr, appTag, fragment, frameNumber, _0, _1, _2, _5, _14, _6$$3, _7$$3, _8$$3, _10$$3, _11$$3, _13$$4;
	zend_long index, ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&item_sub);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&isApp);
	ZVAL_UNDEF(&appClass);
	ZVAL_UNDEF(&openAttr);
	ZVAL_UNDEF(&appTag);
	ZVAL_UNDEF(&fragment);
	ZVAL_UNDEF(&frameNumber);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_14);
	ZVAL_UNDEF(&_6$$3);
	ZVAL_UNDEF(&_7$$3);
	ZVAL_UNDEF(&_8$$3);
	ZVAL_UNDEF(&_10$$3);
	ZVAL_UNDEF(&_11$$3);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_9$$3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_12$$3);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[15];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(index)
		Z_PARAM_OBJECT_OF_CLASS(item, phalcon_support_debug_report_backtraceitem_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 23, __func__);
	zephir_fetch_params(1, 2, 0, &index_param, &item);
	ZEPHIR_INIT_VAR(&frameNumber);
	ZVAL_LONG(&frameNumber, index);
	ZEPHIR_CALL_METHOD_CACHED(&_0, item, "getFile", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&isApp, this_ptr, "isApp", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	if (zephir_is_true(&isApp)) {
		ZEPHIR_INIT_VAR(&appClass);
		ZVAL_STRING(&appClass, "app");
	} else {
		ZEPHIR_INIT_NVAR(&appClass);
		ZVAL_STRING(&appClass, "vendor");
	}
	if (ZEPHIR_IS_LONG(&frameNumber, 0)) {
		ZEPHIR_INIT_VAR(&openAttr);
		ZVAL_STRING(&openAttr, " open");
	} else {
		ZEPHIR_INIT_NVAR(&openAttr);
		ZVAL_STRING(&openAttr, "");
	}
	if (zephir_is_true(&isApp)) {
		ZEPHIR_INIT_VAR(&_1);
		ZVAL_STRING(&_1, "appTag");
		ZEPHIR_CALL_METHOD_CACHED(&appTag, this_ptr, "getTemplate", &_zephir_call_cache[2], &_1);
		zephir_check_call_status();
	} else {
		ZEPHIR_INIT_NVAR(&appTag);
		ZVAL_STRING(&appTag, "");
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "frameOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_2, this_ptr, "getTemplate", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 5, 0);
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "appClass"), &appClass, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[1], "open"), &openAttr, PH_COPY | PH_SEPARATE);
	zephir_cast_to_string(&_4, &frameNumber);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[2], "num"), &_4, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "renderSignature", &_zephir_call_cache[4], item);
	zephir_check_call_status();
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[3], "signature"), &_5, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&_3, ZEPHIR_INTERNED(_zephir_interned[4], "appTag"), &appTag, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_METHOD_CACHED(&html, this_ptr, "toInterpolate", &_zephir_call_cache[5], &_2, &_3);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_5, item, "getFile", &_zephir_call_cache[6]);
	zephir_check_call_status();
	if (Z_TYPE_P(&_5) != IS_NULL) {
		ZEPHIR_INIT_VAR(&_8$$3);
		ZVAL_STRING(&_8$$3, "frameFile");
		ZEPHIR_CALL_METHOD_CACHED(&_7$$3, this_ptr, "getTemplate", &_zephir_call_cache[7], &_8$$3);
		zephir_check_call_status();
		ZEPHIR_INIT_VAR(&_9$$3);
		zephir_create_array(&_9$$3, 2, 0);
		ZEPHIR_CALL_METHOD_CACHED(&_11$$3, item, "getFile", &_zephir_call_cache[8]);
		zephir_check_call_status();
		ZEPHIR_CALL_METHOD_CACHED(&_10$$3, this_ptr, "escapeString", &_zephir_call_cache[9], &_11$$3);
		zephir_check_call_status();
		zephir_array_update_key(&_9$$3, ZEPHIR_INTERNED(_zephir_interned[5], "file"), &_10$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_10$$3, item, "getLine", &_zephir_call_cache[10]);
		zephir_check_call_status();
		zephir_cast_to_string(&_12$$3, &_10$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		zephir_array_update_key(&_9$$3, ZEPHIR_INTERNED(_zephir_interned[6], "line"), &_12$$3, PH_COPY | PH_SEPARATE);
		ZEPHIR_CALL_METHOD_CACHED(&_6$$3, this_ptr, "toInterpolate", &_zephir_call_cache[11], &_7$$3, &_9$$3);
		zephir_check_call_status();
		zephir_concat_self(&html, &_6$$3);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_CALL_METHOD_CACHED(&fragment, item, "getFragment", &_zephir_call_cache[12]);
		zephir_check_call_status();
		if (Z_TYPE_P(&fragment) != IS_NULL) {
			ZEPHIR_CALL_METHOD_CACHED(&_13$$4, this_ptr, "renderFragment", &_zephir_call_cache[13], &fragment);
			zephir_check_call_status();
			zephir_concat_self(&html, &_13$$4);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
		}
	}
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "frameClose");
	ZEPHIR_CALL_METHOD_CACHED(&_14, this_ptr, "getTemplate", &_zephir_call_cache[14], &_1);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VV(return_value, &html, &_14);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @phpstan-param support_debug_variables $variables
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, renderVariables)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[22];
	zval _16$$4;
	zephir_foreach_cursor _10;
	HashPosition _7;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *variables_param = NULL, html, key, value, _0, _1, _2, _4, _5, *_8, _9, _18, _19, _20, _11$$4, _12$$4, _13$$4, _15$$4, _17$$4;
	zval variables, _3, _6, _14$$4;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&variables);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_6);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&html);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_9);
	ZVAL_UNDEF(&_18);
	ZVAL_UNDEF(&_19);
	ZVAL_UNDEF(&_20);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_12$$4);
	ZVAL_UNDEF(&_13$$4);
	ZVAL_UNDEF(&_15$$4);
	ZVAL_UNDEF(&_17$$4);
	ZVAL_UNDEF(&_16$$4);
	ZEND_TLS zend_string *_zephir_interned[5];
	ZEND_TLS zephir_method_cache _zephir_call_cache[10];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(variables, variables_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 22, __func__);
	zephir_fetch_params(1, 1, 0, &variables_param);
	zephir_get_arrval(&variables, variables_param);
	if (ZEPHIR_IS_EMPTY(&variables)) {
		RETURN_MM_STRING("");
	}
	ZEPHIR_INIT_VAR(&_2);
	ZVAL_STRING(&_2, "panelOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getTemplate", &_zephir_call_cache[0], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	zephir_create_array(&_3, 1, 0);
	zephir_array_add_key_stringl(&_3, ZEPHIR_INTERNED(_zephir_interned[0], "id"), SL("variables"));
	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "toInterpolate", &_zephir_call_cache[1], &_1, &_3);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_2);
	ZVAL_STRING(&_2, "tableOpen");
	ZEPHIR_CALL_METHOD_CACHED(&_5, this_ptr, "getTemplate", &_zephir_call_cache[2], &_2);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_6);
	zephir_create_array(&_6, 2, 0);
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[1], "headerOne"), SL("Key"));
	zephir_array_add_key_stringl(&_6, ZEPHIR_INTERNED(_zephir_interned[2], "headerTwo"), SL("Value"));
	ZEPHIR_CALL_METHOD_CACHED(&_4, this_ptr, "toInterpolate", &_zephir_call_cache[3], &_5, &_6);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&html);
	ZEPHIR_CONCAT_VV(&html, &_0, &_4);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_NVAR(&_2);
	_7 = zephir_foreach_init(&_2, &variables, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_10 = zephir_foreach_cursor_at(&_2, _7, 0);
	while (1) {
		_8 = zephir_foreach_next(&_2, &_10, 0, &_9);
		if (!_8) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _8);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_9);
			ZEPHIR_INIT_NVAR(&_13$$4);
			ZVAL_STRING(&_13$$4, "gridRow");
			ZEPHIR_CALL_METHOD_CACHED(&_12$$4, this_ptr, "getTemplate", &_zephir_call_cache[4], &_13$$4);
			zephir_check_call_status();
			ZEPHIR_INIT_NVAR(&_14$$4);
			zephir_create_array(&_14$$4, 2, 0);
			zephir_cast_to_string(&_16$$4, &key);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_15$$4, this_ptr, "escapeString", &_zephir_call_cache[5], &_16$$4);
			zephir_check_call_status();
			zephir_array_update_key(&_14$$4, ZEPHIR_INTERNED(_zephir_interned[3], "key"), &_15$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_OBS_NVAR(&_17$$4);
			zephir_array_fetch_long(&_17$$4, &value, 0, PH_NOISY, "phalcon/Support/Debug/Renderer/HtmlRenderer.zep", 603);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			ZEPHIR_CALL_METHOD_CACHED(&_15$$4, this_ptr, "getVarDump", &_zephir_call_cache[6], &_17$$4);
			zephir_check_call_status();
			zephir_array_update_key(&_14$$4, ZEPHIR_INTERNED(_zephir_interned[4], "value"), &_15$$4, PH_COPY | PH_SEPARATE);
			ZEPHIR_CALL_METHOD_CACHED(&_11$$4, this_ptr, "toInterpolate", &_zephir_call_cache[7], &_12$$4, &_14$$4);
			zephir_check_call_status();
			zephir_concat_self(&html, &_11$$4);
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
	ZEPHIR_INIT_VAR(&_19);
	ZVAL_STRING(&_19, "tableClose");
	ZEPHIR_CALL_METHOD_CACHED(&_18, this_ptr, "getTemplate", &_zephir_call_cache[8], &_19);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_19);
	ZVAL_STRING(&_19, "panelClose");
	ZEPHIR_CALL_METHOD_CACHED(&_20, this_ptr, "getTemplate", &_zephir_call_cache[9], &_19);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VVV(return_value, &html, &_18, &_20);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * @param string   $input
 * @param string[] $context
 * @param string   $left
 * @param string   $right
 *
 * @return string
 */
PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, toInterpolate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[11];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval context, replace;
	zval input_zv, *context_param = NULL, left_zv, right_zv, key, value, _0, _1, *_3, _4, _6$$5;
	zend_string *input = NULL, *left = NULL, *right = NULL;

	ZVAL_UNDEF(&input_zv);
	ZVAL_UNDEF(&left_zv);
	ZVAL_UNDEF(&right_zv);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_6$$5);
	ZVAL_UNDEF(&context);
	ZVAL_UNDEF(&replace);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_STR(input)
		Z_PARAM_OPTIONAL
		ZEPHIR_Z_PARAM_ARRAY(context, context_param)
		Z_PARAM_STR(left)
		Z_PARAM_STR(right)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 11, __func__);
	if (ZEND_NUM_ARGS() > 1) {
		context_param = ZEND_CALL_ARG(execute_data, 2);
	}
	zephir_memory_observe(&input_zv);
	ZVAL_STR_COPY(&input_zv, input);
	if (!context_param) {
		ZEPHIR_INIT_VAR(&context);
		array_init(&context);
	} else {
		zephir_get_arrval(&context, context_param);
	}
	if (!left) {
		left = ZEPHIR_INTERNED(_zephir_interned[0], "%");
		ZVAL_STR(&left_zv, left);
	} else {
		zephir_memory_observe(&left_zv);
	ZVAL_STR_COPY(&left_zv, left);
	}
	if (!right) {
		right = ZEPHIR_INTERNED(_zephir_interned[0], "%");
		ZVAL_STR(&right_zv, right);
	} else {
		zephir_memory_observe(&right_zv);
	ZVAL_STR_COPY(&right_zv, right);
	}
	ZEPHIR_INIT_VAR(&replace);
	array_init(&replace);
	if (ZEPHIR_IS_EMPTY(&context)) {
		RETURN_MM_STR(zend_string_copy(input));
	}
	ZEPHIR_INIT_VAR(&_0);
	zephir_fast_strpos(&_0, &input_zv, &left_zv, 0 );
	if (ZEPHIR_IS_FALSE_IDENTICAL(&_0)) {
		RETURN_MM_STR(zend_string_copy(input));
	}
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &context, 0);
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
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _3);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_4);
			ZEPHIR_INIT_NVAR(&_6$$5);
			ZEPHIR_CONCAT_VVV(&_6$$5, &left_zv, &key, &right_zv);
			if (UNEXPECTED(EG(exception))) {
				ZEPHIR_MM_RESTORE();
				return;
			}
			zephir_array_update_zval(&replace, &_6$$5, &value, PH_COPY | PH_SEPARATE);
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
	ZEPHIR_RETURN_CALL_FUNCTION("strtr", NULL, 1, &input_zv, &replace);
	zephir_check_call_status();
	RETURN_MM();
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, getTemplate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zend_bool _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval name_zv, _0, _1, _3;
	zend_string *name = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);
	zephir_memory_observe(&name_zv);
	ZVAL_STR_COPY(&name_zv, name);
	ZEPHIR_INIT_VAR(&_0);
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1377, PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_2 = zephir_array_isset_value(&_1, &name_zv);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	if (_2) {
		zephir_read_property_cached(&_3, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1377, PH_NOISY_CC | PH_READONLY);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
		ZEPHIR_OBS_NVAR(&_0);
		zephir_array_fetch(&_0, &_3, &name_zv, PH_NOISY, "phalcon/Support/Debug/Traits/TemplateAwareTrait.zep", 33);
		if (UNEXPECTED(EG(exception))) {
			ZEPHIR_MM_RESTORE();
			return;
		}
	} else {
		ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "defaultTemplate", &_zephir_call_cache[0], &name_zv);
		zephir_check_call_status();
	}
	RETURN_CCTOR(&_0);
}

PHP_METHOD(Phalcon_Support_Debug_Renderer_HtmlRenderer, setTemplate)
{
	zval name_zv, template_zv;
	zend_string *name = NULL, *template = NULL;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&name_zv);
	ZVAL_UNDEF(&template_zv);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_STR(template)
	ZEND_PARSE_PARAMETERS_END();
	ZVAL_STR(&name_zv, name);
	ZVAL_STR(&template_zv, template);
	zephir_update_property_array_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "templates"), 1377, &name_zv, &template_zv);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	RETURN_THISW();
}

