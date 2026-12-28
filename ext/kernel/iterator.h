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

#ifndef ZEPHIR_KERNEL_ITERATOR_H
#define ZEPHIR_KERNEL_ITERATOR_H

#include <php.h>
#include <Zend/zend.h>

/**
 * A `for k, v in source` loop, as PHP's `foreach` runs it: generated code
 * keeps a state zval and a position, both plain locals of the C function
 * (a generator step saves them across `yield`), and emits its body once:
 *
 *     position = zephir_foreach_init(&state, source, flags);
 *     cursor = zephir_foreach_cursor_at(&state, position, reverse);
 *     while ((value = zephir_foreach_next(&state, &cursor, reverse, &key))) { body }
 *
 * The state holds what the loop walks: the array (so a write to the source
 * separates it instead of moving the elements under the cursor), the array
 * of a string's characters, or the object's iterator. Releasing the state
 * releases the iterator.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2803
 */

/** `for v in iterator(x)`: x has to be a Traversable object. */
#define ZEPHIR_FOREACH_TRAVERSABLE 1

/** `for v in reverse x`: an array or a string is walked from its end. */
#define ZEPHIR_FOREACH_REVERSE 2

/**
 * Where the loop is in the array it walks. The state holds the array, so its
 * slots stay where they are for the whole loop. The cursor is a local only
 * inline code touches, which lets the compiler keep it in registers across
 * the body. A generator step makes it again from the saved position on each
 * fetch, since it resumes into the body.
 */
typedef struct _zephir_foreach_cursor {
	/* forward: the next slot to read; reverse: one past it */
	zval *slot;
	/* forward: one past the last slot; reverse: the first slot; NULL when not an array */
	zval *end;
	/* the index of `slot` */
	HashPosition position;
	/* the slots are zvals keyed by their index, not buckets */
	zend_bool packed;
} zephir_foreach_cursor;

/**
 * Starts the loop: PHP's FE_RESET_R. The state is a null zval. When nothing
 * is left to walk it stays null, after an exception or the warning PHP gives
 * for a value that is neither an array nor an object. Returns the position
 * the cursor starts at.
 */
HashPosition zephir_foreach_init(zval *state, zval *source, int flags);

/**
 * `for k, &v in source`, PHP's FE_RESET_RW and FE_FETCH_RW. The state is an
 * object that holds the source, a reference to the variable it is in, and an
 * iterator that follows what the body does to it:
 *
 *     zephir_foreach_init_reference(&state, source);
 *     while ((value = zephir_foreach_next_reference(&state, &key))) { bind; body }
 *
 * The value is the element itself, made a reference, or NULL at the end and
 * once an exception is pending.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
void zephir_foreach_init_reference(zval *state, zval *source);
zval *zephir_foreach_next_reference(zval *state, zval *key);

/** The object half of zephir_foreach_next(): PHP's FE_FETCH_R on an object. */
zval *zephir_foreach_object_next(zval *state, zval *key);

static zend_always_inline zephir_foreach_cursor zephir_foreach_cursor_at(zval *state, HashPosition position, int reverse)
{
	zephir_foreach_cursor cursor;
	HashTable *ht;

	cursor.position = position;
	cursor.packed   = 0;

	if (Z_TYPE_P(state) != IS_ARRAY) {
		cursor.slot = NULL;
		cursor.end  = NULL;

		return cursor;
	}

	ht = Z_ARRVAL_P(state);

#if PHP_VERSION_ID >= 80200
	if (HT_IS_PACKED(ht)) {
		cursor.packed = 1;
		cursor.slot   = ht->arPacked + position;
		cursor.end    = reverse ? ht->arPacked : ht->arPacked + ht->nNumUsed;

		return cursor;
	}
#endif

	cursor.slot = &(ht->arData + position)->val;
	cursor.end  = reverse ? &ht->arData->val : &(ht->arData + ht->nNumUsed)->val;

	return cursor;
}

/**
 * The next value, or NULL at the end and when the iterator threw. The value
 * is borrowed: the state keeps it alive until the next call. The key, when
 * asked for, is written to an undefined zval the caller then owns.
 */
static zend_always_inline zval *zephir_foreach_next(zval *state, zephir_foreach_cursor *cursor, int reverse, zval *key)
{
	zval *value;

	/* Not an array: slot and end are both NULL and the walk ends at once. */
	while (cursor->slot != cursor->end) {
		if (reverse) {
			cursor->position--;
			cursor->slot = cursor->packed ? cursor->slot - 1 : &((Bucket *) cursor->slot - 1)->val;
			value        = cursor->slot;
		} else {
			value = cursor->slot;
			cursor->position++;
			cursor->slot = cursor->packed ? cursor->slot + 1 : &((Bucket *) cursor->slot + 1)->val;
		}

		if (Z_TYPE_P(value) == IS_UNDEF) {
			continue;
		}

		if (key) {
			if (cursor->packed) {
				ZVAL_LONG(key, reverse ? cursor->position : cursor->position - 1);
			} else if (((Bucket *) value)->key) {
				ZVAL_STR_COPY(key, ((Bucket *) value)->key);
			} else {
				ZVAL_LONG(key, ((Bucket *) value)->h);
			}
		}

		return value;
	}

	if (UNEXPECTED(cursor->end == NULL) && Z_TYPE_P(state) == IS_OBJECT) {
		return zephir_foreach_object_next(state, key);
	}

	return NULL;
}

#endif
