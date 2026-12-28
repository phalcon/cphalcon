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
#include <php_ext.h>
#include <php_main.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>
#include <Zend/zend_attributes.h>
#include <ext/spl/spl_exceptions.h>

#include "kernel/main.h"
#include "kernel/array.h"
#include "kernel/memory.h"
#include "kernel/fcall.h"
#include "kernel/object.h"
#include "kernel/exception.h"
#include "kernel/buffer.h"
#include "kernel/generator.h"


zend_string* i_parent = NULL;
zend_string* i_static = NULL;
zend_string* i_self   = NULL;

/**
 * Parses method parameters with minimum overhead
 */
int zephir_fetch_parameters(int num_args, int required_args, int optional_args, ...)
{
	va_list va;
	int arg_count = ZEND_CALL_NUM_ARGS(EG(current_execute_data));
	zval *arg, **p;
	int i;

	if (num_args < required_args || (num_args > (required_args + optional_args))) {
		zephir_throw_exception_string(spl_ce_BadMethodCallException, SL("Wrong number of parameters"));
		return FAILURE;
	}

	if (num_args > arg_count) {
		zephir_throw_exception_string(spl_ce_BadMethodCallException, SL("Could not obtain parameters for parsing"));
		return FAILURE;
	}

	if (!num_args) {
		return SUCCESS;
	}

	va_start(va, optional_args);

	i = 0;
	while (num_args-- > 0) {
		arg = ZEND_CALL_ARG(EG(current_execute_data), i + 1);
		p = va_arg(va, zval **);
		*p = arg;

		i++;
	}

	va_end(va);

	return SUCCESS;
}

int zephir_fetch_parameters_variadic(int num_args, int required_args, int optional_args, ...)
{
	va_list va;
	zval *arg, **p;
	int i, fixed_args;

	if (num_args < required_args) {
		zephir_throw_exception_string(spl_ce_BadMethodCallException, SL("Wrong number of parameters"));
		return FAILURE;
	}

	fixed_args = required_args + optional_args;

	va_start(va, optional_args);

	for (i = 0; i < fixed_args; i++) {
		p = va_arg(va, zval **);
		if (i < num_args) {
			arg = ZEND_CALL_ARG(EG(current_execute_data), i + 1);
			*p = arg;
		}
	}

	va_end(va);

	return SUCCESS;
}

/**
 * The slot of a superglobal in the global symbol table, added as null when
 * missing. An auto global created on first use (`_SERVER`, `_ENV`,
 * `_REQUEST`) is created first, so it cannot later overwrite the slot.
 */
static zval *zephir_global_slot(zend_string *name)
{
	zval *slot;

	if (PG(auto_globals_jit)) {
		zend_is_auto_global(name);
	}

	slot = zend_hash_find_ind(&EG(symbol_table), name);
	if (slot == NULL) {
		slot = zend_hash_update(&EG(symbol_table), name, &EG(uninitialized_zval));
	}

	return slot;
}

/**
 * Points `arr` at the value of a superglobal, which it borrows: `arr` owns no
 * reference, so it must never be released or overwritten by anything but this
 * function. A write to an element of `arr` changes the global itself.
 *
 * The slot is changed in place, so a reference to the global, such as the one
 * the session keeps to `$_SESSION`, stays bound to it: a missing or null
 * global becomes an empty array, as Zephir never leaves a superglobal null,
 * and an array other variables share is separated first, as PHP separates it
 * before a write. Any other value is borrowed as it is.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2856
 */
int zephir_get_global(zval *arr, const char *global, unsigned int global_length)
{
	zend_string *name = zend_string_init(global, global_length, 0);
	int status        = zephir_get_global_fast(arr, name);

	zend_string_release(name);

	return status;
}

/**
 * The same with a superglobal name the generated code made once for the
 * process (see ZEPHIR_INTERNED in kernel/main.h).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
int zephir_get_global_fast(zval *arr, zend_string *name)
{
	zval *slot = zephir_global_slot(name);
	int status = SUCCESS;

	ZVAL_DEREF(slot);

	if (Z_TYPE_P(slot) == IS_NULL) {
		array_init(slot);
		status = FAILURE;
	} else if (Z_TYPE_P(slot) == IS_ARRAY) {
		SEPARATE_ARRAY(slot);
	}

	ZVAL_COPY_VALUE(arr, slot);

	return status;
}

/**
 * `let <superglobal> = value`: assigns `value` to the global the way PHP's
 * ASSIGN does. A global bound to a reference is written through it, a typed
 * one checked against its type, and the old value is released only after the
 * slot holds the new one. `value` keeps its own reference.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2856
 */
int zephir_set_global(const char *global, unsigned int global_length, zval *value)
{
	zend_string *name = zend_string_init(global, global_length, 0);
	int status        = zephir_set_global_fast(name, value);

	zend_string_release(name);

	return status;
}

/**
 * The same with a superglobal name made once for the process (#2794).
 */
int zephir_set_global_fast(zend_string *name, zval *value)
{
	zephir_array_assign_value(zephir_global_slot(name), value);

	return EG(exception) ? FAILURE : SUCCESS;
}

/**
 * Makes fast count on implicit array types
 */
void zephir_fast_count(zval *result, zval *value)
{
	if (Z_TYPE_P(value) == IS_ARRAY) {
		ZVAL_LONG(result, zend_hash_num_elements(Z_ARRVAL_P(value)));
		return;
	}

	if (Z_TYPE_P(value) == IS_OBJECT) {
		zval retval;

		if (Z_OBJ_HT_P(value)->count_elements) {
			ZVAL_LONG(result, 1);
			if (SUCCESS == Z_OBJ_HT(*value)->count_elements(Z_OBJ_P(value), &Z_LVAL_P(result))) {
				return;
			}
		}

		if (instanceof_function(Z_OBJCE_P(value), zend_ce_countable)) {
			zend_call_method_with_0_params(Z_OBJ_P(value), NULL, NULL, "count", &retval);
			if (Z_TYPE(retval) != IS_UNDEF) {
				convert_to_long_ex(&retval);
				ZVAL_LONG(result, Z_LVAL(retval));
				zval_ptr_dtor(&retval);
			}
			return;
		}

		ZVAL_LONG(result, 0);
		return;
	}

	if (Z_TYPE_P(value) == IS_NULL) {
		ZVAL_LONG(result, 0);
		return;
	}

	ZVAL_LONG(result, 1);
}

/**
 * Makes fast count on implicit array types without creating a return zval value
 */
int zephir_fast_count_ev(zval *value)
{
	zend_long count = 0;

	if (Z_TYPE_P(value) == IS_ARRAY) {
		return zend_hash_num_elements(Z_ARRVAL_P(value)) > 0;
	}

	if (Z_TYPE_P(value) == IS_OBJECT) {
		zval retval;

		if (Z_OBJ_HT_P(value)->count_elements) {
			Z_OBJ_HT(*value)->count_elements(Z_OBJ_P(value), &count);
			return (int) count > 0;
		}

		if (instanceof_function(Z_OBJCE_P(value), zend_ce_countable)) {
			zend_call_method_with_0_params(Z_OBJ_P(value), NULL, NULL, "count", &retval);
			if (Z_TYPE(retval) != IS_UNDEF) {
				convert_to_long_ex(&retval);
				count = Z_LVAL(retval);
				zval_ptr_dtor(&retval);
				return (int) count > 0;
			}
			return 0;
		}

		return 0;
	}

	if (Z_TYPE_P(value) == IS_NULL) {
		return 0;
	}

	return 1;
}

/**
 * Makes fast count on implicit array types without creating a return zval value
 */
int zephir_fast_count_int(zval *value)
{
	zend_long count = 0;

	if (Z_TYPE_P(value) == IS_ARRAY) {
		return zend_hash_num_elements(Z_ARRVAL_P(value));
	}

	if (Z_TYPE_P(value) == IS_OBJECT) {
		zval retval;

		if (Z_OBJ_HT_P(value)->count_elements) {
			Z_OBJ_HT(*value)->count_elements(Z_OBJ_P(value), &count);
			return (int) count;
		}

		if (instanceof_function(Z_OBJCE_P(value), zend_ce_countable)) {
			zend_call_method_with_0_params(Z_OBJ_P(value), NULL, NULL, "count", &retval);
			if (Z_TYPE(retval) != IS_UNDEF) {
				convert_to_long_ex(&retval);
				count = Z_LVAL(retval);
				zval_ptr_dtor(&retval);
				return (int) count;
			}
			return 0;
		}

		return 0;
	}

	if (Z_TYPE_P(value) == IS_NULL) {
		return 0;
	}

	return 1;
}

/**
 * Check if a function exists
 *
 * @param function_name
 * @return
 */
int zephir_function_exists(const zval *function_name)
{
	if (zend_hash_str_exists(CG(function_table), Z_STRVAL_P(function_name), Z_STRLEN_P(function_name))) {
		return SUCCESS;
	}

	return FAILURE;
}

/**
 * Check if a function exists using explicit function length
 *
 * TODO: Check if make sense to merge all logic of IS_STRING inside zephir_function_exists() function.
 * @param function_name
 * @param function_len strlen(function_name) + 1
 */
int zephir_function_exists_ex(const char *function_name, unsigned int function_len)
{
	if (zend_hash_str_exists(CG(function_table), function_name, function_len)) {
        return SUCCESS;
    }

    return FAILURE;
}

/**
 * Checks if a zval is callable from the running method, as is_callable()
 * judges it from the code that calls it: zend_is_callable_ex() judges it
 * from the nearest userland frame instead, the caller of the method, which
 * cannot see the method's private and protected methods (#2785).
 */
int zephir_is_callable(zval *var)
{
	char *error = NULL;
	zend_bool retval;

	retval = zend_is_callable_at_frame(var, NULL, EG(current_execute_data), 0, NULL, &error);
	if (error) {
		efree(error);
	}

	return (int) retval;
}

/**
 * Checks the argument of a `callable` parameter and throws PHP's TypeError.
 * PHP judges it from inside the method that takes it, so a private method of
 * the calling class does not pass and "self::name" means the method's class.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
int zephir_verify_callable_arg(zval *arg, uint32_t arg_num, bool nullable)
{
	if (EXPECTED(zephir_is_callable(arg))) {
		/* The deprecation of "self::name" (PHP 8.2) may have thrown. */
		return EG(exception) == NULL;
	}

	if (EG(exception) == NULL) {
		zend_argument_type_error(arg_num, "must be of type %s, %s given", nullable ? "?callable" : "callable",
#if PHP_VERSION_ID >= 80300
			zend_zval_value_name(arg)
#else
			zend_zval_type_name(arg)
#endif
		);
	}

	return 0;
}

/**
 * Checks an argument against a type its arg_info does not name: IS_CALLABLE,
 * IS_OBJECT or IS_RESOURCE.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
int zephir_verify_type_arg(zval *arg, uint32_t arg_num, int type, bool nullable)
{
	ZVAL_DEREF(arg);

	if (Z_TYPE_P(arg) == type || (nullable && Z_TYPE_P(arg) == IS_NULL)) {
		return 1;
	}

	if (type == IS_CALLABLE) {
		return zephir_verify_callable_arg(arg, arg_num, nullable);
	}

	zend_argument_type_error(arg_num, "must be of type %s%s, %s given",
		nullable ? "?" : "",
		type == IS_OBJECT ? "object" : "resource",
#if PHP_VERSION_ID >= 80300
		zend_zval_value_name(arg)
#else
		zend_zval_type_name(arg)
#endif
	);

	return 0;
}

/**
 * Checks whether a variable has a scalar type
 */
int zephir_is_scalar(zval *var)
{
	switch (Z_TYPE_P(var)) {
		case IS_TRUE:
		case IS_FALSE:
		case IS_DOUBLE:
		case IS_LONG:
		case IS_STRING:
			return 1;
			break;
	}

	return 0;
}

/**
 * Returns the type of a variable as a string
 */
void zephir_gettype(zval *return_value, zval *arg)
{
	switch (Z_TYPE_P(arg)) {

		case IS_NULL:
			RETVAL_STRING("NULL");
			break;

		case IS_TRUE:
		case IS_FALSE:
			RETVAL_STRING("boolean");
			break;

		case IS_LONG:
			RETVAL_STRING("integer");
			break;

		case IS_DOUBLE:
			RETVAL_STRING("double");
			break;

		case IS_STRING:
			RETVAL_STRING("string");
			break;

		case IS_ARRAY:
			RETVAL_STRING("array");
			break;

		case IS_OBJECT:
			RETVAL_STRING("object");
			break;

		case IS_RESOURCE:
			{
				const char *type_name = zend_rsrc_list_get_rsrc_type(Z_RES_P(arg));

				if (type_name) {
					RETVAL_STRING("resource");
					break;
				}
			}
			/* no break */

		default:
			RETVAL_STRING("unknown type");
	}
}

zend_class_entry* zephir_get_internal_ce(const char *class_name, unsigned int class_name_len)
{
    zend_class_entry* temp_ce;

    if ((temp_ce = zend_hash_str_find_ptr(CG(class_table), class_name, class_name_len)) == NULL) {
        zend_error(E_ERROR, "Class '%s' not found", class_name);
        return NULL;
    }

    return temp_ce;
}

/* Declare constants */
int zephir_declare_class_constant(zend_class_entry *ce, const char *name, size_t name_length, zval *value)
{
	zend_string *key;

	zend_class_constant *inherited;

	if (ce->type == ZEND_INTERNAL_CLASS) {
		key = zend_string_init_interned(name, name_length, 1);
	} else {
		key = zend_string_init(name, name_length, 0);
	}

	/**
	 * A class registered with a parent already holds the parent's constants,
	 * and the engine refuses to declare one of them again, while PHP lets a
	 * class redefine an inherited constant. The inherited entry of an internal
	 * class is a bare copy whose value the parent owns, so only the copy is
	 * freed, as destroy_zend_class() would.
	 *
	 * @see https://github.com/zephir-lang/zephir/issues/2825
	 */
	inherited = zend_hash_find_ptr(&ce->constants_table, key);
	if (inherited && inherited->ce != ce) {
		zend_hash_del(&ce->constants_table, key);
		if (ce->type == ZEND_INTERNAL_CLASS) {
			pefree(inherited, 1);
		}
	}

	zend_declare_class_constant_ex(ce, key, value, ZEND_ACC_PUBLIC, NULL);

	if (ce->type != ZEND_INTERNAL_CLASS) {
		zend_string_release(key);
	}

	return SUCCESS;
}

/**
 * A string owned by the module for the life of the process: persistent, and
 * marked interned so that nothing may addref or release it. The method names
 * of call sites are made with it too (#2793).
 *
 * The interned mark is what lets zephir_persist_constant_zval() below keep
 * HASH_FLAG_STATIC_KEYS truthful. zend_string_addref(), zend_string_delref()
 * and zend_string_release() are all gated on !ZSTR_IS_INTERNED
 * (Zend/zend_string.h), so zend_hash_add_new() neither addrefs such a key nor
 * clears the flag, and a copy of the table that later loses the flag still
 * cannot free what it only borrowed.
 *
 * These strings are deliberately NOT registered in CG(interned_strings).
 * zend_string_init_interned() is the permanent allocator only until
 * php_request_startup() swaps in zend_string_init_interned_request(), which
 * ignores its `permanent` argument and returns a string freed at the end of the
 * request (Zend/zend_string.c; under ZEND_RC_DEBUG it asserts on `permanent`,
 * commented "at least dl() may do this"). An extension loaded with dl() -- which
 * is how tests/ext-bootstrap.php loads this one -- runs MINIT after that swap.
 * Stamping the flags on memory we allocated ourselves keeps the string's
 * lifetime equal to the table's no matter when MINIT runs. php-src does the same
 * in opcache's zend_set_str_gc_flags(), whose file-cache branch marks a string
 * it allocated IS_STR_INTERNED without interning it.
 */
zend_string *zephir_persist_string(const char *val, size_t len)
{
	/* zend_string_init(..., 1) already sets IS_STR_PERSISTENT. */
	zend_string *str = zend_string_init(val, len, 1);

	GC_ADD_FLAGS(str, IS_STR_INTERNED | IS_STR_PERMANENT);
	/* An interned string is expected to carry its hash. */
	zend_string_hash_val(str);

	return str;
}

/**
 * The literal array keys, property names and superglobal names of the
 * generated code, keyed by their text, so each distinct text is made once for
 * the whole process however many functions and threads use it. Every site
 * holding "shared" then holds the same pointer, which the engine compares
 * before it compares bytes. Made with zephir_persist_string() and never
 * freed: a function's slot may outlive a reload of the module, as a call
 * site's method names do (#2793).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
static HashTable zephir_interned_strings;
#ifdef ZTS
static MUTEX_T zephir_interned_strings_mutex = NULL;
#endif

zend_string *zephir_intern_string(const char *val, size_t len)
{
	zend_string *str;

#ifdef ZTS
	tsrm_mutex_lock(zephir_interned_strings_mutex);
#endif

	str = zend_hash_str_find_ptr(&zephir_interned_strings, val, len);
	if (!str) {
		str = zephir_persist_string(val, len);
		zend_hash_add_new_ptr(&zephir_interned_strings, str, str);
	}

#ifdef ZTS
	tsrm_mutex_unlock(zephir_interned_strings_mutex);
#endif

	return str;
}

/**
 * Deep-copies a (request) zval into persistent, immutable memory so it can be
 * stored as a constant or as a property default on a persistently-registered
 * (internal) class. Only the value kinds that may appear in a Zephir array
 * constant are handled: scalars, strings and (nested) arrays.
 *
 * The result is one table shared by every instance and every reader, so it must
 * carry PHP's own shared-immutable-array shape. php-src builds that shape in two
 * places -- zend_empty_array (Zend/zend_hash.c) and opcache's zend_persist_zval()
 * (ext/opcache/zend_persist.c) -- and both agree on three invariants:
 *
 *   1. refcount 2, so SEPARATE_ARRAY()'s `GC_REFCOUNT(arr) > 1` test always
 *      fires and a userland write duplicates instead of mutating this table.
 *      The count never moves: SEPARATE_ARRAY releases via GC_TRY_DELREF(), a
 *      no-op on GC_IMMUTABLE, and ZVAL_COPY never addrefs a non-refcounted zval.
 *   2. every string inside, key or value, is interned, and
 *   3. the table carries HASH_FLAG_STATIC_KEYS.
 *
 * (2) and (3) exist because zend_array_dup()'s immutable branch is a raw memcpy
 * of the buckets with no addref on keys or values, while the copy it produces
 * gets pDestructor = ZVAL_PTR_DTOR and inherits HASH_FLAG_STATIC_KEYS. That copy
 * therefore borrows every string this table owns, and it keeps the flag only
 * until something inserts a key that is not interned. From then on, destroying
 * it releases every key it holds -- including the borrowed ones -- freeing
 * memory this table still points at.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2533
 * @see https://github.com/zephir-lang/zephir/issues/2651
 * @see https://github.com/zephir-lang/zephir/issues/2699
 */
static void zephir_persist_constant_zval(zval *dst, zval *src)
{
	switch (Z_TYPE_P(src)) {
		case IS_STRING:
			/* ZVAL_STR reads ZSTR_IS_INTERNED and stores IS_INTERNED_STRING_EX,
			 * which is plain IS_STRING: non-refcounted, so a copy of the owning
			 * array borrows this string without an addref. */
			ZVAL_STR(dst, zephir_persist_string(Z_STRVAL_P(src), Z_STRLEN_P(src)));
			break;

		case IS_ARRAY: {
			zend_array *ht;
			zend_ulong idx;
			zend_string *key;
			zval *val;

			/* An empty one is PHP's own shared empty array, which already has
			 * this shape, as php-src's generated arginfo declares `= []`. #2799 */
			if (zend_hash_num_elements(Z_ARRVAL_P(src)) == 0) {
				ZVAL_EMPTY_ARRAY(dst);
				break;
			}

			ht = (zend_array *) pemalloc(sizeof(zend_array), 1);
			zend_hash_init(ht, zend_hash_num_elements(Z_ARRVAL_P(src)), NULL, NULL, 1);

			ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(src), idx, key, val) {
				zval copy;
				zephir_persist_constant_zval(&copy, val);
				if (key) {
					/* No release afterwards: an interned key is not addref'd by
					 * the insert, so there is no reference of ours to give back.
					 * The table holds this key until the process exits. */
					zend_hash_add_new(ht, zephir_persist_string(ZSTR_VAL(key), ZSTR_LEN(key)), &copy);
				} else {
					zend_hash_index_add_new(ht, idx, &copy);
				}
			} ZEND_HASH_FOREACH_END();

			ZVAL_ARR(dst, ht);
			/* Set by zend_hash_init() and left alone by every insert above, since
			 * every key is interned. Stated here because a copy of this table
			 * inherits the flag and its correctness depends on it. */
			HT_FLAGS(ht) |= HASH_FLAG_STATIC_KEYS;
			GC_SET_REFCOUNT(ht, 2);
			GC_ADD_FLAGS(ht, IS_ARRAY_IMMUTABLE);
			/* store as a non-refcounted (immutable) array zval */
			Z_TYPE_INFO_P(dst) = IS_ARRAY;
			break;
		}

		default:
			/* IS_LONG / IS_DOUBLE / IS_TRUE / IS_FALSE / IS_NULL: no allocation */
			ZVAL_COPY_VALUE(dst, src);
			break;
	}
}

int zephir_declare_class_constant_array(zend_class_entry *ce, const char *name, size_t name_length, zval *value)
{
	zval persisted;

	zephir_persist_constant_zval(&persisted, value);
	zval_ptr_dtor(value);

	return zephir_declare_class_constant(ce, name, name_length, &persisted);
}

/**
 * Declares a class property whose default value is an array.
 *
 * The array is stored as a persistent, immutable (non-refcounted) zval in the
 * ce's default_properties_table, which is how PHP holds a literal array default:
 * object_properties_init() hands it to every new object, and the first write
 * separates the object's copy. Nothing runs per object, and the engine carries
 * the default wherever it carries defaults: into a subclass, through
 * Reflection, and through zend_do_bind_traits(), which copies a trait's default
 * zvals into a using class but never its object handlers.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2607
 * @see https://github.com/zephir-lang/zephir/issues/2799
 */
int zephir_declare_property_array(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type)
{
	zval persisted;

	zephir_persist_constant_zval(&persisted, value);
	zval_ptr_dtor(value);

	zend_declare_property(ce, name, name_length, &persisted, access_type);

	return SUCCESS;
}

/**
 * Declares a class property with a PHP type (issue #2608).
 *
 * Emits the engine's typed-property machinery so Reflection reports the type
 * and PHP enforces it. `type_mask` is a MAY_BE_* bitmask for builtin/array
 * types with MAY_BE_NULL folded in for `?type`. When `class_name` is non-NULL
 * the property is a class type: the name is stored persistently and resolved
 * lazily by the engine, with nullability taken from the MAY_BE_NULL bit.
 *
 * The default zval is made persistent exactly like zephir_declare_property_array
 * so native trait binding and the immutable default_properties_table carry it.
 * A default of IS_UNDEF yields an uninitialized typed property, matching PHP.
 */
zend_property_info *zephir_declare_typed_property(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type, uint32_t type_mask, const char *class_name, size_t class_name_length)
{
	zend_string *key = zend_string_init_interned(name, name_length, 1);
	zval persisted;
	zend_type type;

	if (class_name != NULL) {
		zend_string *cn = zend_string_init(class_name, class_name_length, 1);
		GC_ADD_FLAGS(cn, IS_STR_PERSISTENT);
		type = (zend_type) ZEND_TYPE_INIT_CLASS(cn, (type_mask & MAY_BE_NULL) ? 1 : 0, 0);
	} else {
		type = (zend_type) ZEND_TYPE_INIT_MASK(type_mask);
	}

	zephir_persist_constant_zval(&persisted, value);
	zval_ptr_dtor(value);

	return zend_declare_typed_property(ce, key, &persisted, access_type, NULL, type);
}

/**
 * Whether the object is an instance of one class named by the type. On PHP
 * 8.0 an internal `A|B` class list stays a single name, so it is split here;
 * 8.1+ splits it into a type list at registration.
 */
static int zephir_union_arg_is_instance(zend_type type, zend_object *object)
{
	/* const: PHP 8.5's ZEND_TYPE_LIST_FOREACH iterates a const zend_type list. */
	const zend_type *list_type;

	if (ZEND_TYPE_HAS_LIST(type)) {
		ZEND_TYPE_LIST_FOREACH(ZEND_TYPE_LIST(type), list_type) {
			if (zephir_union_arg_is_instance(*list_type, object)) {
				return 1;
			}
		} ZEND_TYPE_LIST_FOREACH_END();

		return 0;
	}

	if (!ZEND_TYPE_HAS_NAME(type)) {
		return 0;
	}

	zend_string *names = ZEND_TYPE_NAME(type);
	const char *start  = ZSTR_VAL(names);
	const char *end    = start + ZSTR_LEN(names);

	while (start < end) {
		const char *separator = memchr(start, '|', end - start);
		size_t length         = (separator ? separator : end) - start;
		zend_string *name     = zend_string_init(start, length, 0);
		zend_class_entry *ce  = zend_lookup_class_ex(name, NULL, ZEND_FETCH_CLASS_NO_AUTOLOAD);

		zend_string_release(name);
		if (ce && instanceof_function(object->ce, ce)) {
			return 1;
		}
		if (!separator) {
			break;
		}
		start = separator + 1;
	}

	return 0;
}

/**
 * The engine's weak-mode scalar coercion (`zend_verify_weak_scalar_type_hint`),
 * which is not exported. The argument number makes a null argument raise the
 * same deprecation an internal function's own parameter parsing raises.
 */
static int zephir_union_arg_coerce_weak(uint32_t type_mask, zval *arg, uint32_t arg_num)
{
	zend_long lval;
	double dval;
	zend_string *str;
	bool bval;

	/* Type preference order: int -> float -> string -> bool */
	if (type_mask & MAY_BE_LONG) {
		if ((type_mask & MAY_BE_DOUBLE) && Z_TYPE_P(arg) == IS_STRING) {
			uint8_t type = is_numeric_str_function(Z_STR_P(arg), &lval, &dval);
			if (type == IS_LONG) {
				zend_string_release(Z_STR_P(arg));
				ZVAL_LONG(arg, lval);
				return 1;
			}
			if (type == IS_DOUBLE) {
				zend_string_release(Z_STR_P(arg));
				ZVAL_DOUBLE(arg, dval);
				return 1;
			}
		} else if (zephir_parse_arg_long_weak(arg, &lval, arg_num)) {
			zval_ptr_dtor(arg);
			ZVAL_LONG(arg, lval);
			return 1;
		} else if (UNEXPECTED(EG(exception))) {
			return 0;
		}
	}
	if ((type_mask & MAY_BE_DOUBLE) && zephir_parse_arg_double_weak(arg, &dval, arg_num)) {
		zval_ptr_dtor(arg);
		ZVAL_DOUBLE(arg, dval);
		return 1;
	}
	if ((type_mask & MAY_BE_STRING) && zephir_parse_arg_str_weak(arg, &str, arg_num)) {
		/* on success "arg" is converted to IS_STRING */
		return 1;
	}
	if ((type_mask & MAY_BE_BOOL) == MAY_BE_BOOL && zephir_parse_arg_bool_weak(arg, &bval, arg_num)) {
		zval_ptr_dtor(arg);
		ZVAL_BOOL(arg, bval);
		return 1;
	}

	return 0;
}

/**
 * Mirrors the engine's `zend_check_type()` for a parameter: the type mask,
 * then the class members, then a strict or weak scalar coercion chosen by the
 * caller's `strict_types`. Coercion happens in place, so the method reads the
 * converted value. A weak-mode null reaching a scalar union is coerced as an
 * internal function's parameter parsing does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2761
 */
int zephir_verify_union_arg(zval *arg, uint32_t arg_num)
{
	zend_function *func = EG(current_execute_data)->func;
	zend_arg_info *arg_info;
	zend_reference *ref = NULL;
	uint32_t type_mask;

	if (arg_num <= func->common.num_args) {
		arg_info = &func->common.arg_info[arg_num - 1];
	} else if (func->common.fn_flags & ZEND_ACC_VARIADIC) {
		arg_info = &func->common.arg_info[func->common.num_args];
	} else {
		return 1;
	}

	if (!ZEND_TYPE_IS_SET(arg_info->type)) {
		return 1;
	}

	if (UNEXPECTED(Z_ISREF_P(arg))) {
		ref = Z_REF_P(arg);
		arg = Z_REFVAL_P(arg);
	}

	if (EXPECTED(ZEND_TYPE_CONTAINS_CODE(arg_info->type, Z_TYPE_P(arg)))) {
		return 1;
	}

	if (Z_TYPE_P(arg) == IS_OBJECT && zephir_union_arg_is_instance(arg_info->type, Z_OBJ_P(arg))) {
		return 1;
	}

	type_mask = ZEND_TYPE_FULL_MASK(arg_info->type);
	if ((type_mask & MAY_BE_CALLABLE) && zend_is_callable(arg, 0, NULL)) {
		return 1;
	}

	/* A typed reference cannot be converted. */
	if (!ref || !ZEND_REF_HAS_TYPE_SOURCES(ref)) {
		if (ZEND_ARG_USES_STRICT_TYPES()) {
			/* An int may still widen to float. */
			if ((type_mask & MAY_BE_DOUBLE) && Z_TYPE_P(arg) == IS_LONG) {
				ZVAL_DOUBLE(arg, (double) Z_LVAL_P(arg));
				return 1;
			}
		} else if (zephir_union_arg_coerce_weak(type_mask, arg, arg_num)) {
			return 1;
		}
	}

	if (EG(exception)) {
		return 0;
	}

	zend_string *type_str = zend_type_to_string(arg_info->type);
	zend_argument_type_error(arg_num, "must be of type %s, %s given",
		ZSTR_VAL(type_str),
#if PHP_VERSION_ID >= 80300
		zend_zval_value_name(arg)
#else
		zend_zval_type_name(arg)
#endif
	);
	zend_string_release(type_str);

	return 0;
}

/**
 * Checks what a typed variadic parameter collects: the arguments after the
 * first `skip`, and the named ones the method has no parameter for, which PHP
 * counts as the argument after them. `type` is one arg_info does not name, or
 * IS_UNDEF.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
int zephir_verify_variadic_args(uint32_t skip, int type)
{
	zend_execute_data *ex = EG(current_execute_data);
	uint32_t arg_num      = skip + 1;
	zval *arg;

#define ZEPHIR_VERIFY_VARIADIC_ARG() \
	if (UNEXPECTED(!(type == IS_UNDEF ? zephir_verify_union_arg(arg, arg_num) : zephir_verify_type_arg(arg, arg_num, type, 0)))) { \
		return 0; \
	}

	for (; arg_num <= ZEND_CALL_NUM_ARGS(ex); ++arg_num) {
		arg = ZEND_CALL_ARG(ex, arg_num);
		ZEPHIR_VERIFY_VARIADIC_ARG();
	}

	if (ZEND_CALL_INFO(ex) & ZEND_CALL_HAS_EXTRA_NAMED_PARAMS) {
		ZEND_HASH_FOREACH_VAL(ex->extra_named_params, arg) {
			ZEPHIR_VERIFY_VARIADIC_ARG();
		} ZEND_HASH_FOREACH_END();
	}

#undef ZEPHIR_VERIFY_VARIADIC_ARG

	return 1;
}

zend_property_info *zephir_declare_typed_property_union(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type, uint32_t type_mask, const char **class_names, uint32_t num_classes)
{
	zend_string *key = zend_string_init_interned(name, name_length, 1);
	zval persisted;
	zend_type type;
	uint32_t i;

	if (num_classes == 0) {
		/* Scalar-only union (e.g. int|float|null): a plain OR-ed type mask. */
		type = (zend_type) ZEND_TYPE_INIT_MASK(type_mask);
	} else if (num_classes == 1) {
		/* One class plus optional scalar/null bits (e.g. <Foo>|int, <Foo>|null).
		 * The scalar/null bits ride along in the class type's extra flags. */
		zend_string *cn = zend_string_init(class_names[0], strlen(class_names[0]), 1);
		GC_ADD_FLAGS(cn, IS_STR_PERSISTENT);
		type = (zend_type) ZEND_TYPE_INIT_CLASS(cn, 0, type_mask);
	} else {
		/* Two or more classes (e.g. <A>|<B>|int): a persistent zend_type_list of
		 * class names, with any scalar/null bits kept in the outer union mask.
		 * PHP 8.1+ tags the list with _ZEND_TYPE_UNION_BIT (to distinguish it from
		 * intersection lists); PHP 8.0 has no intersection types and only
		 * _ZEND_TYPE_LIST_BIT, and lacks ZEND_TYPE_INIT_UNION — so build the type
		 * via the portable ZEND_TYPE_INIT_PTR and add the union bit only when it
		 * exists. */
		uint32_t list_kind   = _ZEND_TYPE_LIST_BIT;
		zend_type_list *list = pemalloc(ZEND_TYPE_LIST_SIZE(num_classes), 1);
#ifdef _ZEND_TYPE_UNION_BIT
		list_kind |= _ZEND_TYPE_UNION_BIT;
#endif
		list->num_types = num_classes;
		for (i = 0; i < num_classes; i++) {
			zend_string *cn = zend_string_init(class_names[i], strlen(class_names[i]), 1);
			GC_ADD_FLAGS(cn, IS_STR_PERSISTENT);
			list->types[i] = (zend_type) ZEND_TYPE_INIT_CLASS(cn, 0, 0);
		}
		type = (zend_type) ZEND_TYPE_INIT_PTR(list, list_kind, 0, type_mask);
	}

	zephir_persist_constant_zval(&persisted, value);
	zval_ptr_dtor(value);

	return zend_declare_typed_property(ce, key, &persisted, access_type, NULL, type);
}

int zephir_declare_class_constant_null(zend_class_entry *ce, const char *name, size_t name_length)
{
	zval constant;

	ZVAL_NULL(&constant);
	return zephir_declare_class_constant(ce, name, name_length, &constant);
}

int zephir_declare_class_constant_long(zend_class_entry *ce, const char *name, size_t name_length, zend_long value)
{
	zval constant;

	ZVAL_LONG(&constant, value);
	return zephir_declare_class_constant(ce, name, name_length, &constant);
}

int zephir_declare_class_constant_bool(zend_class_entry *ce, const char *name, size_t name_length, zend_bool value)
{
	zval constant;

	ZVAL_BOOL(&constant, value);
	return zephir_declare_class_constant(ce, name, name_length, &constant);
}

int zephir_declare_class_constant_double(zend_class_entry *ce, const char *name, size_t name_length, double value)
{
	zval constant;

	ZVAL_DOUBLE(&constant, value);
	return zephir_declare_class_constant(ce, name, name_length, &constant);
}

int zephir_declare_class_constant_stringl(zend_class_entry *ce, const char *name, size_t name_length, const char *value, size_t value_length)
{
	zval constant;

	ZVAL_NEW_STR(&constant, zend_string_init(value, value_length, ce->type & ZEND_INTERNAL_CLASS));
	return zephir_declare_class_constant(ce, name, name_length, &constant);
}

int zephir_declare_class_constant_string(zend_class_entry *ce, const char *name, size_t name_length, const char *value)
{
	return zephir_declare_class_constant_stringl(ce, name, name_length, value, strlen(value));
}

/**
 * Attaches a PHP attribute to a Zephir class or to one of its members (#2466).
 *
 * A Zephir class is a ZEND_INTERNAL_CLASS, so every zend_add_*_attribute()
 * wrapper sets ZEND_ATTRIBUTE_PERSISTENT on the record it creates.
 * zend_add_attribute() copies the name into persistent memory itself, so the
 * interned persistent key built here can be released immediately.
 *
 * The attribute class is NOT resolved: the engine keeps a plain name and looks
 * the class up lazily, in ReflectionAttribute::newInstance().
 */
zend_attribute *zephir_add_class_attribute(zend_class_entry *ce, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_string *key;

	if (UNEXPECTED(ce == NULL)) {
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_class_attribute(ce, key, argc);
	zend_string_release(key);

	return attr;
}

/**
 * Looks a declared method up so an attribute can be attached to it.
 *
 * ce->function_table is keyed by the LOWERCASED name (zend_register_functions
 * interns it that way), while Zephir keeps the source spelling in PHP_ME, so
 * the caller lowercases the name for us.
 */
static zend_function *zephir_attribute_method(zend_class_entry *ce, const char *method, size_t method_length, const char *name)
{
	zend_function *func = zend_hash_str_find_ptr(&ce->function_table, method, method_length);

	if (UNEXPECTED(func == NULL)) {
		zend_error(E_WARNING, "Zephir Error: cannot attach attribute #[%s] to %s::%s(): method not found",
			name, ZSTR_VAL(ce->name), method);
	}

	return func;
}

zend_attribute *zephir_add_method_attribute(zend_class_entry *ce, const char *method, size_t method_length, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_function *func;
	zend_string *key;

	if (UNEXPECTED(ce == NULL)) {
		return NULL;
	}

	func = zephir_attribute_method(ce, method, method_length, name);
	if (UNEXPECTED(func == NULL)) {
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_function_attribute(func, key, argc);
	zend_string_release(key);

	return attr;
}

zend_attribute *zephir_add_parameter_attribute(zend_class_entry *ce, const char *method, size_t method_length, uint32_t offset, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_function *func;
	zend_string *key;

	if (UNEXPECTED(ce == NULL)) {
		return NULL;
	}

	func = zephir_attribute_method(ce, method, method_length, name);
	if (UNEXPECTED(func == NULL)) {
		return NULL;
	}

	/* zend_add_parameter_attribute() stores offset + 1, and every engine reader
	 * (zend_get_parameter_attribute, ReflectionParameter, the sensitive-argument
	 * check in a backtrace) adds the 1 too, so the plain 0-based declared
	 * position is what belongs here. */
	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_parameter_attribute(func, offset, key, argc);
	zend_string_release(key);

	return attr;
}

zend_attribute *zephir_add_property_attribute(zend_class_entry *ce, const char *property, size_t property_length, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_property_info *info;
	zend_string *key;

	if (UNEXPECTED(ce == NULL)) {
		return NULL;
	}

	/* ce->properties_info is keyed by the UNMANGLED name for every visibility --
	 * zend_declare_typed_property() mangles property_info->name, not the hash
	 * key -- so a private or protected property is found under the name written
	 * in the .zep source. Looking the property up by name, rather than threading
	 * through the zend_property_info* that zephir_declare_typed_property()
	 * already returns, is what makes this work uniformly for typed,
	 * union-typed, array-default and plain untyped properties. */
	info = zend_hash_str_find_ptr(&ce->properties_info, property, property_length);
	if (UNEXPECTED(info == NULL)) {
		zend_error(E_WARNING, "Zephir Error: cannot attach attribute #[%s] to %s::$%s: property not found",
			name, ZSTR_VAL(ce->name), property);
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_property_attribute(ce, info, key, argc);
	zend_string_release(key);

	return attr;
}

zend_attribute *zephir_add_class_constant_attribute(zend_class_entry *ce, const char *constant, size_t constant_length, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_class_constant *c;
	zend_string *key;

	if (UNEXPECTED(ce == NULL)) {
		return NULL;
	}

	c = zend_hash_str_find_ptr(&ce->constants_table, constant, constant_length);
	if (UNEXPECTED(c == NULL)) {
		zend_error(E_WARNING, "Zephir Error: cannot attach attribute #[%s] to %s::%s: class constant not found",
			name, ZSTR_VAL(ce->name), constant);
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_class_constant_attribute(ce, c, key, argc);
	zend_string_release(key);

	return attr;
}

/**
 * Looks a module function up so an attribute can be attached to it.
 *
 * CG(function_table) is keyed by the lowercased name, and a namespaced function
 * registered through ZEND_NS_NAMED_FE is interned as `<ns>\<name>`, so the
 * caller passes the fully qualified lowercased name.
 */
static zend_function *zephir_attribute_function(const char *function, size_t function_length, const char *name)
{
	zend_function *func = zend_hash_str_find_ptr(CG(function_table), function, function_length);

	if (UNEXPECTED(func == NULL)) {
		zend_error(E_WARNING, "Zephir Error: cannot attach attribute #[%s] to %s(): function not found",
			name, function);
	}

	return func;
}

zend_attribute *zephir_add_function_attribute(const char *function, size_t function_length, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_function *func;
	zend_string *key;

	func = zephir_attribute_function(function, function_length, name);
	if (UNEXPECTED(func == NULL)) {
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_function_attribute(func, key, argc);
	zend_string_release(key);

	return attr;
}

zend_attribute *zephir_add_function_parameter_attribute(const char *function, size_t function_length, uint32_t offset, const char *name, size_t name_length, uint32_t argc)
{
	zend_attribute *attr;
	zend_function *func;
	zend_string *key;

	func = zephir_attribute_function(function, function_length, name);
	if (UNEXPECTED(func == NULL)) {
		return NULL;
	}

	key  = zend_string_init_interned(name, name_length, 1);
	attr = zend_add_parameter_attribute(func, offset, key, argc);
	zend_string_release(key);

	return attr;
}

void zephir_mark_function_flags(const char *function, size_t function_length, uint32_t flags)
{
	zend_function *func;

	if (flags == 0) {
		return;
	}

	func = zend_hash_str_find_ptr(CG(function_table), function, function_length);
	if (UNEXPECTED(func == NULL)) {
		return;
	}

	func->common.fn_flags |= flags;
}

/**
 * Sets the ZEND_ACC_* flag an attached PHP attribute would otherwise have had
 * set for it by the engine's own attribute validator (#2466).
 *
 * A zero `flags` is a no-op, which is how the version gating in kernel/main.h
 * keeps the generated C the same on every supported PHP.
 */
void zephir_mark_class_flags(zend_class_entry *ce, uint32_t flags)
{
	if (UNEXPECTED(ce == NULL) || flags == 0) {
		return;
	}

	ce->ce_flags |= flags;
}

void zephir_mark_method_flags(zend_class_entry *ce, const char *method, size_t method_length, uint32_t flags)
{
	zend_function *func;

	if (UNEXPECTED(ce == NULL) || flags == 0) {
		return;
	}

	func = zend_hash_str_find_ptr(&ce->function_table, method, method_length);
	if (UNEXPECTED(func == NULL)) {
		return;
	}

	func->common.fn_flags |= flags;
}

void zephir_mark_class_constant_flags(zend_class_entry *ce, const char *constant, size_t constant_length, uint32_t flags)
{
	zend_class_constant *c;

	if (UNEXPECTED(ce == NULL) || flags == 0) {
		return;
	}

	c = zend_hash_str_find_ptr(&ce->constants_table, constant, constant_length);
	if (UNEXPECTED(c == NULL)) {
		return;
	}

	ZEND_CLASS_CONST_FLAGS(c) |= flags;
}

/**
 * Writes one argument of an attribute record.
 *
 * A persistent attribute is freed by attr_free() (Zend/zend_attributes.c),
 * which disposes of each argument value with zval_internal_ptr_dtor(). That
 * function handles exactly two shapes (Zend/zend_variables.c): a non-refcounted
 * value, or a persistent, non-interned, refcounted STRING. Handed a refcounted
 * ARRAY it raises
 *   E_CORE_ERROR "Internal zval's can't be arrays, objects, resources or reference"
 * so the two interesting kinds are stored differently:
 *
 *   - a STRING becomes a persistent refcounted string, which attr_free() frees.
 *     This is what php-src's own generated arginfo does; see
 *     ext/pgsql/pgsql_arginfo.h. It must NOT be interned, because
 *     zval_internal_ptr_dtor() asserts the string is not.
 *   - an ARRAY becomes the shared-immutable, NON-refcounted table
 *     zephir_persist_constant_zval() already builds for an array class constant
 *     (refcount 2 + IS_ARRAY_IMMUTABLE + HASH_FLAG_STATIC_KEYS + interned,
 *     non-refcounted nested strings), which zval_internal_ptr_dtor()
 *     correctly leaves alone.
 *   - a scalar is copied by value and needs no allocation at all.
 *
 * Readers go through zend_get_attribute_value()'s ZVAL_COPY_OR_DUP, which for a
 * GC_PERSISTENT refcounted string duplicates into request memory rather than
 * taking a cross-request reference, and for the non-refcounted immutable array
 * makes a plain value copy that a userland write separates. Neither shape can
 * be mutated or freed by a reader.
 *
 * A named argument's name is interned, so attr_free()'s zend_string_release()
 * on it is a no-op.
 */
void zephir_attribute_set_arg(zend_attribute *attr, uint32_t offset, const char *name, size_t name_length, zval *value)
{
	if (UNEXPECTED(attr == NULL || offset >= attr->argc)) {
		zval_ptr_dtor(value);
		return;
	}

	if (name != NULL) {
		attr->args[offset].name = zend_string_init_interned(name, name_length, 1);
	}

	if (Z_TYPE_P(value) == IS_STRING) {
		ZVAL_STR(&attr->args[offset].value, zend_string_init(Z_STRVAL_P(value), Z_STRLEN_P(value), 1));
	} else {
		zephir_persist_constant_zval(&attr->args[offset].value, value);
	}

	zval_ptr_dtor(value);
}

/**
 * Check is PHP Version equals to Runtime PHP Version
 */
int zephir_is_php_version(unsigned int id)
{
	int php_major = PHP_MAJOR_VERSION * 10000;
	int php_minor = PHP_MINOR_VERSION * 100;
	int php_release = PHP_RELEASE_VERSION;

	int zep_major = id / 10000;
	int zep_minor = id / 100 - zep_major * 100;
	int zep_release = id - (zep_major * 10000 + zep_minor * 100);

	if (zep_minor == 0)
	{
		php_minor = 0;
	}

	if (zep_release == 0)
	{
		php_release = 0;
	}

	return ((php_major + php_minor + php_release) == id ? 1 : 0);
}

void zephir_get_args(zval *return_value)
{
	zend_execute_data *ex = EG(current_execute_data);
	uint32_t arg_count    = ZEND_CALL_NUM_ARGS(ex);

	array_init_size(return_value, arg_count);
	if (arg_count) {
		uint32_t first_extra_arg = ex->func->op_array.num_args;
		zval *p    = ZEND_CALL_ARG(ex, 1);
		uint32_t i = 0;

		if (arg_count > first_extra_arg) {
			while (i < first_extra_arg) {
				zval *q = p;

				if (Z_TYPE_P(q) != IS_UNDEF) {
					ZVAL_DEREF(q);
					Z_TRY_ADDREF_P(q);
					zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), q);
				}

				++p;
				++i;
			}

			p = ZEND_CALL_VAR_NUM(ex, i);
		}

		while (i < arg_count) {
			zval *q = p;

			if (Z_TYPE_P(q) != IS_UNDEF) {
				ZVAL_DEREF(q);
				Z_TRY_ADDREF_P(q);
				zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), q);
			}

			++p;
			++i;
		}
	}
}

/**
 * The arguments from `skip` on, for a variadic parameter. `&...args` keeps
 * those passed as references.
 */
static void zephir_collect_args_from(zval *return_value, uint32_t skip, int by_reference)
{
	zend_execute_data *ex = EG(current_execute_data);
	uint32_t arg_count    = ZEND_CALL_NUM_ARGS(ex);

	array_init(return_value);

	if (arg_count > skip) {
		uint32_t first_extra_arg = ex->func->op_array.num_args;
		zval *p    = ZEND_CALL_ARG(ex, 1);
		uint32_t i = 0;

		if (arg_count > first_extra_arg) {
			while (i < first_extra_arg) {
				if (i >= skip) {
					zval *q = p;

					if (Z_TYPE_P(q) != IS_UNDEF) {
						if (!by_reference) {
							ZVAL_DEREF(q);
						}
						Z_TRY_ADDREF_P(q);
						zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), q);
					}
				}

				++p;
				++i;
			}

			p = ZEND_CALL_VAR_NUM(ex, i);
		}

		while (i < arg_count) {
			if (i >= skip) {
				zval *q = p;

				if (Z_TYPE_P(q) != IS_UNDEF) {
					if (!by_reference) {
						ZVAL_DEREF(q);
					}
					Z_TRY_ADDREF_P(q);
					zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), q);
				}
			}

			++p;
			++i;
		}
	}

	/**
	 * Named arguments the method has no parameter for are collected by its
	 * variadic parameter, under their names, as `...$args` collects them.
	 *
	 * @see https://github.com/zephir-lang/zephir/issues/2824
	 */
	if (ZEND_CALL_INFO(ex) & ZEND_CALL_HAS_EXTRA_NAMED_PARAMS) {
		zend_string *name;
		zval *value;

		ZEND_HASH_FOREACH_STR_KEY_VAL(ex->extra_named_params, name, value) {
			if (!by_reference) {
				ZVAL_DEREF(value);
			}
			Z_TRY_ADDREF_P(value);
			zend_hash_add_new(Z_ARRVAL_P(return_value), name, value);
		} ZEND_HASH_FOREACH_END();
	}
}

void zephir_get_args_from(zval *return_value, uint32_t skip)
{
	zephir_collect_args_from(return_value, skip, 0);
}

void zephir_get_reference_args_from(zval *return_value, uint32_t skip)
{
	zephir_collect_args_from(return_value, skip, 1);
}

void zephir_get_arg(zval *return_value, zend_long idx)
{
	zend_execute_data *ex = EG(current_execute_data);
	uint32_t arg_count;
	zval *arg;

	if (UNEXPECTED(idx < 0)) {
		zend_error(E_WARNING, "func_get_arg():  The argument number should be >= 0");
		RETURN_FALSE;
	}

	/**
	 * No zend_forbid_dynamic_call() here: `ex` is the frame of the method
	 * that reads its arguments, and a method called through a callable is a
	 * dynamic call PHP allows. The func_get_arg() Zephir compiles is never
	 * itself called dynamically.
	 */
	arg_count = ZEND_CALL_NUM_ARGS(ex);

	if (UNEXPECTED((zend_ulong)idx >= arg_count)) {
		zend_error(E_WARNING, "func_get_arg():  Argument " ZEND_LONG_FMT " not passed to function", idx);
		RETURN_FALSE;
	}

	arg = ZEND_CALL_VAR_NUM(ex, idx);

	if (EXPECTED(!Z_ISUNDEF_P(arg))) {
		ZVAL_DEREF(arg);
		ZVAL_COPY(return_value, arg);
		return;
	}

	RETURN_NULL();
}

void zephir_module_init()
{
	/* Though these strings won't be interned in ZTS,
	 * we still benefit from using zend_string* instead of char*
	 * in hash tables
	 */
	i_parent = zend_new_interned_string(zend_string_init(ZEND_STRL("parent"), 1));
	i_static = zend_new_interned_string(zend_string_init(ZEND_STRL("static"), 1));
	i_self   = zend_new_interned_string(zend_string_init(ZEND_STRL("self"), 1));

	/* Before any class is registered: everything after may make a string (#2794). */
	zend_hash_init(&zephir_interned_strings, 64, NULL, NULL, 1);
#ifdef ZTS
	zephir_interned_strings_mutex = tsrm_mutex_alloc();
#endif

	zephir_buffer_module_init();
	zephir_generator_module_init();
	zephir_fcall_module_init();
	zephir_closure_module_init();
}

/**
 * Undoes what zephir_module_init() installed process-wide.
 *
 * Called unconditionally from MSHUTDOWN, release builds included: the closure
 * rebinding hooks point at code inside this extension, so leaving them in
 * place once it is unloaded would leave a dangling handler behind.
 */
void zephir_module_shutdown(void)
{
	zephir_closure_module_shutdown();
	zephir_fcall_module_shutdown();

	/* The strings stay, see zephir_intern_string(); only the lock goes (#2794). */
#ifdef ZTS
	if (zephir_interned_strings_mutex) {
		tsrm_mutex_free(zephir_interned_strings_mutex);
		zephir_interned_strings_mutex = NULL;
	}
#endif
}

ZEND_INI_MH(zephir_OnUpdateChar)
{
	char *p = (char *) ZEND_INI_GET_ADDR();

	*p = (new_value && ZSTR_LEN(new_value)) ? ZSTR_VAL(new_value)[0] : '\0';

	return SUCCESS;
}

void zephir_ini_mark_modified(zend_ini_entry **entry, const char *name, size_t length)
{
	zend_ini_entry *ini_entry = *entry;

	if (UNEXPECTED(!ini_entry)) {
		ini_entry = zend_hash_str_find_ptr(EG(ini_directives), name, length);

		/* The engine refused to register the directive, so there is no
		 * value to put back. */
		if (!ini_entry) {
			return;
		}

		*entry = ini_entry;
	}

	if (ini_entry->modified) {
		return;
	}

	/* The same steps as error_reporting() in Zend/zend_builtin_functions.c. */
	if (!EG(modified_ini_directives)) {
		ALLOC_HASHTABLE(EG(modified_ini_directives));
		zend_hash_init(EG(modified_ini_directives), 8, NULL, NULL, 0);
	}

	if (EXPECTED(zend_hash_add_ptr(EG(modified_ini_directives), ini_entry->name, ini_entry) != NULL)) {
		ini_entry->orig_value      = ini_entry->value;
		ini_entry->orig_modifiable = ini_entry->modifiable;
		ini_entry->modified        = 1;
	}
}

void zephir_globals_set_string(char **member, char **owned, zval *value)
{
	zend_string *str = zval_get_string(value);
	char *copy;

	if (UNEXPECTED(EG(exception))) {
		zend_string_release(str);
		return;
	}

	/* pemalloc() fails with a fatal error rather than returning NULL, which
	 * zend_strndup() would, and the member must never be NULL. */
	copy = pemalloc(ZSTR_LEN(str) + 1, 1);
	memcpy(copy, ZSTR_VAL(str), ZSTR_LEN(str) + 1);
	zend_string_release(str);

	zephir_globals_release_string(owned);
	*owned  = copy;
	*member = copy;
}

void zephir_globals_release_string(char **owned)
{
	if (*owned) {
		pefree(*owned, 1);
		*owned = NULL;
	}
}

void zephir_globals_set_hash(HashTable **member, zval *value)
{
	HashTable *previous = *member;
	zval array;

	ZVAL_DEREF(value);

	if (Z_TYPE_P(value) == IS_NULL) {
		*member = NULL;
	} else {
		ZVAL_COPY(&array, value);
		convert_to_array(&array);

		if (UNEXPECTED(EG(exception))) {
			zval_ptr_dtor(&array);
			return;
		}

		/* Never refcounted, so ZVAL_COPY() took no reference to it. */
		if (GC_FLAGS(Z_ARR(array)) & IS_ARRAY_IMMUTABLE) {
			ZVAL_ARR(&array, zend_array_dup(Z_ARR(array)));
		}

		*member = Z_ARR(array);
	}

	if (previous) {
		zend_array_release(previous);
	}
}

void zephir_globals_get_hash(zval *result, HashTable *member)
{
	if (!member) {
		ZVAL_NULL(result);
		return;
	}

	/* One C put there itself: a zval holding it must not count references. */
	if (GC_FLAGS(member) & IS_ARRAY_IMMUTABLE) {
		ZVAL_ARR(result, member);
		Z_TYPE_FLAGS_P(result) = 0;
		return;
	}

	GC_ADDREF(member);
	ZVAL_ARR(result, member);
}

void zephir_globals_release_hash(HashTable **member)
{
	HashTable *previous = *member;

	*member = NULL;

	if (previous) {
		zend_array_release(previous);
	}
}

/**
 * What the engine makes of the source of a default in arg_info: a value, or a
 * constant expression to evaluate in the scope of the class.
 */
static zend_result zephir_parse_default_value(zval *value, const char *code)
{
	zend_result status;
#if PHP_VERSION_ID >= 80600
	zend_arg_info arg_info;

	memset(&arg_info, 0, sizeof(zend_arg_info));
	arg_info.default_value = zend_string_init(code, strlen(code), 0);
	status = zend_get_default_from_internal_arg_info(value, &arg_info);
	zend_string_release(arg_info.default_value);
#else
	zend_internal_arg_info arg_info;
# if PHP_VERSION_ID < 80100
	/* PHP 8.0 asks the function being compiled whether the class `self` names
	 * is known, and there is none. In a closure it is not known. */
	zend_op_array *active_op_array = CG(active_op_array);
	zend_op_array closure;

	memset(&closure, 0, sizeof(zend_op_array));
	closure.fn_flags    = ZEND_ACC_CLOSURE;
	CG(active_op_array) = &closure;
# endif

	memset(&arg_info, 0, sizeof(zend_internal_arg_info));
	arg_info.default_value = code;
	status = zend_get_default_from_internal_arg_info(value, &arg_info);

# if PHP_VERSION_ID < 80100
	CG(active_op_array) = active_op_array;
# endif
#endif

	return status;
}

/**
 * Evaluates the default of a parameter whose value only the running PHP
 * knows, such as a constant of a class outside the extension.
 *
 * `code` is the PHP source arg_info has for it and `scope` the class `self`
 * names there: a call with named arguments that skips the parameter gets its
 * value from the engine the same way. `type` is a mask of the types the
 * parameter takes, and the value is converted to one as an argument is.
 * FAILURE leaves an exception, and `result` as it was.
 */
zend_result zephir_default_value(zval *result, const char *code, zend_class_entry *scope, uint32_t type, uint32_t arg_num)
{
	zval value;

	if (UNEXPECTED(zephir_parse_default_value(&value, code) == FAILURE)) {
		return FAILURE;
	}

	if (Z_TYPE(value) == IS_CONSTANT_AST && UNEXPECTED(zval_update_constant_ex(&value, scope) == FAILURE)) {
		zval_ptr_dtor(&value);
		return FAILURE;
	}

	if (UNEXPECTED(!(type & (1u << Z_TYPE(value))))
		&& !zend_verify_scalar_type_hint(type, &value, ZEND_ARG_USES_STRICT_TYPES(), 0)) {
		if (!EG(exception)) {
			zend_string *expected = zend_type_to_string((zend_type) ZEND_TYPE_INIT_MASK(type));

			zend_argument_type_error(arg_num, "must be of type %s, %s given",
				ZSTR_VAL(expected),
#if PHP_VERSION_ID >= 80300
				zend_zval_value_name(&value)
#else
				zend_zval_type_name(&value)
#endif
			);
			zend_string_release(expected);
		}

		zval_ptr_dtor(&value);
		return FAILURE;
	}

	ZVAL_COPY_VALUE(result, &value);

	return SUCCESS;
}
