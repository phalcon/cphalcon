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

#include "php.h"
#include "php_ext.h"

#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>
#include <Zend/zend_object_handlers.h>
#if PHP_VERSION_ID >= 80400
#include <Zend/zend_lazy_objects.h>
#endif

#include "kernel/main.h"
#include "kernel/iterator.h"
#include "kernel/string.h"

/**
 * The iterator of an object that is not Traversable, and of any array or such
 * an object looped over by reference. It walks the elements or the property
 * table through a hash iterator, as PHP's foreach does, so the loop sees what
 * is added or removed while it runs. Only the foreach helpers below read it,
 * which is why it has no valid/current/key/next handlers; releasing it (the
 * state going away, also on return or an exception) drops the hash iterator.
 */
typedef struct _zephir_property_iterator {
	zend_object_iterator it;
	uint32_t hash_iterator;
} zephir_property_iterator;

static void zephir_property_iterator_dtor(zend_object_iterator *iter)
{
	zend_hash_iterator_del(((zephir_property_iterator *) iter)->hash_iterator);
	zval_ptr_dtor(&iter->data);
}

static HashTable *zephir_property_iterator_get_gc(zend_object_iterator *iter, zval **table, int *n)
{
	*table = &iter->data;
	*n     = 1;

	return NULL;
}

static const zend_object_iterator_funcs zephir_property_iterator_funcs = {
	zephir_property_iterator_dtor,
	NULL, /* valid */
	NULL, /* get_current_data */
	NULL, /* get_current_key */
	NULL, /* move_forward */
	NULL, /* rewind */
	NULL, /* invalidate_current */
	zephir_property_iterator_get_gc,
};

/**
 * PHP's zend_fe_reset_iterator(): rewinds the iterator and keeps it only if
 * it has a first element.
 */
static void zephir_foreach_init_iterator(zval *state, zval *source, int by_ref)
{
	zend_class_entry *ce = Z_OBJCE_P(source);
	zend_object_iterator *iter = ce->get_iterator(ce, source, by_ref);

	if (UNEXPECTED(!iter) || UNEXPECTED(EG(exception))) {
		if (iter) {
			OBJ_RELEASE(&iter->std);
		}
		if (!EG(exception)) {
			zend_throw_exception_ex(NULL, 0, "Object of type %s did not create an Iterator", ZSTR_VAL(ce->name));
		}

		return;
	}

	iter->index = 0;
	if (iter->funcs->rewind) {
		iter->funcs->rewind(iter);
		if (UNEXPECTED(EG(exception))) {
			OBJ_RELEASE(&iter->std);

			return;
		}
	}

	if (iter->funcs->valid(iter) != SUCCESS || UNEXPECTED(EG(exception))) {
		OBJ_RELEASE(&iter->std);

		return;
	}

	/* Set to 0 by the first fetch, which takes the element valid() found. */
	iter->index = -1;
	ZVAL_OBJ(state, &iter->std);
}

/**
 * The state of a loop through a hash iterator over `table`, holding `source`.
 */
static void zephir_foreach_init_table(zval *state, zval *source, HashTable *table)
{
	zephir_property_iterator *iter = emalloc(sizeof(zephir_property_iterator));

	zend_iterator_init(&iter->it);
	ZVAL_COPY(&iter->it.data, source);
	iter->it.funcs      = &zephir_property_iterator_funcs;
	iter->hash_iterator = zend_hash_iterator_add(table, 0);

	ZVAL_OBJ(state, &iter->it.std);
}

/**
 * PHP's FE_RESET_R on an object without get_iterator: its properties. `held`
 * is what the state keeps, the object or the reference to the variable it is
 * in.
 */
static void zephir_foreach_init_properties(zval *state, zval *source, zval *held)
{
	zend_object *object = Z_OBJ_P(source);
	HashTable *properties;

#if PHP_VERSION_ID >= 80400
	if (UNEXPECTED(zend_object_is_lazy(object))) {
		object = zend_lazy_object_init(object);
		if (UNEXPECTED(EG(exception))) {
			return;
		}
	}
#endif

	properties = object->properties;
	if (properties) {
		if (UNEXPECTED(GC_REFCOUNT(properties) > 1)) {
			if (EXPECTED(!(GC_FLAGS(properties) & IS_ARRAY_IMMUTABLE))) {
				GC_DELREF(properties);
			}
			properties = object->properties = zend_array_dup(properties);
		}
	} else {
		properties = object->handlers->get_properties(object);
	}

	if (zend_hash_num_elements(properties) == 0) {
		return;
	}

	zephir_foreach_init_table(state, held, properties);
}

static void zephir_foreach_wrong_source(zval *source)
{
	zend_error(
		E_WARNING,
		"foreach() argument must be of type array|object, %s given",
#if PHP_VERSION_ID >= 80300
		zend_zval_value_name(source)
#else
		zend_zval_type_name(source)
#endif
	);
}

HashPosition zephir_foreach_init(zval *state, zval *source, int flags)
{
	ZVAL_DEREF(source);

	/**
	 * iterator() only takes a Traversable, so its loop never walks the
	 * properties of an object.
	 *
	 * @see https://github.com/zephir-lang/zephir/issues/820
	 */
	if (flags & ZEPHIR_FOREACH_TRAVERSABLE) {
		if (UNEXPECTED(Z_TYPE_P(source) != IS_OBJECT)) {
			zend_type_error("iterator() argument must be of type Traversable, %s given", zend_zval_type_name(source));
			return 0;
		}
		if (UNEXPECTED(Z_OBJCE_P(source)->get_iterator == NULL)) {
			zend_type_error("iterator() argument must be of type Traversable, %s given", ZSTR_VAL(Z_OBJCE_P(source)->name));
			return 0;
		}
	}

	switch (Z_TYPE_P(source)) {
		case IS_ARRAY:
			ZVAL_COPY(state, source);
			break;

		/* A string walks its characters, as 1-character strings (#2773). */
		case IS_STRING:
			zephir_string_to_char_array(state, source);
			break;

		case IS_OBJECT:
			if (Z_OBJCE_P(source)->get_iterator) {
				zephir_foreach_init_iterator(state, source, 0);
			} else {
				zephir_foreach_init_properties(state, source, source);
			}
			return 0;

		default:
			zephir_foreach_wrong_source(source);
			return 0;
	}

	return (flags & ZEPHIR_FOREACH_REVERSE) ? Z_ARRVAL_P(state)->nNumUsed : 0;
}

/**
 * Makes a reference of a declared property a loop by reference reached, which
 * a readonly one refuses. One to a typed property carries its type.
 */
static int zephir_property_iterator_make_ref(zend_object *object, zval *value, zend_string *name)
{
	zend_property_info *prop_info;

	if (Z_ISREF_P(value)) {
		return 1;
	}

	prop_info = zend_get_property_info_for_slot(object, value);
	if (prop_info == NULL) {
		return 1;
	}

#if PHP_VERSION_ID >= 80100
	if (UNEXPECTED(prop_info->flags & ZEND_ACC_READONLY)) {
		zend_throw_error(
			NULL,
			"Cannot acquire reference to readonly property " ZEPHIR_ZSTR_FMT "::$" ZEPHIR_ZSTR_FMT,
			ZEPHIR_ZSTR_ARG(prop_info->ce->name),
			ZEPHIR_ZSTR_ARG(name)
		);

		return 0;
	}
#endif

	if (ZEND_TYPE_IS_SET(prop_info->type)) {
		ZVAL_NEW_REF(value, value);
		ZEND_REF_ADD_TYPE_SOURCE(Z_REF_P(value), prop_info);
	}

	return 1;
}

/**
 * The next visible property: the plain object branch of PHP's FE_FETCH_R, or
 * of FE_FETCH_RW `by_ref`.
 * The table is read again on each step, and the position through the hash
 * iterator, which follows the table when it grows or is rebuilt.
 */
static zval *zephir_property_iterator_next(zephir_property_iterator *iter, zval *object, zval *key, int by_ref)
{
	HashTable *properties = Z_OBJPROP_P(object);
	HashPosition pos      = zend_hash_iterator_pos(iter->hash_iterator, properties);
	Bucket *bucket        = properties->arData + pos;
	zval *value;

	while (1) {
		if (UNEXPECTED(pos >= properties->nNumUsed)) {
			return NULL;
		}
		pos++;
		value = &bucket->val;
		if (EXPECTED(Z_TYPE_P(value) != IS_UNDEF)) {
			if (UNEXPECTED(Z_TYPE_P(value) == IS_INDIRECT)) {
				value = Z_INDIRECT_P(value);
				if (EXPECTED(Z_TYPE_P(value) != IS_UNDEF)
					&& EXPECTED(zend_check_property_access(Z_OBJ_P(object), bucket->key, 0) == SUCCESS)) {
					if (by_ref && !zephir_property_iterator_make_ref(Z_OBJ_P(object), value, bucket->key)) {
						return NULL;
					}
					break;
				}
			} else if (EXPECTED(Z_OBJCE_P(object)->default_properties_count == 0)
				|| !bucket->key
				|| zend_check_property_access(Z_OBJ_P(object), bucket->key, 1) == SUCCESS) {
				break;
			}
		}
		bucket++;
	}

	EG(ht_iterators)[iter->hash_iterator].pos = pos;

	if (key) {
		if (UNEXPECTED(!bucket->key)) {
			ZVAL_LONG(key, bucket->h);
		} else if (ZSTR_VAL(bucket->key)[0]) {
			ZVAL_STR_COPY(key, bucket->key);
		} else {
			const char *class_name, *property_name;
			size_t property_name_length;

			zend_unmangle_property_name_ex(bucket->key, &class_name, &property_name, &property_name_length);
			ZVAL_STRINGL(key, property_name, property_name_length);
		}
	}

	return value;
}

/**
 * The array branch of PHP's FE_FETCH_RW. The array is separated first, and the
 * position is read through the hash iterator, which starts over when the body
 * assigned another array.
 */
static zval *zephir_array_iterator_next(zephir_property_iterator *iter, zval *array, zval *key)
{
	HashPosition pos = zend_hash_iterator_pos_ex(iter->hash_iterator, array);
	HashTable *ht    = Z_ARRVAL_P(array);
	zval *value      = NULL;

#if PHP_VERSION_ID >= 80200
	if (HT_IS_PACKED(ht)) {
		while (pos < ht->nNumUsed && Z_TYPE(ht->arPacked[pos]) == IS_UNDEF) {
			pos++;
		}
		if (pos >= ht->nNumUsed) {
			return NULL;
		}

		value = &ht->arPacked[pos];
		if (key) {
			ZVAL_LONG(key, pos);
		}
	}
#endif

	if (value == NULL) {
		while (pos < ht->nNumUsed && Z_TYPE(ht->arData[pos].val) == IS_UNDEF) {
			pos++;
		}
		if (pos >= ht->nNumUsed) {
			return NULL;
		}

		value = &ht->arData[pos].val;
		if (key && ht->arData[pos].key) {
			ZVAL_STR_COPY(key, ht->arData[pos].key);
		} else if (key) {
			ZVAL_LONG(key, ht->arData[pos].h);
		}
	}

	EG(ht_iterators)[iter->hash_iterator].pos = pos + 1;

	/* The globals table keeps its values in the slots of the main script. */
	if (UNEXPECTED(Z_TYPE_P(value) == IS_INDIRECT)) {
		value = Z_INDIRECT_P(value);
	}

	return value;
}

void zephir_foreach_init_reference(zval *state, zval *source)
{
	zval *value = source;
	zval own;

	ZVAL_UNDEF(&own);
	ZVAL_DEREF(value);

	if (Z_TYPE_P(value) == IS_ARRAY) {
		/* A value of its own, whose elements nothing else can see written. */
		if (value == source) {
			ZVAL_COPY(&own, value);
			ZVAL_NEW_REF(&own, &own);
			source = &own;
			value  = Z_REFVAL_P(source);
		}
		SEPARATE_ARRAY(value);
		zephir_foreach_init_table(state, source, Z_ARRVAL_P(value));
		zval_ptr_dtor(&own);
	} else if (Z_TYPE_P(value) != IS_OBJECT) {
		zephir_foreach_wrong_source(value);
	} else if (Z_OBJCE_P(value)->get_iterator) {
		zephir_foreach_init_iterator(state, value, 1);
	} else {
		zephir_foreach_init_properties(state, value, source);
	}
}

zval *zephir_foreach_next_reference(zval *state, zval *key)
{
	zend_object_iterator *iter;
	zval *value;

	if (Z_TYPE_P(state) != IS_OBJECT) {
		return NULL;
	}

	iter = (zend_object_iterator *) Z_OBJ_P(state);
	if (iter->funcs == &zephir_property_iterator_funcs) {
		zval *source = &iter->data;

		ZVAL_DEREF(source);
		if (Z_TYPE_P(source) == IS_ARRAY) {
			value = zephir_array_iterator_next((zephir_property_iterator *) iter, source, key);
		} else if (Z_TYPE_P(source) == IS_OBJECT) {
			value = zephir_property_iterator_next((zephir_property_iterator *) iter, source, key, 1);
		} else {
			/* The body assigned something else to the variable. */
			zephir_foreach_wrong_source(source);
			value = NULL;
		}
	} else {
		value = zephir_foreach_object_next(state, key);
	}

	if (value != NULL) {
		ZVAL_MAKE_REF(value);
	}

	return value;
}

zval *zephir_foreach_object_next(zval *state, zval *key)
{
	zend_object_iterator *iter = (zend_object_iterator *) Z_OBJ_P(state);
	zval *value;

	if (iter->funcs == &zephir_property_iterator_funcs) {
		return zephir_property_iterator_next((zephir_property_iterator *) iter, &iter->data, key, 0);
	}

	if (EXPECTED(++iter->index > 0)) {
		iter->funcs->move_forward(iter);
		if (UNEXPECTED(EG(exception))) {
			return NULL;
		}
		if (UNEXPECTED(iter->funcs->valid(iter) == FAILURE)) {
			return NULL;
		}
	}

	value = iter->funcs->get_current_data(iter);
	if (UNEXPECTED(EG(exception)) || UNEXPECTED(value == NULL)) {
		return NULL;
	}

	if (key) {
		if (iter->funcs->get_current_key) {
			iter->funcs->get_current_key(iter, key);
			if (UNEXPECTED(EG(exception))) {
				zval_ptr_dtor(key);
				ZVAL_UNDEF(key);

				return NULL;
			}
		} else {
			ZVAL_LONG(key, iter->index);
		}
	}

	return value;
}
