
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
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/concat.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by AuraPHP
 * @link    https://github.com/auraphp/Aura.Html
 * @license https://github.com/auraphp/Aura.Html/blob/2.x/LICENSE
 */
/**
 * This class helps to work with HTML Attributes
 *
 * @extends Collection<mixed>
 */
ZEPHIR_INIT_CLASS(Phalcon_Html_Attributes)
{
	ZEPHIR_REGISTER_CLASS_EX(Phalcon\\Html, Attributes, phalcon, html_attributes, phalcon_support_collection_ce, phalcon_html_attributes_method_entry, 0);

	zend_class_implements(phalcon_html_attributes_ce, 1, phalcon_html_attributes_renderinterface_ce);
	return SUCCESS;
}

/**
 * Alias of the render method
 */
PHP_METHOD(Phalcon_Html_Attributes, __toString)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZEND_TLS zephir_method_cache _zephir_call_cache[1];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, NULL, 0, __func__);

	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "render", &_zephir_call_cache[0]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Render attributes as HTML attributes
 */
PHP_METHOD(Phalcon_Html_Attributes, render)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[1];
	zval _0;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 1, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "toArray", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(this_ptr, "renderAttributes", &_zephir_call_cache[1], &_0);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * @todo remove this when we refactor forms. Maybe remove this class? Put it into traits
 *
 * @phpstan-param array<array-key, mixed> $attributes
 */
PHP_METHOD(Phalcon_Html_Attributes, renderAttributes)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[18];
	zval _13$$4;
	zend_bool _5$$3, _6$$4;
	zephir_foreach_cursor _4;
	HashPosition _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zephir_fcall_cache_entry *_12 = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *attributes_param = NULL, __$null, escaper, intersect, key, result, results, value, _0, _1, *_3, _9$$4, _10$$4, _11$$4, _14$$4, _15$$4, _7$$5, _8$$5;
	zval attributes, order;

	ZVAL_UNDEF(&attributes);
	ZVAL_UNDEF(&order);
	ZVAL_NULL(&__$null);
	ZVAL_UNDEF(&escaper);
	ZVAL_UNDEF(&intersect);
	ZVAL_UNDEF(&key);
	ZVAL_UNDEF(&result);
	ZVAL_UNDEF(&results);
	ZVAL_UNDEF(&value);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_9$$4);
	ZVAL_UNDEF(&_10$$4);
	ZVAL_UNDEF(&_11$$4);
	ZVAL_UNDEF(&_14$$4);
	ZVAL_UNDEF(&_15$$4);
	ZVAL_UNDEF(&_7$$5);
	ZVAL_UNDEF(&_8$$5);
	ZVAL_UNDEF(&_13$$4);
	ZEND_TLS zend_string *_zephir_interned[11];
	ZEND_TLS zephir_method_cache _zephir_call_cache[5];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		ZEPHIR_Z_PARAM_ARRAY(attributes, attributes_param)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 18, __func__);
	zephir_fetch_params(1, 1, 0, &attributes_param);
	zephir_get_arrval(&attributes, attributes_param);
	ZEPHIR_INIT_VAR(&order);
	zephir_create_array(&order, 10, 0);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[0], "rel"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[1], "type"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[2], "for"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[3], "src"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[4], "href"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[5], "action"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[6], "id"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[7], "name"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[8], "value"), &__$null, PH_COPY | PH_SEPARATE);
	zephir_array_update_key(&order, ZEPHIR_INTERNED(_zephir_interned[9], "class"), &__$null, PH_COPY | PH_SEPARATE);
	ZEPHIR_CALL_FUNCTION(&intersect, "array_intersect_key", NULL, 4, &order, &attributes);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&results);
	zephir_fast_array_merge(&results, &intersect, &attributes);
	zephir_array_unset_key(&results, ZEPHIR_INTERNED(_zephir_interned[10], "escape"), PH_SEPARATE);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_INIT_VAR(&_0);
	object_init_ex(&_0, phalcon_html_escaper_attributeescaper_ce);
	if (zephir_has_constructor(&_0)) {
		zephir_constructor_start(&_0);
		ZEPHIR_CALL_METHOD_CACHED(NULL, &_0, "__construct", &_zephir_call_cache[0]);
		zephir_check_call_status();
		zephir_constructor_finish(&_0);
	}

	ZEPHIR_CPY_WRT(&escaper, &_0);
	ZEPHIR_INIT_NVAR(&_0);
	ZEPHIR_RESOLVE_METHOD_CACHED(&escaper, "setFlags", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZVAL_LONG(&_1, 3);
	ZEPHIR_CALL_METHOD_CACHED(NULL, &escaper, "setFlags", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&result);
	ZVAL_STRING(&result, "");
	ZEPHIR_INIT_NVAR(&_0);
	_2 = zephir_foreach_init(&_0, &results, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_4 = zephir_foreach_cursor_at(&_0, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_0, &_4, 0, &_1);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&value);
		ZVAL_COPY_DEREF(&value, _3);
		ZEPHIR_INIT_NVAR(&key);
		ZVAL_COPY_VALUE(&key, &_1);
			_5$$3 = Z_TYPE_P(&key) == IS_STRING;
			if (_5$$3) {
				_5$$3 = Z_TYPE_P(&value) != IS_NULL;
			}
			if (_5$$3) {
				_6$$4 = Z_TYPE_P(&value) == IS_ARRAY;
				if (!(_6$$4)) {
					_6$$4 = (Z_TYPE_P(&value) == IS_RESOURCE);
				}
				if (_6$$4) {
					ZEPHIR_INIT_NVAR(&_7$$5);
					object_init_ex(&_7$$5, phalcon_html_exceptions_attributenotrenderable_ce);
					zephir_constructor_start(&_7$$5);
					ZEPHIR_INIT_NVAR(&_8$$5);
					zephir_gettype(&_8$$5, &value);
					ZEPHIR_CALL_METHOD_CACHED(NULL, &_7$$5, "__construct", &_zephir_call_cache[2], &key, &_8$$5);
					zephir_check_call_status();
					zephir_constructor_finish(&_7$$5);
					zephir_throw_exception_debug(&_7$$5, "phalcon/Html/Attributes.zep", 89);
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_RESOLVE_METHOD_CACHED(&escaper, "escape", &_zephir_call_cache[3]);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_9$$4);
				ZVAL_STRING(&_9$$4, "~[\\s/=]~");
				ZEPHIR_INIT_NVAR(&_10$$4);
				ZVAL_STRING(&_10$$4, "");
				ZEPHIR_CALL_FUNCTION(&_11$$4, "preg_replace", &_12, 2, &_9$$4, &_10$$4, &key);
				zephir_check_call_status();
				zephir_cast_to_string(&_13$$4, &_11$$4);
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				ZEPHIR_CALL_METHOD_CACHED(&key, &escaper, "escape", &_zephir_call_cache[3], &_13$$4);
				zephir_check_call_status();
				ZEPHIR_CALL_METHOD_CACHED(&_14$$4, &escaper, "escape", &_zephir_call_cache[4], &value);
				zephir_check_call_status();
				ZEPHIR_INIT_NVAR(&_15$$4);
				ZEPHIR_CONCAT_VSVS(&_15$$4, &key, "=\"", &_14$$4, "\" ");
				if (UNEXPECTED(EG(exception))) {
					ZEPHIR_MM_RESTORE();
					return;
				}
				zephir_concat_self(&result, &_15$$4);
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

