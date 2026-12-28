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

#ifndef ZEPHIR_KERNEL_ARRAY_H
#define ZEPHIR_KERNEL_ARRAY_H

#define ZEPHIR_MAX_ARRAY_LEVELS 16

#include <php.h>
#include <Zend/zend.h>
#include "kernel/globals.h"
#include "kernel/main.h"

void ZEPHIR_FASTCALL zephir_create_array(zval *return_value, uint32_t size, int initialize);

/*
 * The `*_long` helpers take a signed `zend_long`, the same width PHP uses for
 * an array key or a string offset. They used to take `unsigned long`, which is
 * 32-bit on Windows (LLP64): a negative or large offset was truncated there
 * before the callee ever saw it, so `s[-1]` read index 4294967295 and a write
 * tried to grow the string to 4 GB.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2666
 */

/**
 * Combined isset/fetch.
 *
 * `readonly` asserts that `arr` is a native array which owns the value, so the
 * helper may hand back a borrowed pointer (ZVAL_COPY_VALUE, no addref) that the
 * caller neither observes nor releases. It is the caller's job to be sure: the
 * emitter sets it for a container the NativeArrayPass proves holds an array,
 * or for a by-reference call argument, where a borrowed pointer is the only
 * way the callee's write reaches the container at all and PHP refuses the
 * same construct on an object with "Indirect modification of overloaded
 * element". zephir_array_update_multi_ex() sets it only after refusing
 * anything but IS_ARRAY.
 *
 * The ArrayAccess branch ignores the flag, because offsetGet() synthesises the
 * value and owns nothing afterwards, so there is nothing to borrow from: the
 * result is handed over owned, exactly as PHP's zend_std_read_dimension()
 * hands one back (Zend/zend_object_handlers.c, which writes the result into
 * the caller's slot and never releases it). Honouring the flag there dropped
 * the last reference to a live value.
 *
 * The string branch ignores it too, harmlessly: it yields an interned
 * one-character string or NULL, neither of which is refcounted.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2682
 */
int zephir_array_isset_fetch(zval *fetched, const zval *arr, zval *index, int readonly);
int zephir_array_isset_string_fetch(zval *fetched, const zval *arr, char *index, uint32_t index_length, int readonly);
int zephir_array_isset_long_fetch(zval *fetched, const zval *arr, zend_long index, int readonly);

/** Check for index existence */
int ZEPHIR_FASTCALL zephir_array_isset(const zval *arr, zval *index);
int ZEPHIR_FASTCALL zephir_array_isset_long(const zval *arr, zend_long index);
int ZEPHIR_FASTCALL zephir_array_isset_string(const zval *arr, const char *index, uint32_t index_length);

/**
 * PHP isset() semantics: index exists AND the stored value is not IS_NULL.
 * Used by the user-facing isset() codegen path. The key-only variants above
 * stay available for internal callers that legitimately want existence-only
 * semantics (e.g. array_key_exists).
 */
int ZEPHIR_FASTCALL zephir_array_isset_value(const zval *arr, zval *index);
int ZEPHIR_FASTCALL zephir_array_isset_value_long(const zval *arr, zend_long index);
int ZEPHIR_FASTCALL zephir_array_isset_value_string(const zval *arr, const char *index, uint32_t index_length);

/** PHP's silent `empty($container[$offset])` handler */
int zephir_isempty_dim(zval *container, zval *offset);
int zephir_isempty_dim_long(zval *container, zend_long offset);
int zephir_isempty_dim_string(zval *container, char *offset, uint32_t offset_length);

/** Unset existing indexes */
int ZEPHIR_FASTCALL zephir_array_unset(zval *arr, zval *index, int flags);
int ZEPHIR_FASTCALL zephir_array_unset_long(zval *arr, zend_long index, int flags);
int ZEPHIR_FASTCALL zephir_array_unset_string(zval *arr, const char *index, uint32_t index_length, int flags);
void zephir_array_unset_path(zval *container, uint32_t count, zval **keys);

/**
 * Fetch items from arrays.
 *
 * PH_READONLY carries the same contract as the `readonly` argument above, and
 * the ArrayAccess branch ignores it for the same reason.
 *
 * PH_WRITE is its opposite and the two are mutually exclusive: the caller is
 * about to write through the value, which is what a by-reference call argument
 * does. The result is always owned, so the emitter observes the target and the
 * memory frame releases it whichever branch ran.
 *
 * It is the whole of PHP's write context. The container is separated before
 * anything is looked up in it, a missing element is created rather than
 * reported, and the element becomes a real reference so the write reaches the
 * container. Separating is only safe because the emitter never hands a write
 * context a borrowed container -- see zephir_array_write_container(). An
 * ArrayAccess container is the one case the write cannot be carried home, and
 * gets PHP's "Indirect modification of overloaded element ... has no effect"
 * notice under PHP's own condition.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2682
 * @see https://github.com/zephir-lang/zephir/issues/2691
 */
int zephir_array_fetch(zval *return_value, zval *arr, zval *index, int flags ZEPHIR_DEBUG_PARAMS);
int zephir_array_fetch_string(zval *return_value, zval *arr, const char *index, uint32_t index_length, int flags ZEPHIR_DEBUG_PARAMS);
int zephir_array_fetch_long(zval *return_value, zval *arr, zend_long index, int flags ZEPHIR_DEBUG_PARAMS);

/** Append elements to arrays */
int zephir_array_append(zval *arr, zval *value, int separate ZEPHIR_DEBUG_PARAMS);
void zephir_merge_append(zval *left, zval *values);

/** Modify array */
int zephir_array_update_zval(zval *arr, zval *index, zval *value, int flags);
int zephir_array_update_string(zval *arr, const char *index, uint32_t index_length, zval *value, int flags);
int zephir_array_update_long(zval *arr, zend_long index, zval *value, int flags ZEPHIR_DEBUG_PARAMS);

void zephir_array_keys(zval *return_value, zval *arr);
int zephir_array_key_exists(zval *arr, zval *key);

/* Update array using multiple keys */
void zephir_array_update_multi_ex(zval *arr, zval *value, const char *types, int types_length, int types_count, va_list ap);
int zephir_array_update_multi(zval *arr, zval *value, const char *types, int types_length, int types_count, ...);

/**
 * `container[o1]...[oN] OP= value`, PHP's ZEND_ASSIGN_DIM_OP. `types` uses the
 * zephir_array_update_multi() encoding, a trailing 'a' being `[]`, and `op` is
 * one of the engine's binary operator functions, such as add_function().
 */
void zephir_array_assign_op(zval *container, zval *value, binary_op_type op, const char *types, int types_length, int types_count, ...);

/**
 * `container[o1]...[oN] = &x`, for a `reference` that is one, with the same
 * `types`.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
void zephir_array_bind(zval *container, zval *reference, const char *types, int types_length, int types_count, ...);

/**
 * `container[o1]...[oN]` where it is taken by reference, the PH_WRITE fetch of
 * more than one offset. Only the element itself is made a reference.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
void zephir_array_fetch_reference(zval *return_value, zval *container, const char *types, int types_length, int types_count, ...);

/** Stores `value` in a variable slot, as zend_assign_to_variable() does */
void zephir_array_assign_value(zval *slot, zval *value);

/** Applies a binary operator to a variable slot in place, as ZEND_ASSIGN_OP does */
void zephir_array_apply_op(zval *var_ptr, zval *value, binary_op_type op);

/** `container[dim] = value` (`[]` for a NULL dim) on a container slot the caller resolved */
int zephir_array_assign_dim(zval *container, zval *dim, zval *value);

/*
 * The same operations with a literal key the generated code made once for
 * the process (see ZEPHIR_INTERNED in kernel/main.h): hashed already, never
 * refcounted, and the same pointer at every site that spells it.
 *
 * Each takes the path a string zval key takes, which is PHP's literal key
 * exactly: a numeric string such as "3" is the integer key 3, as php-src
 * folds it while it compiles, decided by the zend_long of the PHP that runs;
 * an ArrayAccess object still gets the string, as it does in PHP (php
 * #63217); every other container gets PHP's diagnostic. The ones a plain
 * array reaches most look it up directly (see kernel/array.c), the others box
 * the key in a zval of their own. The `*_string` functions above stay for C
 * written by hand.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
int zephir_array_fetch_key(zval *return_value, zval *arr, zend_string *key, int flags ZEPHIR_DEBUG_PARAMS);
int zephir_array_isset_key_fetch(zval *fetched, const zval *arr, zend_string *key, int readonly);
int ZEPHIR_FASTCALL zephir_array_isset_value_key(const zval *arr, zend_string *key);
int zephir_array_update_key(zval *arr, zend_string *key, zval *value, int flags);

static zend_always_inline int zephir_isempty_dim_key(zval *container, zend_string *key)
{
	zval index;

	ZVAL_STR(&index, key);

	return zephir_isempty_dim(container, &index);
}

static zend_always_inline int zephir_array_unset_key(zval *arr, zend_string *key, int flags)
{
	zval index;

	ZVAL_STR(&index, key);

	return zephir_array_unset(arr, &index, flags);
}

/*
 * An element of an array literal the code just created, as add_assoc_*_ex()
 * adds it: through the symbol table functions, so "3" is the integer key 3.
 */
static zend_always_inline void zephir_array_add_key_long(zval *arr, zend_string *key, zend_long value)
{
	zval element;

	ZVAL_LONG(&element, value);
	zend_symtable_update(Z_ARRVAL_P(arr), key, &element);
}

static zend_always_inline void zephir_array_add_key_double(zval *arr, zend_string *key, double value)
{
	zval element;

	ZVAL_DOUBLE(&element, value);
	zend_symtable_update(Z_ARRVAL_P(arr), key, &element);
}

static zend_always_inline void zephir_array_add_key_stringl(zval *arr, zend_string *key, const char *value, size_t length)
{
	zval element;

	ZVAL_STRINGL(&element, value, length);
	zend_symtable_update(Z_ARRVAL_P(arr), key, &element);
}

/** Fast Array Merge */
void zephir_fast_array_merge(zval *return_value, zval *array1, zval *array2);

/* In Array */
int zephir_fast_in_array(zval *needle, zval *haystack);

#define zephir_array_fast_append(arr, value) \
	do { \
		Z_TRY_ADDREF_P(value); \
		zend_hash_next_index_insert(Z_ARRVAL_P(arr), value); \
	} while (0)

#endif
