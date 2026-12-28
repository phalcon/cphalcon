/**
 * This file is part of the Zephir.
 *
 * (c) Phalcon Team <team@zephir-lang.com>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code. If you did not receive
 * a copy of the license it is available through the world-wide-web at the
 * following url: https://docs.zephir-lang.com/en/latest/license
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <php.h>
#include "php_ext.h"

#include <Zend/zend_closures.h>
#include <Zend/zend_constants.h>
#include <Zend/zend_execute.h>
#include <Zend/zend_string.h>
#include <Zend/zend_interfaces.h>
#if PHP_VERSION_ID >= 80400
#include <Zend/zend_lazy_objects.h>
#endif

#include "kernel/main.h"
#include "kernel/memory.h"
#include "kernel/object.h"
#include "kernel/exception.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/operators.h"
#include "kernel/reference.h"
#include "kernel/static.h"

/**
 * The class PHP's `instanceof` and `catch` look for: one that is already
 * loaded, or NULL. Nothing is autoloaded, and a class that is not loaded has
 * no instances, so it is no error.
 *
 * zend_fetch_class() is no substitute: from PHP 8.1 it reports a missing class
 * with ZEND_FETCH_CLASS_NO_AUTOLOAD too.
 */
static zend_class_entry *zephir_lookup_loaded_class(zend_string *class_name)
{
	return zend_lookup_class_ex(class_name, NULL, ZEND_FETCH_CLASS_NO_AUTOLOAD);
}

/**
 * `object instanceof ce`: false for a value that is not an object, and for a
 * class that is not loaded (NULL).
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
int zephir_instance_of_ev(zval *object, const zend_class_entry *ce)
{
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	return Z_TYPE_P(z) == IS_OBJECT && ce && instanceof_function(Z_OBJCE_P(z), ce);
}

/**
 * Check if an object is instance of a class
 */
int zephir_is_instance_of(zval *object, const char *class_name, unsigned int class_length)
{
	zend_class_entry *ce, *temp_ce;
	zend_string *name;
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	if (Z_TYPE_P(z) == IS_OBJECT) {

		ce = Z_OBJCE_P(z);
		if (ZSTR_LEN(ce->name) == class_length) {
			if (!zend_binary_strcasecmp(ZSTR_VAL(ce->name), ZSTR_LEN(ce->name), class_name, class_length)) {
				return 1;
			}
		}

		name = zend_string_init(class_name, class_length, 0);
		temp_ce = zephir_lookup_loaded_class(name);
		zend_string_release(name);

		return temp_ce && instanceof_function(ce, temp_ce);
	}

	return 0;
}

int zephir_zval_is_traversable(zval *object)
{
	zend_class_entry *ce;
	uint32_t i;
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	if (Z_TYPE_P(z) == IS_OBJECT) {
		ce = Z_OBJCE_P(z);

		if (ce->get_iterator || (ce->parent && ce->parent->get_iterator)) {
			return 1;
		}

		for (i = 0; i < ce->num_interfaces; i++) {
			if (ce->interfaces[i] == zend_ce_aggregate ||
				ce->interfaces[i] == zend_ce_iterator ||
				ce->interfaces[i] == zend_ce_traversable
			) {
				return 1;
			}
		}
	}

	return 0;
}

/**
 * Returns the called in class in the current scope
 */
void zephir_get_called_class(zval *return_value)
{
	zend_class_entry *called_scope = zephir_get_called_scope(EG(current_execute_data));
	if (called_scope) {
		ZVAL_STR(return_value, zend_string_dup(called_scope->name, 0));
	}

	if (!zend_get_executed_scope())  {
		php_error_docref(NULL, E_WARNING, "zephir_get_called_class() called from outside a class");
	}
}

/**
 * The name of the class `self` stands for in the running code, which
 * `self::class` and `__CLASS__` name in a method of a trait: the class that
 * uses the trait is only known when the method runs, as in PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2785
 */
void zephir_get_self_class(zval *return_value)
{
	zend_class_entry *scope = zephir_get_calling_scope();

	if (scope) {
		ZVAL_STR_COPY(return_value, scope->name);
	} else {
		ZVAL_EMPTY_STRING(return_value);
	}
}

/**
 * Reads a class constant into `return_value`.
 *
 * Emitted for `Foo::BAR` only when the `static-constant-class-folding`
 * optimization is off, which is the one state where the value is not inlined
 * at compile time. That branch has emitted a call to this function since
 * before the current history, and the function has never existed, so the
 * option could not be turned off without the generated C failing to compile.
 *
 * `ce` is passed as the scope, so the read ignores visibility exactly as the
 * folding path does. Both halves of the option have to answer alike.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2711
 */
void zephir_get_class_constant(zval *return_value, zend_class_entry *ce, const char *constant_name, size_t constant_length)
{
	zend_string *name;

	/* The class fetch threw `Class "X" not found`, as ZEND_FETCH_CLASS_CONSTANT
	 * does; the caller's exception check hands it on (#2869). */
	if (UNEXPECTED(ce == NULL)) {
		ZVAL_NULL(return_value);
		return;
	}

	name = zend_string_init(constant_name, constant_length, 0);

#if PHP_VERSION_ID >= 80100
	zval *value = zend_get_class_constant_ex(ce->name, name, ce, 0);

	if (EXPECTED(value != NULL)) {
		ZVAL_COPY(return_value, value);
	} else {
		ZVAL_NULL(return_value);
	}
#else
	/* PHP 8.0 has neither zend_get_class_constant_ex() nor
	 * CE_CONSTANTS_TABLE(), so the table is read directly. Inherited and
	 * interface constants are copied into the child during inheritance, so
	 * one lookup covers them. A constant still held as an AST is evaluated
	 * in its own declaring scope, which is what the 8.0 VM does at
	 * ZEND_FETCH_CLASS_CONSTANT. */
	zend_class_constant *c = zend_hash_find_ptr(&ce->constants_table, name);

	if (UNEXPECTED(c == NULL)) {
		zend_throw_error(NULL, "Undefined constant %s::%s", ZSTR_VAL(ce->name), ZSTR_VAL(name));
		ZVAL_NULL(return_value);
	} else if (UNEXPECTED(zval_update_constant_ex(&c->value, c->ce) == FAILURE)) {
		ZVAL_NULL(return_value);
	} else {
		ZVAL_COPY(return_value, &c->value);
	}
#endif

	zend_string_release(name);
}

zend_class_entry *zephir_fetch_class_str_ex(const char *class_name, size_t length, int fetch_type)
{
	zend_class_entry *retval;
	zend_string *str = zend_string_init(class_name, length, 0);
	retval = zend_fetch_class(str, fetch_type);
	zend_string_release(str);
	return retval;
}

/**
 * Fetches the class of `{className}::method()` or `new {className}()` from a
 * zval, as PHP's ZEND_FETCH_CLASS does for `$className::method()` and
 * `new $className()`: an object stands for its class, a string is looked up
 * (autoloading, no `self`/`static`/`parent` keywords), and an unknown class
 * throws a catchable Error. Anything else throws as well. Returns NULL
 * whenever it threw.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2723
 * @see https://github.com/zephir-lang/zephir/issues/2848
 */
zend_class_entry *zephir_fetch_class(zval *class_name)
{
	zval *z = Z_ISREF_P(class_name) ? Z_REFVAL_P(class_name) : class_name;

	if (Z_TYPE_P(z) == IS_OBJECT) {
		return Z_OBJCE_P(z);
	}

	if (Z_TYPE_P(z) == IS_STRING) {
		return zend_fetch_class(Z_STR_P(z), ZEND_FETCH_CLASS_DEFAULT | ZEND_FETCH_CLASS_EXCEPTION);
	}

	zend_throw_error(NULL, "Class name must be a valid object or a string");

	return NULL;
}

/**
 * The class on the right of `instanceof` when it is only known at run time:
 * an object stands for its class, a string is looked up as written, and any
 * other value throws. NULL for a class that is not loaded, or after a throw.
 *
 * @see https://github.com/zephir-lang/zephir/issues/822
 */
zend_class_entry *zephir_fetch_class_no_autoload(zval *class_name)
{
	zval *z = Z_ISREF_P(class_name) ? Z_REFVAL_P(class_name) : class_name;

	if (Z_TYPE_P(z) == IS_OBJECT) {
		return Z_OBJCE_P(z);
	}

	if (Z_TYPE_P(z) == IS_STRING) {
		return zephir_lookup_loaded_class(Z_STR_P(z));
	}

	zend_throw_error(NULL, "Class name must be a valid object or a string");

	return NULL;
}

/**
 * Returns a class name into a zval result
 */
void zephir_get_class(zval *result, zval *object, int lower)
{
	zend_class_entry *ce;
	zend_string *class_name;
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	if (Z_TYPE_P(z) == IS_OBJECT) {
		ce = Z_OBJCE_P(z);
		//zval_ptr_dtor(result);
		class_name = zend_string_init(ZSTR_VAL(ce->name), ZSTR_LEN(ce->name), 0);
		ZVAL_STR(result, class_name);

		if (lower) {
			zend_str_tolower(Z_STRVAL_P(result), Z_STRLEN_P(result));
		}

	} else {
		ZVAL_NULL(result);
		php_error_docref(NULL, E_WARNING, "zephir_get_class expects an object");
	}
}

/**
 * Returns a class name into a zval result
 */
void zephir_get_class_ns(zval *result, zval *object, int lower)
{
	int found = 0;
	unsigned int i, class_length;
	char *cursor, *class_name;
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	if (Z_TYPE_P(z) != IS_OBJECT) {
		if (Z_TYPE_P(z) != IS_STRING) {
			ZVAL_NULL(result);
			php_error_docref(NULL, E_WARNING, "zephir_get_class_ns expects an object");
			return;
		}

		class_name   = Z_STRVAL_P(z);
		class_length = Z_STRLEN_P(z);
	}
	else {
		zend_class_entry *ce = Z_OBJCE_P(z);
		class_name   = ZSTR_VAL(ce->name);
		class_length = ZSTR_LEN(ce->name);
	}

	if (!class_length) {
		ZVAL_NULL(result);
		return;
	}

	i = class_length;
	cursor = (char *) (class_name + class_length - 1);

	while (i > 0) {
		if ((*cursor) == '\\') {
			found = 1;
			break;
		}
		cursor--;
		i--;
	}

	if (found) {
		int cursor_length = class_length - i;
		cursor = (char *) emalloc(cursor_length + 1);
		memcpy(cursor, class_name + i, cursor_length);
		cursor[cursor_length] = 0;
		ZVAL_STRING(result, cursor);
		efree(cursor);
	} else {
		ZVAL_STRINGL(result, class_name, class_length);
	}

	if (lower) {
		zend_str_tolower(Z_STRVAL_P(result), Z_STRLEN_P(result));
	}
}

/**
 * Returns a namespace from a class name
 */
void zephir_get_ns_class(zval *result, zval *object, int lower)
{
	int found = 0;
	unsigned int i, j, class_length;
	char *cursor, *class_name;
	zval *z = Z_ISREF_P(object) ? Z_REFVAL_P(object) : object;

	ZVAL_NULL(result);

	if (Z_TYPE_P(z) != IS_OBJECT) {
		if (Z_TYPE_P(z) != IS_STRING) {
			php_error_docref(NULL, E_WARNING, "zephir_get_ns_class expects an object");
			return;
		}

		class_name   = Z_STRVAL_P(z);
		class_length = Z_STRLEN_P(z);
	}
	else {
		zend_class_entry *ce = Z_OBJCE_P(z);
		class_name   = ZSTR_VAL(ce->name);
		class_length = ZSTR_LEN(ce->name);
	}

	if (!class_length) {
		return;
	}

	j = 0;
	i = class_length;
	cursor = (char *) (class_name + class_length - 1);

	while (i > 0) {
		if ((*cursor) == '\\') {
			found = 1;
			break;
		}
		cursor--;
		i--;
		j++;
	}

	if (j > 0) {

		if (found) {
			int cursor_length = class_length - j - 1;
			cursor = (char *) emalloc(cursor_length + 1);
			memcpy(cursor, class_name, cursor_length);
			cursor[cursor_length] = 0;
			ZVAL_STRING(result, cursor);
			efree(cursor);
		} else {
			ZVAL_EMPTY_STRING(result);
		}

		if (lower) {
			zend_str_tolower(Z_STRVAL_P(result), Z_STRLEN_P(result));
		}
	}
}

/**
 * Checks if a class exist
 */
int zephir_class_exists(zval *class_name, int autoload)
{
	zend_class_entry *ce;
	zval *z = Z_ISREF_P(class_name) ? Z_REFVAL_P(class_name) : class_name;

	if (Z_TYPE_P(z) == IS_STRING) {
		if ((ce = zend_lookup_class_ex(Z_STR_P(z), NULL, autoload)) != NULL) {
			return (ce->ce_flags & (ZEND_ACC_INTERFACE | (ZEND_ACC_INTERFACE | ZEND_ACC_TRAIT))) == 0;
		}
		return 0;
	}

	php_error_docref(NULL, E_WARNING, "class name must be a string");
	return 0;
}

/**
 * Checks if a interface exist
 */
int zephir_interface_exists(zval *class_name, int autoload)
{
	zend_class_entry *ce;
	zval *z = Z_ISREF_P(class_name) ? Z_REFVAL_P(class_name) : class_name;

	if (Z_TYPE_P(z) == IS_STRING) {
		if ((ce = zend_lookup_class(Z_STR_P(z))) != NULL) {
			return ((ce->ce_flags & ZEND_ACC_INTERFACE) > 0);
		}
		return 0;
	}

	php_error_docref(NULL, E_WARNING, "interface name must be a string");
	return 0;
}

/**
 * Clones an object from obj to destination
 */
int zephir_clone(zval *destination, zval *obj)
{
	int status = SUCCESS;
	zend_class_entry *ce;
	zend_object_clone_obj_t clone_call;

	if (Z_TYPE_P(obj) != IS_OBJECT) {
		php_error_docref(NULL, E_ERROR, "__clone method called on non-object");
		status = FAILURE;
	} else {
		ce = Z_OBJCE_P(obj);
		clone_call =  Z_OBJ_HT_P(obj)->clone_obj;
		if (!clone_call) {
			if (ce) {
				php_error_docref(NULL, E_ERROR, "Trying to clone an uncloneable object of class %s", ZSTR_VAL(ce->name));
			} else {
				php_error_docref(NULL, E_ERROR, "Trying to clone an uncloneable object");
			}
			status = FAILURE;
		} else if (zephir_check_clone_access(obj) == FAILURE) {
			status = FAILURE;
		} else {
			if (!EG(exception)) {
				ZVAL_OBJ(destination, clone_call(Z_OBJ_P(obj)));
				if (EG(exception)) {
					zval_ptr_dtor(destination);
				}
			}
		}
	}

	return status;
}

/**
 * The inline cache record of a property access site, from the per-request
 * zeroed module globals. Site 0 is uncached: NULL makes the engine resolve
 * the property every time. A zeroed record is a safe miss, the engine's
 * `ce == slot[0]` check fails against NULL and it fills the record.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1884
 */
static void **zephir_property_cache(zend_ulong cache_slot)
{
	zend_zephir_globals_def *zephir_globals_ptr;

	if (!cache_slot) {
		return NULL;
	}

	zephir_globals_ptr = ZEPHIR_VGLOBAL;

	return &zephir_globals_ptr->pcache[cache_slot * ZEPHIR_PROPERTY_CACHE_SLOT_SIZE];
}

/**
 * PHP's `ZEND_ISSET_ISEMPTY_PROP_OBJ`: `check` is ZEND_PROPERTY_ISSET for
 * isset(), which is true when the property exists and is not null, and
 * ZEND_PROPERTY_NOT_EMPTY for empty(), which answers the negation. The
 * object's has_property handler decides, so `__isset()` is asked first and
 * `__get()` only for empty() once `__isset()` said yes, and an inaccessible
 * or uninitialized property is not set. A non-object is not set and empty.
 * `cache` is the site's inline cache record, or NULL.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2385
 * @see https://github.com/zephir-lang/zephir/issues/2831
 */
static int zephir_property_isset_isempty(zval *object, zend_string *name, void **cache, int check)
{
	int empty = check == ZEND_PROPERTY_NOT_EMPTY;

	if (Z_TYPE_P(object) != IS_OBJECT || !Z_OBJ_HT_P(object)->has_property) {
		return empty;
	}

	return empty ^ Z_OBJ_HT_P(object)->has_property(Z_OBJ_P(object), name, check, cache);
}

/**
 * The same for a property named at runtime, `o->{name}`. The name is turned
 * into a string the way PHP does it there, and a name that does not convert
 * answers false for both, with the Error pending.
 */
static int zephir_property_isset_isempty_zval(zval *object, const zval *property, int check)
{
	zend_string *tmp_name;
	zend_string *name;
	int result;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return check == ZEND_PROPERTY_NOT_EMPTY;
	}

	name = zval_try_get_tmp_string((zval *) property, &tmp_name);
	if (UNEXPECTED(name == NULL)) {
		return 0;
	}

	result = zephir_property_isset_isempty(object, name, NULL, check);
	zend_tmp_string_release(tmp_name);

	return result;
}

int zephir_isset_property_value(zval *object, const char *property_name, unsigned int property_length)
{
	zend_string *name;
	int result;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return 0;
	}

	name   = zend_string_init(property_name, property_length, 0);
	result = zephir_property_isset_isempty(object, name, NULL, ZEND_PROPERTY_ISSET);
	zend_string_release(name);

	return result;
}

int zephir_isset_property_value_zval(zval *object, const zval *property)
{
	return zephir_property_isset_isempty_zval(object, property, ZEND_PROPERTY_ISSET);
}

int zephir_isset_property_value_fast(zval *object, zend_string *property_name)
{
	return zephir_isset_property_cached(object, property_name, 0);
}

int zephir_isempty_property_fast(zval *object, zend_string *property_name)
{
	return zephir_isempty_property_cached(object, property_name, 0);
}

/**
 * isset() and empty() of a property named in the code, with the inline
 * cache slot of the access (0 for none), as PHP hands its opcode's slot to
 * has_property().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
int zephir_isset_property_cached(zval *object, zend_string *name, zend_ulong cache_slot)
{
	return zephir_property_isset_isempty(object, name, zephir_property_cache(cache_slot), ZEND_PROPERTY_ISSET);
}

int zephir_isempty_property_cached(zval *object, zend_string *name, zend_ulong cache_slot)
{
	return zephir_property_isset_isempty(object, name, zephir_property_cache(cache_slot), ZEND_PROPERTY_NOT_EMPTY);
}

int zephir_isempty_property_zval(zval *object, const zval *property)
{
	return zephir_property_isset_isempty_zval(object, property, ZEND_PROPERTY_NOT_EMPTY);
}

/**
 * Lookup for the real owner of the property
 */
static inline zend_class_entry *zephir_lookup_class_ce(
	zend_class_entry *ce,
	const char *property_name,
	unsigned int property_length
) {
	zend_class_entry *original_ce = ce;
	zend_property_info *info;
	const zend_class_entry *scope;
	zval member;

	ZVAL_STRINGL(&member, property_name, property_length);

	/* Backup current scope */
	scope = zephir_get_scope(0);

	while (ce) {
		/* Use the scope of the current object */
		zephir_set_scope(ce);

		info = zend_get_property_info(ce, Z_STR(member), 1);
		if (info && info != ZEND_WRONG_PROPERTY_INFO) {
			zval_ptr_dtor(&member);
			/* Restore original scope */
			zephir_set_scope(scope);

			return ce;
		}

		ce = ce->parent;
	}

	zval_ptr_dtor(&member);

	/* Restore original scope */
	zephir_set_scope(scope);

	return original_ce;
}

/**
 * The fetch a property read runs as. PH_NOISY is PHP's `$o->x`, BP_VAR_R:
 * `__get()` is called without asking `__isset()`, an undefined property warns
 * and an inaccessible or uninitialized one throws. Without it the read is
 * BP_VAR_IS, the silent fetch of the object in `isset($o->x[k])`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2831
 */
static int zephir_property_read_type(int flags)
{
	return (flags & PH_NOISY) == PH_NOISY ? BP_VAR_R : BP_VAR_IS;
}

/**
 * PHP's `zend_wrong_property_read()`, a property read from a non-object.
 */
static void zephir_wrong_property_read(const zval *object, const char *name)
{
#if PHP_VERSION_ID >= 80300
	zend_error(E_WARNING, "Attempt to read property \"%s\" on %s", name, zend_zval_value_name(object));
#else
	zend_error(E_WARNING, "Attempt to read property \"%s\" on %s", name, zend_zval_type_name(object));
#endif
}

/**
 * PHP's `zend_throw_non_object_error()`, a property written on a non-object:
 * `verb` is "assign" for an assignment or a compound one,
 * "increment/decrement" for `++` and `--`, and "modify" for a write context.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
static void zephir_throw_non_object_error(const zval *object, const char *name, const char *verb)
{
#if PHP_VERSION_ID >= 80300
	zend_throw_error(NULL, "Attempt to %s property \"%s\" on %s", verb, name, zend_zval_value_name(object));
#else
	zend_throw_error(NULL, "Attempt to %s property \"%s\" on %s", verb, name, zend_zval_type_name(object));
#endif
}

/**
 * Hands a property read to the caller. A value the handler built in `rv`,
 * such as what __get() returned, becomes the caller's. With `deref`, as
 * ZEND_FETCH_OBJ_R does, a property PHP code holds by reference is read as
 * the value it refers to. Code generated by Zephir only reads with
 * PH_READONLY where __get() cannot answer.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2805
 */
static void zephir_property_read_result(zval *result, zval *res, zval *rv, int flags, zend_bool deref)
{
	if (res == rv) {
		if (deref && Z_ISREF_P(rv)) {
			zend_unwrap_reference(rv);
		}

		ZVAL_COPY_VALUE(result, rv);
		return;
	}

	if (deref) {
		ZVAL_DEREF(res);
	}

	if ((flags & PH_READONLY) == PH_READONLY) {
		ZVAL_COPY_VALUE(result, res);
	} else {
		ZVAL_COPY(result, res);
	}
}

/**
 * Checks whether obj is an object and reads a property from this object.
 *
 * This function is intended to use in initializer.  Do not use it for a
 * regular property updating.
 */
int zephir_read_property_ex(
	zval *result,
	zval *object,
	const char *property_name,
	uint32_t property_length, int flags
) {
	const zend_class_entry *scope;
	int retval;

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zend_class_entry *ce;

		/* Backup current scope */
		scope = zephir_get_scope(0);
		ce = Z_OBJCE_P(object);

		/* Lookup for the real owner of the property */
		if (ce->parent) {
			ce = zephir_lookup_class_ce(ce, property_name, property_length);
		}

		/* Use the scope of the found object */
		zephir_set_scope(ce);
	}
	/* Read the property */
	retval = zephir_read_property(result, object, property_name, property_length, flags);

	if (Z_TYPE_P(object) == IS_OBJECT) {
		/* Restore original scope */
		zephir_set_scope(scope);
	}

	return retval;
}

/**
 * The same with a property name the generated code made once for the
 * process (see ZEPHIR_INTERNED in kernel/main.h).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
int zephir_read_property_ex_fast(zval *result, zval *object, zend_string *name, int flags)
{
	const zend_class_entry *scope;
	int retval;

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zend_class_entry *ce;

		scope = zephir_get_scope(0);
		ce = Z_OBJCE_P(object);

		if (ce->parent) {
			ce = zephir_lookup_class_ce(ce, ZSTR_VAL(name), ZSTR_LEN(name));
		}

		zephir_set_scope(ce);
	}

	retval = zephir_read_property_fast(result, object, name, flags);

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zephir_set_scope(scope);
	}

	return retval;
}

/**
 * Checks whether obj is an object and reads a property from this object, as
 * it is: a property holding a reference is handed over as the reference,
 * which a closure's capture carrier and the kernel helpers that write
 * through what they read rely on. A read for generated code goes through
 * zephir_read_property_cached().
 */
int zephir_read_property(
	zval *result,
	zval *object,
	const char *property_name,
	uint32_t property_length,
	int flags
) {
	zend_string *name = zend_string_init(property_name, property_length, 0);
	int status        = zephir_read_property_fast(result, object, name, flags);

	zend_string_release(name);

	return status;
}

/**
 * The same with a property name made once for the process, such as a
 * closure's capture (#2794).
 */
int zephir_read_property_fast(zval *result, zval *object, zend_string *name, int flags)
{
	zval tmp;
	zval *res;

	ZVAL_UNDEF(&tmp);

	if (Z_TYPE_P(object) != IS_OBJECT) {
		if ((flags & PH_NOISY) == PH_NOISY) {
			zephir_wrong_property_read(object, ZSTR_VAL(name));
		}

		ZVAL_NULL(result);
		return FAILURE;
	}

	if (!Z_OBJ_HT_P(object)->read_property) {
		zend_error(E_CORE_ERROR, "Property %s of class %s cannot be read", ZSTR_VAL(name), ZSTR_VAL(Z_OBJCE_P(object)->name));
	}

	res = Z_OBJ_HT_P(object)->read_property(Z_OBJ_P(object), name,
											zephir_property_read_type(flags),
											NULL, &tmp);

	zephir_property_read_result(result, res, &tmp, flags, 0);

	return SUCCESS;
}

/**
 * Fast object-property read for compile-time-known names.
 *
 * Identical semantics to zephir_read_property(), but the name is a
 * zend_string made once for the process (see ZEPHIR_INTERNED in
 * kernel/main.h), skipping the per-call zend_string_init/dtor, and an optional inline
 * cache slot index may be supplied. cache_slot == 0 means "uncached"
 * (a NULL cache_slot is handed to the engine, i.e. today's behavior).
 * See https://github.com/zephir-lang/zephir/issues/1884 (property access).
 */
int zephir_read_property_cached(
	zval *result,
	zval *object,
	zend_string *name,
	zend_ulong cache_slot,
	int flags
) {
	zval tmp;
	zval *res;
	void **slot = zephir_property_cache(cache_slot);

	ZVAL_UNDEF(&tmp);

	if (Z_TYPE_P(object) != IS_OBJECT) {
		if ((flags & PH_NOISY) == PH_NOISY) {
			zephir_wrong_property_read(object, ZSTR_VAL(name));
		}

		ZVAL_NULL(result);
		return FAILURE;
	}

	if (!Z_OBJ_HT_P(object)->read_property) {
		zend_error(E_CORE_ERROR, "Property %s of class %s cannot be read", ZSTR_VAL(name), ZSTR_VAL(Z_OBJCE_P(object)->name));
	}

	res = Z_OBJ_HT_P(object)->read_property(Z_OBJ_P(object), name,
											zephir_property_read_type(flags),
											slot, &tmp);

	zephir_property_read_result(result, res, &tmp, flags, 1);

	return SUCCESS;
}

/**
 * The property slot a write context writes through.
 *
 * PHP's `ZEND_FETCH_OBJ_W` hands the VM an IS_INDIRECT to the property itself
 * (`zend_fetch_property_address()`, Zend/zend_execute.c). That is what lets a
 * by-reference argument separate a shared array in place, create a missing
 * element, and be replaced outright by a callee that assigns rather than
 * mutates. A borrowed copy of the property loses all three, and the last one
 * frees the array the property is still pointing at.
 *
 * `get_property_ptr_ptr` answers NULL when there is no slot to hand out: a
 * magic __get, a readonly or asymmetrically visible property, or an object
 * whose handlers do not offer one. PHP falls back to read_property() in write
 * mode, and that is what raises "Indirect modification of overloaded property
 * %s::$%s has no effect" (Zend/zend_object_handlers.c), so this does the same
 * and lets the engine speak. The value goes into `fallback`, owned, which the
 * caller has registered with the memory frame, and the write reaches no
 * further than it.
 *
 * `type` is BP_VAR_W for a write context and BP_VAR_RW for a compound
 * assignment, which reads before it writes: PHP's `ZEND_FETCH_OBJ_RW` warns
 * for an undefined property and throws for an uninitialized typed one where a
 * plain write would create or initialize it. BP_VAR_UNSET is the fetch of
 * `unset($o->x[k])`, whose caller leaves a non-object alone first.
 *
 * `cache` is the inline cache record of the access, or NULL, handed to both
 * handlers as `zend_fetch_property_address()` hands them its opcode's.
 *
 * `overloaded` tells whether a getter gave the value, or is NULL.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2691
 * @see https://github.com/zephir-lang/zephir/issues/2747
 * @see https://github.com/zephir-lang/zephir/issues/2784
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
static zval *zephir_fetch_property_slot(
	zval *object,
	zend_string *name,
	void **cache,
	zval *fallback,
	int type,
	zend_bool *overloaded
) {
	zval tmp;
	zval *res;

	ZVAL_NULL(fallback);

	if (UNEXPECTED(Z_TYPE_P(object) != IS_OBJECT)) {
		/* The same for both contexts. */
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "modify");

		return fallback;
	}

	if (EXPECTED(Z_OBJ_HT_P(object)->get_property_ptr_ptr != NULL)) {
		res = Z_OBJ_HT_P(object)->get_property_ptr_ptr(Z_OBJ_P(object), name, type, cache);

		if (EXPECTED(res != NULL && res != &EG(error_zval))) {
			return res;
		}

		/* The getter already threw: an inaccessible property, an
		 * uninitialized typed one in a read-write context, a dynamic one
		 * the class forbids. PHP stops there (zend_fetch_property_address()),
		 * where read_property() would only throw the same Error again. */
		if (UNEXPECTED(res == &EG(error_zval))) {
			return fallback;
		}
	}

	if (UNEXPECTED(!Z_OBJ_HT_P(object)->read_property)) {
		return fallback;
	}

	ZVAL_UNDEF(&tmp);
	res = Z_OBJ_HT_P(object)->read_property(Z_OBJ_P(object), name, type, cache, &tmp);

	/* A getter builds its result in `tmp` and hands over what it owns, while a
	 * real slot stays the object's and has to be addref'd. */
	if (res == &tmp) {
		ZVAL_COPY_VALUE(fallback, res);
	} else {
		ZVAL_COPY(fallback, res);
	}

	if (overloaded) {
		*overloaded = res == &tmp;
	}

	return fallback;
}

zval *zephir_fetch_property_write(zval *object, zend_string *name, zval *fallback)
{
	return zephir_fetch_property_write_cached(object, name, 0, fallback);
}

/**
 * The same with the inline cache slot of the access (0 for none).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
zval *zephir_fetch_property_write_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback)
{
	return zephir_fetch_property_slot(object, name, zephir_property_cache(cache_slot), fallback, BP_VAR_W, NULL);
}

/**
 * Whether a typed property may become an array, `check_type_array_assignable()`.
 * Before 8.2 `iterable` was a type bit of its own rather than an alias.
 */
static int zephir_property_type_allows_array(const zend_property_info *prop_info)
{
	uint32_t allowed = MAY_BE_ARRAY;

#ifdef MAY_BE_ITERABLE
	allowed |= MAY_BE_ITERABLE;
#endif

	return !ZEND_TYPE_IS_SET(prop_info->type) || (ZEND_TYPE_FULL_MASK(prop_info->type) & allowed) != 0;
}

/**
 * An offset write into a null, false or uninitialized property turns it into
 * an array, which a typed property only allows when its type does. PHP checks
 * it when it fetches the property for the write (`zend_handle_fetch_obj_flags()`)
 * and throws `zend_throw_auto_init_in_prop_error()`'s TypeError otherwise.
 */
static int zephir_property_dim_assignable(const zend_property_info *prop_info, zval *slot)
{
	zend_string *type;

	if (prop_info == NULL || Z_TYPE_P(slot) > IS_FALSE || zephir_property_type_allows_array(prop_info)) {
		return SUCCESS;
	}

	type = zend_type_to_string(prop_info->type);
	zend_type_error(
		"Cannot auto-initialize an array inside property " ZEPHIR_ZSTR_FMT "::$%s of type " ZEPHIR_ZSTR_FMT,
		ZEPHIR_ZSTR_ARG(prop_info->ce->name), zend_get_unmangled_property_name(prop_info->name), ZEPHIR_ZSTR_ARG(type)
	);
	zend_string_release(type);

	return FAILURE;
}

static zend_always_inline int zephir_is_declared_slot(const zend_object *obj, const zval *slot)
{
	return slot >= obj->properties_table && slot < obj->properties_table + obj->ce->default_properties_count;
}

/**
 * The typed property a slot belongs to, or NULL. Only a declared property
 * lives in `properties_table` and can carry a type; a dynamic one is a slot of
 * the properties hash, where the engine's own lookup would read past the table.
 * An initialized lazy proxy gives the slots of its instance.
 */
static zend_property_info *zephir_property_info_for_slot(zend_object *obj, zval *slot)
{
#if PHP_VERSION_ID >= 80400
	if (!zephir_is_declared_slot(obj, slot) && zend_object_is_lazy_proxy(obj) && zend_lazy_object_initialized(obj)) {
		obj = zend_lazy_object_init(obj);
	}
#endif

	return zephir_is_declared_slot(obj, slot) ? zend_get_typed_property_info_for_slot(obj, slot) : NULL;
}

/**
 * The slot of a property an offset is about to be written into, `x->p[k] = v`
 * (`type` BP_VAR_W) or `x->p[k] OP= v` (BP_VAR_RW). NULL once an error is
 * pending.
 *
 * Only the write checks that a typed property may become an array: PHP flags
 * ZEND_FETCH_DIM_WRITE on FETCH_OBJ_W alone, so FETCH_OBJ_RW auto-initializes
 * an array even into a property whose type does not allow one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2747
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
static zval *zephir_fetch_property_dim(zval *object, zend_string *name, void **cache, zval *fallback, int type)
{
	zval *slot = zephir_fetch_property_slot(object, name, cache, fallback, type, NULL);

	if (UNEXPECTED(EG(exception))) {
		return NULL;
	}

	if (type == BP_VAR_W
		&& slot != fallback
		&& zephir_property_dim_assignable(zephir_property_info_for_slot(Z_OBJ_P(object), slot), slot) == FAILURE) {
		return NULL;
	}

	return slot;
}

zval *zephir_fetch_property_rw(zval *object, zend_string *name, zval *fallback)
{
	return zephir_fetch_property_rw_cached(object, name, 0, fallback);
}

zval *zephir_fetch_property_rw_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback)
{
	zval *slot = zephir_fetch_property_dim(object, name, zephir_property_cache(cache_slot), fallback, BP_VAR_RW);

	return slot != NULL ? slot : fallback;
}

zval *zephir_fetch_property_dim_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback)
{
	zval *slot = zephir_fetch_property_dim(object, name, zephir_property_cache(cache_slot), fallback, BP_VAR_W);

	return slot != NULL ? slot : fallback;
}

/**
 * Makes a reference of a property's slot, as `zend_handle_fetch_obj_flags()`
 * does for ZEND_FETCH_REF: one to a typed property carries the type, so that
 * a write through it is checked, and an uninitialized one has to allow null.
 */
static int zephir_property_slot_make_ref(zval *slot, zend_property_info *prop_info)
{
	if (Z_ISREF_P(slot)) {
		return SUCCESS;
	}

	if (prop_info != NULL && !ZEND_TYPE_IS_SET(prop_info->type)) {
		prop_info = NULL;
	}

	if (Z_TYPE_P(slot) == IS_UNDEF) {
		if (prop_info != NULL && !ZEND_TYPE_ALLOW_NULL(prop_info->type)) {
			zend_throw_error(
				NULL,
				"Cannot access uninitialized non-nullable property " ZEPHIR_ZSTR_FMT "::$%s by reference",
				ZEPHIR_ZSTR_ARG(prop_info->ce->name),
				zend_get_unmangled_property_name(prop_info->name)
			);

			return FAILURE;
		}
		ZVAL_NULL(slot);
	}

	ZVAL_NEW_REF(slot, slot);
	if (prop_info != NULL) {
		ZEND_REF_ADD_TYPE_SOURCE(Z_REF_P(slot), prop_info);
	}

	return SUCCESS;
}

/**
 * Binds a property's slot to a reference: `zend_assign_to_property_reference()`
 * and `zend_assign_to_typed_property_reference()`.
 */
static int zephir_property_slot_bind(zval *slot, zend_property_info *prop_info, zval *reference)
{
	zval garbage;

	if (UNEXPECTED(!Z_ISREF_P(reference))) {
		return zephir_reference_assign_result(slot, prop_info, reference);
	}

	if (prop_info != NULL && ZEND_TYPE_IS_SET(prop_info->type)) {
		if (!zend_verify_prop_assignable_by_ref(prop_info, reference, 0)) {
			return FAILURE;
		}
		if (Z_ISREF_P(slot)) {
			ZEND_REF_DEL_TYPE_SOURCE(Z_REF_P(slot), prop_info);
		}
		ZEND_REF_ADD_TYPE_SOURCE(Z_REF_P(reference), prop_info);
	}

	/* The old value goes last, because its destructor may run userland code. */
	ZVAL_COPY_VALUE(&garbage, slot);
	ZVAL_COPY(slot, reference);
	zval_ptr_dtor(&garbage);

	return SUCCESS;
}

static void zephir_property_reference(zval *result, zval *object, zend_string *name, void **cache)
{
	zval *slot = zephir_fetch_property_slot(object, name, cache, result, BP_VAR_W, NULL);

	if (UNEXPECTED(EG(exception))) {
		return;
	}

	if (UNEXPECTED(slot == result)) {
		/* What __get() returned, a reference if it returns one. */
		ZVAL_MAKE_REF(result);

		return;
	}

	if (zephir_property_slot_make_ref(slot, zephir_property_info_for_slot(Z_OBJ_P(object), slot)) == SUCCESS) {
		ZVAL_COPY(result, slot);
	}
}

static int zephir_property_bind(zval *object, zend_string *name, void **cache, zval *reference)
{
	zval fallback;
	zend_bool overloaded = 0;
	zval *slot = zephir_fetch_property_slot(object, name, cache, &fallback, BP_VAR_W, &overloaded);

	if (UNEXPECTED(slot == &fallback)) {
		/* As in PHP, also after an error about the value a getter gave. */
		if (overloaded || !EG(exception)) {
			zend_throw_error(NULL, "Cannot assign by reference to overloaded object");
		}
		zval_ptr_dtor(&fallback);

		return FAILURE;
	}

	if (UNEXPECTED(EG(exception))) {
		return FAILURE;
	}

	return zephir_property_slot_bind(slot, zephir_property_info_for_slot(Z_OBJ_P(object), slot), reference);
}

void zephir_property_reference_cached(zval *result, zval *object, zend_string *name, zend_ulong cache_slot)
{
	zephir_property_reference(result, object, name, zephir_property_cache(cache_slot));
}

int zephir_property_bind_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *reference)
{
	return zephir_property_bind(object, name, zephir_property_cache(cache_slot), reference);
}

void zephir_property_reference_zval(zval *result, zval *object, zval *property)
{
	zend_string *tmp_name;
	zend_string *name = zval_get_tmp_string(property, &tmp_name);

	zephir_property_reference(result, object, name, NULL);
	zend_tmp_string_release(tmp_name);
}

int zephir_property_bind_zval(zval *object, zval *property, zval *reference)
{
	zend_string *tmp_name;
	zend_string *name = zval_get_tmp_string(property, &tmp_name);
	int status        = zephir_property_bind(object, name, NULL, reference);

	zend_tmp_string_release(tmp_name);

	return status;
}

/**
 * The same for a property named at runtime, `this->{name}`.
 *
 * PHP's `ZEND_FETCH_OBJ_W` takes the same path whether the name came from a
 * literal or from a variable, so this one only has to turn the name into a
 * zend_string, the way PHP does, and hand over.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2691
 * @see https://github.com/zephir-lang/zephir/issues/2705
 */
zval *zephir_fetch_property_write_zval(zval *object, zval *property, zval *fallback)
{
	zend_string *tmp_name;
	/* Not the try_ variant: a name that does not convert throws, yet PHP
	 * still goes on with the empty string it got back. */
	zend_string *name = zval_get_tmp_string(property, &tmp_name);
	zval *slot = zephir_fetch_property_write(object, name, fallback);

	zend_tmp_string_release(tmp_name);

	return slot;
}

zval *zephir_fetch_property_dim_zval(zval *object, zval *property, zval *fallback)
{
	zend_string *tmp_name;
	zend_string *name = zval_get_tmp_string(property, &tmp_name);
	zval *slot        = zephir_fetch_property_dim_cached(object, name, 0, fallback);

	zend_tmp_string_release(tmp_name);

	return slot;
}

/**
 * zephir_read_property_cached() for a name given as a C string.
 */
static int zephir_read_property_value(zval *result, zval *object, const char *property_name, size_t property_length, int flags)
{
	zend_string *name = zend_string_init(property_name, property_length, 0);
	int status        = zephir_read_property_cached(result, object, name, 0, flags);

	zend_string_release(name);

	return status;
}

/**
 * `fetch value, o->x` is PHP's `isset($o->x)` followed by a read of `$o->x`,
 * except that a property which exists and holds null is found, as `fetch` of
 * an array key holding null is. has_property is asked ZEND_PROPERTY_ISSET
 * first, so whenever isset() is true the same handlers run in the same order
 * as in PHP. Only when it is false, and nothing threw, is it asked
 * ZEND_PROPERTY_EXISTS, which never calls `__isset()`. The read is PHP's
 * BP_VAR_R one. `result` may be the object or the name itself, so it is
 * written last.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2832
 */
static int zephir_fetch_property_named(zval *result, zval *object, zend_string *name)
{
	zend_object *zobj = Z_OBJ_P(object);

	if (!zobj->handlers->has_property(zobj, name, ZEND_PROPERTY_ISSET, NULL)
		&& (EG(exception) || !zobj->handlers->has_property(zobj, name, ZEND_PROPERTY_EXISTS, NULL))
	) {
		ZVAL_NULL(result);
		return 0;
	}

	zephir_read_property_cached(result, object, name, 0, PH_NOISY);

	return 1;
}

/**
 * Fetches a property named in the code, `fetch value, o->x`. A non-object
 * has no property.
 */
int zephir_fetch_property(zval *result, zval *object, const char *property_name, uint32_t property_length, int silent)
{
	zend_string *name;
	int found;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		ZVAL_NULL(result);
		return 0;
	}

	name  = zend_string_init(property_name, property_length, 0);
	found = zephir_fetch_property_named(result, object, name);
	zend_string_release(name);

	return found;
}

/**
 * The same with a property name the generated code made once for the
 * process (see ZEPHIR_INTERNED in kernel/main.h).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
int zephir_fetch_property_fast(zval *result, zval *object, zend_string *name, int silent)
{
	if (Z_TYPE_P(object) != IS_OBJECT) {
		ZVAL_NULL(result);
		return 0;
	}

	return zephir_fetch_property_named(result, object, name);
}

/**
 * Fetches a property named at runtime, `fetch value, o->{name}`. As in PHP's
 * isset(), a non-object has no property before the name is looked at, and
 * the name is then turned into a string, which may warn or throw. A name
 * that does not convert is not found, with the Error pending.
 */
int zephir_fetch_property_zval(zval *result, zval *object, zval *property, int silent)
{
	zend_string *tmp_name;
	zend_string *name;
	int found;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		ZVAL_NULL(result);
		return 0;
	}

	name = zval_try_get_tmp_string(property, &tmp_name);
	if (UNEXPECTED(name == NULL)) {
		ZVAL_NULL(result);
		return 0;
	}

	found = zephir_fetch_property_named(result, object, name);
	zend_tmp_string_release(tmp_name);

	return found;
}

int zephir_return_property(zval *return_value, zval *object, char *property_name, unsigned int property_length)
{
	ZVAL_NULL(return_value);
	return zephir_read_property_value(return_value, object, property_name, property_length, PH_NOISY);
}

/**
 * Reads a property named at runtime, `o->{name}`, as PHP's `ZEND_FETCH_OBJ_R`
 * (`_IS` without PH_NOISY) does: a non-object is reported before the name is
 * looked at, and the name is then turned into a string, which may warn or
 * throw. A name that does not convert reads null.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2831
 */
int zephir_read_property_zval(zval *result, zval *object, zval *property, int flags)
{
	zend_string *tmp_name;
	zend_string *name;
	int status;

	if (UNEXPECTED(Z_TYPE_P(object) != IS_OBJECT)) {
		if ((flags & PH_NOISY) == PH_NOISY) {
			name = zval_get_tmp_string(property, &tmp_name);
			zephir_wrong_property_read(object, ZSTR_VAL(name));
			zend_tmp_string_release(tmp_name);
		}

		ZVAL_NULL(result);
		return FAILURE;
	}

	name = zval_try_get_tmp_string(property, &tmp_name);
	if (UNEXPECTED(name == NULL)) {
		ZVAL_NULL(result);
		return FAILURE;
	}

	status = zephir_read_property_cached(result, object, name, 0, flags);
	zend_tmp_string_release(tmp_name);

	return status;
}

/**
 * Checks whether obj is an object and updates property with another zval.
 *
 * This function is intended to use in initializer.  Do not use it for a
 * regular property updating.
 */
int zephir_update_property_zval_ex(
	zval *object,
	const char *property_name,
	unsigned int property_length,
	zval *value
) {
	const zend_class_entry *scope;
	int retval;

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zend_class_entry *ce;

		/* Backup current scope */
		scope = zephir_get_scope(0);
		ce = Z_OBJCE_P(object);

		/* Lookup for the real owner of the property */
		if (ce->parent) {
			ce = zephir_lookup_class_ce(ce, property_name, property_length);
		}

		/* Use the scope of the found object */
		zephir_set_scope(ce);
	}
	/* Update the property */
	retval = zephir_update_property_zval(object, property_name, property_length, value);

	if (Z_TYPE_P(object) == IS_OBJECT) {
		/* Restore original scope */
		zephir_set_scope(scope);
	}

	return retval;
}

/**
 * The same with a property name made once for the process (#2794).
 */
int zephir_update_property_zval_ex_fast(zval *object, zend_string *name, zval *value)
{
	const zend_class_entry *scope;
	int retval;

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zend_class_entry *ce;

		scope = zephir_get_scope(0);
		ce = Z_OBJCE_P(object);

		if (ce->parent) {
			ce = zephir_lookup_class_ce(ce, ZSTR_VAL(name), ZSTR_LEN(name));
		}

		zephir_set_scope(ce);
	}

	retval = zephir_update_property_zval_cached(object, name, 0, value);

	if (Z_TYPE_P(object) == IS_OBJECT) {
		zephir_set_scope(scope);
	}

	return retval;
}

/**
 * `object->property = value`, PHP's ZEND_ASSIGN_OBJ.
 *
 * The value is read as PHP reads the operand, through a reference, and
 * write_property() takes a reference to it: an array is shared, not copied,
 * and the first write through any of its holders separates it. Every kernel
 * write to an array separates first, and the emitter hands a write only a
 * container that owns its value (see zephir_array_write_container()).
 *
 * The array used to be copied here, a 2019 workaround (#1855) for separating
 * a value the caller only borrowed.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2795
 */
int zephir_update_property_zval(
	zval *object,
	const char *property_name,
	unsigned int property_length,
	zval *value
) {
	zval property;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		zephir_throw_non_object_error(object, property_name, "assign");
		return FAILURE;
	}

	if (!Z_OBJ_HT_P(object)->write_property) {
		zend_error(E_CORE_ERROR, "Property %s of class %s cannot be updated", property_name, ZSTR_VAL(Z_OBJCE_P(object)->name));
	}

	ZVAL_STRINGL(&property, property_name, property_length);
	ZVAL_DEREF(value);

	Z_OBJ_HT_P(object)->write_property(Z_OBJ_P(object), Z_STR(property), value, 0);

	zval_ptr_dtor(&property);

	if (UNEXPECTED(EG(exception))) {
		return FAILURE;
	}

	return SUCCESS;
}

/**
 * Fast object-property write for compile-time-known names.
 *
 * Identical semantics to zephir_update_property_zval(), but the name is a
 * zend_string made once for the process and an optional inline cache slot index may be
 * supplied. cache_slot == 0 means "uncached" (NULL cache_slot to the engine).
 * See https://github.com/zephir-lang/zephir/issues/1884 (property access).
 */
int zephir_update_property_zval_cached(
	zval *object,
	zend_string *name,
	zend_ulong cache_slot,
	zval *value
) {
	void **slot = zephir_property_cache(cache_slot);

	if (Z_TYPE_P(object) != IS_OBJECT) {
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "assign");
		return FAILURE;
	}

	if (!Z_OBJ_HT_P(object)->write_property) {
		zend_error(E_CORE_ERROR, "Property %s of class %s cannot be updated", ZSTR_VAL(name), ZSTR_VAL(Z_OBJCE_P(object)->name));
	}

	ZVAL_DEREF(value);

	Z_OBJ_HT_P(object)->write_property(Z_OBJ_P(object), name, value, slot);

	if (UNEXPECTED(EG(exception))) {
		return FAILURE;
	}

	return SUCCESS;
}

/**
 * `object->{property} = value`, PHP's ZEND_ASSIGN_OBJ with a runtime name: a
 * non-object throws first, then the name is converted as PHP converts it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
int zephir_update_property_zval_zval(zval *object, zval *property, zval *value)
{
	zend_string *tmp_name;
	zend_string *name;
	int status;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		name = zval_get_tmp_string(property, &tmp_name);
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "assign");
		zend_tmp_string_release(tmp_name);

		return FAILURE;
	}

	name = zval_try_get_tmp_string(property, &tmp_name);
	if (UNEXPECTED(name == NULL)) {
		return FAILURE;
	}

	status = zephir_update_property_zval(object, ZSTR_VAL(name), ZSTR_LEN(name), value);
	zend_tmp_string_release(tmp_name);

	return status;
}

/**
 * `object->property[index] = value`, PHP's FETCH_OBJ_W then ASSIGN_DIM.
 *
 * The write goes through the property's own slot, so the container is
 * separated, auto-initialized or refused exactly as a local one is (see
 * zephir_array_assign_dim()), a typed property keeps its type, a readonly one
 * refuses the write and an ArrayAccess object gets offsetSet(). A magic
 * property has no slot: the write reaches only the copy __get() returned,
 * with PHP's "Indirect modification" notice.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2747
 */
int zephir_update_property_array(zval *object, const char *property, uint32_t property_length, const zval *index, zval *value)
{
	zend_string *name = zend_string_init(property, property_length, 0);
	int status        = zephir_update_property_array_cached(object, name, 0, index, value);

	zend_string_release(name);

	return status;
}

/**
 * The same with a property name the generated code made once for the
 * process (see ZEPHIR_INTERNED in kernel/main.h) and the inline cache slot
 * of the access (0 for none), so no call makes the name again or looks the
 * property up by it. A NULL `index` appends.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
int zephir_update_property_array_cached(zval *object, zend_string *name, zend_ulong cache_slot, const zval *index, zval *value)
{
	zval fallback, *slot;
	int status = FAILURE;

	slot = zephir_fetch_property_dim(object, name, zephir_property_cache(cache_slot), &fallback, BP_VAR_W);

	if (slot != NULL) {
		status = zephir_array_assign_dim(slot, (zval *) index, value);
	}

	zval_ptr_dtor(&fallback);

	return status;
}

/**
 * `object->property[] = value`. See zephir_update_property_array().
 */
int zephir_update_property_array_append(zval *object, char *property, unsigned int property_length, zval *value)
{
	return zephir_update_property_array(object, property, property_length, NULL, value);
}

int zephir_update_property_array_append_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *value)
{
	return zephir_update_property_array_cached(object, name, cache_slot, NULL, value);
}

static int zephir_update_property_array_multi_va(zval *object, zend_string *name, void **cache, zval *value, const char *types, int types_length, int types_count, va_list ap)
{
	zval fallback, *slot;

	slot = zephir_fetch_property_dim(object, name, cache, &fallback, BP_VAR_W);

	if (slot != NULL) {
		zephir_array_update_multi_ex(slot, value, types, types_length, types_count, ap);
	}

	zval_ptr_dtor(&fallback);

	return EG(exception) ? FAILURE : SUCCESS;
}

/**
 * `object->property[a][b][] = value`. See zephir_update_property_array().
 */
int zephir_update_property_array_multi(zval *object, const char *property, uint32_t property_length, zval *value, const char *types, int types_length, int types_count, ...)
{
	zend_string *name = zend_string_init(property, property_length, 0);
	int status;
	va_list ap;

	va_start(ap, types_count);
	status = zephir_update_property_array_multi_va(object, name, NULL, value, types, types_length, types_count, ap);
	va_end(ap);

	zend_string_release(name);

	return status;
}

int zephir_update_property_array_multi_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *value, const char *types, int types_length, int types_count, ...)
{
	int status;
	va_list ap;

	va_start(ap, types_count);
	status = zephir_update_property_array_multi_va(object, name, zephir_property_cache(cache_slot), value, types, types_length, types_count, ap);
	va_end(ap);

	return status;
}

/**
 * PHP's `unset($o->x)` (ZEND_UNSET_OBJ). The class of the code running decides
 * what it reaches, never the class of the object: an inaccessible property
 * throws, or goes to __unset() when the class has it. A non-object is left
 * alone.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2784
 */
int zephir_unset_property(zval* object, const char* name)
{
	zend_string *member;
	int status;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return FAILURE;
	}

	member = zend_string_init(name, strlen(name), 0);
	status = zephir_unset_property_cached(object, member, 0);
	zend_string_release(member);

	return status;
}

/**
 * The same with a property name made once for the process and the inline
 * cache slot of the access (0 for none), as PHP hands its opcode's slot to
 * unset_property().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
int zephir_unset_property_cached(zval *object, zend_string *name, zend_ulong cache_slot)
{
	if (Z_TYPE_P(object) != IS_OBJECT) {
		return FAILURE;
	}

	Z_OBJ_HT_P(object)->unset_property(Z_OBJ_P(object), name, zephir_property_cache(cache_slot));

	return SUCCESS;
}

/**
 * `unset(obj->{name})`: zephir_unset_property() with a name of any type,
 * converted as PHP converts it once it knows the container is an object.
 */
int zephir_unset_property_zval(zval *object, const zval *name)
{
	zend_string *member, *tmp_member;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return FAILURE;
	}

	member = zval_try_get_tmp_string((zval *) name, &tmp_member);
	if (UNEXPECTED(member == NULL)) {
		return FAILURE;
	}

	Z_OBJ_HT_P(object)->unset_property(Z_OBJ_P(object), member, NULL);
	zend_tmp_string_release(tmp_member);

	return SUCCESS;
}

/**
 * PHP's `unset($o->x[k])`: the property is fetched for unset
 * (ZEND_FETCH_OBJ_UNSET), which hands out its slot, or else what __get()
 * returns with the engine's "Indirect modification" notice, and the offset is
 * unset in that (ZEND_UNSET_DIM). A non-object is left alone.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2784
 */
int zephir_unset_property_array(zval *object, char *property, unsigned int property_length, zval *index)
{
	zend_string *name;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return SUCCESS;
	}

	name = zend_string_init(property, property_length, 0);
	zephir_unset_property_array_cached(object, name, 0, index);
	zend_string_release(name);

	return SUCCESS;
}

/**
 * The same with a property name made once for the process (#2794) and the
 * inline cache slot of the access, 0 for none (#2796).
 */
int zephir_unset_property_array_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *index)
{
	zval fallback;
	zval *slot;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return SUCCESS;
	}

	slot = zephir_fetch_property_slot(object, name, zephir_property_cache(cache_slot), &fallback, BP_VAR_UNSET, NULL);

	if (!EG(exception)) {
		zephir_array_unset(slot, index, PH_SEPARATE);
	}

	zval_ptr_dtor(&fallback);

	return SUCCESS;
}

int zephir_method_exists_ex(zval *object, const char *method_name, unsigned int method_len)
{
	zend_class_entry *ce;
	zend_object *obj;
	union _zend_function *func = NULL;
	zend_string *method;

	if (EXPECTED(Z_TYPE_P(object) == IS_OBJECT)) {
		ce = Z_OBJCE_P(object);
	} else if (Z_TYPE_P(object) == IS_STRING) {
		ce = zend_fetch_class(Z_STR_P(object), ZEND_FETCH_CLASS_DEFAULT);
	} else {
		return FAILURE;
	}

	if (zend_hash_str_exists(&ce->function_table, method_name, method_len)) {
		return SUCCESS;
	}

	/* A handler may answer for the object it forwards calls to, writing that
	 * object back through the pointer it gets: hand it a copy, as PHP's
	 * method_exists() does, not the caller's zval (#2786). */
	obj    = Z_TYPE_P(object) == IS_OBJECT ? Z_OBJ_P(object) : NULL;
	method = zend_string_init(method_name, method_len, 0);
	if (
		   obj
		&& obj->handlers->get_method
		&& (func = obj->handlers->get_method(&obj, method, NULL))
	) {
		if (func->common.fn_flags & ZEND_ACC_CALL_VIA_TRAMPOLINE) {
			int status = (func->common.scope == zend_ce_closure && zend_string_equals_literal(method, ZEND_INVOKE_FUNC_NAME));

			zend_string_release(method);
			zend_string_release(func->common.function_name);
			zend_free_trampoline(func);
			return status ? SUCCESS : FAILURE;
		}

		zend_string_release(method);
		return SUCCESS;
	}

	zend_string_release(method);
	return FAILURE;
}

int zephir_method_exists(zval *object, const zval *method_name)
{
	if (Z_TYPE_P(method_name) != IS_STRING) {
		zend_error(E_WARNING, "method_exists expected a string");
		return 0;
	}

	char *lcname = zend_str_tolower_dup(Z_STRVAL_P(method_name), Z_STRLEN_P(method_name));
	int res = zephir_method_exists_ex(object, lcname, Z_STRLEN_P(method_name));
	efree(lcname);

	return res;
}

/**
 * The zval a static property lives in, the way ZEND_FETCH_STATIC_PROP_* finds
 * it: from the access's record when the record was filled for this class in
 * this request, otherwise by a lookup that fills it. NULL once an error is
 * pending.
 *
 * Visibility is checked against `scope`, the class the code is written in, as
 * PHP checks it against the class of the running code. An access always
 * passes the same scope, so the record only has to match the class. Neither
 * a NULL record nor a property of a trait is cached, the latter so that the
 * deprecation PHP raises for it comes at every access, as in PHP.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2805
 */
static zval *zephir_static_property_slot(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	int type,
	zephir_static_property_cache *site,
	zend_property_info **prop_info
) {
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	const zend_class_entry *old_scope;
	zend_string *name;
	zval *slot;

	if (site != NULL && site->ce == ce && site->request == zephir_globals_ptr->request_number) {
		*prop_info = site->info;
		slot       = site->slot;

		/* zend_fetch_static_property_address() makes the same check on a cached slot */
		if (UNEXPECTED(Z_TYPE_P(slot) == IS_UNDEF)
			&& (type == BP_VAR_R || type == BP_VAR_RW)
			&& ZEND_TYPE_IS_SET(site->info->type)
		) {
			zend_throw_error(
				NULL,
				"Typed static property %s::$%s must not be accessed before initialization",
				ZSTR_VAL(site->info->ce->name),
				zend_get_unmangled_property_name(site->info->name)
			);
			return NULL;
		}

		return slot;
	}

	old_scope = zephir_get_scope(0);
	zephir_set_scope(scope);

	name = zend_string_init(property, property_length, 0);
	slot = zend_std_get_static_property_with_info(ce, name, type, prop_info);
	zend_string_release(name);

	zephir_set_scope(old_scope);

	if (slot == NULL) {
		return NULL;
	}

	if (site != NULL && !((*prop_info)->ce->ce_flags & ZEND_ACC_TRAIT)) {
		site->ce      = ce;
		site->slot    = slot;
		site->info    = *prop_info;
		site->request = zephir_globals_ptr->request_number;
	}

	return slot;
}

/**
 * The static property slot an offset is about to be written into, with the
 * typed-property check zephir_fetch_property_dim() makes for a write, and as
 * there not for a read-write fetch. NULL once an error is pending.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2747
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
static zval *zephir_static_property_dim(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	int type,
	zephir_static_property_cache *site
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, type, site, &prop_info);

	if (slot == NULL || EG(exception)) {
		return NULL;
	}

	if (type != BP_VAR_W || !ZEND_TYPE_IS_SET(prop_info->type)) {
		prop_info = NULL;
	}

	return zephir_property_dim_assignable(prop_info, slot) == SUCCESS ? slot : NULL;
}

void zephir_static_property_reference(
	zval *result,
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_W, site, &prop_info);

	ZVAL_NULL(result);
	if (slot != NULL && !EG(exception) && zephir_property_slot_make_ref(slot, prop_info) == SUCCESS) {
		ZVAL_COPY(result, slot);
	}
}

int zephir_static_property_bind(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *reference
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_W, site, &prop_info);

	if (slot == NULL || EG(exception)) {
		return FAILURE;
	}

	return zephir_property_slot_bind(slot, prop_info, reference);
}

/**
 * Assigns to the zval a static property lives in, as
 * zend_update_static_property_ex() does once it has found it.
 */
static int zephir_assign_static_property_slot(zval *slot, zend_property_info *prop_info, zval *value)
{
	zval tmp;

	ZVAL_DEREF(value);
	Z_TRY_ADDREF_P(value);

	if (ZEND_TYPE_IS_SET(prop_info->type)) {
		ZVAL_COPY_VALUE(&tmp, value);
		if (!zend_verify_property_type(prop_info, &tmp, /* strict */ 0)) {
			Z_TRY_DELREF_P(value);
			return FAILURE;
		}

		value = &tmp;
	}

	zend_assign_to_variable(slot, value, IS_TMP_VAR, /* strict */ 0);

	return SUCCESS;
}

/**
 * Reads a static property, `ZEND_FETCH_STATIC_PROP_R`, or `_IS` without
 * PH_NOISY. A property PHP code holds by reference is read as the value it
 * refers to.
 */
int zephir_read_static_property_cached(
	zval *result,
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	int flags
) {
	zend_property_info *prop_info;
	int type   = (flags & PH_NOISY) == PH_NOISY ? BP_VAR_R : BP_VAR_IS;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, type, site, &prop_info);

	if (slot == NULL || Z_TYPE_P(slot) == IS_UNDEF) {
		ZVAL_NULL(result);
		return FAILURE;
	}

	ZVAL_DEREF(slot);

	if ((flags & PH_READONLY) == PH_READONLY) {
		ZVAL_COPY_VALUE(result, slot);
	} else {
		ZVAL_COPY(result, slot);
	}

	return SUCCESS;
}

/**
 * `isset(X::$y)`: silent, and false for null.
 */
int zephir_isset_static_property_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_IS, site, &prop_info);

	if (slot == NULL) {
		return 0;
	}

	ZVAL_DEREF(slot);

	return Z_TYPE_P(slot) > IS_NULL;
}

int zephir_update_static_property_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_W, site, &prop_info);

	if (slot == NULL) {
		return FAILURE;
	}

	return zephir_assign_static_property_slot(slot, prop_info, value);
}

/**
 * The slot of a static property a write context writes through,
 * `ZEND_FETCH_STATIC_PROP_W`.
 *
 * zend_std_get_static_property() throws for a property that does not exist
 * rather than answering NULL, so the fallback is only reached when an error
 * is already pending.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2691
 */
zval *zephir_fetch_static_property_write_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *fallback
) {
	zend_property_info *prop_info;
	zval *slot;

	ZVAL_NULL(fallback);
	slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_W, site, &prop_info);

	return slot != NULL ? slot : fallback;
}

/**
 * The read-write slot of a static property, `ZEND_FETCH_STATIC_PROP_RW`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2747
 */
zval *zephir_fetch_static_property_rw_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *fallback
) {
	zval *slot;

	ZVAL_NULL(fallback);
	slot = zephir_static_property_dim(ce, scope, property, property_length, BP_VAR_RW, site);

	return slot != NULL ? slot : fallback;
}

static int zephir_update_static_property_array_multi_va(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value,
	const char *types,
	int types_length,
	int types_count,
	va_list ap
) {
	zval *slot = zephir_static_property_dim(ce, scope, property, property_length, BP_VAR_W, site);

	if (slot != NULL) {
		zephir_array_update_multi_ex(slot, value, types, types_length, types_count, ap);
	}

	return EG(exception) ? FAILURE : SUCCESS;
}

/*
 * Multiple array-offset update
 */
int zephir_update_static_property_array_multi_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value,
	const char *types,
	int types_length,
	int types_count,
	...
) {
	va_list ap;
	int status;

	va_start(ap, types_count);
	status = zephir_update_static_property_array_multi_va(ce, scope, property, property_length, site, value, types, types_length, types_count, ap);
	va_end(ap);

	return status;
}

/*
 * The uncached forms, for code not generated by Zephir. The class is its own
 * scope, as zend_read_static_property() and zend_update_static_property()
 * make it.
 */
int zephir_read_static_property_ce(zval *result, zend_class_entry *ce, const char *property, int len, int flags)
{
	return zephir_read_static_property_cached(result, ce, ce, property, (uint32_t) len, NULL, flags);
}

int zephir_update_static_property_ce(zend_class_entry *ce, const char *property_name, uint32_t property_length, zval *value)
{
	return zephir_update_static_property_cached(ce, ce, property_name, property_length, NULL, value);
}

int zephir_add_static_property_ce(zend_class_entry *ce, const char *property_name, uint32_t property_length, zval *value)
{
	return zephir_add_static_property_cached(ce, ce, property_name, property_length, NULL, value);
}

int zephir_sub_static_property_ce(zend_class_entry *ce, const char *property_name, uint32_t property_length, zval *value)
{
	return zephir_sub_static_property_cached(ce, ce, property_name, property_length, NULL, value);
}

zval *zephir_fetch_static_property_write_ce(zend_class_entry *ce, const char *property, uint32_t property_length, zval *fallback)
{
	return zephir_fetch_static_property_write_cached(ce, ce, property, property_length, NULL, fallback);
}

zval *zephir_fetch_static_property_rw_ce(zend_class_entry *ce, const char *property, uint32_t property_length, zval *fallback)
{
	return zephir_fetch_static_property_rw_cached(ce, ce, property, property_length, NULL, fallback);
}

int zephir_update_static_property_array_multi_ce(
	zend_class_entry *ce,
	const char *property,
	uint32_t property_length,
	zval *value,
	const char *types,
	int types_length,
	int types_count,
	...
) {
	va_list ap;
	int status;

	va_start(ap, types_count);
	status = zephir_update_static_property_array_multi_va(ce, ce, property, property_length, NULL, value, types, types_length, types_count, ap);
	va_end(ap);

	return status;
}

/**
 * `zend_binary_assign_op_typed_prop()`: the result replaces a typed property's
 * value only if the type accepts it. A string is concatenated in place, as in
 * PHP. Like PHP, the result is checked whatever the operator returned.
 */
static void zephir_property_apply_op(zend_property_info *prop_info, zval *zptr, zval *value, binary_op_type op)
{
	zval result;

	if (prop_info == NULL) {
		op(zptr, zptr, value);
		return;
	}

	if (op == concat_function && Z_TYPE_P(zptr) == IS_STRING) {
		concat_function(zptr, zptr, value);
		return;
	}

	ZVAL_UNDEF(&result);
	op(&result, zptr, value);

	if (EXPECTED(zend_verify_property_type(prop_info, &result, 0))) {
		zval_ptr_dtor(zptr);
		ZVAL_COPY_VALUE(zptr, &result);
	} else {
		zval_ptr_dtor(&result);
	}
}

/**
 * `zend_assign_op_overloaded_property()`: an object with no slot to give, for
 * a magic `__get()`, a readonly or a hooked property, is read, operated on
 * and written back.
 */
static void zephir_property_assign_op_overloaded(zend_object *zobj, zend_string *name, void **slot, zval *value, binary_op_type op)
{
	zval rv, result;
	zval *z;

	GC_ADDREF(zobj);
	z = zobj->handlers->read_property(zobj, name, BP_VAR_R, slot, &rv);
	if (UNEXPECTED(EG(exception))) {
		OBJ_RELEASE(zobj);
		return;
	}

	ZVAL_UNDEF(&result);
	if (op(&result, z, value) == SUCCESS) {
		zobj->handlers->write_property(zobj, name, &result, slot);
	}

	if (z == &rv) {
		zval_ptr_dtor(z);
	}

	zval_ptr_dtor(&result);
	OBJ_RELEASE(zobj);
}

/**
 * `o->x op= v`, PHP's ZEND_ASSIGN_OBJ_OP (Zend/zend_vm_def.h).
 *
 * The property is fetched once, read-write, and the operator applies to it in
 * place. That fetch creates an undefined property before it warns (after PHP
 * 8.2's dynamic property deprecation), so a throwing error handler still
 * leaves the property behind with the operator applied, and a class with only
 * `__set()` never sees the write. A reference is operated on through, with
 * the types it is bound to checked as in `zend_binary_assign_op_typed_ref()`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
void zephir_property_assign_op(zval *object, zend_string *name, zend_ulong cache_slot, zval *value, binary_op_type op)
{
	void **slot = zephir_property_cache(cache_slot);
	zend_object *zobj;
	zval *zptr;

	if (UNEXPECTED(Z_TYPE_P(object) != IS_OBJECT)) {
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "assign");
		return;
	}

	zobj = Z_OBJ_P(object);
	zptr = zobj->handlers->get_property_ptr_ptr(zobj, name, BP_VAR_RW, slot);

	if (UNEXPECTED(zptr == NULL)) {
		zephir_property_assign_op_overloaded(zobj, name, slot, value, op);
		return;
	}

	if (UNEXPECTED(Z_ISERROR_P(zptr))) {
		return;
	}

	if (UNEXPECTED(Z_ISREF_P(zptr))) {
		zephir_array_apply_op(zptr, value, op);
		return;
	}

	zephir_property_apply_op(zephir_property_info_for_slot(zobj, zptr), zptr, value, op);
}

/**
 * The same for a property named at runtime, `o->{n} op= v`. A non-object
 * throws before the name is used, which is then converted as PHP converts it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
void zephir_property_assign_op_zval(zval *object, zval *property, zval *value, binary_op_type op)
{
	zend_string *tmp_name;
	zend_string *name;

	if (UNEXPECTED(Z_TYPE_P(object) != IS_OBJECT)) {
		name = zval_get_tmp_string(property, &tmp_name);
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "assign");
		zend_tmp_string_release(tmp_name);

		return;
	}

	name = zval_try_get_tmp_string(property, &tmp_name);
	if (UNEXPECTED(name == NULL)) {
		return;
	}

	zephir_property_assign_op(object, name, 0, value, op);
	zend_tmp_string_release(tmp_name);
}

/**
 * `X::$p op= v`, PHP's ZEND_ASSIGN_STATIC_PROP_OP (Zend/zend_vm_def.h).
 *
 * The property is fetched once, read-write, and the operator applies to it in
 * place, as zephir_property_assign_op() applies it to `o->x`: `.=` extends the
 * string the property owns and `+=` adds to its array. Reading the value out
 * first, as this used to, left it shared, so the operator copied it whole. A
 * reference is operated on through, with the types it is bound to checked,
 * and a typed property takes the result only if its type accepts it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2797
 */
int zephir_static_property_assign_op(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value,
	binary_op_type op
) {
	zend_property_info *prop_info;
	zval *slot = zephir_static_property_slot(ce, scope, property, property_length, BP_VAR_RW, site, &prop_info);

	if (slot == NULL) {
		return FAILURE;
	}

	if (UNEXPECTED(Z_ISREF_P(slot))) {
		zephir_array_apply_op(slot, value, op);
	} else {
		zephir_property_apply_op(ZEND_TYPE_IS_SET(prop_info->type) ? prop_info : NULL, slot, value, op);
	}

	return EG(exception) ? FAILURE : SUCCESS;
}

/*
 * `X::$p += v` and `X::$p -= v` as code generated before #2797 calls them.
 */
int zephir_add_static_property_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value
) {
	return zephir_static_property_assign_op(ce, scope, property, property_length, site, value, add_function);
}

int zephir_sub_static_property_cached(
	zend_class_entry *ce,
	zend_class_entry *scope,
	const char *property,
	uint32_t property_length,
	zephir_static_property_cache *site,
	zval *value
) {
	return zephir_static_property_assign_op(ce, scope, property, property_length, site, value, sub_function);
}

/**
 * `zend_throw_incdec_prop_error()`, an integer property past the range of its
 * type, and the value it is left with.
 */
static zend_long zephir_throw_incdec_prop_error(const zend_property_info *prop_info, int increment)
{
	zend_string *type = zend_type_to_string(prop_info->type);

	zend_type_error(
		increment
			? "Cannot increment property " ZEPHIR_ZSTR_FMT "::$%s of type " ZEPHIR_ZSTR_FMT " past its maximal value"
			: "Cannot decrement property " ZEPHIR_ZSTR_FMT "::$%s of type " ZEPHIR_ZSTR_FMT " past its minimal value",
		ZEPHIR_ZSTR_ARG(prop_info->ce->name),
		zend_get_unmangled_property_name(prop_info->name),
		ZEPHIR_ZSTR_ARG(type)
	);
	zend_string_release(type);

	return increment ? ZEND_LONG_MAX : ZEND_LONG_MIN;
}

/**
 * `zend_get_prop_not_accepting_double()`: the first typed property a
 * reference is bound to that a float cannot be assigned to.
 */
static zend_property_info *zephir_prop_not_accepting_double(zend_reference *ref)
{
	zend_property_info *prop_info;

	ZEND_REF_FOREACH_TYPE_SOURCES(ref, prop_info) {
		if (!(ZEND_TYPE_FULL_MASK(prop_info->type) & MAY_BE_DOUBLE)) {
			return prop_info;
		}
	} ZEND_REF_FOREACH_TYPE_SOURCES_END();

	return NULL;
}

/**
 * `zend_throw_incdec_ref_error()`, the same past the range of a reference.
 */
static zend_long zephir_throw_incdec_ref_error(const zend_property_info *prop_info, int increment)
{
	zend_string *type = zend_type_to_string(prop_info->type);

	zend_type_error(
		increment
			? "Cannot increment a reference held by property " ZEPHIR_ZSTR_FMT "::$%s of type " ZEPHIR_ZSTR_FMT " past its maximal value"
			: "Cannot decrement a reference held by property " ZEPHIR_ZSTR_FMT "::$%s of type " ZEPHIR_ZSTR_FMT " past its minimal value",
		ZEPHIR_ZSTR_ARG(prop_info->ce->name),
		zend_get_unmangled_property_name(prop_info->name),
		ZEPHIR_ZSTR_ARG(type)
	);
	zend_string_release(type);

	return increment ? ZEND_LONG_MAX : ZEND_LONG_MIN;
}

/**
 * `zend_incdec_typed_ref()`: a reference bound to typed properties keeps
 * their types, and an integer one that cannot become a float stops at the
 * range limit.
 */
static void zephir_incdec_typed_ref(zend_reference *ref, int increment)
{
	zval *var_ptr = &ref->val;
	zval copy;

	ZVAL_COPY(&copy, var_ptr);

	if (increment) {
		increment_function(var_ptr);
	} else {
		decrement_function(var_ptr);
	}

	if (UNEXPECTED(Z_TYPE_P(var_ptr) == IS_DOUBLE) && Z_TYPE(copy) == IS_LONG) {
		zend_property_info *error_prop = zephir_prop_not_accepting_double(ref);

		if (UNEXPECTED(error_prop)) {
			ZVAL_LONG(var_ptr, zephir_throw_incdec_ref_error(error_prop, increment));
		}
	} else if (UNEXPECTED(!zend_verify_ref_assignable_zval(ref, var_ptr, 0))) {
		zval_ptr_dtor(var_ptr);
		ZVAL_COPY_VALUE(var_ptr, &copy);
	} else {
		zval_ptr_dtor(&copy);
	}
}

/**
 * `zend_incdec_typed_prop()`, the same for a declared typed property.
 */
static void zephir_incdec_typed_prop(zend_property_info *prop_info, zval *var_ptr, int increment)
{
	zval copy;

	ZVAL_COPY(&copy, var_ptr);

	if (increment) {
		increment_function(var_ptr);
	} else {
		decrement_function(var_ptr);
	}

	if (UNEXPECTED(Z_TYPE_P(var_ptr) == IS_DOUBLE) && Z_TYPE(copy) == IS_LONG) {
		if (!(ZEND_TYPE_FULL_MASK(prop_info->type) & MAY_BE_DOUBLE)) {
			ZVAL_LONG(var_ptr, zephir_throw_incdec_prop_error(prop_info, increment));
		}
	} else if (UNEXPECTED(!zend_verify_property_type(prop_info, var_ptr, 0))) {
		zval_ptr_dtor(var_ptr);
		ZVAL_COPY_VALUE(var_ptr, &copy);
	} else {
		zval_ptr_dtor(&copy);
	}
}

/**
 * `zend_pre_incdec_property_zval()`: the property slot itself is incremented.
 */
static void zephir_property_incdec_slot(zval *prop, zend_property_info *prop_info, int increment)
{
	if (EXPECTED(Z_TYPE_P(prop) == IS_LONG)) {
		if (increment) {
			fast_long_increment_function(prop);
		} else {
			fast_long_decrement_function(prop);
		}

		if (UNEXPECTED(Z_TYPE_P(prop) != IS_LONG) && prop_info
			&& !(ZEND_TYPE_FULL_MASK(prop_info->type) & MAY_BE_DOUBLE)) {
			ZVAL_LONG(prop, zephir_throw_incdec_prop_error(prop_info, increment));
		}

		return;
	}

	if (Z_ISREF_P(prop)) {
		zend_reference *ref = Z_REF_P(prop);

		prop = Z_REFVAL_P(prop);
		if (UNEXPECTED(ZEND_REF_HAS_TYPE_SOURCES(ref))) {
			zephir_incdec_typed_ref(ref, increment);
			return;
		}
	}

	if (prop_info) {
		zephir_incdec_typed_prop(prop_info, prop, increment);
	} else if (increment) {
		increment_function(prop);
	} else {
		decrement_function(prop);
	}
}

/**
 * `let x++` and `let x--` for an `x` that is a reference.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
void zephir_reference_increment(zval *reference)
{
	zephir_property_incdec_slot(reference, NULL, 1);
}

void zephir_reference_decrement(zval *reference)
{
	zephir_property_incdec_slot(reference, NULL, 0);
}

/**
 * `zend_pre_incdec_overloaded_property()`: read, increment, write back.
 */
static void zephir_property_incdec_overloaded(zend_object *zobj, zend_string *name, void **slot, int increment)
{
	zval rv, copy;
	zval *z;

	GC_ADDREF(zobj);
	z = zobj->handlers->read_property(zobj, name, BP_VAR_R, slot, &rv);
	if (UNEXPECTED(EG(exception))) {
		OBJ_RELEASE(zobj);
		return;
	}

	ZVAL_COPY_DEREF(&copy, z);
	if (increment) {
		increment_function(&copy);
	} else {
		decrement_function(&copy);
	}

	zobj->handlers->write_property(zobj, name, &copy, slot);
	OBJ_RELEASE(zobj);
	zval_ptr_dtor(&copy);

	if (z == &rv) {
		zval_ptr_dtor(z);
	}
}

/**
 * `o->x++` and `o->x--`, PHP's ZEND_PRE_INC_OBJ and ZEND_PRE_DEC_OBJ: the
 * read-write fetch of a compound assignment, then PHP's increment, with its
 * range limit for an integer typed property.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2808
 */
void zephir_property_incdec(zval *object, zend_string *name, zend_ulong cache_slot, int increment)
{
	void **slot = zephir_property_cache(cache_slot);
	zend_object *zobj;
	zval *zptr;

	if (UNEXPECTED(Z_TYPE_P(object) != IS_OBJECT)) {
		zephir_throw_non_object_error(object, ZSTR_VAL(name), "increment/decrement");
		return;
	}

	zobj = Z_OBJ_P(object);
	zptr = zobj->handlers->get_property_ptr_ptr(zobj, name, BP_VAR_RW, slot);

	if (UNEXPECTED(zptr == NULL)) {
		zephir_property_incdec_overloaded(zobj, name, slot, increment);
		return;
	}

	if (UNEXPECTED(Z_ISERROR_P(zptr))) {
		return;
	}

	zephir_property_incdec_slot(zptr, zephir_property_info_for_slot(zobj, zptr), increment);
}

/**
 * Writes a PHP reference into a declared property without dereferencing it.
 *
 * write_property() assigns *through* a reference, which is the opposite of
 * what a by-reference closure capture needs: the carrier has to hold the
 * reference itself, so that the closure and the enclosing scope keep sharing
 * one storage slot.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2652
 */
int zephir_update_property_reference(zval *object, const char *property_name, uint32_t property_length, zval *value)
{
	zend_string *property = zend_string_init(property_name, property_length, 0);
	int status            = zephir_update_property_reference_fast(object, property, value);

	zend_string_release(property);

	return status;
}

/**
 * The same with a property name made once for the process, such as a
 * closure's capture (#2794).
 */
int zephir_update_property_reference_fast(zval *object, zend_string *property, zval *value)
{
	zval *slot;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		php_error_docref(NULL, E_WARNING, "Attempt to assign property '%s' of non-object", ZSTR_VAL(property));
		return FAILURE;
	}

	slot = zend_std_get_property_ptr_ptr(Z_OBJ_P(object), property, BP_VAR_W, NULL);

	if (slot == NULL) {
		return FAILURE;
	}

	zval_ptr_dtor(slot);
	ZVAL_COPY(slot, value);

	return SUCCESS;
}

/**
 * Turns a local into a PHP reference holding NULL.
 *
 * NULL rather than UNDEF on purpose: ZEPHIR_CPY_WRT() observes its
 * destination when it is UNDEF, which would register the reference's inner
 * slot with the memory frame and free it twice.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2652
 */
void zephir_make_local_reference(zval *var)
{
	zval value;

	ZVAL_NULL(&value);
	ZVAL_NEW_REF(var, &value);
}

/**
 * -------------------------------------------------------------------------
 * Rebinding a closure that owns a capture carrier
 * -------------------------------------------------------------------------
 *
 * The engine gives an internal-function closure exactly one owned per-instance
 * slot, its bound `$this`, and a capturing closure spends it on the capture
 * carrier. `bindTo()`, `Closure::bind()` and `Closure::call()` each rebuild the
 * closure around a different `$this`, which drops the carrier: the captures
 * read back as NULL and the generated prologue then reads a property off a
 * NULL `this_ptr`.
 *
 * There is no second slot to move the captures into, so the three rebinding
 * entry points are wrapped instead. Each one delegates to the engine's own
 * handler, so scope resolution, validation and the version-specific
 * diagnostics stay PHP's, and then re-points the closure the engine produced
 * at a copy of the carrier.
 *
 * Zephir closures are tagged by giving them a private copy of Closure's object
 * handler table; pointer identity of that table is the marker. A closure that
 * is not ours reaches the saved original handler untouched.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2667
 */

/** Carries the enclosing `$this` on a carrier whose body reads it. */
#define ZEPHIR_CLOSURE_BOUND_THIS "__$zephir_this"

/** Tag for closures that own a capture carrier; rebinding one copies it. */
static zend_object_handlers zephir_closure_carrier_handlers;
/** Tag for closures without captures, so var_dump() has somewhere to land. */
static zend_object_handlers zephir_closure_plain_handlers;
static int zephir_closure_handlers_ready = 0;

static zend_object *(*zephir_closure_std_clone)(zend_object *object) = NULL;

static zend_object *zephir_closure_copy_carrier(zend_object *carrier);
static void zephir_closure_attach_carrier(zval *closure, zend_object *carrier);

static zend_function *zephir_closure_bind_to_fn = NULL;

static zif_handler zephir_closure_std_bind_to = NULL;
static zif_handler zephir_closure_std_bind    = NULL;
static zif_handler zephir_closure_std_call    = NULL;

/**
 * The object a closure is bound to, or NULL. zend_get_closure_this_ptr()
 * returns the `$this` slot before PHP 8.6 and the object from 8.6 on.
 */
static zend_object *zephir_closure_bound_object(zval *closure)
{
#if PHP_VERSION_ID >= 80600
	return zend_get_closure_this_ptr(closure);
#else
	zval *bound = zend_get_closure_this_ptr(closure);

	return bound != NULL && Z_TYPE_P(bound) == IS_OBJECT ? Z_OBJ_P(bound) : NULL;
#endif
}

static int zephir_closure_is_ours(zval *closure)
{
	return closure != NULL
		&& Z_TYPE_P(closure) == IS_OBJECT
		&& (Z_OBJ_HT_P(closure) == &zephir_closure_carrier_handlers
			|| Z_OBJ_HT_P(closure) == &zephir_closure_plain_handlers);
}

static int zephir_closure_has_carrier(zval *closure)
{
	return closure != NULL
		&& Z_TYPE_P(closure) == IS_OBJECT
		&& Z_OBJ_HT_P(closure) == &zephir_closure_carrier_handlers;
}

/**
 * Rebinding a closure without captures needs no carrier, but the closure the
 * engine returns is a fresh object carrying the engine's own handlers, so it
 * has to be re-tagged or var_dump() of it would crash again.
 */
static void zephir_closure_delegate_plain(zval *rebound)
{
	if (!EG(exception) && Z_TYPE_P(rebound) == IS_OBJECT) {
		Z_OBJ_P(rebound)->handlers = &zephir_closure_plain_handlers;
	}
}

/**
 * A clone keeps whichever tag its source carried, so `clone $closure` followed
 * by a rebind still finds the carrier. It gets a carrier of its own: PHP
 * copies the captures and the static variables of a closure it clones.
 */
static zend_object *zephir_closure_clone_obj(zend_object *object)
{
	const zend_object_handlers *handlers = object->handlers;
	zend_object *clone = zephir_closure_std_clone(object);
	zend_object *carrier;
	zval closure;

	if (clone == NULL) {
		return NULL;
	}

	clone->handlers = handlers;

	if (handlers != &zephir_closure_carrier_handlers) {
		return clone;
	}

	ZVAL_OBJ(&closure, object);
	carrier = zephir_closure_bound_object(&closure);

	if (carrier == NULL) {
		return clone;
	}

	ZVAL_OBJ(&closure, clone);
	zephir_closure_attach_carrier(&closure, zephir_closure_copy_carrier(carrier));

	return Z_OBJ(closure);
}

/**
 * zend_closure_get_debug_info() reads func.op_array.filename with no
 * ZEND_USER_FUNCTION guard, and that field lies past the end of a
 * zend_internal_function, so var_dump() of any closure compiled by Zephir used
 * to hand zend_string_addref() a NULL pointer. Report the shape an internal
 * closure actually has: its name, its captures, and the object its body sees
 * as `$this` rather than the carrier holding it.
 */
static HashTable *zephir_closure_get_debug_info(zend_object *object, int *is_temp)
{
	const zend_function *func;
	zend_object *carrier = NULL;
	zend_object *bound;
	zend_string *name;
	zend_property_info *info;
	zval closure_zv, captures, value;
	HashTable *debug_info;

	*is_temp   = 1;
	debug_info = zend_new_array(4);
	func       = zend_get_closure_method_def(object);

	ZVAL_STR_COPY(&value, func->common.function_name);
	zend_hash_str_update(debug_info, ZEND_STRL("name"), &value);

	ZVAL_OBJ(&closure_zv, object);
	bound = zephir_closure_bound_object(&closure_zv);

	if (bound != NULL) {
		if (object->handlers == &zephir_closure_carrier_handlers) {
			carrier = bound;
		} else {
			ZVAL_OBJ_COPY(&value, bound);
			zend_hash_str_update(debug_info, ZEND_STRL("this"), &value);
		}
	}

	if (carrier == NULL) {
		return debug_info;
	}

	array_init(&captures);

	ZEND_HASH_FOREACH_STR_KEY_PTR(&carrier->ce->properties_info, name, info) {
		zval *slot = OBJ_PROP(carrier, info->offset);

		if (name == NULL || Z_TYPE_P(slot) == IS_UNDEF) {
			continue;
		}

		/* A static variable the body has not reached yet. */
		if ((info->flags & ZEND_ACC_PRIVATE) && !zephir_static_has_value(slot)) {
			continue;
		}

		if (zend_string_equals_literal(name, ZEPHIR_CLOSURE_BOUND_THIS)) {
			if (Z_TYPE_P(slot) == IS_OBJECT) {
				ZVAL_COPY(&value, slot);
				zend_hash_str_update(debug_info, ZEND_STRL("this"), &value);
			}

			continue;
		}

		ZVAL_COPY(&value, Z_ISREF_P(slot) ? Z_REFVAL_P(slot) : slot);
		zend_hash_update(Z_ARRVAL(captures), name, &value);
	} ZEND_HASH_FOREACH_END();

	if (zend_hash_num_elements(Z_ARRVAL(captures)) > 0) {
		zend_hash_str_update(debug_info, ZEND_STRL("static"), &captures);
	} else {
		zval_ptr_dtor(&captures);
	}

	return debug_info;
}

/**
 * Copies a capture carrier for a closure that is cloned or rebound.
 */
static zend_object *zephir_closure_copy_carrier(zend_object *carrier)
{
	zval carrier_zv;
	zend_object *copy;
	uint32_t i;

	object_init_ex(&carrier_zv, carrier->ce);
	copy = Z_OBJ(carrier_zv);

	for (i = 0; i < (uint32_t) carrier->ce->default_properties_count; i++) {
		zval *source = &carrier->properties_table[i];
		zval *target = &copy->properties_table[i];

		if (Z_TYPE_P(source) == IS_UNDEF) {
			continue;
		}

		zval_ptr_dtor(target);

		/**
		 * The rule zend_array_dup_value() applies to a user closure's
		 * `use (...)` slots on a rebind: a reference nobody else holds is
		 * split off into a private copy, one that is still shared stays
		 * shared. Matching it is what makes `use (&x)` behave the same in a
		 * rebound Zephir closure as in a rebound PHP one.
		 *
		 * PHP dereferences the slot outright, which cannot be done here: the
		 * generated body reads a by-reference capture through Z_REFVAL_P()
		 * unconditionally, so the copy has to stay a reference. A brand new
		 * one nobody else holds is indistinguishable from a plain value.
		 */
		if (Z_ISREF_P(source) && Z_REFCOUNT_P(source) == 1) {
			zval inner;

			ZVAL_COPY(&inner, Z_REFVAL_P(source));
			ZVAL_NEW_REF(target, &inner);
		} else {
			ZVAL_COPY(target, source);
		}
	}

	return copy;
}

/**
 * Closure::call() runs the closure itself on another `$this`, so what the body
 * writes to a capture by reference or a static variable stays in the closure:
 * the copy it runs on refers to the same values. A static variable without a
 * value is shared as well, for the copy to give it one.
 */
static void zephir_closure_share_references(zend_object *carrier, zend_object *copy)
{
	uint32_t i;

	for (i = 0; i < (uint32_t) carrier->ce->default_properties_count; i++) {
		zval *source = &carrier->properties_table[i];
		zval *target = &copy->properties_table[i];

		/* The compiler declares a static variable, and nothing else, private. */
		if (!Z_ISREF_P(source) && (carrier->ce->properties_info_table[i]->flags & ZEND_ACC_PRIVATE)) {
			zval no_value;

			ZVAL_UNDEF(&no_value);
			ZVAL_NEW_REF(source, &no_value);
		}

		if (Z_ISREF_P(source)) {
			zval_ptr_dtor(target);
			ZVAL_COPY(target, source);
		}
	}
}

/**
 * Re-points a closure the engine has just built at `carrier`, whose reference
 * it takes over.
 */
static void zephir_closure_attach_carrier(zval *closure, zend_object *carrier)
{
#if PHP_VERSION_ID >= 80600
	zend_class_entry *called_scope;
	zend_function *bound_func;
	zend_function *invoke;
	zend_object *bound_this;
	zval fresh;

	/**
	 * PHP 8.6 no longer hands out the `$this` slot, so the closure is built
	 * again around the copy, with the scope and called scope the engine just
	 * resolved. It is built from the carrier class's own `__invoke`, as at
	 * creation: the engine drops `$this` from a closure over a function that
	 * has no scope, and an unbound scope is exactly what the rebound
	 * function may now carry.
	 */
	invoke = zend_hash_str_find_ptr(&carrier->ce->function_table, ZEND_STRL(ZEND_INVOKE_FUNC_NAME));

	if (invoke == NULL
		|| Z_OBJ_HT_P(closure)->get_closure(Z_OBJ_P(closure), &called_scope, &bound_func, &bound_this, 1) == FAILURE) {
		OBJ_RELEASE(carrier);
		return;
	}

	zend_create_closure(&fresh, invoke, bound_func->common.scope, called_scope, carrier);
	OBJ_RELEASE(carrier);

	zval_ptr_dtor(closure);
	ZVAL_COPY_VALUE(closure, &fresh);
#else
	zval *slot = zend_get_closure_this_ptr(closure);

	if (slot == NULL) {
		OBJ_RELEASE(carrier);
		return;
	}

	/* Releases the `$this` the engine bound; safe on the IS_UNDEF an unbind leaves. */
	zval_ptr_dtor(slot);
	ZVAL_OBJ(slot, carrier);
#endif

	Z_OBJ_P(closure)->handlers = &zephir_closure_carrier_handlers;
}

/**
 * Gives a closure the engine has just rebound a copy of `source`'s carrier,
 * so it keeps the captures the rebind would otherwise have dropped, and
 * points the copy's enclosing `$this` at the new object.
 */
static void zephir_closure_adopt_carrier(zval *rebound, zval *source, zval *new_this)
{
	zend_object *carrier = zephir_closure_bound_object(source);
	zval copy, bound;

	if (carrier == NULL) {
		return;
	}

	ZVAL_OBJ(&copy, zephir_closure_copy_carrier(carrier));

	if (zend_hash_str_exists(&carrier->ce->properties_info, ZEND_STRL(ZEPHIR_CLOSURE_BOUND_THIS))) {
		if (new_this != NULL && Z_TYPE_P(new_this) == IS_OBJECT) {
			ZVAL_COPY_VALUE(&bound, new_this);
		} else {
			ZVAL_NULL(&bound);
		}

		zephir_update_property_zval(&copy, ZEND_STRL(ZEPHIR_CLOSURE_BOUND_THIS), &bound);
	}

	zephir_closure_attach_carrier(rebound, Z_OBJ(copy));
}

/**
 * PHP refuses to unbind `$this` from a closure whose body reads it, but it
 * gates that on ZEND_ACC_USES_THIS, a flag its compiler only ever sets on a
 * user function. An internal-function closure can never carry it, so the check
 * has to be made here. The carrier declaring ZEPHIR_CLOSURE_BOUND_THIS is
 * exactly the compiler's record that the body reads `this`.
 */
static int zephir_closure_refuse_unbind(zval *closure, zval *new_this)
{
	zend_object *bound;

	if (new_this != NULL && Z_TYPE_P(new_this) == IS_OBJECT) {
		return 0;
	}

	bound = zephir_closure_bound_object(closure);

	if (bound == NULL
		|| !zend_hash_str_exists(&bound->ce->properties_info, ZEND_STRL(ZEPHIR_CLOSURE_BOUND_THIS))) {
		return 0;
	}

#if PHP_VERSION_ID >= 80500
	zend_error(E_WARNING, "Cannot unbind $this of closure using $this, this will be an error in PHP 9");
#else
	zend_error(E_WARNING, "Cannot unbind $this of closure using $this");
#endif

	return 1;
}

static ZEND_NAMED_FUNCTION(zephir_closure_bind_to)
{
	zval *closure  = getThis();
	zval *new_this = NULL;

	if (!zephir_closure_has_carrier(closure)) {
		zephir_closure_std_bind_to(INTERNAL_FUNCTION_PARAM_PASSTHRU);

		if (zephir_closure_is_ours(closure)) {
			zephir_closure_delegate_plain(return_value);
		}

		return;
	}

	/**
	 * Read the argument off the frame rather than parsing it: the delegated
	 * handler parses the same frame, and parsing here as well would report a
	 * bad argument twice.
	 */
	if (ZEND_NUM_ARGS() >= 1) {
		new_this = ZEND_CALL_ARG(execute_data, 1);

		if (zephir_closure_refuse_unbind(closure, new_this)) {
			RETURN_NULL();
		}
	}

	zephir_closure_std_bind_to(INTERNAL_FUNCTION_PARAM_PASSTHRU);

	if (EG(exception) || Z_TYPE_P(return_value) != IS_OBJECT) {
		return;
	}

	zephir_closure_adopt_carrier(return_value, closure, new_this);
}

static ZEND_NAMED_FUNCTION(zephir_closure_bind)
{
	zval *closure  = ZEND_NUM_ARGS() >= 1 ? ZEND_CALL_ARG(execute_data, 1) : NULL;
	zval *new_this = NULL;

	if (!zephir_closure_has_carrier(closure)) {
		zephir_closure_std_bind(INTERNAL_FUNCTION_PARAM_PASSTHRU);

		if (zephir_closure_is_ours(closure)) {
			zephir_closure_delegate_plain(return_value);
		}

		return;
	}

	if (ZEND_NUM_ARGS() >= 2) {
		new_this = ZEND_CALL_ARG(execute_data, 2);

		if (zephir_closure_refuse_unbind(closure, new_this)) {
			RETURN_NULL();
		}
	}

	zephir_closure_std_bind(INTERNAL_FUNCTION_PARAM_PASSTHRU);

	if (EG(exception) || Z_TYPE_P(return_value) != IS_OBJECT) {
		return;
	}

	zephir_closure_adopt_carrier(return_value, closure, new_this);
}

static ZEND_NAMED_FUNCTION(zephir_closure_call)
{
	zval *closure  = getThis();
	zval *new_this;
	zval rebound, retval;
	zend_fcall_info fci;
	zend_fcall_info_cache fci_cache;
	char *error = NULL;

	if (!zephir_closure_has_carrier(closure)
		|| zephir_closure_bind_to_fn == NULL
		|| ZEND_NUM_ARGS() < 1
		|| Z_TYPE_P(ZEND_CALL_ARG(execute_data, 1)) != IS_OBJECT) {
		zephir_closure_std_call(INTERNAL_FUNCTION_PARAM_PASSTHRU);
		return;
	}

	new_this = ZEND_CALL_ARG(execute_data, 1);

	/**
	 * Closure::call() builds no lasting closure of its own: it copies the
	 * function onto the stack, delivers `$this` out of band and restores the
	 * unwrapped internal handler, so there is nothing to re-point afterwards.
	 * It binds the new object as both `$this` and the scope, which is what
	 * bindTo($object, $object) does, so route it through there to get the
	 * identical validation and diagnostics and then invoke the result.
	 */
	ZVAL_UNDEF(&rebound);
	zend_call_known_instance_method_with_2_params(
		zephir_closure_bind_to_fn,
		Z_OBJ_P(closure),
		&rebound,
		new_this,
		new_this
	);

	if (EG(exception) || Z_TYPE(rebound) != IS_OBJECT) {
		zval_ptr_dtor(&rebound);
		RETURN_NULL();
	}

	zephir_closure_share_references(zephir_closure_bound_object(closure), zephir_closure_bound_object(&rebound));

	ZVAL_UNDEF(&retval);

	if (zend_fcall_info_init(&rebound, 0, &fci, &fci_cache, NULL, &error) == SUCCESS) {
		fci.retval       = &retval;
		fci.param_count  = ZEND_NUM_ARGS() - 1;
		fci.params       = fci.param_count > 0 ? ZEND_CALL_ARG(execute_data, 2) : NULL;
		fci.named_params = (ZEND_CALL_INFO(execute_data) & ZEND_CALL_HAS_EXTRA_NAMED_PARAMS)
			? EX(extra_named_params)
			: NULL;

		zend_call_function(&fci, &fci_cache);
	}

	if (error != NULL) {
		efree(error);
	}

	zval_ptr_dtor(&rebound);

	if (Z_TYPE(retval) != IS_UNDEF) {
		if (Z_ISREF(retval)) {
			zend_unwrap_reference(&retval);
		}

		ZVAL_COPY_VALUE(return_value, &retval);
	}
}

static zif_handler zephir_closure_install(const char *name, size_t name_length, zif_handler handler, zend_function **function)
{
	zend_function *entry = zend_hash_str_find_ptr(&zend_ce_closure->function_table, name, name_length);
	zif_handler previous;

	if (entry == NULL || entry->type != ZEND_INTERNAL_FUNCTION) {
		return NULL;
	}

	previous = entry->internal_function.handler;
	entry->internal_function.handler = handler;

	if (function != NULL) {
		*function = entry;
	}

	return previous;
}

static void zephir_closure_restore(const char *name, size_t name_length, zif_handler ours, zif_handler previous)
{
	zend_function *entry;

	if (previous == NULL) {
		return;
	}

	entry = zend_hash_str_find_ptr(&zend_ce_closure->function_table, name, name_length);

	/* Only when nobody wrapped us in turn, so two Zephir extensions unload safely. */
	if (entry != NULL && entry->type == ZEND_INTERNAL_FUNCTION && entry->internal_function.handler == ours) {
		entry->internal_function.handler = previous;
	}
}

/**
 * Tags a freshly created closure, snapshotting Closure's handler table the
 * first time round.
 *
 * The snapshot cannot be taken at MINIT: the table is file-static in the
 * engine, ce->default_object_handlers only exists from PHP 8.3, and a closure
 * cannot be built before init_executor() has set up the object store. Threads
 * racing here write identical bytes.
 */
static void zephir_closure_tag(zval *closure, int has_carrier)
{
	zend_object *object = Z_OBJ_P(closure);

	if (!zephir_closure_handlers_ready) {
		memcpy(&zephir_closure_carrier_handlers, object->handlers, sizeof(zend_object_handlers));

		zephir_closure_std_clone = zephir_closure_carrier_handlers.clone_obj;

		zephir_closure_carrier_handlers.clone_obj      = zephir_closure_clone_obj;
		zephir_closure_carrier_handlers.get_debug_info = zephir_closure_get_debug_info;

		memcpy(&zephir_closure_plain_handlers, &zephir_closure_carrier_handlers, sizeof(zend_object_handlers));

		zephir_closure_handlers_ready = 1;
	}

	object->handlers = has_carrier
		? &zephir_closure_carrier_handlers
		: &zephir_closure_plain_handlers;
}

void zephir_closure_module_init(void)
{
	zephir_closure_std_bind_to = zephir_closure_install(ZEND_STRL("bindto"), zephir_closure_bind_to, &zephir_closure_bind_to_fn);
	zephir_closure_std_bind    = zephir_closure_install(ZEND_STRL("bind"), zephir_closure_bind, NULL);
	zephir_closure_std_call    = zephir_closure_install(ZEND_STRL("call"), zephir_closure_call, NULL);
}

void zephir_closure_module_shutdown(void)
{
	zephir_closure_restore(ZEND_STRL("bindto"), zephir_closure_bind_to, zephir_closure_std_bind_to);
	zephir_closure_restore(ZEND_STRL("bind"), zephir_closure_bind, zephir_closure_std_bind);
	zephir_closure_restore(ZEND_STRL("call"), zephir_closure_call, zephir_closure_std_call);

	zephir_closure_std_bind_to = NULL;
	zephir_closure_std_bind    = NULL;
	zephir_closure_std_call    = NULL;
	zephir_closure_bind_to_fn  = NULL;
}

/**
 * Creates a closure bound to `bound_this`, scoped by `scope_this`.
 *
 * A closure with `use (...)` captures binds a per-creation capture carrier as
 * its `$this`, because that is the only per-instance slot the engine gives an
 * internal-function closure. The scope has to keep coming from the enclosing
 * object, or the body would lose access to its protected/private members.
 * The two are the same object for every other closure.
 *
 * `has_carrier` says which of the two it is. It is passed explicitly rather
 * than inferred from the two arguments being different, because rebinding
 * depends on it: only a carrier has to be copied across to the new closure.
 */
static int zephir_create_closure_impl(zval *return_value, zval *bound_this, zval *scope_this, zend_class_entry *ce, const char *method_name, uint32_t method_length, int has_carrier)
{
	zend_function *function_ptr;
	zend_class_entry *scope_ce;
	zend_class_entry *called_ce;

	if ((function_ptr = zend_hash_str_find_ptr(&ce->function_table, method_name, method_length)) == NULL) {
		ZVAL_NULL(return_value);
		return FAILURE;
	}

	/**
	 * The scope is the class the closure is written in, as PHP takes it from
	 * the declaring function, and not the class of the enclosing object, which
	 * may be a subclass: the body reaches exactly the private and protected
	 * members that code could. The called scope, what `static` names, is the
	 * enclosing object's class or else the creator's own called scope, as PHP
	 * takes it from the creating frame. A closure written in a function has
	 * no class.
	 *
	 * @see https://github.com/zephir-lang/zephir/issues/2734
	 * @see https://github.com/zephir-lang/zephir/issues/2825
	 */
	scope_ce  = zephir_get_calling_scope();
	called_ce = (scope_this && Z_TYPE_P(scope_this) == IS_OBJECT)
		? Z_OBJCE_P(scope_this)
		: zephir_get_called_scope(EG(current_execute_data));

	/**
	 * The engine wraps an internal function's handler with
	 * zend_closure_internal_handler(), whose only job is to release the
	 * reference every call path takes on the closure object
	 * (zend_call_function() does it unconditionally for ZEND_ACC_CLOSURE, and
	 * the internal-call teardown releases nothing else). Restoring
	 * orig_internal_handler here used to bypass that release, so each
	 * invocation leaked one reference and the closure - with everything it
	 * held - was never freed.
	 */
#if PHP_VERSION_ID >= 80600
	zend_create_closure(
		return_value,
		function_ptr,
		scope_ce,
		called_ce,
		bound_this && Z_TYPE_P(bound_this) == IS_OBJECT ? Z_OBJ_P(bound_this) : NULL
	);
#else
	zend_create_closure(return_value, function_ptr, scope_ce, called_ce, bound_this);
#endif

	/* Marks the closure as ours, so a rebind can find its carrier. */
	zephir_closure_tag(return_value, has_carrier);

	return SUCCESS;
}

/**
 * The name PHP gives a closure, which `__FUNCTION__` and `__METHOD__` report
 * in its body: `Ns\{closure}` before PHP 8.4 and `{closure:Class::method():LINE}`
 * from 8.4 on.
 *
 * The closure itself keeps the name of the method it is built from: Xdebug
 * reads a function with ZEND_ACC_CLOSURE and a name ending in `}` as a user
 * closure, and dereferences op_array fields an internal function lacks.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2825
 */
void zephir_closure_name(zval *return_value, const char *legacy, size_t legacy_length, const char *modern, size_t modern_length)
{
#if PHP_VERSION_ID >= 80400
	ZVAL_STRINGL(return_value, modern, modern_length);
#else
	ZVAL_STRINGL(return_value, legacy, legacy_length);
#endif
}

/**
 * Creates a closure bound to a per-creation capture carrier.
 */
int zephir_create_closure_bound(zval *return_value, zval *bound_this, zval *scope_this, zend_class_entry *ce, const char *method_name, uint32_t method_length)
{
	return zephir_create_closure_impl(return_value, bound_this, scope_this, ce, method_name, method_length, 1);
}

/**
 * Creates a closure whose bound object doubles as its scope.
 */
int zephir_create_closure_ex(zval *return_value, zval *this_ptr, zend_class_entry *ce, const char *method_name, uint32_t method_length)
{
	return zephir_create_closure_impl(return_value, this_ptr, this_ptr, ce, method_name, method_length, 0);
}

/**
 * Copied from php-src source tree for PHP 8.4, with its fix for positional
 * parameters in named_params (6d7cc61e048)
 */
#if PHP_VERSION_ID < 80400
static zend_result object_init_with_constructor(zval *arg, zend_class_entry *class_type, uint32_t param_count, zval *params, HashTable *named_params)
{
	zend_result status = object_and_properties_init(arg, class_type, NULL);
	if (UNEXPECTED(status == FAILURE)) {
		ZVAL_UNDEF(arg);
		return FAILURE;
	}
	zend_object *obj = Z_OBJ_P(arg);
	zend_function *constructor = obj->handlers->get_constructor(obj);
	if (constructor == NULL) {
		/* The constructor can be NULL for 2 different reasons:
		 * - It is not defined
		 * - We are not allowed to call the constructor (e.g. private, or internal opaque class)
		 *   and an exception has been thrown
		 * in the former case, we are (mostly) done and the object is initialized,
		 * in the latter we need to destroy the object as initialization failed
		 */
		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(arg);
			ZVAL_UNDEF(arg);
			return FAILURE;
		}

		/* Surprisingly, this is the only case where internal classes will allow to pass extra arguments
		 * However, if there are named arguments (and it is not empty),
		 * an Error must be thrown to be consistent with new ClassName() */
		if (UNEXPECTED(named_params != NULL && zend_hash_num_elements(named_params) != 0)) {
			/* As named_arguments may contain positional args we need to check there is actually a string key */
			zend_string *arg_name;
			ZEND_HASH_FOREACH_STR_KEY(named_params, arg_name) {
				if (arg_name == NULL) {
					continue;
				}
				/* Throw standard Error */
				zend_throw_error(NULL, "Unknown named parameter $%s", ZSTR_VAL(arg_name));
				/* Do not call destructor, free object, and set arg to IS_UNDEF */
				zend_object_store_ctor_failed(obj);
				zval_ptr_dtor(arg);
				ZVAL_UNDEF(arg);
				return FAILURE;
			} ZEND_HASH_FOREACH_END();
		}
		return SUCCESS;
	}
	/* A constructor should not return a value, however if an exception is thrown
	 * zend_call_known_function() will set the retval to IS_UNDEF */
	zval retval;
	zend_call_known_function(
		constructor,
		obj,
		class_type,
		&retval,
		param_count,
		params,
		named_params
	);
	if (Z_TYPE(retval) == IS_UNDEF) {
		/* Do not call destructor, free object, and set arg to IS_UNDEF */
		zend_object_store_ctor_failed(obj);
		zval_ptr_dtor(arg);
		ZVAL_UNDEF(arg);
		return FAILURE;
	} else {
		/* Unlikely, but user constructors may return any value they want */
		zval_ptr_dtor(&retval);
		return SUCCESS;
	}
}
#endif

/**
 * Creates a new instance dynamically. Call constructor without parameters
 */
int zephir_create_instance(zval *return_value, const zval *class_name)
{
	zend_class_entry *ce;

	if (Z_TYPE_P(class_name) != IS_STRING) {
		zephir_throw_exception_string(spl_ce_RuntimeException, SL("Invalid class name"));
		return FAILURE;
	}

	ce = zend_fetch_class(Z_STR_P(class_name), ZEND_FETCH_CLASS_DEFAULT);
	if (!ce) {
		ZVAL_NULL(return_value);
		return FAILURE;
	}

	return object_init_with_constructor(return_value, ce, 0, NULL, NULL);
}

/**
 * Creates a new instance dynamically calling constructor with parameters
 */
int zephir_create_instance_params(zval *return_value, const zval *class_name, zval *params)
{
	zend_class_entry *ce;
	HashTable *named_params = NULL;
	zend_string *key;
	zval *args = NULL, *value;
	uint32_t param_count = 0, size;
	int status;

	if (Z_TYPE_P(class_name) != IS_STRING) {
		zephir_throw_exception_string(spl_ce_RuntimeException, SL("Invalid class name"));
		return FAILURE;
	}

	if (Z_TYPE_P(params) != IS_ARRAY) {
		zephir_throw_exception_string(spl_ce_RuntimeException, SL("Instantiation parameters must be an array"));
		return FAILURE;
	}

	ce = zend_fetch_class(Z_STR_P(class_name), ZEND_FETCH_CLASS_AUTO);
	if (!ce) {
		ZVAL_NULL(return_value);
		return FAILURE;
	}

	/**
	 * Send the integer keys before the first string key as positional
	 * parameters and all other keys as named parameters, as
	 * new ClassName(...params) does. The first named key is then always a
	 * string, which object_init_with_constructor() needs to report an unknown
	 * named parameter for a class without a constructor (before php-src
	 * 6d7cc61e048 it read a NULL name).
	 */
	size = zend_hash_num_elements(Z_ARRVAL_P(params));
	if (size > 0) {
		args = safe_emalloc(size, sizeof(zval), 0);
	}

	ZEND_HASH_FOREACH_STR_KEY_VAL(Z_ARRVAL_P(params), key, value) {
		if (key == NULL && named_params == NULL) {
			/* Borrowed: the call copies its arguments before running */
			ZVAL_COPY_VALUE(&args[param_count++], value);
			continue;
		}

		if (named_params == NULL) {
			named_params = zend_new_array(size - param_count);
		}

		Z_TRY_ADDREF_P(value);
		if (key != NULL) {
			zend_hash_add_new(named_params, key, value);
		} else {
			/* A positional argument after a named one: the call rejects it */
			zend_hash_next_index_insert_new(named_params, value);
		}
	} ZEND_HASH_FOREACH_END();

	status = object_init_with_constructor(return_value, ce, param_count, args, named_params);

	if (named_params != NULL) {
		zend_array_destroy(named_params);
	}

	if (args != NULL) {
		efree(args);
	}

	return status;
}
