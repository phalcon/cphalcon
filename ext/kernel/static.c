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

#include "php_ext.h"
#include "kernel/main.h"
#include "kernel/static.h"

typedef struct _zephir_static_key {
	const void *owner;
	const void *name;
	const void *site;
} zephir_static_key;

#if PHP_VERSION_ID < 80100
/**
 * The function in a function table that `func` stands for. A closure made of
 * a method and the frame of a generator have a zend_function of their own,
 * which is freed with them.
 */
static const zend_function *zephir_static_function(const zend_function *func)
{
	const zend_function *found = NULL;
	zend_class_entry *called_scope;

	if (func->type == ZEND_INTERNAL_FUNCTION
		&& func->internal_function.handler != NULL
		&& !(func->common.fn_flags & ZEND_ACC_CLOSURE)) {
		return func;
	}

	if (func->common.scope == NULL) {
		return zend_hash_find_ptr_lc(EG(function_table), func->common.function_name);
	}

	called_scope = zend_get_called_scope(EG(current_execute_data));

	if (called_scope != NULL) {
		found = zend_hash_find_ptr_lc(&called_scope->function_table, func->common.function_name);
	}

	/* The called class overrides the method. */
	if (found == NULL || found->common.scope != func->common.scope) {
		found = zend_hash_find_ptr_lc(&func->common.scope->function_table, func->common.function_name);
	}

	return found;
}
#endif

/**
 * PHP 8.1 made an inherited method share the static variables of its parent.
 * Before, every class has its own, as it has its own zend_function.
 */
static void zephir_static_key_init(zephir_static_key *key, const zend_function *func, const char *site)
{
	memset(key, 0, sizeof(zephir_static_key));
	key->site = site;

	if (func == NULL) {
		return;
	}

#if PHP_VERSION_ID >= 80100
	key->owner = func->common.scope;
	key->name  = func->common.function_name;
#else
	key->owner = zephir_static_function(func);
#endif
}

zval *zephir_static_slot(const zend_function *func, const char *site)
{
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	zephir_static_key key;
	zval *slot;
	zval empty;

	if (zephir_globals_ptr->initialized != 1) {
		return NULL;
	}

	if (zephir_globals_ptr->static_variables == NULL) {
		ALLOC_HASHTABLE(zephir_globals_ptr->static_variables);
		zend_hash_init(zephir_globals_ptr->static_variables, 8, NULL, ZVAL_PTR_DTOR, 0);
	}

	zephir_static_key_init(&key, func, site);
	slot = zend_hash_str_find(zephir_globals_ptr->static_variables, (const char *) &key, sizeof(key));

	if (slot == NULL) {
		ZVAL_NULL(&empty);
		slot = zend_hash_str_add_new(zephir_globals_ptr->static_variables, (const char *) &key, sizeof(key), &empty);
	}

	return slot;
}

int zephir_static_bind(zval *var, zval *slot)
{
	zval previous, value;
	int has_value = slot != NULL && zephir_static_has_value(slot);

	/* Released last: a destructor may run this statement again. */
	ZVAL_COPY_VALUE(&previous, var);

	if (has_value) {
		ZVAL_COPY(var, slot);
	} else {
		ZVAL_NULL(&value);
		ZVAL_NEW_REF(var, &value);
	}

	zval_ptr_dtor(&previous);

	return has_value;
}

void zephir_static_init(zval *var, zval *slot)
{
	/* PHP leaves the variable without a value when computing it throws. */
	if (slot == NULL || EG(exception)) {
		return;
	}

	/* A call made while the value was computed gave it one, which PHP keeps. */
	if (zephir_static_has_value(slot)) {
		zephir_static_bind(var, slot);
		return;
	}

	/* Closure::call() shares the slot of the closure before it has a value. */
	if (Z_ISREF_P(slot)) {
		ZVAL_COPY(Z_REFVAL_P(slot), Z_REFVAL_P(var));
		zephir_static_bind(var, slot);
		return;
	}

	ZVAL_COPY(slot, var);
}

void zephir_static_release(void)
{
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	HashTable *static_variables = zephir_globals_ptr->static_variables;

	/* Releasing a value may run code, which must not find the table. */
	zephir_globals_ptr->static_variables = NULL;

	/* The engine drops all request memory after a fatal error. */
	if (static_variables != NULL && !CG(unclean_shutdown)) {
		zend_array_destroy(static_variables);
	}
}
