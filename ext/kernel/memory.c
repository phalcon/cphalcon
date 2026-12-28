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

#include "php.h"
#include "php_ext.h"
#include "kernel/memory.h"
#include "kernel/array.h"

#include <Zend/zend_alloc.h>

#include "kernel/fcall.h"
#include "kernel/backtrace.h"
#include "kernel/static.h"

/*
 * Memory Frames/Virtual Symbol Scopes
 *------------------------------------
 *
 * Zephir uses memory frames to track the variables used within a method
 * in order to free them or reduce their reference counting accordingly before
 * exit the method in execution.
 *
 * This adds a minimum overhead to execution but save us the work of
 * free memory in each method manually.
 *
 * Each method's frame and the array of addresses it registers are declared on
 * the method's own C stack, so a frame allocates nothing unless the method
 * registers more variables than the compiler counted.
 *
 * Not all methods must grow/restore the zephir_memory_entry.
 */

static zend_always_inline zend_execute_data* find_symbol_table(zend_execute_data* ex)
{
 while (ex && (!ex->func || !ZEND_USER_CODE(ex->func->common.type))) {
	 ex = ex->prev_execute_data;
 }

 return ex;
}

/**
 * Opens the memory frame of the executed method in `g`, both on the method's
 * C stack. `slots` holds `capacity` addresses, as many as the compiler
 * counted variables the method may register; it may be NULL when that is 0.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2798
 */
void ZEPHIR_FASTCALL zephir_memory_grow_stack(zephir_method_globals *g, zval **slots, size_t capacity, const char *func)
{
	g->memory.pointer   = 0;
	g->memory.capacity  = capacity;
	g->memory.addresses = slots;
	g->memory.slots     = slots;
#ifndef ZEPHIR_RELEASE
	g->memory.func = func;
#endif

	g->active_memory       = &g->memory;
	g->active_symbol_table = NULL;
}

void ZEPHIR_FASTCALL zephir_memory_restore_stack(zephir_method_globals *g, const char *func)
{
size_t i;
zephir_memory_entry *active_memory;
zephir_symbol_table *active_symbol_table;
zval *ptr;
#ifndef ZEPHIR_RELEASE
int show_backtrace = 0;
#endif

#ifndef ZEPHIR_RELEASE
if (UNEXPECTED(g->active_memory == NULL)) {
	fprintf(stderr, "WARNING: calling zephir_memory_restore_stack() without an active memory frame!\n");
	fprintf(stderr, "The frame was created by %s\n", g->active_memory->func);
	fprintf(stderr, "Calling function: %s\n", func);
	zephir_print_backtrace();
	return;
}

if (UNEXPECTED(g->active_memory->func != func)) {
	fprintf(stderr, "Trying to free someone else's memory frame!\n");
	fprintf(stderr, "The frame was created by %s\n", g->active_memory->func);
	fprintf(stderr, "Calling function: %s\n", func);
	zephir_print_backtrace();
	return;
}
#endif

active_memory = g->active_memory;
assert(active_memory != NULL);

if (EXPECTED(!CG(unclean_shutdown))) {
	/* Clean active symbol table */
	if (g->active_symbol_table) {
		active_symbol_table = g->active_symbol_table;
		while (active_symbol_table && active_symbol_table->scope == active_memory) {
			zend_execute_data *ex = find_symbol_table(EG(current_execute_data));
#ifndef ZEPHIR_RELEASE
			if (UNEXPECTED(!ex)) {
				fprintf(stderr, "ERROR: unable to find a symbol table");
				zephir_print_backtrace();
				return;
			}
#endif
			/* An included file binds the variables of the calling code to this
			 * table. They move back into it, or nothing would release them.
			 *
			 * @see https://github.com/zephir-lang/zephir/issues/2936 */
			zend_detach_symbol_table(ex);
			zend_hash_destroy(ex->symbol_table);
			efree(ex->symbol_table);
			ex->symbol_table = active_symbol_table->symbol_table;
			zend_attach_symbol_table(ex);
			zend_rebuild_symbol_table();

			g->active_symbol_table = active_symbol_table->prev;
			efree(active_symbol_table);
			active_symbol_table = g->active_symbol_table;
		}
	}

#ifndef ZEPHIR_RELEASE
	for (i = 0; i < active_memory->pointer; ++i) {
		if (active_memory->addresses[i] != NULL) {
			zval *var = active_memory->addresses[i];
			if (Z_TYPE_P(var) > IS_CALLABLE) {
				fprintf(stderr, "%s: observed variable #%d (%p) has invalid type %u [%s]\n", __func__, (int)i, var, Z_TYPE_P(var), active_memory->func);
				show_backtrace = 1;
			}

			if (!Z_REFCOUNTED_P(var)) {
				continue;
			}

			if (Z_REFCOUNT_P(var) == 0) {
				fprintf(stderr, "%s: observed variable #%d (%p) has 0 references, type=%d [%s]\n", __func__, (int)i, var, Z_TYPE_P(var), active_memory->func);
				show_backtrace = 1;
			}
			else if (Z_REFCOUNT_P(var) >= 1000000) {
				fprintf(stderr, "%s: observed variable #%d (%p) has too many references (%u), type=%d  [%s]\n", __func__, (int)i, var, Z_REFCOUNT_P(var), Z_TYPE_P(var), active_memory->func);
				show_backtrace = 1;
			}
		}
	}
#endif

	/* Traverse all zvals allocated, reduce the reference counting or free them */
	for (i = 0; i < active_memory->pointer; ++i) {
		ptr = active_memory->addresses[i];
		if (EXPECTED(ptr != NULL)) {
			if (!Z_REFCOUNTED_P(ptr)) continue;
			if (Z_REFCOUNT_P(ptr) == 1) {
				zval_ptr_dtor(ptr);
			} else {
				Z_DELREF_P(ptr);
			}
		}
	}
}

#ifndef ZEPHIR_RELEASE
active_memory->func = NULL;
#endif

/* Only addresses registered beyond the slots moved to the heap. */
if (active_memory->addresses != active_memory->slots) {
	efree(active_memory->addresses);
}

g->active_memory = NULL;

#ifndef ZEPHIR_RELEASE
if (show_backtrace == 1) {
	zephir_print_backtrace();
}
#endif
}

/**
 * Pre-allocates memory for further use in execution
 */
void zephir_initialize_memory(zend_zephir_globals_def *zephir_globals_ptr)
{
	zephir_globals_ptr->fcache = pemalloc(sizeof(HashTable), 1);
	zend_hash_init(zephir_globals_ptr->fcache, 128, NULL, NULL, 1); // zephir_fcall_cache_dtor

	zephir_globals_ptr->initialized = 1;
}

/**
 * Deinitializes all the memory allocated by Zephir
 */
void zephir_deinitialize_memory()
{
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;

	/**
	 * The functions of PHP code are freed after this, and a call site with a
	 * slot calls the function the slot holds: a call made after this, by a
	 * post-request destructor, looks it up again (#2793).
	 */
	memset(zephir_globals_ptr->scache, '\0', sizeof(zephir_fcall_cache_entry*) * ZEPHIR_MAX_CACHE_SLOTS);

	if (zephir_globals_ptr->initialized != 1) {
		zephir_globals_ptr->initialized = 0;
		return;
	}

	zend_hash_destroy(zephir_globals_ptr->fcache);
	pefree(zephir_globals_ptr->fcache, 1);
	zephir_globals_ptr->fcache = NULL;

	zephir_globals_ptr->initialized = 0;

	zephir_static_release();
}

/**
 * Creates a virtual symbol tables dynamically
 */
void zephir_create_symbol_table(zephir_method_globals *gptr)
{
	zephir_symbol_table *entry;
	zend_array *symbol_table;

#ifndef ZEPHIR_RELEASE
	if (!gptr->active_memory) {
		fprintf(stderr, "ERROR: Trying to create a virtual symbol table without a memory frame");
		zephir_print_backtrace();
		return;
	}
#endif

	zend_execute_data* ex = find_symbol_table(EG(current_execute_data));
#ifndef ZEPHIR_RELEASE
    if (UNEXPECTED(!ex)) {
        fprintf(stderr, "ERROR: unable to find a symbol table");
        zephir_print_backtrace();
        return;
    }
#endif

	zend_rebuild_symbol_table();
	zend_detach_symbol_table(ex);

	entry               = (zephir_symbol_table*)emalloc(sizeof(zephir_symbol_table));
	entry->scope        = gptr->active_memory;
	entry->symbol_table = ex->symbol_table;
	entry->prev         = gptr->active_symbol_table;

	symbol_table = (zend_array*)emalloc(sizeof(zend_array));
	zend_hash_init(symbol_table, 0, NULL, ZVAL_PTR_DTOR, 0);
	zend_hash_real_init(symbol_table, 0);

	ex->symbol_table          = symbol_table;
	gptr->active_symbol_table = entry;
}

/**
 * Resolves the slot `${name}` names in the active symbol table, as
 * zend_fetch_var_address_helper() does for BP_VAR_W and BP_VAR_RW.
 *
 * Without create_symbol_table() the table is the calling function's own, whose
 * compiled variables are IS_INDIRECT slots, so the variable itself is returned
 * rather than the table entry pointing at it. A missing `this` throws, and a
 * read-write of an undefined variable warns and starts from null.
 *
 * Returns NULL, with an exception pending or a warning raised, on failure.
 */
static zval *zephir_symbol_slot(zend_string *name, int type)
{
	zend_array *symbol_table;
	zval *slot;

	symbol_table = zend_rebuild_symbol_table();
	if (!symbol_table) {
		php_error_docref(NULL, E_WARNING, "Cannot find a valid symbol_table");
		return NULL;
	}

	slot = zend_hash_find(symbol_table, name);
	if (slot != NULL && Z_TYPE_P(slot) == IS_INDIRECT) {
		slot = Z_INDIRECT_P(slot);
		if (Z_TYPE_P(slot) != IS_UNDEF) {
			return slot;
		}
	} else if (slot != NULL) {
		return slot;
	}

	if (UNEXPECTED(zend_string_equals_literal(name, "this"))) {
		zend_throw_error(NULL, "Cannot re-assign $this");
		return NULL;
	}

	if (type == BP_VAR_RW) {
		zend_error(E_WARNING, "Undefined variable $%s", ZSTR_VAL(name));
		if (UNEXPECTED(EG(exception))) {
			return NULL;
		}
	}

	/* An undefined compiled variable keeps its slot. */
	if (slot != NULL) {
		ZVAL_NULL(slot);
		return slot;
	}

	return zend_hash_update(symbol_table, name, &EG(uninitialized_zval));
}

/**
 * `${name} = value`, or `${name} op= value` for a non-NULL `op`.
 */
static int zephir_symbol_assign(zend_string *name, zval *value, binary_op_type op)
{
	zval *slot = zephir_symbol_slot(name, op == NULL ? BP_VAR_W : BP_VAR_RW);

	if (UNEXPECTED(slot == NULL)) {
		return FAILURE;
	}

	if (op == NULL) {
		zephir_array_assign_value(slot, value);
	} else {
		zephir_array_apply_op(slot, value, op);
	}

	return EG(exception) ? FAILURE : SUCCESS;
}

/**
 * `${key_name} = value` (op NULL) or `${key_name} op= value`, with the name
 * converted to a string as PHP does: "Array" with a warning for an array, an
 * Error for an object that cannot be converted.
 *
 * A variable name is never folded to an integer key, so `${'3'}` is the
 * string key '3', unlike an array subscript.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2710
 */
static int zephir_symbol_assign_zval(zval *key_name, zval *value, binary_op_type op)
{
	zend_string *tmp_name, *name;
	int status;

	ZVAL_DEREF(key_name);
	name = zval_try_get_tmp_string(key_name, &tmp_name);
	if (UNEXPECTED(!name)) {
		return FAILURE;
	}

	status = zephir_symbol_assign(name, value, op);
	zend_tmp_string_release(tmp_name);

	return status;
}

static int zephir_symbol_assign_str(const char *key_name, size_t key_length, zval *value, binary_op_type op)
{
	zend_string *name = zend_string_init(key_name, key_length, 0);
	int status        = zephir_symbol_assign(name, value, op);

	zend_string_release(name);

	return status;
}

/**
 * The value `${name}` has in the active symbol table, as BP_VAR_IS reads it:
 * null, and no warning, when there is no such variable.
 *
 * @see https://github.com/zephir-lang/zephir/issues/1824
 */
void zephir_read_symbol_key(zval *return_value, zend_string *name)
{
	zend_array *symbol_table = zend_rebuild_symbol_table();
	zval *slot               = symbol_table ? zend_hash_find_ind(symbol_table, name) : NULL;

	if (slot != NULL) {
		ZVAL_COPY_DEREF(return_value, slot);
	} else {
		ZVAL_NULL(return_value);
	}
}

void zephir_read_symbol(zval *return_value, zval *key_name)
{
	zend_string *tmp_name, *name;

	ZVAL_DEREF(key_name);
	name = zval_try_get_tmp_string(key_name, &tmp_name);
	if (UNEXPECTED(!name)) {
		ZVAL_NULL(return_value);
		return;
	}

	zephir_read_symbol_key(return_value, name);
	zend_tmp_string_release(tmp_name);
}

/**
 * Exports `let {name} = value` to the active symbol table.
 */
int zephir_set_symbol(zval *key_name, zval *value)
{
	return zephir_symbol_assign_zval(key_name, value, NULL);
}

/**
 * Exports `let {"name"} = value` to the active symbol table.
 *
 * Deleted in 0cfdd9040 as unused, because its only caller is a PHP string in
 * the compiler rather than any C in this tree, and restored once that made
 * `let {"name"} = value` emit C that does not compile.
 */
int zephir_set_symbol_str(const char *key_name, size_t key_length, zval *value)
{
	return zephir_symbol_assign_str(key_name, key_length, value, NULL);
}

/**
 * `let {"name"} = value` and `let {"name"} op= value` with the name the
 * generated code made once for the process (see ZEPHIR_INTERNED in
 * kernel/main.h).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
int zephir_set_symbol_key(zend_string *name, zval *value)
{
	return zephir_symbol_assign(name, value, NULL);
}

int zephir_set_symbol_key_op(zend_string *name, zval *value, binary_op_type op)
{
	return zephir_symbol_assign(name, value, op);
}

/**
 * `let {name} op= value`, one of the engine's binary operator functions.
 */
int zephir_set_symbol_op(zval *key_name, zval *value, binary_op_type op)
{
	return zephir_symbol_assign_zval(key_name, value, op);
}

/**
 * `let {"name"} op= value`, one of the engine's binary operator functions.
 */
int zephir_set_symbol_str_op(const char *key_name, size_t key_length, zval *value, binary_op_type op)
{
	return zephir_symbol_assign_str(key_name, key_length, value, op);
}

void ZEPHIR_FASTCALL zephir_do_memory_observe(zval *var, const zephir_method_globals *g)
{
	zephir_memory_entry *frame = g->active_memory;
#ifndef ZEPHIR_RELEASE
	if (UNEXPECTED(frame == NULL)) {
		fprintf(stderr, "ZEPHIR_MM_GROW() must be called before using any of MM functions or macros!");
		zephir_print_backtrace();
		abort();
	}
#endif

	/**
	 * More registered than the compiler counted, such as a variable registered
	 * twice, or by C code: the addresses move to the heap, and grow there.
	 */
	if (UNEXPECTED(frame->pointer == frame->capacity)) {
		size_t capacity = frame->capacity + 16;

		if (frame->addresses == frame->slots) {
			zval **addresses = emalloc(sizeof(zval *) * capacity);
			if (frame->pointer > 0) {
				memcpy(addresses, frame->slots, sizeof(zval *) * frame->pointer);
			}
			frame->addresses = addresses;
		} else {
			frame->addresses = erealloc(frame->addresses, sizeof(zval *) * capacity);
		}

		frame->capacity = capacity;
	}

#ifndef ZEPHIR_RELEASE
	{
		size_t i;
		for (i = 0; i < frame->pointer; ++i) {
			if (frame->addresses[i] == var) {
				fprintf(stderr, "Variable %p is already observed", var);
				zephir_print_backtrace();
				abort();
			}
		}
	}
#endif

	frame->addresses[frame->pointer] = var;
	++frame->pointer;
}
