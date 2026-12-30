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

#ifndef ZEPHIR_KERNEL_STATIC_H
#define ZEPHIR_KERNEL_STATIC_H

#include <php.h>
#include <Zend/zend.h>

/**
 * Static variables (#941): `static n = 0;`.
 *
 * The local is a PHP reference, and a slot that outlives the call holds the
 * same reference. A statement compiles to:
 *
 *   if (!zephir_static_bind(&n, <slot>)) {
 *       <n = initial value>
 *       zephir_static_init(&n, <slot>);
 *   }
 *
 * The slot is looked up twice, since computing the initial value can run code
 * that moves it.
 */

/**
 * The slot of a static variable of a method or a function, for the request.
 *
 * `site` is an address that belongs to the statement. `func` is the function
 * being run, which tells the copies PHP makes of one compiled method apart:
 * a class using a trait has its own variables, and so does an alias. It is
 * NULL for a method that runs without a frame of its own.
 *
 * NULL outside of a request.
 */
zval *zephir_static_slot(const zend_function *func, const char *site);

/**
 * The slot of a static variable of a closure. Each closure object has its
 * own, in the carrier it is bound to.
 */
#define ZEPHIR_CLOSURE_STATIC_SLOT(index) OBJ_PROP_NUM(Z_OBJ(EX(This)), index)

/** Whether the slot has been given a value. */
static zend_always_inline bool zephir_static_has_value(const zval *slot)
{
	return Z_ISREF_P(slot) && Z_TYPE_P(Z_REFVAL_P(slot)) != IS_UNDEF;
}

/**
 * Makes `var` a reference to the value in the slot and returns 1. When there
 * is no value yet, makes it a reference of its own holding null and returns 0.
 */
int zephir_static_bind(zval *var, zval *slot);

/** Stores the reference `var` in the slot, unless it was given a value meanwhile. */
void zephir_static_init(zval *var, zval *slot);

/** Releases every slot; the last step of the request. */
void zephir_static_release(void);

#endif /* ZEPHIR_KERNEL_STATIC_H */
