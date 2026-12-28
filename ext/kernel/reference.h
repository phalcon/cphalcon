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

#ifndef ZEPHIR_KERNEL_REFERENCE_H
#define ZEPHIR_KERNEL_REFERENCE_H

#include <php.h>
#include <Zend/zend.h>

/**
 * PHP references (#609).
 *
 * A local that is referenced anywhere in its method is an IS_REFERENCE zval
 * for the whole call, made by zephir_make_local_reference() in the prologue.
 * The memory frame owns that zval. The value lives in Z_REFVAL_P(), which the
 * generated code reads directly and which the frame never sees.
 */

/**
 * `let x = value`: moves the value of the temporary `value` into the variable
 * the reference `var` holds, and leaves null in the temporary. A reference to
 * a typed property keeps the property's type: the value is coerced or a
 * TypeError is left pending, as zend_assign_to_variable() does.
 */
void zephir_reference_assign(zval *var, zval *value);

/**
 * `let x = &y`: makes the reference `var` share the reference `source`. A
 * `source` that is no reference, an argument the caller could not pass by
 * reference, only gives its value.
 */
void zephir_reference_bind(zval *var, zval *source);

/** Lets go of a reference that was taken to bind or to pass it. */
void zephir_reference_release(zval *reference);

/**
 * Lets go of `count` temporaries, each of which may hold a reference or a value
 * with one in it, as soon as PHP would. One that no path wrote stays as it is.
 */
void zephir_release_temporaries(int count, ...);

/** `unset x`: leaves whatever `var` was bound to and holds null of its own. */
void zephir_reference_unset(zval *var);

/**
 * `let x = &f()`: binds `var` to the reference `f()` returned. A `result` that
 * is none is only assigned, with the notice PHP gives.
 */
void zephir_reference_bind_result(zval *var, zval *result);

/**
 * `g(f())` where `g()` takes a reference: a `result` that is none is made one
 * for the length of the call, with the notice PHP gives.
 */
void zephir_reference_pass_result(zval *result);

/**
 * What the other targets of `&f()` do with a result that is no reference:
 * assigns it to `slot`, a property of `prop_info` when that is not NULL.
 */
int zephir_reference_assign_result(zval *slot, zend_property_info *prop_info, zval *result);

/**
 * `return x` in a `function &f()`. A `value` that is no reference, or NULL for
 * a function that returned nothing, is returned in one of its own, with the
 * notice PHP gives.
 */
void zephir_return_reference(zval *return_value, zval *value);

/** `return this` in a `function &f()`, of which PHP says nothing. */
void zephir_return_this_reference(zval *return_value, zval *this_ptr);

#endif /* ZEPHIR_KERNEL_REFERENCE_H */
