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

#include <php.h>
#include "php_ext.h"

#include <Zend/zend_API.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_execute.h>
#include <Zend/zend_observer.h>

#include "kernel/main.h"
#include "kernel/fcall.h"
#include "kernel/memory.h"
#include "kernel/operators.h"
#include "kernel/exception.h"
#include "kernel/require.h"
#include "kernel/backtrace.h"
#include "kernel/variables.h"

/* See the declaration in kernel/fcall.h for what the frame stands in for. */
void zephir_init_internal_frame(zend_internal_function *frame, zend_class_entry *scope, const char *name, size_t name_length)
{
	memset(frame, 0, sizeof(zend_internal_function));
	frame->type          = ZEND_INTERNAL_FUNCTION;
	frame->function_name = zend_string_init_interned(name, name_length, 1);
	frame->scope         = scope;
}

int zephir_has_constructor_ce(const zend_class_entry *ce)
{
	do {
		if (ce->constructor != NULL) {
			return 1;
		}

		ce = ce->parent;
	} while (ce);

	return 0;
}

/**
 * A method name as written and lower-cased, made once for the process.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
typedef struct _zephir_method_names {
	zend_string *name;
	zend_string *lc_name;
} zephir_method_names;

/**
 * The method names of every call site, keyed by the name as written, so each
 * distinct name is made once for the whole process however many sites and
 * threads use it. The strings are made with zephir_persist_string(): marked
 * interned, never refcounted, hashed, and read only once made, so a string
 * made by one thread is safe in every other. Nothing here is ever freed: a
 * site's record may outlive a reload of the module (see globals.h).
 */
static HashTable zephir_method_names_table;
#ifdef ZTS
static MUTEX_T zephir_method_names_mutex = NULL;
#endif

/**
 * Counts the starts of the module: a cache kept for the life of the process
 * and filled under an earlier start is not used (#2793).
 */
static uint32_t zephir_module_generation = 0;

/**
 * The names of `method_name`, made the first time any call site asks for
 * them. PHP's method tables are keyed by the name lower-cased the way
 * zend_str_tolower_copy() does it, ASCII only.
 */
static const zephir_method_names *zephir_intern_method_names(const char *method_name, size_t method_len)
{
	zephir_method_names *names;
	char *lc;
	ALLOCA_FLAG(use_heap);

	/* Folded before the lock: do_alloca() may emalloc(), which may bail out. */
	lc = do_alloca(method_len + 1, use_heap);
	zend_str_tolower_copy(lc, method_name, method_len);

#ifdef ZTS
	tsrm_mutex_lock(zephir_method_names_mutex);
#endif

	names = zend_hash_str_find_ptr(&zephir_method_names_table, method_name, method_len);
	if (!names) {
		names       = pemalloc(sizeof(zephir_method_names), 1);
		names->name = zephir_persist_string(method_name, method_len);
		names->lc_name = memcmp(lc, method_name, method_len) == 0
			? names->name
			: zephir_persist_string(lc, method_len);

		zend_hash_add_new_ptr(&zephir_method_names_table, names->name, names);
	}

#ifdef ZTS
	tsrm_mutex_unlock(zephir_method_names_mutex);
#endif

	free_alloca(lc, use_heap);

	return names;
}

/**
 * Fills a call site's record with its method names the first time it misses,
 * `lc_name` before `name`, which says the record is filled. Returns 0, and
 * leaves the record as it is, when the record holds another name: a record
 * serves one call site, which has one name.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
static bool zephir_method_cache_names(zephir_method_cache *site, const char *method_name, uint32_t method_len)
{
	if (EXPECTED(site->name != NULL)) {
		if (UNEXPECTED(ZSTR_LEN(site->name) != method_len || memcmp(ZSTR_VAL(site->name), method_name, method_len) != 0)) {
			/* Not ZEND_ASSERT() alone: a release build compiles it to an assumption. */
#if ZEND_DEBUG
			ZEND_ASSERT(0 && "a call site's cache record serves one method name");
#endif
			return 0;
		}

		return 1;
	}

	{
		const zephir_method_names *names = zephir_intern_method_names(method_name, method_len);

		site->lc_name = names->lc_name;
		site->name    = names->name;
	}

	return 1;
}

/**
 * Looks a method up in a method table: by the lower-cased name when the call
 * has it, else by folding `name` as zend_is_callable_check_method() does.
 */
static zend_always_inline zend_function *zephir_find_method(const HashTable *table, zend_string *name, zend_string *lc_name)
{
	return lc_name ? zend_hash_find_ptr(table, lc_name) : zend_hash_find_ptr_lc(table, name);
}

/**
 * Creates a unique key to cache the current method/function call address for the current scope
 */
static int zephir_make_fcall_key(zend_string* s, zephir_call_type type, zend_class_entry *ce, zval *function, const zend_class_entry* called_scope)
{
	const zend_class_entry *calling_scope;
	unsigned char t;

	/* `self` and `parent` are keyed by the class populate_fcic() searches,
	 * which is the class the call is written in or its parent: the executed
	 * scope is not that class inside an internal call or a generator (#2734). */
	switch (type) {
		case zephir_fcall_parent:
			if (UNEXPECTED(!ce || !ce->parent)) {
				return FAILURE;
			}

			calling_scope = ce->parent;
			break;

		case zephir_fcall_static:
			calling_scope = called_scope;
			if (UNEXPECTED(!calling_scope)) {
				return FAILURE;
			}

			break;

		case zephir_fcall_self:
			if (UNEXPECTED(!ce)) {
				return FAILURE;
			}

			calling_scope = ce;
			break;

		case zephir_fcall_function:
			/* Only a plain function name resolves the same from every scope:
			 * a cached `[obj, "m"]` would lose its object and a cached
			 * "C::m" its visibility check (#2734). */
			if (Z_TYPE_P(function) != IS_STRING || memchr(Z_STRVAL_P(function), ':', Z_STRLEN_P(function))) {
				return FAILURE;
			}

			calling_scope = NULL;
			called_scope  = NULL;
			break;

		case zephir_fcall_ce:
			calling_scope = ce;
			called_scope  = ce;
			break;

		case zephir_fcall_method:
			if (Z_TYPE_P(function) == IS_OBJECT) {
				return FAILURE;
			}

			calling_scope = ce;
			called_scope  = ce;
			break;

		default:
			return FAILURE;
	}

	if (called_scope == calling_scope) {
	/* Calls within the same scope, this won't trigger magic methods or failures due to restricted visibility */
		t = 0;
	}
	else if (called_scope && calling_scope && (instanceof_function(called_scope, calling_scope) || instanceof_function(calling_scope, called_scope))) {
	/* Calls within the same chain of inheritance; can call protected methods */
		t = 1;
	}
	else {
		/* Can safely call only public methods */
		t = 2;
	}

	{
		char* cls      = calling_scope ? ZSTR_VAL(calling_scope->name) : "";
		size_t cls_len = calling_scope ? ZSTR_LEN(calling_scope->name) : 0;
		char* mth      = NULL;
		size_t mth_len = 0;
		char* buf;

		if (Z_TYPE_P(function) == IS_STRING) {
			mth     = Z_STRVAL_P(function);
			mth_len = Z_STRLEN_P(function);
		} else if (Z_TYPE_P(function) == IS_ARRAY) {
			zval *method;
			HashTable *function_hash = Z_ARRVAL_P(function);

			if (
				function_hash->nNumOfElements == 2 &&
				((method = zend_hash_index_find(function_hash, 1)) != NULL) &&
				Z_TYPE_P(method) == IS_STRING
			) {
				mth     = Z_STRVAL_P(method);
				mth_len = Z_STRLEN_P(method);
			}
		}

		if (cls_len + 1 + mth_len + sizeof(unsigned char) > 255) {
			return FAILURE;
		}

		ZSTR_LEN(s) = cls_len + 1 + mth_len + sizeof(unsigned char);
		buf = ZSTR_VAL(s);
		zend_str_tolower_copy(buf, cls, cls_len + 1);
		zend_str_tolower_copy(buf + cls_len + 1, mth, mth_len);
		buf[cls_len + 1 + mth_len] = t;
		buf[cls_len + 1 + mth_len + sizeof(t)] = '\0';
	}

	ZSTR_H(s) = zend_hash_func(ZSTR_VAL(s), ZSTR_LEN(s));
	return SUCCESS;
}

/**
 * Builds the array callable, the object or class and the method name, that
 * zend_call_function() falls back to when no handler was resolved up front:
 * a magic `__call()` / `__callStatic()` dispatch.
 *
 * `self`, `parent` and `static` are written as the class they stand for
 * whenever the call knows it. As keywords the engine resolves them against
 * the nearest userland frame, which an extension method never is, so they
 * named the caller's class instead, and PHP 8.2+ deprecates them in callables.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2723
 */
static void resolve_callable(zval* retval, zephir_call_type type, zend_class_entry *ce, zval *object, zval *function)
{
	array_init_size(retval, 2);
	zend_hash_real_init(Z_ARRVAL_P(retval), 1);
	ZEND_HASH_FILL_PACKED(Z_ARRVAL_P(retval)) {
		zval q;
		switch (type) {
			case zephir_fcall_parent:
				if (ce && ce->parent) {
					ZVAL_STR_COPY(&q, ce->parent->name);
				} else {
					ZVAL_STR_COPY(&q, i_parent);
				}
				ZEND_HASH_FILL_ADD(&q);
				break;

			case zephir_fcall_self:
				ZVAL_STR_COPY(&q, ce ? ce->name : i_self);
				ZEND_HASH_FILL_ADD(&q);
				break;

			case zephir_fcall_static:
				ZVAL_STR_COPY(&q, ce ? ce->name : i_static);
				ZEND_HASH_FILL_ADD(&q);
				break;

			case zephir_fcall_ce:
				assert(ce);
				zend_string_addref(ce->name);
				ZVAL_STR(&q, ce->name);
				ZEND_HASH_FILL_ADD(&q);
				break;

			default:
				assert(object);
				Z_TRY_ADDREF_P(object);
				ZEND_HASH_FILL_ADD(object);
				break;
		}

		Z_TRY_ADDREF_P(function);
		ZEND_HASH_FILL_ADD(function);
	} ZEND_HASH_FILL_END();
}

/**
 * The callable of a call for zend_is_callable_at_frame() and
 * zend_call_function(): a function name, a closure or a callable array is
 * its own callable; a method call resolves on the object, every static form
 * on the class the call names, which `self`, `parent` and `static` need
 * (#2723). Inline, so that a closure call copies a zval and builds nothing,
 * as it did when resolve_callable() had a single caller (#2793).
 */
static zend_always_inline void zephir_build_callable(zval *callable, zephir_call_type type, zend_class_entry *obj_ce, zval *object_pp, zval *function_name)
{
	if (type == zephir_fcall_function || IS_ARRAY == Z_TYPE_P(function_name) || IS_OBJECT == Z_TYPE_P(function_name)) {
		ZVAL_COPY(callable, function_name);
		return;
	}

	resolve_callable(callable, type, (object_pp && type == zephir_fcall_method ? Z_OBJCE_P(object_pp) : obj_ce), object_pp, function_name);
}

/**
 * Fills the fcall info cache (scopes, object, handler) for a call.
 *
 * When `cached_handler` is non-NULL the already-resolved function is reused
 * instead of re-running the `zend_hash_find_ptr` method-table lookups: the
 * scope assignments are unchanged, only the redundant resolution is skipped.
 * See the FastCall investigation: https://github.com/zephir-lang/zephir/issues/1510
 */
/**
 * Resolves the handler a call will use, so the engine can skip its own lookup.
 *
 * `func` carries the method name as it was written at the call site, while
 * `function_table` is keyed by the lower-cased name, so every lookup here has
 * to fold the case the way PHP folds it: `zend_std_get_method()` lower-cases
 * for the table and keeps the original only for the `__call()` trampoline, and
 * `zend_is_callable_check_method()` uses this very function.
 *
 * At most one of the lookups below runs per call, and none of them runs once a
 * handler has been cached. A call site that has its name lower-cased already
 * passes it as `lc_name`, and the lookup folds nothing (#2793).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2715
 * @see https://github.com/zephir-lang/zephir/issues/2793
 */
static void populate_fcic(zend_fcall_info_cache* fcic, zephir_call_type type, zend_class_entry* ce, zval *this_ptr, zval *func, zend_string *lc_name, zend_class_entry* called_scope, zend_function* cached_handler)
{
	zend_class_entry* calling_scope;

	fcic->function_handler = NULL;

	if (type == zephir_fcall_function && Z_TYPE_P(func) == IS_STRING) {
		fcic->called_scope  = NULL;
		fcic->calling_scope = NULL;
		fcic->object        = NULL;
		return;
	}

	fcic->called_scope = called_scope;
	calling_scope = zephir_get_called_scope(EG(current_execute_data));
	fcic->object = this_ptr ? Z_OBJ_P(this_ptr) : NULL;
	switch (type) {
		case zephir_fcall_parent:
			if (ce && Z_TYPE_P(func) == IS_STRING) {
				fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&ce->parent->function_table, Z_STR_P(func), lc_name);
				/* The declaring class's parent, not the parent of whatever class
				 * the object is: an undefined method and the __call() check both
				 * have to name the class PHP names (#2723). */
				fcic->calling_scope = ce->parent;
				break;
			} else if (EXPECTED(calling_scope && calling_scope->parent)) {
				if (Z_TYPE_P(func) == IS_STRING) {
					fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&calling_scope->parent->function_table, Z_STR_P(func), lc_name);
				}
				fcic->calling_scope = calling_scope->parent;
			} else {
				return;
			}

			if (UNEXPECTED(!calling_scope || !calling_scope->parent)) {
				return;
			}

			fcic->calling_scope = calling_scope->parent;
			break;

		case zephir_fcall_static:
			if (ce && Z_TYPE_P(func) == IS_STRING) {
				fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&ce->function_table, Z_STR_P(func), lc_name);
				fcic->calling_scope = ce;
			} else if (calling_scope && Z_TYPE_P(func) == IS_STRING) {
				fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&calling_scope->function_table, Z_STR_P(func), lc_name);
				fcic->calling_scope = called_scope;
			}

			break;

		case zephir_fcall_self:
			if (ce && Z_TYPE_P(func) == IS_STRING) {
				fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&ce->function_table, Z_STR_P(func), lc_name);
				fcic->calling_scope = ce;
			} else if (calling_scope && Z_TYPE_P(func) == IS_STRING) {
				fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&calling_scope->function_table, Z_STR_P(func), lc_name);
				// TODO: Review when error will be enabled in zend_is_callable_ex() calls
				//fcic->object = zend_get_this_object(EG(current_execute_data));
				//fcic->called_scope = zend_get_called_scope(EG(current_execute_data));
				fcic->calling_scope = calling_scope;
			}
			break;

		case zephir_fcall_ce:
			/**
			 * @see https://github.com/zephir-lang/zephir/issues/2321
			 * Set the calling/called scope up-front so the engine resolves
			 * visibility against the class entry we were asked to use, even
			 * when no function handler can be found in the PHP 8 fast path.
			 */
			fcic->calling_scope = ce;
			fcic->called_scope  = ce;

#if PHP_VERSION_ID >= 80000
			if (Z_TYPE_P(func) == IS_STRING) {
				if (ce) {
					fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&ce->function_table, Z_STR_P(func), lc_name);
				} else if (calling_scope) {
					fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&calling_scope->function_table, Z_STR_P(func), lc_name);
					fcic->calling_scope = calling_scope;
				}
			}
#endif
			break;

		case zephir_fcall_function:
		case zephir_fcall_method:
			if (Z_TYPE_P(func) == IS_OBJECT) {
				/**
				 * @see https://github.com/zephir-lang/zephir/issues/2321
				 * Seed `calling_scope` from `this_ptr` first so that closures
				 * bound to the enclosing instance retain access to its
				 * private/protected members. `get_closure` may overwrite the
				 * scope when the value is itself a Closure.
				 */
				if (Z_TYPE_P(this_ptr) == IS_OBJECT) {
					fcic->calling_scope = Z_OBJCE_P(this_ptr);
				}

#if PHP_VERSION_ID >= 80000
				if (
					Z_OBJ_HANDLER_P(func, get_closure)
					&& Z_OBJ_HANDLER_P(func, get_closure)(Z_OBJ_P(func), &fcic->calling_scope, &fcic->function_handler, &fcic->object, 1) == SUCCESS
				) {
#else
				if (
					Z_OBJ_HANDLER_P(func, get_closure)
					&& Z_OBJ_HANDLER_P(func, get_closure)(func, &fcic->calling_scope, &fcic->function_handler, &fcic->object) == SUCCESS
				) {
#endif
					fcic->called_scope = fcic->calling_scope;
					break;
				}
			} else if (Z_TYPE_P(func) == IS_STRING) {
				/**
				 * @see https://github.com/zephir-lang/zephir/issues/2321
				 * `[this, 'methodName']` style callback. When `ce` is set,
				 * pin the calling scope to it so the engine permits access
				 * to private/protected methods declared on `ce`.
				 *
				 * If `ce` is NULL we still need to leave `fcic` in a
				 * well-defined state — `fcic` is stack-allocated by the
				 * caller and not zeroed, so skipping the writes here would
				 * leak whatever a prior `zend_is_callable_at_frame()` left
				 * behind (or stack garbage on its failure path) into
				 * `zend_call_function()`. Derive scope from `this_ptr`,
				 * matching the pre-#2321 fallback.
				 */
				if (ce) {
					fcic->calling_scope = ce;

#if PHP_VERSION_ID >= 80000
					fcic->function_handler = cached_handler ? cached_handler : zephir_find_method(&ce->function_table, Z_STR_P(func), lc_name);
#endif
				} else {
					fcic->calling_scope = this_ptr ? Z_OBJCE_P(this_ptr) : NULL;
				}

				fcic->called_scope = fcic->calling_scope;
			}

			break;
	}
}

/* zend_visibility_string() is not exported. */
static const char *zephir_visibility_string(uint32_t fn_flags)
{
	if (fn_flags & ZEND_ACC_PUBLIC) {
		return "public";
	}

	return (fn_flags & ZEND_ACC_PRIVATE) ? "private" : "protected";
}

/* zend_bad_method_call(), exported only from PHP 8.5 on. */
static void zephir_bad_method_call(const zend_function *fbc, const zend_string *method_name, const zend_class_entry *scope)
{
	zend_throw_error(
		NULL,
		"Call to %s method %s::%s() from %s%s",
		zephir_visibility_string(fbc->common.fn_flags),
		ZEND_FN_SCOPE_NAME(fbc),
		ZSTR_VAL(method_name),
		scope ? "scope " : "global scope",
		scope ? ZSTR_VAL(scope->name) : ""
	);
}

/* zend_abstract_method_call(), exported only from PHP 8.5 on. */
static void zephir_abstract_method_call(const zend_function *fbc)
{
	zend_throw_error(
		NULL,
		"Cannot call abstract method %s::%s()",
		ZSTR_VAL(fbc->common.scope->name),
		ZSTR_VAL(fbc->common.function_name)
	);
}

/**
 * Whether a call written as `X::__construct()` names the constructor, with `X`
 * a class or `parent`, `self` or `static`. PHP calls the class's constructor
 * for it without looking the method up (see zephir_call_constructor()); a name
 * held in a variable is looked up like any other method.
 */
static zend_always_inline bool zephir_is_constructor_call(zephir_call_type type, const char *method_name, uint32_t method_len)
{
	return type != zephir_fcall_method
		&& method_len == sizeof("__construct") - 1
		&& zend_binary_strcasecmp(method_name, method_len, "__construct", sizeof("__construct") - 1) == 0;
}

/* From PHP 8.6 on, zend_get_call_trampoline_func() takes the magic method. */
static zend_function *zephir_call_trampoline(zend_class_entry *ce, zend_string *method_name, bool is_static)
{
#if PHP_VERSION_ID >= 80600
	return zend_get_call_trampoline_func(is_static ? ce->__callstatic : ce->__call, method_name);
#else
	return zend_get_call_trampoline_func(ce, method_name, is_static);
#endif
}

/**
 * The method a static call to class `ce` takes for a name the class does not
 * have (`undefined`), or has but does not let the calling code reach:
 * `__call()` on `$this` when that is an instance of `ce`, `__callStatic()`
 * otherwise, or NULL (get_static_method_fallback()). PHP 8.0 sends an
 * unreachable method to `__callStatic()` only.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2734
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
static zend_function *zephir_static_call_fallback(zend_fcall_info_cache *fcic, zend_class_entry *ce, zend_string *method_name, bool undefined)
{
	bool may_use_call = undefined;

#if PHP_VERSION_ID >= 80100
	may_use_call = 1;
#endif

	if (may_use_call && ce->__call) {
		zend_object *object = zend_get_this_object(EG(current_execute_data));

		if (object && instanceof_function(object->ce, ce)) {
			fcic->object       = object;
			fcic->called_scope = object->ce;

			return zephir_call_trampoline(object->ce, method_name, 0);
		}
	}

	if (ce->__callstatic) {
		fcic->object       = NULL;
		fcic->called_scope = ce;

		return zephir_call_trampoline(ce, method_name, 1);
	}

	return NULL;
}

/**
 * zend_check_method_accessible(), exported only from PHP 8.5 on, with
 * zend_check_protected() inlined: it runs on every call to an inherited
 * protected method, so the walk that usually answers it, from the calling
 * class up to the method's root class, comes first.
 */
static zend_always_inline bool zephir_is_method_accessible(const zend_function *fbc, const zend_class_entry *scope)
{
	const zend_class_entry *root;
	const zend_class_entry *ce;

	if ((fbc->common.fn_flags & ZEND_ACC_PUBLIC) || fbc->common.scope == scope) {
		return 1;
	}

	if (fbc->common.fn_flags & ZEND_ACC_PRIVATE) {
		return 0;
	}

	root = zend_get_function_root_class(fbc);

	for (ce = scope; ce; ce = ce->parent) {
		if (ce == root) {
			return 1;
		}
	}

	for (ce = root; ce; ce = ce->parent) {
		if (ce == scope) {
			return 1;
		}
	}

	return 0;
}

/**
 * Checks that `new` may construct the object it has just initialized, as
 * ZEND_NEW does before the arguments are evaluated, and releases the object
 * when it may not, as PHP frees it before any `catch` runs.
 *
 * The engine's get_constructor handler decides, so each PHP version keeps its
 * own rules, messages and destructor behavior, except in the global scope:
 * Zephir code without a class, a function or a closure written in one, runs
 * there, while the handler would walk up to the class of its caller (see
 * zephir_get_calling_scope()).
 *
 * A non-object means object_init_ex() refused the class, such as an abstract
 * class reached through `new static()`, and threw.
 *
 * @see https://github.com/zephir-lang/zephir/issues/882
 * @see https://github.com/zephir-lang/zephir/issues/2802
 */
int zephir_check_constructor_access(zval *object)
{
	zend_object *obj;
	zend_function *constructor;

	if (Z_TYPE_P(object) != IS_OBJECT) {
		return EG(exception) ? FAILURE : SUCCESS;
	}

	obj         = Z_OBJ_P(object);
	constructor = obj->ce->constructor;

	if (constructor
		&& !(constructor->common.fn_flags & ZEND_ACC_PUBLIC)
		&& obj->handlers->get_constructor == zend_std_get_constructor
		&& !zephir_get_calling_scope()
	) {
		zend_throw_error(
			NULL,
			"Call to %s %s::%s() from global scope",
			zephir_visibility_string(constructor->common.fn_flags),
			ZSTR_VAL(constructor->common.scope->name),
			ZSTR_VAL(constructor->common.function_name)
		);
		/* GH-14456: from these versions on, a refused object is freed without its destructor. */
#if PHP_VERSION_ID >= 80309 || (PHP_VERSION_ID >= 80221 && PHP_VERSION_ID < 80300)
		zend_object_store_ctor_failed(obj);
#endif
	} else {
		obj->handlers->get_constructor(obj);
	}

	if (!EG(exception)) {
		return SUCCESS;
	}

	zval_ptr_dtor(object);
	ZVAL_NULL(object);

	return FAILURE;
}

/* zend_get_parent_private_method(), static in the engine. */
static zend_function *zephir_get_parent_private_method(const zend_class_entry *scope, const zend_class_entry *ce, zend_string *method_name, zend_string *lc_name)
{
	const zend_class_entry *parent = ce->parent;
	zend_function *fbc;

	if (!scope || scope == ce) {
		return NULL;
	}

	while (parent && parent != scope) {
		parent = parent->parent;
	}

	if (!parent) {
		return NULL;
	}

	fbc = zephir_find_method(&scope->function_table, method_name, lc_name);
	if (fbc && (fbc->common.fn_flags & ZEND_ACC_PRIVATE) && fbc->common.scope == scope) {
		return fbc;
	}

	return NULL;
}

/**
 * The method PHP runs for a call, once the class the calling code belongs to
 * is known, or NULL with PHP's Error thrown.
 *
 * Mirrors the access checks of zend_std_get_method() for `obj->m()` and of
 * zend_std_get_static_method() for every static form: a private method of
 * the calling class wins over a same-named one of a subclass (instance calls
 * only), an inaccessible method goes to `__call()` or `__callStatic()`, and
 * anything else is an Error.
 *
 * `fcic` arrives filled by populate_fcic(), whose `calling_scope` is the
 * class the method was looked up in. A static call that falls back to
 * `__call()` runs it on `$this`, as the engine does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2734
 */
static zend_function *zephir_resolve_visible_method(zend_fcall_info_cache *fcic, zephir_call_type type, zend_string *method_name, zend_string *lc_name)
{
	zend_function *fbc = fcic->function_handler;
	zend_class_entry *scope;
	zend_class_entry *ce;

	if (EXPECTED(!(fbc->common.fn_flags & (ZEND_ACC_CHANGED | ZEND_ACC_PRIVATE | ZEND_ACC_PROTECTED)))) {
		return fbc;
	}

	scope = zephir_get_calling_scope();
	if (fbc->common.scope == scope) {
		return fbc;
	}

	if (type == zephir_fcall_method && fcic->object) {
		ce = fcic->object->ce;

		if (fbc->common.fn_flags & ZEND_ACC_CHANGED) {
			zend_function *updated = zephir_get_parent_private_method(scope, ce, method_name, lc_name);

			if (updated) {
				return updated;
			}

			if (fbc->common.fn_flags & ZEND_ACC_PUBLIC) {
				return fbc;
			}
		}

		if (zephir_is_method_accessible(fbc, scope)) {
			return fbc;
		}

		if (ce->__call) {
			return zephir_call_trampoline(ce, method_name, 0);
		}

		zephir_bad_method_call(fbc, method_name, scope);
		return NULL;
	}

	if (zephir_is_method_accessible(fbc, scope)) {
		return fbc;
	}

	if (fcic->calling_scope) {
		zend_function *fallback = zephir_static_call_fallback(fcic, fcic->calling_scope, method_name, 0);

		if (fallback) {
			return fallback;
		}
	}

	zephir_bad_method_call(fbc, method_name, scope);
	return NULL;
}

/**
 * Throws PHP's Error and returns FAILURE when the object's __clone() is not
 * accessible from the calling class, as the `clone` operator checks it.
 *
 * PHP 8.5 words it as the method call it became; earlier versions leave
 * out "method".
 *
 * @see https://github.com/zephir-lang/zephir/issues/2734
 */
int zephir_check_clone_access(const zval *object)
{
	zend_function *clone = Z_OBJCE_P(object)->clone;
	zend_class_entry *scope;

	if (!clone || (clone->common.fn_flags & ZEND_ACC_PUBLIC)) {
		return SUCCESS;
	}

	scope = zephir_get_calling_scope();
	if (zephir_is_method_accessible(clone, scope)) {
		return SUCCESS;
	}

#if PHP_VERSION_ID >= 80500
	zephir_bad_method_call(clone, clone->common.function_name, scope);
#else
	zend_throw_error(
		NULL,
		"Call to %s %s::__clone() from %s%s",
		zephir_visibility_string(clone->common.fn_flags),
		ZSTR_VAL(clone->common.scope->name),
		scope ? "scope " : "global scope",
		scope ? ZSTR_VAL(scope->name) : ""
	);
#endif

	return FAILURE;
}

/**
 * The argument vector of a call that is only resolved, not made: every call
 * path passes its arguments through to zephir_invoke() untouched, which stops
 * there once the call is known to be possible. See zephir_resolve_class_method().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
static zval *zephir_resolve_only_vector[1] = {NULL};
#define ZEPHIR_RESOLVE_ONLY zephir_resolve_only_vector

#if !ZEND_DEBUG
/**
 * Whether zephir_call_internal() may stand in for zend_call_function(), set
 * once at MINIT by zephir_fcall_module_init().
 */
static bool zephir_direct_internal_calls = 0;
#endif

/**
 * Decides once, at MINIT, whether a resolved internal function may be called
 * by zephir_call_internal() instead of zend_call_function().
 *
 * zephir_call_internal() repeats what zend_call_function() does once the
 * function returns, and patch releases changed that: PHP 8.2.35, 8.3.36,
 * 8.4.27, 8.5.12 and 8.6.0 delay an out-of-memory error raised where bailing
 * out is unsafe, and raise it after the call. An extension built against
 * headers that say otherwise than the running engine, another patch release
 * of the same PHP, leaves every call to zend_call_function(), which belongs
 * to the engine it runs in. Debug builds always do, for the checks
 * zend_call_function() makes there.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
void zephir_fcall_module_init(void)
{
#if !ZEND_DEBUG
	zval *version = zend_get_constant_str(ZEND_STRL("PHP_VERSION_ID"));
	zend_long id  = version && Z_TYPE_P(version) == IS_LONG ? Z_LVAL_P(version) : 0;
	bool delays_oom = (id >= 80235 && id < 80300)
		|| (id >= 80336 && id < 80400)
		|| (id >= 80427 && id < 80500)
		|| id >= 80512;

# ifdef ZEND_HAS_OOM
	zephir_direct_internal_calls = delays_oom;
# else
	zephir_direct_internal_calls = !delays_oom;
# endif
#endif

	/* The method names of the call sites, and the start the kernel's caches belong to (#2793). */
	zend_hash_init(&zephir_method_names_table, 64, NULL, NULL, 1);
	zephir_module_generation++;
#ifdef ZTS
	zephir_method_names_mutex = tsrm_mutex_alloc();
#endif
}

/**
 * Frees what zephir_fcall_module_init() allocated for threads to share. The
 * method names stay: a call site's record may point at them after a reload
 * of the module (#2793).
 */
void zephir_fcall_module_shutdown(void)
{
#ifdef ZTS
	if (zephir_method_names_mutex) {
		tsrm_mutex_free(zephir_method_names_mutex);
		zephir_method_names_mutex = NULL;
	}
#endif
}

#if !ZEND_DEBUG
/**
 * Whether zephir_call_internal() can make a resolved call: an internal
 * function, Zephir's own methods included, given positional arguments only,
 * each passed by value, and none of what only zend_call_function() handles.
 * A closure, a trampoline (Closure::__invoke() is one too), a deprecated
 * function, a pending exception or out-of-memory error, PHP 8.6's stack limit
 * and PHP 8.0's fake frame for a call from user code all keep it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
static zend_always_inline bool zephir_can_call_internal(const zend_function *fn, uint32_t param_count, zval **params)
{
	uint32_t i;

	if (
		!zephir_direct_internal_calls
		|| fn->type != ZEND_INTERNAL_FUNCTION
		|| (fn->common.fn_flags & (ZEND_ACC_CALL_VIA_TRAMPOLINE | ZEND_ACC_CLOSURE | ZEND_ACC_DEPRECATED))
		|| !EG(active)
		|| EG(exception)
		|| !zephir_has_stack_for_direct_call()
	) {
		return 0;
	}

# ifdef ZEND_HAS_OOM
	if (ZEND_HAS_OOM()) {
		return 0;
	}
# endif

# if PHP_VERSION_ID < 80100
	if (
		!EG(current_execute_data)
		|| !EG(current_execute_data)->func
		|| ZEND_USER_CODE(EG(current_execute_data)->func->common.type)
	) {
		return 0;
	}
# endif

	for (i = 0; i < param_count; ++i) {
		if (Z_ISUNDEF_P(params[i]) || ARG_SHOULD_BE_SENT_BY_REF(fn, i + 1)) {
			return 0;
		}
	}

	return 1;
}

# ifdef ZEND_HAS_OOM
/**
 * Raises the out-of-memory error PHP left pending, as zend_call_function()
 * does with zend_handle_delayed_oom(). That function is exported only by the
 * patch releases that added it, so naming it here would keep the extension
 * from loading on an earlier one. zend_call_function() raises a pending error
 * before it looks at what it is asked to call, and returns.
 */
static void zephir_raise_delayed_oom(void)
{
	zend_fcall_info fci;
	zval unused;

	memset(&fci, 0, sizeof(fci));
	fci.size   = sizeof(fci);
	fci.retval = &unused;
	ZVAL_UNDEF(&fci.function_name);

	zend_call_function(&fci, NULL);
}
# endif

/**
 * What zend_call_function() does once an internal function returns and the
 * engine has asked to be interrupted: the time limit, an out-of-memory error
 * PHP delayed, or the interrupt hook (pcntl's signals, for one). Zephir code
 * never checks the flag itself, so a loop of calls stops at the time limit
 * here.
 *
 * The flag is read, then cleared, as the VM's own check after a call does: the
 * effect of zend_call_function()'s exchange, without a locked instruction on
 * every call.
 */
static zend_always_inline void zephir_check_interrupt(zval *retval)
{
# ifndef ZEND_HAS_OOM
	(void) retval; /* only a delayed out-of-memory error releases it */
# endif

# if PHP_VERSION_ID >= 80200
	if (UNEXPECTED(zend_atomic_bool_load_ex(&EG(vm_interrupt)))) {
		zend_atomic_bool_store_ex(&EG(vm_interrupt), false);

		if (zend_atomic_bool_load_ex(&EG(timed_out))) {
			zend_timeout();
#  ifdef ZEND_HAS_OOM
		} else if (ZEND_HAS_OOM()) {
			zephir_raise_delayed_oom();
			zval_ptr_dtor(retval);
			ZVAL_UNDEF(retval);
#  endif
		} else if (zend_interrupt_function) {
			zend_interrupt_function(EG(current_execute_data));
		}
	}
# else
	if (UNEXPECTED(EG(vm_interrupt))) {
		EG(vm_interrupt) = 0;

		if (EG(timed_out)) {
			zend_timeout();
		} else if (zend_interrupt_function) {
			zend_interrupt_function(EG(current_execute_data));
		}
	}
# endif
}

/**
 * Calls the internal function of a resolved call the way zend_call_function()
 * calls one, as ZEND_DO_ICALL does from PHP code: a real frame, which
 * backtraces, coercive typing and func_get_args() read, the hooks profilers
 * and debuggers install, and an exception passed on to user code. The
 * arguments go into the frame straight from the Zephir argument vector.
 * zephir_can_call_internal() has ruled out everything else.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2792
 */
static void zephir_call_internal(zend_fcall_info_cache *fcic, zval *retval, uint32_t param_count, zval **params)
{
	zend_function *fn      = fcic->function_handler;
	zend_object *object    = (fn->common.fn_flags & ZEND_ACC_STATIC) ? NULL : fcic->object;
	const zend_class_entry *orig_fake_scope;
	zend_execute_data *call;
	uint32_t i;

	if (object) {
# if PHP_VERSION_ID >= 80600
		/* PHP 8.6 keeps the object alive until the call is over. */
		GC_ADDREF(object);
# endif
		call = zend_vm_stack_push_call_frame(ZEND_CALL_TOP_FUNCTION | ZEND_CALL_DYNAMIC | ZEND_CALL_HAS_THIS, fn, param_count, object);
	} else {
		call = zend_vm_stack_push_call_frame(ZEND_CALL_TOP_FUNCTION | ZEND_CALL_DYNAMIC, fn, param_count, fcic->called_scope);
	}

	for (i = 0; i < param_count; ++i) {
		zval *arg = params[i];

		ZVAL_DEREF(arg);
		ZVAL_COPY(ZEND_CALL_ARG(call, i + 1), arg);
	}

	orig_fake_scope = EG(fake_scope);
	EG(fake_scope)  = NULL;

	ZVAL_NULL(retval);
	call->prev_execute_data  = EG(current_execute_data);
	EG(current_execute_data) = call;

# if PHP_VERSION_ID >= 80200
	ZEND_OBSERVER_FCALL_BEGIN(call);
# endif
	if (EXPECTED(zend_execute_internal == NULL)) {
		fn->internal_function.handler(call, retval);
	} else {
		zend_execute_internal(call, retval);
	}
# if PHP_VERSION_ID >= 80200
	ZEND_OBSERVER_FCALL_END(call, retval);
# endif

	EG(current_execute_data) = call->prev_execute_data;
	zend_vm_stack_free_args(call);

	if (UNEXPECTED(ZEND_CALL_INFO(call) & ZEND_CALL_HAS_EXTRA_NAMED_PARAMS)) {
		zend_array_release(call->extra_named_params);
	}

	if (EG(exception)) {
		zval_ptr_dtor(retval);
		ZVAL_UNDEF(retval);
	}

	zephir_check_interrupt(retval);

# if PHP_VERSION_ID >= 80200
	if (UNEXPECTED(ZEND_CALL_INFO(call) & ZEND_CALL_RELEASE_THIS)) {
		OBJ_RELEASE(Z_OBJ(call->This));
	}
# endif

	EG(fake_scope) = (zend_class_entry *) orig_fake_scope;

# if PHP_VERSION_ID >= 80600
	if (object) {
		OBJ_RELEASE(object);
	}
# endif

	zend_vm_stack_free_call_frame(call);

	if (UNEXPECTED(EG(exception))) {
		if (UNEXPECTED(!EG(current_execute_data))) {
			zend_throw_exception_internal(NULL);
		} else if (EG(current_execute_data)->func && ZEND_USER_CODE(EG(current_execute_data)->func->common.type)) {
			zend_rethrow_exception(EG(current_execute_data));
		}
	}
}
#endif

/**
 * The position of the parameter `name` names, as zend_get_arg_offset_by_name()
 * (static in the engine) finds it: num_args for a name a variadic function,
 * the `__call()` trampoline included, collects, (uint32_t) -1 for none.
 */
static uint32_t zephir_arg_offset_by_name(const zend_function *fbc, const zend_string *name)
{
	uint32_t i;
	uint32_t num_args = fbc->common.num_args;

#if PHP_VERSION_ID < 80600
	/* Internal arg_info names are C strings before PHP 8.6 unified them. */
	if (fbc->type == ZEND_INTERNAL_FUNCTION && !(fbc->common.fn_flags & ZEND_ACC_USER_ARG_INFO)) {
		for (i = 0; i < num_args; i++) {
			const char *arg_name = fbc->internal_function.arg_info[i].name;
			size_t length        = strlen(arg_name);
			if (length == ZSTR_LEN(name) && !memcmp(arg_name, ZSTR_VAL(name), length)) {
				return i;
			}
		}
	} else
#endif
	{
		for (i = 0; i < num_args; i++) {
			if (zend_string_equals(name, fbc->common.arg_info[i].name)) {
				return i;
			}
		}
	}

	return (fbc->common.fn_flags & ZEND_ACC_VARIADIC) ? num_args : (uint32_t) -1;
}

/**
 * Binds the names of `names`, after `positional` arguments passed by
 * position, to the parameters of `fbc`, throwing PHP's Error for one that
 * zend_handle_named_arg() refuses: a name with no parameter, or a parameter
 * an argument already filled. The values are not read.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2847
 */
static int zephir_bind_named_params(const zend_function *fbc, uint32_t positional, HashTable *names)
{
	zend_string *name;
	uint32_t offset;

	ZEND_HASH_FOREACH_STR_KEY(names, name) {
		if (!name) {
			continue;
		}

		offset = zephir_arg_offset_by_name(fbc, name);
		if (offset == (uint32_t) -1) {
			zend_throw_error(NULL, "Unknown named parameter $%s", ZSTR_VAL(name));
			return FAILURE;
		}

		if (offset < fbc->common.num_args && offset < positional) {
			zend_throw_error(NULL, "Named parameter $%s overwrites previous argument", ZSTR_VAL(name));
			return FAILURE;
		}
	} ZEND_HASH_FOREACH_END();

	return SUCCESS;
}

/**
 * Copies the arguments into the array zend_call_function() reads, and makes
 * the call. An internal function, unless the call needs what only
 * zend_call_function() handles, is called by zephir_call_internal() (#2792).
 *
 * Given ZEPHIR_RESOLVE_ONLY instead of arguments, it releases what resolving
 * the call allocated, a trampoline or the `__invoke()` copy of a Closure, and
 * reports that the call could be made, as PHP's INIT opcodes leave it. With
 * named parameters, it reports whether they bind after `param_count`
 * arguments passed by position, which is then a count only, as PHP binds a
 * named argument when it is sent (#2847).
 */
static int zephir_invoke(zend_fcall_info *fci, zend_fcall_info_cache *fcic, uint32_t param_count, zval **params)
{
	int status;
	uint32_t i;

	/* For zephir_finish_call() only. */
	param_count &= ~ZEPHIR_KEEP_REFERENCE;

	/**
	 * zend_call_function() leaves this check to zend_is_callable(), which a
	 * resolved handler skips, and would run a non-static method without an
	 * object. PHP throws instead, e.g. for `self::m()` in a static method.
	 *
	 * @see https://github.com/zephir-lang/zephir/issues/2825
	 */
	if (
		fcic->function_handler
		&& !fcic->object
		&& fcic->function_handler->common.scope
		&& !(fcic->function_handler->common.fn_flags & (ZEND_ACC_STATIC | ZEND_ACC_CLOSURE))
	) {
		zend_throw_error(
			NULL,
			"Non-static method %s::%s() cannot be called statically",
			ZSTR_VAL(fcic->function_handler->common.scope->name),
			ZSTR_VAL(fcic->function_handler->common.function_name)
		);

		return FAILURE;
	}

	if (params == ZEPHIR_RESOLVE_ONLY) {
		status = SUCCESS;
		if (fci->named_params && fcic->function_handler) {
			status = zephir_bind_named_params(fcic->function_handler, param_count, fci->named_params);
		}

		zend_release_fcall_info_cache(fcic);

		return status;
	}

#if !ZEND_DEBUG
	if (
		fcic->function_handler
		&& !fci->named_params
		&& zephir_can_call_internal(fcic->function_handler, param_count, params)
	) {
		zephir_call_internal(fcic, fci->retval, param_count, params);

		return SUCCESS;
	}
#endif

#ifdef _MSC_VER
	zval *p = emalloc(sizeof(zval) * (param_count + 1));
#else
	zval p[param_count];
#endif

	for (i = 0; i < param_count; ++i) {
		zval *arg = params[i];

		/**
		 * zend_call_function() reads through a reference the callee does not
		 * take, but hands it to `__call()`, where PHP passes the value.
		 *
		 * @see https://github.com/zephir-lang/zephir/issues/609
		 */
		if (
			Z_ISREF_P(arg)
			&& fcic->function_handler
			&& (fcic->function_handler->common.fn_flags & ZEND_ACC_CALL_VIA_TRAMPOLINE)
			&& !ARG_SHOULD_BE_SENT_BY_REF(fcic->function_handler, i + 1)
		) {
			arg = Z_REFVAL_P(arg);
		}

		ZVAL_COPY_VALUE(&p[i], arg);
	}

	fci->param_count = param_count;
	fci->params      = p;
#if PHP_VERSION_ID >= 80600
	/* Every argument is copied; a set bit would move it out of `p` unreferenced. */
	fci->consumed_args = 0;
#endif

	status = zend_call_function(fci, fcic);

#ifdef _MSC_VER
	efree(p);
#endif

	return status;
}

/**
 * Leaves the return value of a call the way every Zephir call leaves it:
 * NULL after a failure or an exception.
 *
 * An array stays shared with whatever the callee returned, as a PHP call
 * result does: every write separates it first (#2890). A function returning a
 * reference gives its value, as it does to a PHP call that takes no reference
 * of the result, unless `param_count` has ZEPHIR_KEEP_REFERENCE (#609).
 */
static void zephir_finish_call(zval *retval_ptr, zval *local_retval_ptr, int status, uint32_t param_count)
{
	if (!retval_ptr) {
		zval_ptr_dtor(local_retval_ptr);
	} else if (FAILURE == status || EG(exception)) {
		ZVAL_NULL(retval_ptr);
	} else if (UNEXPECTED(Z_ISREF_P(retval_ptr)) && !(param_count & ZEPHIR_KEEP_REFERENCE)) {
		zend_unwrap_reference(retval_ptr);
	}
}

/**
 * Calls a function/method in the PHP userland
 *
 * `site`, when given, is the inline cache of the call site, filled once the
 * method is resolved (#2790).
 *
 * `lc_name`, when given, is the method name lower-cased: the method tables
 * are searched with it directly, and the call needs no key into the call
 * cache, whose lookup would cost what the method table's does (#2793).
 */
static int zephir_call_user_function(
    zval *object_pp,
    zend_class_entry *obj_ce,
    zephir_call_type type,
	zval *function_name,
	zend_string *lc_name,
	zval *retval_ptr,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	zephir_method_cache *site,
	uint32_t param_count,
	zval *params[],
	HashTable *named_params
) {
	zval local_retval_ptr;
	int status;
	zend_fcall_info fci;
	zend_fcall_info_cache fcic;
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	char fcall_key[sizeof(zend_string) + 256];
	int key_ok = FAILURE;
	zephir_fcall_cache_entry *temp_cache_entry = NULL;
	zephir_fcall_cache_entry *cache_entry_temp;
	zend_function *raw_handler;
	bool raw_is_trampoline;
	zval callable;
	zend_class_entry* called_scope = zephir_get_called_scope(EG(current_execute_data));

	assert(obj_ce || !object_pp);
	ZVAL_UNDEF(&callable);
	ZVAL_UNDEF(&local_retval_ptr);

	/**
	 * The call cache lives from RINIT to RSHUTDOWN: a call made after
	 * RSHUTDOWN, such as by a session save handler that another extension's
	 * RSHUTDOWN runs, resolves without it (#2793).
	 */
	if (!lc_name && (!cache_entry || !*cache_entry) && zephir_globals_ptr->cache_enabled && zephir_globals_ptr->fcache) {
		int reload_cache = 1;
		if (cache_slot > 0 && zephir_globals_ptr->scache[cache_slot]) {
			reload_cache = 0;
			temp_cache_entry = zephir_globals_ptr->scache[cache_slot];
			if (cache_entry) {
				*cache_entry = temp_cache_entry;
			} else if (type == zephir_fcall_function) {
				/* The slot holds the function its name resolves to (#2793). */
				cache_entry = &temp_cache_entry;
			}
		}

		if (reload_cache) {
			key_ok = zephir_make_fcall_key((zend_string*)fcall_key, type, (object_pp && type == zephir_fcall_method ? Z_OBJCE_P(object_pp) : obj_ce), function_name, called_scope);
			if (SUCCESS == key_ok) {
				zend_string* zs = (zend_string*)fcall_key;

				GC_SET_REFCOUNT(zs, 1);
				GC_TYPE_INFO(zs) = IS_STRING;

				temp_cache_entry = zend_hash_find_ptr(zephir_globals_ptr->fcache, zs);
				if (temp_cache_entry) {
					/**
					 * A function found here is the one the caller's cache
					 * and the function's slot are for: keep it there, so the
					 * next call makes no key (#2793). A method keeps the old
					 * rules: a handler kept without its class is #2790's bug.
					 */
					if (type == zephir_fcall_function) {
						if (cache_entry) {
							*cache_entry = temp_cache_entry;
						}

						if (cache_slot > 0) {
							zephir_globals_ptr->scache[cache_slot] = temp_cache_entry;
						}
					}

					cache_entry = &temp_cache_entry;
				}
			}
		}
	}

	fci.size        = sizeof(fci);
	fci.object      = object_pp ? Z_OBJ_P(object_pp) : NULL;
	ZVAL_COPY_VALUE(&fci.function_name, function_name);
	fci.retval      = retval_ptr ? retval_ptr : &local_retval_ptr;
	fci.param_count = param_count;
	fci.named_params = named_params;

	if (cache_entry && *cache_entry) {
		/* We have a cache record: reuse the resolved handler and skip the
		 * redundant method-table lookup while still setting up the scopes. */
		populate_fcic(&fcic, type, obj_ce, object_pp, function_name, lc_name, called_scope, *cache_entry);
		if (!fcic.function_handler) {
			fcic.function_handler = *cache_entry;
		}

		ZVAL_UNDEF(&fci.function_name);
	} else if (lc_name || (cache_entry && !*cache_entry) || zephir_globals_ptr->cache_enabled) {
		/* The caller is interested in caching OR we have the call cache enabled */
		char *is_callable_error = NULL;
		bool resolved = 0;

		/**
		 * Only zend_is_callable_at_frame() and zend_call_function() read the
		 * callable, so it is built for them alone: a call with a class looks
		 * its method up below (#2793).
		 */
		if (!obj_ce) {
			zephir_build_callable(&callable, type, obj_ce, object_pp, function_name);
#if PHP_VERSION_ID >= 80200
			resolved = zend_is_callable_at_frame(&callable, fci.object, EG(current_execute_data), IS_CALLABLE_SUPPRESS_DEPRECATIONS, &fcic, &is_callable_error);
#else
			resolved = zend_is_callable_at_frame(&callable, fci.object, EG(current_execute_data), 0, &fcic, &is_callable_error);
#endif
		}

		if (!resolved) {
			if (is_callable_error) {
				/* zend_is_callable_ex() fills this in to explain the failure to
				 * whoever throws; PHP itself raises no diagnostic before the
				 * error, so neither do we. The caller turns this FAILURE into
				 * the same Error PHP would throw (#2712). */
				efree(is_callable_error);

				/* resolve_callable() built this; the tail that releases it is
				 * below this early return. */
				if (Z_TYPE(callable) != IS_UNDEF) {
					zval_ptr_dtor(&callable);
				}

				return FAILURE;
			}

			populate_fcic(&fcic, type, obj_ce, object_pp, function_name, lc_name, called_scope, NULL);

			/**
			 * A method the class does not have goes to the magic method PHP
			 * picks for it: `__call()` for `obj->m()`, the one
			 * zephir_static_call_fallback() picks for every static form.
			 * Without one, PHP reports "Call to undefined method C::m()".
			 * Left to zend_call_function(), a class with the other magic
			 * method only got "Invalid callback ..." instead, once the
			 * arguments had run.
			 *
			 * populate_fcic() has just looked the method up in the scope PHP
			 * would name; every other failure, visibility included, is settled
			 * below.
			 *
			 * @see https://github.com/zephir-lang/zephir/issues/2712
			 * @see https://github.com/zephir-lang/zephir/issues/2788
			 */
			if (
				!fcic.function_handler
				&& type != zephir_fcall_function
				&& Z_TYPE_P(function_name) == IS_STRING
				&& fcic.calling_scope
			) {
				if (type == zephir_fcall_method) {
					if (fcic.calling_scope->__call) {
						fcic.function_handler = zephir_call_trampoline(fcic.calling_scope, Z_STR_P(function_name), 0);
					}
				} else {
					fcic.function_handler = zephir_static_call_fallback(&fcic, fcic.calling_scope, Z_STR_P(function_name), 1);
				}

				if (!fcic.function_handler) {
					zend_throw_error(
						NULL,
						"Call to undefined method %s::%s()",
						ZSTR_VAL(fcic.calling_scope->name),
						Z_STRVAL_P(function_name)
					);

					if (Z_TYPE(callable) != IS_UNDEF) {
						zval_ptr_dtor(&callable);
					}

					return FAILURE;
				}
			}
		}
	}

	/**
	 * PHP checks visibility on every call, against the class the calling code
	 * belongs to. No cache key holds that class, so a handler that came from a
	 * cache is checked as well. Only the handler found in the class is ever
	 * cached, never the one this check settles on, and never a trampoline,
	 * which the engine frees once it has run (#2734).
	 */
	raw_handler = fcic.function_handler;
	raw_is_trampoline = raw_handler && (raw_handler->common.fn_flags & ZEND_ACC_CALL_VIA_TRAMPOLINE);

	if (raw_handler && type != zephir_fcall_function && Z_TYPE_P(function_name) == IS_STRING) {
		zend_function *resolved = zephir_resolve_visible_method(&fcic, type, Z_STR_P(function_name), lc_name);

		/**
		 * PHP refuses an abstract method once visibility is settled, before it
		 * checks whether the method is static, and before the handler, an empty
		 * body or none at all for an interface, could run (#2789). A constructor
		 * named literally never gets here: zephir_call_constructor() takes it.
		 */
		if (resolved && UNEXPECTED(resolved->common.fn_flags & ZEND_ACC_ABSTRACT)) {
			zephir_abstract_method_call(resolved);
			resolved = NULL;
		}

		if (UNEXPECTED(!resolved)) {
			if (Z_TYPE(callable) != IS_UNDEF) {
				zval_ptr_dtor(&callable);
			}

			if (retval_ptr) {
				ZVAL_NULL(retval_ptr);
			}

			return FAILURE;
		}

		fcic.function_handler = resolved;
	}

	/**
	 * The method found in the class, settled for the calling class, is all a
	 * call site's cache keeps. A trampoline is never kept: the engine frees
	 * it once it has run, and which one a call gets depends on more than the
	 * two classes (#2790).
	 */
	if (
		site
		&& obj_ce
		&& raw_handler
		&& !raw_is_trampoline
		&& !(fcic.function_handler->common.fn_flags & ZEND_ACC_CALL_VIA_TRAMPOLINE)
	) {
		site->ce      = obj_ce;
		site->scope   = zephir_get_calling_scope();
		site->func    = fcic.function_handler;
		site->request = zephir_globals_ptr->request_number;
	}

	if (!fcic.function_handler) {
		if (Z_TYPE(callable) == IS_UNDEF) {
			zephir_build_callable(&callable, type, obj_ce, object_pp, function_name);
		}

		ZVAL_COPY_VALUE(&fci.function_name, &callable);
	}

	status = zephir_invoke(&fci, &fcic, param_count, params);

	if (Z_TYPE(callable) != IS_UNDEF) {
		zval_ptr_dtor(&callable);
	}

	/**
	 * Skip caching IF:
	 * call failed OR there was an exception (to be safe) OR cache key is not defined OR
	 * fcall cache was de-initialized OR we have a slot cache
	 */
	int initialized = 1;

	if (raw_handler) {
		cache_entry_temp = raw_is_trampoline ? NULL : raw_handler;
	} else {
		/* Resolved by zend_call_function(), which drops a trampoline. */
		cache_entry_temp = fcic.function_handler;
	}

	if (EXPECTED(status != FAILURE) && !EG(exception) && SUCCESS == key_ok && initialized && !temp_cache_entry && cache_entry_temp) {
		if (cache_entry) {
			*cache_entry = cache_entry_temp;
			if (cache_slot > 0) {
				zephir_globals_ptr->scache[cache_slot] = *cache_entry;
			}
		} else if (type == zephir_fcall_function && cache_slot > 0) {
			/* A call site with no cache of its own still fills the function's slot (#2793). */
			zephir_globals_ptr->scache[cache_slot] = cache_entry_temp;
		}

		if (zephir_globals_ptr->cache_enabled && zephir_globals_ptr->fcache) {
			zend_string *zs = (zend_string*)fcall_key;
			zend_hash_str_add_ptr(zephir_globals_ptr->fcache, ZSTR_VAL(zs), ZSTR_LEN(zs), cache_entry_temp);
		}
	}

	zephir_finish_call(retval_ptr, &local_retval_ptr, status, param_count);

	return status;
}

/**
 * The call a call site makes when its cache holds the method: the object and
 * scopes populate_fcic() gives the same call, with no name to copy, no key to
 * build, no lookup and no visibility check (#2790). Named arguments bind to
 * the cached method, which is the method the object has for the calling class
 * (#2793).
 */
static int zephir_call_cached_method(
	zval *retval_ptr,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	zend_function *func,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	zval local_retval_ptr;
	zend_fcall_info fci;
	zend_fcall_info_cache fcic;
	int status;

	ZVAL_UNDEF(&local_retval_ptr);

	fcic.function_handler = func;
	fcic.object           = object ? Z_OBJ_P(object) : NULL;

	switch (type) {
		case zephir_fcall_parent:
			fcic.calling_scope = ce->parent;
			fcic.called_scope  = zephir_get_called_scope(EG(current_execute_data));
			break;

		case zephir_fcall_self:
		case zephir_fcall_static:
			fcic.calling_scope = ce;
			fcic.called_scope  = zephir_get_called_scope(EG(current_execute_data));
			break;

		default:
			fcic.calling_scope = ce;
			fcic.called_scope  = ce;
			break;
	}

	fci.size         = sizeof(fci);
	fci.object       = fcic.object;
	fci.retval       = retval_ptr ? retval_ptr : &local_retval_ptr;
	fci.named_params = named_params;
	ZVAL_UNDEF(&fci.function_name);

	status = zephir_invoke(&fci, &fcic, param_count, params);
	zephir_finish_call(retval_ptr, &local_retval_ptr, status, param_count);

	return status;
}

/**
 * The call of a function its call site's cache or slot holds: no scope and no
 * object, as populate_fcic() and zend_is_callable_at_frame() give a function,
 * and no name to make (#2793).
 */
static int zephir_call_cached_function(
	zval *retval_ptr,
	zend_function *func,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	zval local_retval_ptr;
	zend_fcall_info fci;
	zend_fcall_info_cache fcic;
	int status;

	ZVAL_UNDEF(&local_retval_ptr);

	fcic.function_handler = func;
	fcic.object           = NULL;
	fcic.calling_scope    = NULL;
	fcic.called_scope     = NULL;

	fci.size         = sizeof(fci);
	fci.object       = NULL;
	fci.retval       = retval_ptr ? retval_ptr : &local_retval_ptr;
	fci.named_params = named_params;
	ZVAL_UNDEF(&fci.function_name);

	status = zephir_invoke(&fci, &fcic, param_count, params);
	zephir_finish_call(retval_ptr, &local_retval_ptr, status, param_count);

	return status;
}

/**
 * Whether `obj->m()` asks the object's get_method handler, as
 * ZEND_INIT_METHOD_CALL does for every call, rather than Zephir's own lookup
 * in the method table.
 *
 * Only a class that replaces the standard handler can answer otherwise:
 * Closure provides `__invoke()`, the SPL iterators forward a method they lack
 * to their inner iterator, PDO adds its driver's methods, XMLReader runs
 * `open()` and `XML()` on the instance, and the SPL file classes refuse an
 * object whose parent constructor never ran.
 *
 * `new` calls the constructor as a method, and ZEND_NEW never asks the
 * handler, so `__construct` is left out.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
static zend_always_inline bool zephir_asks_get_method(zephir_call_type type, const zval *object, const char *method_name, uint32_t method_len)
{
	return type == zephir_fcall_method
		&& object
		&& !zephir_has_std_get_method(object)
		&& !(method_len == sizeof("__construct") - 1
			&& zend_binary_strcasecmp(method_name, method_len, "__construct", sizeof("__construct") - 1) == 0);
}

/**
 * The method the object's get_method handler gives for `name`, which may
 * replace `*object` with the object the handler forwards the call to.
 *
 * The handlers judge visibility through zend_std_get_method(), from
 * zend_get_executed_scope(), which walks past the frame of a function body to
 * the class of its caller, where PHP runs a function in no class (see
 * zephir_get_calling_scope()). Such a call to a method the running code
 * cannot reach is settled here as the standard handler settles it for that
 * code: `__call()` when the class has one, PHP's Error otherwise.
 */
static zend_function *zephir_get_handler_method(zend_object **object, zend_string *name, zend_string *lc_name)
{
	zend_class_entry *scope = zephir_get_calling_scope();
	zval key;

	if (scope != zend_get_executed_scope()) {
		zend_function *fbc = zephir_find_method(&(*object)->ce->function_table, name, lc_name);

		if (fbc && !zephir_is_method_accessible(fbc, scope)) {
			if ((*object)->ce->__call) {
				return zephir_call_trampoline((*object)->ce, name, 0);
			}

			zephir_bad_method_call(fbc, name, scope);

			return NULL;
		}
	}

	/* ZEND_INIT_METHOD_CALL passes the lower-cased name as the key too. */
	if (lc_name) {
		ZVAL_STR(&key, lc_name);
	}

	return (*object)->handlers->get_method(object, name, lc_name ? &key : NULL);
}

/**
 * Whether PHP keeps the handler's answer for the call site, which it then
 * calls on an object of the same class without asking the handler again
 * (ZEND_INIT_METHOD_CALL's run-time cache): a method of the object's class,
 * for a call the handler did not forward. A trampoline frees itself once it
 * has run, which Closure::__invoke() also does, a PDO driver method belongs
 * to its connection (ZEND_ACC_NEVER_CACHE from PHP 8.6 on), and a forwarded
 * method to another object. The method may have another name than the call,
 * such as the `_bad_state_ex()` the SPL file classes answer with before
 * PHP 8.2.
 */
static bool zephir_handler_method_is_cacheable(const zend_function *fbc, const zend_object *original, const zend_object *target)
{
	return target == original
		&& !(fbc->common.fn_flags & ZEND_ACC_CALL_VIA_TRAMPOLINE)
		&& fbc->common.function_name
		&& fbc == zend_hash_find_ptr_lc(&original->ce->function_table, fbc->common.function_name);
}

/**
 * `obj->m()` on an object whose class has its own get_method handler, made
 * the way ZEND_INIT_METHOD_CALL makes it, and kept in the call site's cache
 * when PHP keeps it (see zephir_handler_method_is_cacheable()). The handler's
 * answer is not read after the call, which may have freed it.
 *
 * A method the handler does not provide is undefined in the class of the
 * object the call was made on from PHP 8.4, in the class of the object the
 * handler forwarded it to before (GH-16574).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2786
 */
static int zephir_call_method_by_handler(
	zval *return_value,
	zval *object,
	zend_string *name,
	zend_string *lc_name,
	zephir_method_cache *site,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	zend_object *original = Z_OBJ_P(object);
	zend_object *target   = original;
	zval local_retval_ptr;
	zend_fcall_info fci;
	zend_fcall_info_cache fcic;
	bool forwarded;
	int status;

	memset(&fcic, 0, sizeof(fcic));
	fcic.function_handler = zephir_get_handler_method(&target, name, lc_name);

	if (UNEXPECTED(!fcic.function_handler || EG(exception))) {
		if (fcic.function_handler) {
			/* Found after an Error the handler threw on the way, such as a
			 * visibility one; a trampoline is freed by its only caller. */
			zend_release_fcall_info_cache(&fcic);
		} else if (!EG(exception)) {
#if PHP_VERSION_ID >= 80400
			zend_throw_error(NULL, "Call to undefined method %s::%s()", ZSTR_VAL(original->ce->name), ZSTR_VAL(name));
#else
			zend_throw_error(NULL, "Call to undefined method %s::%s()", ZSTR_VAL(target->ce->name), ZSTR_VAL(name));
#endif
		}

		if (return_value) {
			ZVAL_NULL(return_value);
		}

		return FAILURE;
	}

	if (site && zephir_handler_method_is_cacheable(fcic.function_handler, original, target)) {
		site->ce      = original->ce;
		site->scope   = zephir_get_calling_scope();
		site->func    = fcic.function_handler;
		site->request = zephir_globals_ptr->request_number;
	}

	if (fcic.function_handler->common.fn_flags & ZEND_ACC_STATIC) {
		fcic.object = NULL;
		forwarded   = 0;
	} else {
		fcic.object = target;
		forwarded   = target != original;
	}

	/* The engine holds a forwarded object for the call (ZEND_CALL_RELEASE_THIS). */
	if (forwarded) {
		GC_ADDREF(target);
	}

	fcic.called_scope  = original->ce;
	fcic.calling_scope = target->ce;

	ZVAL_UNDEF(&local_retval_ptr);

	fci.size         = sizeof(fci);
	fci.object       = fcic.object;
	fci.retval       = return_value ? return_value : &local_retval_ptr;
	fci.named_params = named_params;
	ZVAL_UNDEF(&fci.function_name);

	status = zephir_invoke(&fci, &fcic, param_count, params);
	zephir_finish_call(return_value, &local_retval_ptr, status, param_count);

	if (forwarded) {
		OBJ_RELEASE(target);
	}

	return EG(exception) ? FAILURE : status;
}

static int zephir_call_func_ex(
	zval *return_value_ptr,
	const char *func_name,
	uint32_t func_length,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	int status;
	zval rv, *rvp = return_value_ptr ? return_value_ptr : &rv;
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;
	zephir_fcall_cache_entry *known = NULL;

	ZVAL_UNDEF(&rv);

#ifndef ZEPHIR_RELEASE
	if (return_value_ptr != NULL && Z_TYPE_P(return_value_ptr) > IS_NULL) {
		fprintf(stderr, "%s: *return_value_ptr must be NULL\n", __func__);
		zephir_print_backtrace();
		abort();
	}
#endif

	/**
	 * A function the call site's cache or the function's slot holds is called
	 * without making its name; only a call that looks the function up needs
	 * it (#2793).
	 */
	if (cache_entry && *cache_entry) {
		known = *cache_entry;
	} else if (cache_slot > 0 && zephir_globals_ptr->cache_enabled && zephir_globals_ptr->scache[cache_slot]) {
		known = zephir_globals_ptr->scache[cache_slot];
		if (cache_entry) {
			*cache_entry = known;
		}
	}

	if (known) {
		status = zephir_call_cached_function(rvp, known, named_params, param_count, params);
	} else {
		zval f;
		ZVAL_STRINGL(&f, func_name, func_length);
		status = zephir_call_user_function(NULL, NULL, zephir_fcall_function, &f, NULL, rvp, cache_entry, cache_slot, NULL, param_count, params, named_params);
		zval_ptr_dtor(&f);
	}

	if (status == FAILURE && !EG(exception)) {
		/* PHP throws Error here, not an SPL exception (#2712). */
		zend_throw_error(NULL, "Call to undefined function %s()", func_name);
	} else if (EG(exception)) {
		status = FAILURE;
	}

	if (!return_value_ptr) {
		zval_ptr_dtor(&rv);
	}

	return status;
}

int zephir_call_func_aparams(
	zval *return_value_ptr,
	const char *func_name,
	uint32_t func_length,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_func_ex(return_value_ptr, func_name, func_length, cache_entry, cache_slot, param_count, params, NULL);
}

/**
 * A call the kernel makes to a function PHP or an extension provides, such as
 * str_replace(), with `cache` a record of the calling kernel function, kept
 * for the life of the process. Only a function of an extension loaded at
 * startup lives that long: a PHP function of the same name, which PHP code
 * may declare once the internal one is disabled, and a function of an
 * extension loaded with dl() are freed with their request, so neither is
 * kept (#2793).
 */
int zephir_call_builtin_func_aparams(
	zval *return_value_ptr,
	const char *func_name,
	uint32_t func_length,
	zephir_builtin_function_cache *cache,
	uint32_t param_count,
	zval **params
) {
	/* The call fills a local cache: a fatal error in it never leaves a function here. */
	zephir_fcall_cache_entry *func = cache->generation == zephir_module_generation ? cache->func : NULL;
	int status = zephir_call_func_ex(return_value_ptr, func_name, func_length, &func, 0, param_count, params, NULL);

	if (
		func
		&& func->type == ZEND_INTERNAL_FUNCTION
		&& func->internal_function.module
		&& func->internal_function.module->type == MODULE_PERSISTENT
	) {
		cache->func       = func;
		cache->generation = zephir_module_generation;
	} else {
		cache->func = NULL;
	}

	return status;
}

int zephir_call_func_named(
	zval *return_value_ptr,
	const char *func_name,
	uint32_t func_length,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_func_ex(return_value_ptr, func_name, func_length, NULL, 0, param_count, params, named_params);
}

/**
 * Throws the Error PHP throws for `$f()` when $f names method `method` of class
 * `ce` and zend_is_callable() refused it, checking what INIT_DYNAMIC_CALL
 * checks, in its order: the method exists, is visible from the calling class,
 * is not abstract, and is static when no object goes with it. Getting here
 * means zend_is_callable() raised no exception of its own, so a `__call()` or
 * `__callStatic()` fallback is no longer in play.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2734
 * @see https://github.com/zephir-lang/zephir/issues/2789
 */
static void zephir_throw_method_callback_error(zend_class_entry *ce, zend_string *method, bool without_object)
{
	zend_class_entry *scope;
	zend_function *fbc = zend_hash_find_ptr_lc(&ce->function_table, method);

	if (!fbc) {
		zend_throw_error(NULL, "Call to undefined method %s::%s()", ZSTR_VAL(ce->name), ZSTR_VAL(method));
		return;
	}

	scope = zephir_get_calling_scope();
	if (!zephir_is_method_accessible(fbc, scope)) {
		zephir_bad_method_call(fbc, method, scope);
		return;
	}

	if (fbc->common.fn_flags & ZEND_ACC_ABSTRACT) {
		zephir_abstract_method_call(fbc);
		return;
	}

	if (without_object && !(fbc->common.fn_flags & ZEND_ACC_STATIC)) {
		zend_throw_error(
			NULL,
			"Non-static method %s::%s() cannot be called statically",
			ZSTR_VAL(fbc->common.scope->name),
			ZSTR_VAL(fbc->common.function_name)
		);
		return;
	}

	zend_throw_error(NULL, "Call to undefined function undefined()");
}

/**
 * The class a callback names, for the errors below. zend_is_callable() has
 * already tried to load it, and PHP runs the autoloader once, so the lookup
 * skips it. PHP 8.0 reports nothing for a lookup without the autoloader, so
 * the Error is thrown here.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
static zend_class_entry *zephir_callback_class(zend_string *class_name)
{
	zend_class_entry *ce = zend_lookup_class_ex(class_name, NULL, ZEND_FETCH_CLASS_NO_AUTOLOAD);

	if (!ce && !EG(exception)) {
		zend_throw_error(NULL, "Class \"%s\" not found", ZSTR_VAL(class_name));
	}

	return ce;
}

/**
 * The Error for an array callback, as zend_init_dynamic_call_array() words it.
 */
static void zephir_throw_array_callback_error(zval *callback)
{
	HashTable *ht = Z_ARRVAL_P(callback);
	zval *target;
	zval *method;
	zend_class_entry *ce;

	if (zend_hash_num_elements(ht) != 2) {
		zend_throw_error(NULL, "Array callback must have exactly two elements");
		return;
	}

	target = zend_hash_index_find(ht, 0);
	method = zend_hash_index_find(ht, 1);
	if (!target || !method) {
		zend_throw_error(NULL, "Array callback has to contain indices 0 and 1");
		return;
	}

	ZVAL_DEREF(target);
	if (Z_TYPE_P(target) != IS_STRING && Z_TYPE_P(target) != IS_OBJECT) {
		zend_throw_error(NULL, "First array member is not a valid class name or object");
		return;
	}

	ZVAL_DEREF(method);
	if (Z_TYPE_P(method) != IS_STRING) {
		zend_throw_error(NULL, "Second array member is not a valid method");
		return;
	}

	if (Z_TYPE_P(target) == IS_OBJECT) {
		ce = Z_OBJCE_P(target);
	} else {
		ce = zephir_callback_class(Z_STR_P(target));
		if (!ce) {
			return;
		}
	}

	zephir_throw_method_callback_error(ce, Z_STR_P(method), Z_TYPE_P(target) == IS_STRING);
}

/**
 * The Error for a string callback, as zend_init_dynamic_call_string() words
 * it: a "Class::method" string is split at its last "::", any other string
 * names a function.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2789
 */
static void zephir_throw_string_callback_error(zval *callback)
{
	const char *name = Z_STRVAL_P(callback);
	size_t length = Z_STRLEN_P(callback);
	const char *colon = zend_memrchr(name, ':', length);
	zend_string *class_name;
	zend_string *method;
	zend_class_entry *ce;

	if (!colon || colon == name || *(colon - 1) != ':') {
		zend_throw_error(NULL, "Call to undefined function %s()", name);
		return;
	}

	class_name = zend_string_init(name, colon - name - 1, 0);
	ce = zephir_callback_class(class_name);
	zend_string_release(class_name);
	if (!ce) {
		return;
	}

	method = zend_string_init(colon + 1, length - (size_t) (colon + 1 - name), 0);
	zephir_throw_method_callback_error(ce, method, 1);
	zend_string_release(method);
}

/**
 * The Error INIT_DYNAMIC_CALL throws for `$f()` when zend_is_callable()
 * refused `$f` without throwing, by what `$f` holds once a reference is
 * unwrapped.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
static void zephir_throw_callback_error(zval *callback)
{
	ZVAL_DEREF(callback);

	switch (Z_TYPE_P(callback)) {
		case IS_ARRAY:
			zephir_throw_array_callback_error(callback);
			break;

		case IS_STRING:
			zephir_throw_string_callback_error(callback);
			break;

		case IS_OBJECT:
			zend_throw_error(NULL, "Object of type %s is not callable", ZSTR_VAL(Z_OBJCE_P(callback)->name));
			break;

		default:
			zend_throw_error(NULL, "Value of type %s is not callable", zend_zval_type_name(callback));
			break;
	}
}

static int zephir_call_zval_func_ex(
	zval *return_value_ptr,
	zval *func_name,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	int status;
	zval rv, *rvp = return_value_ptr ? return_value_ptr : &rv;

	ZVAL_UNDEF(&rv);

#ifndef ZEPHIR_RELEASE
	if (return_value_ptr != NULL && Z_TYPE_P(return_value_ptr) > IS_NULL) {
		fprintf(stderr, "%s: *return_value_ptr must be NULL\n", __func__);
		zephir_print_backtrace();
		abort();
	}
#endif

	status = zephir_call_user_function(NULL, NULL, zephir_fcall_function, func_name, NULL, rvp, cache_entry, cache_slot, NULL, param_count, params, named_params);

	if (status == FAILURE && !EG(exception)) {
		/* PHP throws Error here, not an SPL exception (#2712). */
		zephir_throw_callback_error(func_name);
	} else if (EG(exception)) {
		status = FAILURE;
	}

	if (!return_value_ptr) {
		zval_ptr_dtor(&rv);
	}

	return status;
}

int zephir_call_zval_func_aparams(
	zval *return_value_ptr,
	zval *func_name,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_zval_func_ex(return_value_ptr, func_name, cache_entry, cache_slot, param_count, params, NULL);
}

int zephir_call_zval_func_named(
	zval *return_value_ptr,
	zval *func_name,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_zval_func_ex(return_value_ptr, func_name, NULL, 0, param_count, params, named_params);
}

/**
 * Whether a call site's cache was filled in this request, for code of the
 * class that is calling now.
 */
static zend_always_inline bool zephir_method_cache_is_current(const zephir_method_cache *site)
{
	zend_zephir_globals_def *zephir_globals_ptr = ZEPHIR_VGLOBAL;

	return site->request == zephir_globals_ptr->request_number && site->scope == zephir_get_calling_scope();
}

/**
 * Calls a method by its name, through the call site's inline cache when it has
 * one (#2790).
 *
 * A call that misses the cache needs the name as a string: the one `name`
 * gives (a name held in a variable, with `lc_name` lower-cased), else the one
 * the call site's record keeps for the life of the process, else one made
 * for this call (#2793).
 */
static int zephir_call_class_method_site(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zend_string *name,
	zend_string *lc_name,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	zephir_method_cache *site,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	int status;

#ifndef ZEPHIR_RELEASE
	if (return_value != NULL && Z_TYPE_P(return_value) > IS_NULL) {
		fprintf(stderr, "%s: *return_value must be IS_NULL or IS_UNDEF\n", __func__);
		zephir_print_backtrace();
		abort();
	}
#endif

	/**
	 * A method named through a class runs on `$this` when `$this` is an
	 * instance of that class, and without an object otherwise, which
	 * zephir_invoke() refuses for a non-static method, as
	 * ZEND_INIT_STATIC_METHOD_CALL does (#2854).
	 */
	if (type == zephir_fcall_ce && object && (Z_TYPE_P(object) != IS_OBJECT || !ce || !instanceof_function(Z_OBJCE_P(object), ce))) {
		object = NULL;
	}

	if (object && Z_TYPE_P(object) != IS_OBJECT) {
		/**
		 * Same sentence and same throwable as zend_invalid_method_call(). The
		 * tail is the value name from 8.3 on and the type name before it, so
		 * `true` reads as "on true" there and "on bool" here (#2712).
		 */
		zend_throw_error(
			NULL,
			"Call to a member function %s() on %s",
			method_name,
#if PHP_VERSION_ID >= 80300
			zend_zval_value_name(object)
#else
			zend_zval_type_name(object)
#endif
		);
		if (return_value) {
			ZVAL_NULL(return_value);
		}
		return FAILURE;
	}

	if (site && ce && site->ce == ce && zephir_method_cache_is_current(site)) {
		status = zephir_call_cached_method(return_value, ce, type, object, site->func, named_params, param_count, params);
	} else {
		zend_string *owned = NULL;
		bool by_handler    = zephir_asks_get_method(type, object, method_name, method_len);

		if (!name) {
			if (site && zephir_method_cache_names(site, method_name, method_len)) {
				name    = site->name;
				lc_name = site->lc_name;
			} else {
				name = owned = zend_string_init(method_name, method_len, 0);
			}
		}

		if (by_handler) {
			status = zephir_call_method_by_handler(return_value, object, name, lc_name, site, param_count, params, named_params);
		} else {
			/* The call borrows the name: no copy, and nothing to release. */
			zval method;
			ZVAL_STR(&method, name);
			status = zephir_call_user_function(object, ce, type, &method, lc_name, return_value, cache_entry, cache_slot, site, param_count, params, named_params);
		}

		if (owned) {
			zend_string_release(owned);
		}

		/* The handler path throws its own errors. */
		if (by_handler) {
			return status;
		}
	}

	if (status == FAILURE && !EG(exception)) {
		/**
		 * PHP never names the keyword, it names the class the lookup actually
		 * used: `parent::` reports the parent, `self::` and `static::` report
		 * the resolved class. Mirror the scope populate_fcic() looks in, and
		 * throw the Error PHP throws (#2712).
		 */
		zend_class_entry *scope;

		switch (type) {
			case zephir_fcall_parent:
				scope = ce ? ce->parent : NULL;
				break;

			case zephir_fcall_static:
				scope = zephir_get_called_scope(EG(current_execute_data));
				if (!scope) {
					scope = ce;
				}
				break;

			default:
				scope = ce;
				break;
		}

		if (scope) {
			zend_throw_error(NULL, "Call to undefined method %s::%s()", ZSTR_VAL(scope->name), method_name);
		} else {
			zend_throw_error(NULL, "Call to undefined method %s()", method_name);
		}
	} else if (EG(exception)) {
		status = FAILURE;
	}

	return status;
}

/**
 * `X::__construct()` with the name written out, for `X` a class or `parent`,
 * `self` or `static`. PHP compiles that call without the method's name
 * (ZEND_INIT_STATIC_METHOD_CALL with no method operand): when it runs, it takes
 * the constructor of the class the call names, with no visibility check, no
 * abstract check and no __call() fallback, and throws
 *
 * - "Cannot call constructor" when the class has none (#2852);
 * - "Cannot call private X::__construct()", naming the class the call names,
 *   when the constructor is private and `$this` is an object of another class
 *   than the one declaring it (#2853);
 * - "Non-static method X::__construct() cannot be called statically" when
 *   `$this` is not an instance of the class the call names (#2854), which
 *   zephir_invoke() does for a call without an object.
 */
static int zephir_call_constructor(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	zend_class_entry *scope = type == zephir_fcall_parent ? (ce ? ce->parent : NULL) : ce;
	zend_function *constructor = scope ? scope->constructor : NULL;
	zval local_retval_ptr;
	zend_fcall_info fci;
	zend_fcall_info_cache fcic;
	int status;

	if (object && Z_TYPE_P(object) != IS_OBJECT) {
		object = NULL;
	}

	if (!constructor) {
		zend_throw_error(NULL, "Cannot call constructor");
	} else if (
		object
		&& Z_OBJCE_P(object) != constructor->common.scope
		&& (constructor->common.fn_flags & ZEND_ACC_PRIVATE)
	) {
		zend_throw_error(NULL, "Cannot call private %s::__construct()", ZSTR_VAL(scope->name));
	}

	if (EG(exception)) {
		if (return_value) {
			ZVAL_NULL(return_value);
		}

		return FAILURE;
	}

	if (object && !instanceof_function(Z_OBJCE_P(object), scope)) {
		object = NULL;
	}

	/**
	 * An interface registers its methods without a body, where the abstract
	 * method PHP runs here has an empty one (#2789). Without an object,
	 * zephir_invoke() throws before it would reach the body.
	 */
	if (object && constructor->type == ZEND_INTERNAL_FUNCTION && !constructor->internal_function.handler) {
		if (return_value) {
			ZVAL_NULL(return_value);
		}

		return SUCCESS;
	}

	ZVAL_UNDEF(&local_retval_ptr);

	fcic.function_handler = constructor;
	fcic.object           = object ? Z_OBJ_P(object) : NULL;
	fcic.calling_scope    = scope;
	fcic.called_scope     = object ? Z_OBJCE_P(object) : scope;

	fci.size         = sizeof(fci);
	fci.object       = fcic.object;
	fci.retval       = return_value ? return_value : &local_retval_ptr;
	fci.named_params = named_params;
	ZVAL_UNDEF(&fci.function_name);

	status = zephir_invoke(&fci, &fcic, param_count, params);
	zephir_finish_call(return_value, &local_retval_ptr, status, param_count);

	return EG(exception) ? FAILURE : status;
}

int zephir_call_class_method_aparams(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params
) {
	if (zephir_is_constructor_call(type, method_name, method_len)) {
		return zephir_call_constructor(return_value, ce, type, object, param_count, params, NULL);
	}

	return zephir_call_class_method_site(return_value, ce, type, object, method_name, method_len, NULL, NULL, cache_entry, cache_slot, NULL, param_count, params, NULL);
}

int zephir_call_class_method_cached(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zephir_method_cache *cache,
	uint32_t param_count,
	zval **params
) {
	if (zephir_is_constructor_call(type, method_name, method_len)) {
		return zephir_call_constructor(return_value, ce, type, object, param_count, params, NULL);
	}

	return zephir_call_class_method_site(return_value, ce, type, object, method_name, method_len, NULL, NULL, NULL, 0, cache, param_count, params, NULL);
}

/**
 * The class of the object a method call is made on, which the call site
 * leaves to the kernel; every other call names its class.
 */
static zend_always_inline zend_class_entry *zephir_named_call_ce(zend_class_entry *ce, zephir_call_type type, zval *object)
{
	if (!ce && type == zephir_fcall_method && object && Z_TYPE_P(object) == IS_OBJECT) {
		return Z_OBJCE_P(object);
	}

	return ce;
}

int zephir_call_class_method_named(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_class_method_named_cached(return_value, ce, type, object, method_name, method_len, NULL, named_params, param_count, params);
}

/**
 * A call with named arguments by a method name known at compile time, through
 * the call site's inline cache. `X::__construct()` takes the constructor of
 * the class the call names, with the named arguments (#2793).
 */
int zephir_call_class_method_named_cached(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zephir_method_cache *cache,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	if (zephir_is_constructor_call(type, method_name, method_len)) {
		return zephir_call_constructor(return_value, ce, type, object, param_count, params, named_params);
	}

	return zephir_call_class_method_site(
		return_value,
		zephir_named_call_ce(ce, type, object),
		type,
		object,
		method_name,
		method_len,
		NULL,
		NULL,
		NULL,
		0,
		cache,
		param_count,
		params,
		named_params
	);
}

/**
 * Calls a method whose name is held in a zval: `obj->{name}()` and every
 * `X::{name}()` form.
 *
 * Mirrors the checks PHP's INIT_METHOD_CALL and INIT_STATIC_METHOD_CALL run
 * before the call, in their order:
 *
 * - a static call whose class could not be fetched stops there; the fetch has
 *   thrown already;
 * - the name must be a string once a reference is unwrapped, and nothing else
 *   is converted: "Method name must be a string";
 * - a static call reaching a non-static method runs it with the current `$this`
 *   when that is an instance of the class the method was looked up in, and
 *   throws otherwise, rather than run the body without an object.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2723
 */
static int zephir_call_class_method_zval_ex(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	zval *method,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params,
	HashTable *named_params
) {
	zval *name = method;
	zend_string *lc_name;
	int status;
	ALLOCA_FLAG(use_heap);

	if (type != zephir_fcall_method && !ce) {
		if (!EG(exception)) {
			zend_throw_error(NULL, "Class name must be a valid object or a string");
		}

		return FAILURE;
	}

	ZVAL_DEREF(name);

	if (Z_TYPE_P(name) != IS_STRING) {
		zend_throw_error(NULL, "Method name must be a string");

		return FAILURE;
	}

	/**
	 * The name is folded once, on the stack as zend_std_get_method() folds a
	 * name with no key, and every lookup of this call uses it (#2793).
	 */
	ZSTR_ALLOCA_ALLOC(lc_name, Z_STRLEN_P(name), use_heap);
	zend_str_tolower_copy(ZSTR_VAL(lc_name), Z_STRVAL_P(name), Z_STRLEN_P(name));

	if (type != zephir_fcall_method) {
		zend_class_entry *scope = type == zephir_fcall_parent ? ce->parent : ce;
		zend_function *function;

		if (object && (Z_TYPE_P(object) != IS_OBJECT || !scope || !instanceof_function(Z_OBJCE_P(object), scope))) {
			object = NULL;
		}

		/* PHP settles visibility, and with it any __call()/__callStatic()
		 * fallback, before it looks at whether the method is abstract (#2789),
		 * then static (#2734). A name held here is always looked up, so an
		 * abstract constructor is refused as well. */
		function = scope ? zend_hash_find_ptr(&scope->function_table, lc_name) : NULL;
		if (function && zephir_is_method_accessible(function, zephir_get_calling_scope())) {
			if (function->common.fn_flags & ZEND_ACC_ABSTRACT) {
				zephir_abstract_method_call(function);
				ZSTR_ALLOCA_FREE(lc_name, use_heap);

				return FAILURE;
			}

			if (!(function->common.fn_flags & ZEND_ACC_STATIC) && !object) {
				zend_throw_error(
					NULL,
					"Non-static method %s::%s() cannot be called statically",
					ZSTR_VAL(function->common.scope->name),
					ZSTR_VAL(function->common.function_name)
				);
				ZSTR_ALLOCA_FREE(lc_name, use_heap);

				return FAILURE;
			}
		}
	}

	status = zephir_call_class_method_site(
		return_value,
		ce,
		type,
		object,
		Z_STRVAL_P(name),
		(uint32_t) Z_STRLEN_P(name),
		Z_STR_P(name),
		lc_name,
		cache_entry,
		cache_slot,
		NULL,
		param_count,
		params,
		named_params
	);

	ZSTR_ALLOCA_FREE(lc_name, use_heap);

	return status;
}

int zephir_call_class_method_zval(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	zval *method,
	zephir_fcall_cache_entry **cache_entry,
	int cache_slot,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_class_method_zval_ex(return_value, ce, type, object, method, cache_entry, cache_slot, param_count, params, NULL);
}

int zephir_call_class_method_zval_named(
	zval *return_value,
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	zval *method,
	HashTable *named_params,
	uint32_t param_count,
	zval **params
) {
	return zephir_call_class_method_zval_ex(
		return_value,
		zephir_named_call_ce(ce, type, object),
		type,
		object,
		method,
		NULL,
		0,
		param_count,
		params,
		named_params
	);
}

/**
 * Resolves a call to a method by a name known at compile time, as the call
 * itself resolves it, without making it: PHP looks the method up before the
 * arguments are evaluated (ZEND_INIT_METHOD_CALL, ZEND_INIT_STATIC_METHOD_CALL),
 * so a call it cannot make throws before any argument runs. Returns FAILURE
 * with PHP's Error thrown, or SUCCESS with the call site's cache filled as the
 * call fills it, so the call that follows the arguments normally finds the
 * method there. `ce` NULL with a method call takes the object's class, as the
 * named-argument calls leave it.
 *
 * Nothing the lookup allocates is kept: an argument may throw, or the call
 * site may be left, before the call is made.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
int zephir_resolve_class_method(
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zephir_method_cache *site
) {
	return zephir_call_class_method_cached(
		NULL,
		zephir_named_call_ce(ce, type, object),
		type,
		object,
		method_name,
		method_len,
		site,
		0,
		ZEPHIR_RESOLVE_ONLY
	);
}

/**
 * zephir_resolve_class_method() for a method name held in a zval.
 */
int zephir_resolve_class_method_zval(zend_class_entry *ce, zephir_call_type type, zval *object, zval *method)
{
	return zephir_call_class_method_zval(NULL, zephir_named_call_ce(ce, type, object), type, object, method, NULL, 0, 0, ZEPHIR_RESOLVE_ONLY);
}

/**
 * Resolves a call to a function by its name, as ZEND_INIT_FCALL_BY_NAME does
 * before the arguments, filling the call's cache.
 */
int zephir_resolve_function(const char *func_name, uint32_t func_length, zephir_fcall_cache_entry **cache_entry, int cache_slot)
{
	return zephir_call_func_aparams(NULL, func_name, func_length, cache_entry, cache_slot, 0, ZEPHIR_RESOLVE_ONLY);
}

/**
 * Resolves `{f}()`, as ZEND_INIT_DYNAMIC_CALL does before the arguments.
 */
int zephir_resolve_zval_function(zval *func_name)
{
	return zephir_call_zval_func_aparams(NULL, func_name, NULL, 0, 0, ZEPHIR_RESOLVE_ONLY);
}

/* The names a zephir_bind_named_*() call passes: the one to check. */
static void zephir_named_check_init(HashTable *names, const char *name)
{
	zend_hash_init(names, 1, NULL, NULL, 0);
	zend_hash_str_add_empty_element(names, name, strlen(name));
}

/**
 * Checks, right after a named argument is evaluated and before the arguments
 * after it, that the call binds `name` after `positional` arguments passed by
 * position, as PHP binds each named argument when it is sent
 * (zend_handle_named_arg()). The call is resolved again, through the entry
 * point of the call itself, so the name is bound to the function the call
 * runs. Returns FAILURE with PHP's Error thrown, or SUCCESS.
 *
 * Only the name given is checked: an earlier name was checked when it was
 * evaluated, and no two names are the same.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2847
 */
int zephir_bind_named_class_method(
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	uint32_t positional,
	const char *name
) {
	HashTable names;
	int status;

	zephir_named_check_init(&names, name);
	status = zephir_call_class_method_named(NULL, ce, type, object, method_name, method_len, &names, positional, ZEPHIR_RESOLVE_ONLY);
	zend_hash_destroy(&names);

	return status;
}

/**
 * zephir_bind_named_class_method() through the call site's inline cache, which
 * the call itself uses after it (#2793).
 */
int zephir_bind_named_class_method_cached(
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	const char *method_name,
	uint32_t method_len,
	zephir_method_cache *cache,
	uint32_t positional,
	const char *name
) {
	HashTable names;
	int status;

	zephir_named_check_init(&names, name);
	status = zephir_call_class_method_named_cached(NULL, ce, type, object, method_name, method_len, cache, &names, positional, ZEPHIR_RESOLVE_ONLY);
	zend_hash_destroy(&names);

	return status;
}

int zephir_bind_named_class_method_zval(
	zend_class_entry *ce,
	zephir_call_type type,
	zval *object,
	zval *method,
	uint32_t positional,
	const char *name
) {
	HashTable names;
	int status;

	zephir_named_check_init(&names, name);
	status = zephir_call_class_method_zval_named(NULL, ce, type, object, method, &names, positional, ZEPHIR_RESOLVE_ONLY);
	zend_hash_destroy(&names);

	return status;
}

int zephir_bind_named_function(const char *func_name, uint32_t func_length, uint32_t positional, const char *name)
{
	HashTable names;
	int status;

	zephir_named_check_init(&names, name);
	status = zephir_call_func_named(NULL, func_name, func_length, &names, positional, ZEPHIR_RESOLVE_ONLY);
	zend_hash_destroy(&names);

	return status;
}

int zephir_bind_named_zval_function(zval *func_name, uint32_t positional, const char *name)
{
	HashTable names;
	int status;

	zephir_named_check_init(&names, name);
	status = zephir_call_zval_func_named(NULL, func_name, &names, positional, ZEPHIR_RESOLVE_ONLY);
	zend_hash_destroy(&names);

	return status;
}

/**
 * Resolves the callback of call_user_func() or call_user_func_array(), named
 * by `caller` in the TypeError PHP throws for one it cannot call.
 *
 * The callback is resolved in the class whose code is running, as PHP resolves
 * it in a method. PHP's own functions resolve it at the nearest PHP frame
 * instead, which is the caller of the Zephir method, and an internal method or
 * a generator step runs on a borrowed frame of no class: a private method of
 * the class would not be callable from either.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2824
 */
static bool zephir_user_func_is_callable(const char *caller, zval *handler, zend_fcall_info_cache *fci_cache)
{
	char *is_callable_error = NULL;
	zend_execute_data *frame = EG(current_execute_data);
	zend_execute_data scoped_frame;
	zend_internal_function scoped_func;
	zend_class_entry *scope = zephir_get_calling_scope();

	/* A frame of the calling class, for the callable check only: its scope
	 * is the one thing read off a function the check never calls. */
	if (frame && (!frame->func || frame->func->common.scope != scope)) {
		memset(&scoped_func, 0, sizeof(scoped_func));
		scoped_func.type  = ZEND_INTERNAL_FUNCTION;
		scoped_func.scope = scope;

		scoped_frame      = *frame;
		scoped_frame.func = (zend_function *) &scoped_func;
		frame             = &scoped_frame;
	}

#if PHP_VERSION_ID >= 80200
	if (!zend_is_callable_at_frame(handler, NULL, frame, IS_CALLABLE_SUPPRESS_DEPRECATIONS, fci_cache, &is_callable_error)) {
#else
	if (!zend_is_callable_at_frame(handler, NULL, frame, 0, fci_cache, &is_callable_error)) {
#endif
		zend_type_error(
			"%s(): Argument #1 ($callback) must be a valid callback, %s",
			caller,
			is_callable_error ? is_callable_error : "no array or string given"
		);

		if (is_callable_error) {
			efree(is_callable_error);
		}

		return 0;
	}

	if (is_callable_error) {
		efree(is_callable_error);
	}

	return 1;
}

/**
 * call_user_func() and call_user_func_array(), named by `caller` in the errors.
 * A string key in `params` names an argument, as call_user_func_array() takes
 * it. Like PHP, a callback or an argument list it cannot use throws a TypeError.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2824
 */
int zephir_call_user_func(zval *return_value, const char *caller, zval *handler, zval *params)
{
	zend_fcall_info fci;
	zend_fcall_info_cache fci_cache;
	int status;

	if (!zephir_user_func_is_callable(caller, handler, &fci_cache)) {
		ZVAL_NULL(return_value);

		return FAILURE;
	}

	if (params && Z_TYPE_P(params) != IS_ARRAY) {
		zend_type_error(
			"%s(): Argument #2 ($args) must be of type array, %s given",
			caller,
#if PHP_VERSION_ID >= 80300
			zend_zval_value_name(params)
#else
			zend_zval_type_name(params)
#endif
		);
		/* The check may have made a __call() trampoline. */
		zend_release_fcall_info_cache(&fci_cache);
		ZVAL_NULL(return_value);

		return FAILURE;
	}

	fci.size = sizeof(fci);
	fci.object = fci_cache.object;
	/* We have an FCC so no need to copy the callable */
	ZVAL_UNDEF(&fci.function_name);
	fci.param_count = 0;
	fci.params = NULL;
#if PHP_VERSION_ID >= 80600
	fci.consumed_args = 0;
#endif
	fci.retval = return_value;
	fci.named_params = params ? Z_ARRVAL_P(params) : NULL;

	status = zend_call_function(&fci, &fci_cache);

	/* Like PHP's, it returns by value what the callback returns by reference. */
	if (UNEXPECTED(Z_ISREF_P(return_value))) {
		zend_unwrap_reference(return_value);
	}

	return status;
}

/**
 * Checks the callback of a fully qualified `\call_user_func()` or
 * `\call_user_func_array()`, which PHP compiles to ZEND_INIT_USER_CALL: it
 * refuses a callback before the other arguments are evaluated.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
int zephir_resolve_user_func(const char *caller, zval *handler)
{
	zend_fcall_info_cache fci_cache;

	if (!zephir_user_func_is_callable(caller, handler, &fci_cache)) {
		return FAILURE;
	}

	zend_release_fcall_info_cache(&fci_cache);

	return SUCCESS;
}

/**
 * call_user_func_array() that does not return FAILURE for an exception thrown
 * by the callback.
 */
int zephir_call_user_func_array_noex(zval *return_value, zval *handler, zval *params)
{
	return zephir_call_user_func(return_value, "call_user_func_array", handler, params);
}

/**
 * If a retval_ptr is specified, PHP's implementation of zend_eval_stringl
 * simply prepends a "return " which causes only the first statement to be executed
 */
void zephir_eval_php(zval *str, zval *retval_ptr, char *context)
{
	zval local_retval;
	zend_op_array *new_op_array = NULL;
	uint32_t original_compiler_options;

	ZVAL_UNDEF(&local_retval);

	original_compiler_options = CG(compiler_options);
	CG(compiler_options) = ZEND_COMPILE_DEFAULT_FOR_EVAL;
#if PHP_VERSION_ID >= 80200
	new_op_array = zend_compile_string(Z_STR_P(str), context, ZEND_COMPILE_POSITION_AFTER_OPEN_TAG);
#else
	new_op_array = zend_compile_string(Z_STR_P(str), context);
#endif

	CG(compiler_options) = original_compiler_options;

	if (new_op_array) {
		EG(no_extensions) = 1;
		zend_try {
			zend_execute(new_op_array, &local_retval);
		} zend_catch {
			destroy_op_array(new_op_array);
			efree_size(new_op_array, sizeof(zend_op_array));
			zend_bailout();
		} zend_end_try();
		EG(no_extensions) = 0;

		if (Z_TYPE(local_retval) != IS_UNDEF) {
			if (retval_ptr) {
				ZVAL_COPY_VALUE(retval_ptr, &local_retval);
			} else {
				zval_ptr_dtor(&local_retval);
			}
		} else if (retval_ptr) {
			ZVAL_NULL(retval_ptr);
		}

		zephir_release_op_array(new_op_array);
	}
}
