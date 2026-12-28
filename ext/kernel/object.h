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

#ifndef ZEPHIR_KERNEL_OBJECT_H
#define ZEPHIR_KERNEL_OBJECT_H

#include <php.h>
#include <Zend/zend.h>

#include "kernel/globals.h"
#include "kernel/main.h"

/* Working with scopes.
 * In PHP 8.5, EG(fake_scope) became `const zend_class_entry *` while
 * zend_get_executed_scope() still returns non-const. The cast keeps the
 * assignment well-typed on both PHP 8.4 (non-const target) and 8.5+ (const). */
# define zephir_get_scope(e) ((e) ? zend_get_executed_scope() : EG(fake_scope))
# define zephir_set_scope(s) EG(fake_scope) = (zend_class_entry *) (s)

/** Class Retrieving/Checking */
int zephir_class_exists(zval *class_name, int autoload);
int zephir_interface_exists(zval *interface_name, int autoload);
void zephir_get_called_class(zval *return_value);
void zephir_get_self_class(zval *return_value);
void zephir_get_class_constant(zval *return_value, zend_class_entry *ce, const char *constant_name, size_t constant_length);
zend_class_entry *zephir_fetch_class(zval *class_name);
zend_class_entry *zephir_fetch_class_no_autoload(zval *class_name);
zend_class_entry *zephir_fetch_class_str_ex(const char *class_name, size_t length, int fetch_type);
void zephir_get_class(zval *result, zval *object, int lower);
void zephir_get_class_ns(zval *result, zval *object, int lower);
void zephir_get_ns_class(zval *result, zval *object, int lower);

/** Cloning/Instance of */
int zephir_clone(zval *destination, zval *obj);
int zephir_is_instance_of(zval *object, const char *class_name, unsigned int class_length);
int zephir_instance_of_ev(zval *object, const zend_class_entry *ce);
int zephir_zval_is_traversable(zval *object);

/** Method exists */
int zephir_method_exists(zval *object, const zval *method_name);

/**
 * PHP isset() semantics for object properties: property exists AND the
 * stored value is not IS_NULL. Used by the user-facing isset() codegen path.
 * See https://github.com/zephir-lang/zephir/issues/2385.
 */
int zephir_isset_property_value(zval *object, const char *property_name, unsigned int property_length);
int zephir_isset_property_value_zval(zval *object, const zval *property);

/**
 * Same as zephir_isset_property_value() but takes a pre-allocated zend_string,
 * skipping the per-call zend_string_init/release. Intended for compile-time
 * known property names: the codegen passes the name made once for the
 * process (see ZEPHIR_INTERNED in kernel/main.h).
 */
int zephir_isset_property_value_fast(zval *object, zend_string *property_name);

/**
 * empty() of a property, PHP's ZEND_ISSET_ISEMPTY_PROP_OBJ: true for a
 * non-object, a property that is not set, and an empty value.
 */
int zephir_isempty_property_fast(zval *object, zend_string *property_name);
int zephir_isempty_property_zval(zval *object, const zval *property);

/**
 * isset() and empty() of a property named in the code, with the inline cache
 * slot of the access, 0 for none (see zephir_read_property_cached()).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
int zephir_isset_property_cached(zval *object, zend_string *name, zend_ulong cache_slot);
int zephir_isempty_property_cached(zval *object, zend_string *name, zend_ulong cache_slot);

/** Reading properties */
int zephir_read_property_ex(zval *result, zval *object, const char *property_name, uint32_t property_length, int flags);
int zephir_read_property(zval *result, zval *object, const char *property_name, uint32_t property_length, int flags);
int zephir_read_property_ex_fast(zval *result, zval *object, zend_string *name, int flags);
int zephir_read_property_fast(zval *result, zval *object, zend_string *name, int flags);
int zephir_read_property_cached(zval *result, zval *object, zend_string *name, zend_ulong cache_slot, int flags);
int zephir_read_property_zval(zval *result, zval *object, zval *property, int flags);
int zephir_return_property(zval *return_value, zval *object, char *property_name, unsigned int property_length);

/**
 * `fetch value, o->x`: PHP's isset($o->x) followed by a read of $o->x, except
 * that a property which exists and holds null is found.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2832
 */
int zephir_fetch_property(zval *result, zval *object, const char *property_name, uint32_t property_length, int silent);
int zephir_fetch_property_fast(zval *result, zval *object, zend_string *name, int silent);
int zephir_fetch_property_zval(zval *result, zval *object, zval *property, int silent);

/**
 * Reading properties in write context.
 *
 * These hand back the storage slot rather than a copy of it, which is what
 * makes a by-reference call argument behave as PHP's does. `fallback` is an
 * owned, memory-frame-registered zval the caller supplies for the case where
 * the object has no slot to give.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2691
 */
zval *zephir_fetch_property_write(zval *object, zend_string *name, zval *fallback);
zval *zephir_fetch_property_write_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback);
zval *zephir_fetch_property_write_zval(zval *object, zval *property, zval *fallback);
zval *zephir_fetch_static_property_write_ce(zend_class_entry *ce, const char *property, uint32_t property_length, zval *fallback);
zval *zephir_fetch_property_rw(zval *object, zend_string *name, zval *fallback);
zval *zephir_fetch_property_rw_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback);
zval *zephir_fetch_static_property_rw_ce(zend_class_entry *ce, const char *property, uint32_t property_length, zval *fallback);

/** The slot of a property an offset of which is written, which a typed one may refuse */
zval *zephir_fetch_property_dim_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *fallback);
zval *zephir_fetch_property_dim_zval(zval *object, zval *property, zval *fallback);

/**
 * References to properties. `_reference` is `&o->p`: it makes a reference of
 * the property and gives the caller a hold of it, or null once an exception is
 * pending. `_bind` is `o->p = &x`, for a `reference` that is one.
 *
 * @see https://github.com/zephir-lang/zephir/issues/609
 */
void zephir_property_reference_cached(zval *result, zval *object, zend_string *name, zend_ulong cache_slot);
void zephir_property_reference_zval(zval *result, zval *object, zval *property);
int zephir_property_bind_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *reference);
int zephir_property_bind_zval(zval *object, zval *property, zval *reference);

/** Updating properties */
int zephir_update_property_zval_ex(zval *obj, const char *property_name, unsigned int property_length, zval *value);
int zephir_update_property_zval_ex_fast(zval *object, zend_string *name, zval *value);
int zephir_update_property_zval(zval *obj, const char *property_name, unsigned int property_length, zval *value);
int zephir_update_property_zval_cached(zval *obj, zend_string *name, zend_ulong cache_slot, zval *value);
int zephir_update_property_zval_zval(zval *obj, zval *property, zval *value);

/**
 * Updating array properties.
 *
 * The `_cached` forms take a property name made once for the process and the
 * inline cache slot of the access, 0 for none.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2796
 */
int zephir_update_property_array(zval *object, const char *property, uint32_t property_length, const zval *index, zval *value);
int zephir_update_property_array_cached(zval *object, zend_string *name, zend_ulong cache_slot, const zval *index, zval *value);
int zephir_update_property_array_string(zval *object, char *property, unsigned int property_length, char *index, unsigned int index_length, zval *value);
int zephir_update_property_array_append(zval *object, char *property, unsigned int property_length, zval *value);
int zephir_update_property_array_append_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *value);
int zephir_update_property_array_multi(zval *object, const char *property, uint32_t property_length, zval *value, const char *types, int types_length, int types_count, ...);
int zephir_update_property_array_multi_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *value, const char *types, int types_length, int types_count, ...);

/** Unset properties */
int zephir_unset_property(zval* object, const char* name);
int zephir_unset_property_cached(zval *object, zend_string *name, zend_ulong cache_slot);
int zephir_unset_property_zval(zval *object, const zval *name);
int zephir_unset_property_array(zval *object, char *property, unsigned int property_length, zval *index);
int zephir_unset_property_array_cached(zval *object, zend_string *name, zend_ulong cache_slot, zval *index);

/**
 * Static properties.
 *
 * The `_cached` forms take the class the code is written in, which
 * visibility is checked against, and the cache record of the access.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2805
 */
int zephir_read_static_property_cached(zval *result, zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, int flags);
int zephir_isset_static_property_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site);
int zephir_update_static_property_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *value);
int zephir_add_static_property_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *value);
int zephir_sub_static_property_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *value);
zval *zephir_fetch_static_property_write_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *fallback);
zval *zephir_fetch_static_property_rw_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *fallback);
void zephir_static_property_reference(zval *result, zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site);
int zephir_static_property_bind(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *reference);
int zephir_update_static_property_array_multi_cached(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *value, const char *types, int types_length, int types_count, ...);

int zephir_read_static_property_ce(zval *result, zend_class_entry *ce, const char *property, int len, int flags);
int zephir_update_static_property_ce(zend_class_entry *ce, const char *property, uint32_t len, zval *value);
int zephir_add_static_property_ce(zend_class_entry *ce, const char *property, uint32_t len, zval *value);
int zephir_sub_static_property_ce(zend_class_entry *ce, const char *property, uint32_t len, zval *value);
int zephir_update_static_property_array_multi_ce(zend_class_entry *ce, const char *property, uint32_t property_length, zval *value, const char *types, int types_length, int types_count, ...);

/** Create closures */
int zephir_create_closure_ex(zval *return_value, zval *this_ptr, zend_class_entry *ce, const char *method_name, uint32_t method_length);
void zephir_closure_name(zval *return_value, const char *legacy, size_t legacy_length, const char *modern, size_t modern_length);
int zephir_create_closure_bound(zval *return_value, zval *bound_this, zval *scope_this, zend_class_entry *ce, const char *method_name, uint32_t method_length);
int zephir_update_property_reference(zval *object, const char *property_name, uint32_t property_length, zval *value);
int zephir_update_property_reference_fast(zval *object, zend_string *property, zval *value);
void zephir_make_local_reference(zval *var);

/** Rebinding a closure that owns a capture carrier (issue #2667) */
void zephir_closure_module_init(void);
void zephir_closure_module_shutdown(void);

/** Create instances */
int zephir_create_instance(zval *return_value, const zval *class_name);
int zephir_create_instance_params(zval *return_value, const zval *class_name, zval *params);

/** Increment/Decrement properties */
void zephir_property_assign_op(zval *object, zend_string *name, zend_ulong cache_slot, zval *value, binary_op_type op);
void zephir_property_assign_op_zval(zval *object, zval *property, zval *value, binary_op_type op);
int zephir_static_property_assign_op(zend_class_entry *ce, zend_class_entry *scope, const char *property, uint32_t property_length, zephir_static_property_cache *site, zval *value, binary_op_type op);
void zephir_property_incdec(zval *object, zend_string *name, zend_ulong cache_slot, int increment);
void zephir_reference_increment(zval *reference);
void zephir_reference_decrement(zval *reference);

/** Methods */
int zephir_method_exists_ex(zval *object, const char *method_name, unsigned int method_len);

#endif
