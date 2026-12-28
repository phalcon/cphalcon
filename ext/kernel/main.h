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

#ifndef ZEPHIR_KERNEL_MAIN_H
#define ZEPHIR_KERNEL_MAIN_H

#include <php.h>
#include <Zend/zend_interfaces.h>
#include <ext/spl/spl_exceptions.h>
#include <ext/spl/spl_iterators.h>
#include <Zend/zend_string.h>
#include <Zend/zend.h>
#include <Zend/zend_attributes.h>
/* ZEND_INI_MH and ZEND_INI_GET_ADDR; <php.h> does not pull this in. */
#include <Zend/zend_ini.h>

extern zend_string* i_parent;
extern zend_string* i_static;
extern zend_string* i_self;

/* Main macros */
#define PH_DEBUG 0

#define PH_NOISY 256
#define PH_SILENT 1024
#define PH_READONLY 4096
/**
 * A read whose value the caller is about to write through, which is what a
 * by-reference call argument does. Mutually exclusive with PH_READONLY.
 *
 * The container it is applied to must own its value, because the write context
 * separates it. The emitter guarantees that: a local variable, or a property
 * slot from zephir_fetch_property_write().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2682
 * @see https://github.com/zephir-lang/zephir/issues/2691
 */
#define PH_WRITE 8192

#define PH_NOISY_CC PH_NOISY
#define PH_SILENT_CC PH_SILENT

#define PH_SEPARATE 256
#define PH_COPY 1024
#define PH_CTOR 4096

#ifndef ZEND_ACC_FINAL_CLASS
 #define ZEND_ACC_FINAL_CLASS ZEND_ACC_FINAL
#endif

/* readonly properties (issue #2614) are PHP 8.1+; on 8.0 the flag does not
 * exist, so it degrades to a no-op (the property compiles as a normal typed
 * property, without write-once enforcement). Keeps generated C version-uniform. */
#ifndef ZEND_ACC_READONLY
 #define ZEND_ACC_READONLY 0
#endif

/* Class-constant flags moved behind an accessor macro in PHP 8.3. The
 * underlying Z_CONSTANT_FLAGS() has been there since 8.0, so this shim lets one
 * expression address the field on every supported version (issue #2466). */
#ifndef ZEND_CLASS_CONST_FLAGS
 #define ZEND_CLASS_CONST_FLAGS(c) Z_CONSTANT_FLAGS((c)->value)
#endif

/* The float-to-int coercion PHP applies to a `%` operand. PHP 8.1 started
 * deprecating a conversion that loses precision ("Deprecate implicit
 * non-integer-compatible float to int conversions"), and carries that
 * diagnostic in zend_dval_to_lval_safe(), which does not exist on 8.0. Routing
 * through this shim keeps the kernel's `%` byte-identical to the engine's on
 * every supported version: silent on 8.0, deprecating from 8.1.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2666 */
#if PHP_VERSION_ID >= 80100
 #define ZEPHIR_DVAL_TO_LVAL(d) zend_dval_to_lval_safe(d)
#else
 #define ZEPHIR_DVAL_TO_LVAL(d) zend_dval_to_lval(d)
#endif

#define SL(str) ZEND_STRL(str)
#define SS(str) ZEND_STRS(str)
#define ISL(str) (zephir_interned_##str), (sizeof(#str)-1)
#define ISS(str) (zephir_interned_##str), (sizeof(#str))

#include <Zend/zend_constants.h>
#include <Zend/zend_closures.h>
#include "kernel/exception.h"

/**
 * The zend_string * a method's C copy (`internal-call-transformation`) borrows
 * for a native string parameter. Its call sites pass a string, or null where
 * the parameter allows it, or leave the argument out; the last two give NULL,
 * as PHP's parameter parsing does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2791
 */
static zend_always_inline zend_string *zephir_internal_str_arg(zval *arg)
{
	return arg != NULL && Z_TYPE_P(arg) == IS_STRING ? Z_STR_P(arg) : NULL;
}

/**
 * The engine's weak-mode scalar parsers under one signature: true with the
 * value in `dest`, false when the value does not convert (an exception may be
 * pending). PHP 8.1 added `arg_num`, the argument a null deprecation names,
 * and PHP 8.6 returns the value instead of writing it through `dest`.
 */
static zend_always_inline bool zephir_parse_arg_long_weak(zval *arg, zend_long *dest, uint32_t arg_num)
{
#if PHP_VERSION_ID >= 80100
	return zend_parse_arg_long_weak(arg, dest, arg_num);
#else
	(void) arg_num;
	return zend_parse_arg_long_weak(arg, dest);
#endif
}

static zend_always_inline bool zephir_parse_arg_double_weak(zval *arg, double *dest, uint32_t arg_num)
{
#if PHP_VERSION_ID >= 80600
	*dest = zend_parse_arg_double_weak(arg, arg_num);
	return !zend_isnan(*dest);
#elif PHP_VERSION_ID >= 80100
	return zend_parse_arg_double_weak(arg, dest, arg_num);
#else
	(void) arg_num;
	return zend_parse_arg_double_weak(arg, dest);
#endif
}

static zend_always_inline bool zephir_parse_arg_str_weak(zval *arg, zend_string **dest, uint32_t arg_num)
{
#if PHP_VERSION_ID >= 80600
	*dest = zend_parse_arg_str_weak(arg, arg_num);
	return *dest != NULL;
#elif PHP_VERSION_ID >= 80100
	return zend_parse_arg_str_weak(arg, dest, arg_num);
#else
	(void) arg_num;
	return zend_parse_arg_str_weak(arg, dest);
#endif
}

static zend_always_inline bool zephir_parse_arg_bool_weak(zval *arg, bool *dest, uint32_t arg_num)
{
#if PHP_VERSION_ID >= 80600
	zpp_parse_bool_status status = zend_parse_arg_bool_weak(arg, arg_num);

	*dest = status == ZPP_PARSE_BOOL_STATUS_TRUE;
	return status != ZPP_PARSE_BOOL_STATUS_ERROR;
#elif PHP_VERSION_ID >= 80100
	return zend_parse_arg_bool_weak(arg, dest, arg_num);
#else
	(void) arg_num;
	return zend_parse_arg_bool_weak(arg, dest);
#endif
}

/* class/interface registering */
#define ZEPHIR_REGISTER_CLASS(ns, class_name, lower_ns, name, methods, flags)		\
	{																				\
		zend_class_entry ce;														\
		memset(&ce, 0, sizeof(zend_class_entry));									\
		INIT_NS_CLASS_ENTRY(ce, #ns, #class_name, methods);							\
		lower_ns## _ ##name## _ce = zend_register_internal_class(&ce);				\
		if (UNEXPECTED(!lower_ns## _ ##name## _ce)) {								\
			const char *_n = (#ns);													\
			const char *_c = (#class_name);											\
			zend_error(E_ERROR, "%s\\%s: class registration has failed.", _n, _c);	\
			return FAILURE;															\
		}																			\
		lower_ns## _ ##name## _ce->ce_flags |= flags;								\
	}

#define ZEPHIR_REGISTER_CLASS_EX(ns, class_name, lower_ns, lcname, parent_ce, methods, flags) \
	{ \
		zend_class_entry ce; \
		if (!parent_ce) { \
			fprintf(stderr, "Can't register class %s::%s with null parent\n", #ns, #class_name); \
			return FAILURE; \
		} \
		memset(&ce, 0, sizeof(zend_class_entry)); \
		INIT_NS_CLASS_ENTRY(ce, #ns, #class_name, methods); \
		lower_ns## _ ##lcname## _ce = zend_register_internal_class_ex(&ce, parent_ce); \
		if (!lower_ns## _ ##lcname## _ce) { \
			fprintf(stderr, "Zephir Error: Class to extend '%s' was not found when registering class '%s'\n", (parent_ce ? ZSTR_VAL(parent_ce->name) : "(null)"), ZEND_NS_NAME(#ns, #class_name)); \
			return FAILURE; \
		} \
		lower_ns## _ ##lcname## _ce->ce_flags |= flags;  \
	}

/* Registers a real zend trait (ZEND_ACC_TRAIT) so PHP userland can `use` it */
#define ZEPHIR_REGISTER_TRAIT(ns, class_name, lower_ns, name, methods)				\
	{																				\
		zend_class_entry ce;														\
		memset(&ce, 0, sizeof(zend_class_entry));									\
		INIT_NS_CLASS_ENTRY(ce, #ns, #class_name, methods);							\
		lower_ns## _ ##name## _ce = zend_register_internal_class(&ce);				\
		if (UNEXPECTED(!lower_ns## _ ##name## _ce)) {								\
			const char *_n = (#ns);													\
			const char *_c = (#class_name);											\
			zend_error(E_ERROR, "%s\\%s: trait registration has failed.", _n, _c);	\
			return FAILURE;															\
		}																			\
		lower_ns## _ ##name## _ce->ce_flags |= ZEND_ACC_TRAIT;						\
	}

#define ZEPHIR_REGISTER_INTERFACE(ns, classname, lower_ns, name, methods) \
	{ \
		zend_class_entry ce; \
		memset(&ce, 0, sizeof(zend_class_entry)); \
		INIT_NS_CLASS_ENTRY(ce, #ns, #classname, methods); \
		lower_ns## _ ##name## _ce = zend_register_internal_interface(&ce); \
	}

#define ZEPHIR_REGISTER_INTERFACE_EX(ns, classname, lower_ns, lcname, parent_ce, methods) \
	{ \
		zend_class_entry ce; \
		if (!parent_ce) { \
			fprintf(stderr, "Can't register interface %s with null parent\n", ZEND_NS_NAME(#ns, #classname)); \
			return FAILURE; \
		} \
		memset(&ce, 0, sizeof(zend_class_entry)); \
		INIT_NS_CLASS_ENTRY(ce, #ns, #classname, methods); \
		lower_ns## _ ##lcname## _ce = zend_register_internal_interface(&ce); \
		if (parent_ce) { \
			zend_do_inheritance(ce, parent_ce); \
		} \
		if (!lower_ns## _ ##lcname## _ce) { \
			fprintf(stderr, "Can't register interface %s with parent %s\n", ZEND_NS_NAME(#ns, #classname), (parent_ce ? ZSTR_VAL(parent_ce->name) : "(null)")); \
			return FAILURE; \
		} \
	}

/** Return zval with always ctor */
#define RETURN_CTOR(var)        \
	do {                        \
		RETVAL_ZVAL(var, 1, 0); \
		ZEPHIR_MM_RESTORE();    \
		return;                 \
	} while (0)

/** Return zval with always ctor, without restoring the memory stack */
#define RETURN_CTORW(var)       \
	do {                        \
		RETVAL_ZVAL(var, 1, 0); \
		return;                 \
	} while (0)

/**
 * Return a local's value. Shared, as PHP's ZEND_RETURN shares it: an array
 * is separated by the first write through any of its holders, so copying it
 * here only doubled it (#2890).
 */
#define RETURN_CCTOR(v)                   \
	do {                                  \
		ZVAL_COPY_DEREF(return_value, v); \
		ZEPHIR_MM_RESTORE();              \
		return;                           \
	} while (0)

/** Return a local's value, shared, without restoring the memory stack */
#define RETURN_CCTORW(v)                  \
	do {                                  \
		ZVAL_COPY_DEREF(return_value, v); \
		return;                           \
	} while (0)

/** Return zval with always ctor, without restoring the memory stack */
#define RETURN_THISW() \
	RETURN_ZVAL(getThis(), 1, 0);

/** Return this pointer */
#define RETURN_THIS() { \
		RETVAL_ZVAL(getThis(), 1, 0); \
	} \
	ZEPHIR_MM_RESTORE(); \
	return;

/**
 * Return an explicitly named object instead of getThis().
 *
 * A capturing closure binds its capture carrier as `$this`, so getThis() is
 * not the enclosing object there; `this_ptr` is. These are the RETURN_THIS
 * pair with the object spelled out.
 */
#define RETURN_THISW_ZVAL(object) \
	RETURN_ZVAL(object, 1, 0);

#define RETURN_THIS_ZVAL(object) { \
		RETVAL_ZVAL(object, 1, 0); \
	} \
	ZEPHIR_MM_RESTORE(); \
	return;

#define RETURN_LCTORW(var) RETURN_CCTORW(var);

#define RETURN_LCTOR(var) RETURN_CCTOR(var);

/**
 * Returns a zval in an object member
 */
#define RETURN_MEMBER(object, member_name) \
	zephir_return_property(return_value, object, SL(member_name)); \
	return;

/** Return without change return_value */
#define RETURN_MM()                 { ZEPHIR_MM_RESTORE(); return; }

/** Return null restoring memory frame */
#define RETURN_MM_BOOL(value)       { RETVAL_BOOL(value); ZEPHIR_MM_RESTORE(); return; }

/** Return string restoring memory frame */
#define RETURN_MM_STRING(str)       { RETVAL_STRING(str); ZEPHIR_MM_RESTORE(); return; }
#define RETURN_MM_EMPTY_STRING()    { RETVAL_EMPTY_STRING(); ZEPHIR_MM_RESTORE(); return; }

/** Return zend_string restoring memory frame */
#define RETURN_MM_STR(s)            { RETVAL_STR(s); ZEPHIR_MM_RESTORE(); return; }

/* Return long */
#define RETURN_MM_LONG(value)       { RETVAL_LONG(value); ZEPHIR_MM_RESTORE(); return; }

/* Return double */
#define RETURN_MM_DOUBLE(value)     { RETVAL_DOUBLE(value); ZEPHIR_MM_RESTORE(); return; }

/**
 * Returns a zval in an object member
 */
#define RETURN_MM_MEMBER(object, member_name) \
  zephir_return_property(return_value, object, SL(member_name)); \
  RETURN_MM();

/**
 * Throws a TypeError that matches PHP's userland return-type message format:
 *   "Class\Method(): Return value must be of type <expected>, <actual> returned"
 *
 * Used by RETURN_*_MEMBER_TYPED macros to enforce strict scalar return types
 * on methods that return a runtime value (e.g. `return this->property`) where
 * the static checker in src/Statements/ReturnStatement.php can't prove the
 * type matches. Without this, internal C extensions bypass the engine's
 * return-type verification (which only runs in ZEND_DEBUG builds).
 *
 * See https://github.com/zephir-lang/zephir/issues/1991
 */
static inline void zephir_throw_return_type_error(uint32_t expected_type, zval *retval)
{
	zend_execute_data *ex = EG(current_execute_data);
	const char *expected = zend_get_type_by_const(expected_type);
	const char *actual   = zend_zval_type_name(retval);

	if (ex && ex->func && ex->func->common.function_name) {
		zend_string *fname = ex->func->common.function_name;
		zend_class_entry *scope = ex->func->common.scope;
		if (scope) {
			zend_type_error("%s::%s(): Return value must be of type %s, %s returned",
				ZSTR_VAL(scope->name), ZSTR_VAL(fname), expected, actual);
		} else {
			zend_type_error("%s(): Return value must be of type %s, %s returned",
				ZSTR_VAL(fname), expected, actual);
		}
	} else {
		zend_type_error("Return value must be of type %s, %s returned",
			expected, actual);
	}
}

/**
 * Throws the TypeError for a value that a typed local cannot hold, worded as
 * PHP words it for a typed property. PHP never coerces into `array`, so a
 * local declared `array` rejects every other value, null included.
 *
 * See https://github.com/zephir-lang/zephir/issues/2689
 */
static inline void zephir_throw_variable_type_error(zval *value, const char *name, const char *type)
{
	zend_type_error("Cannot assign %s to variable $%s of type %s",
#if PHP_VERSION_ID >= 80300
		zend_zval_value_name(value),
#else
		zend_zval_type_name(value),
#endif
		name, type);
}

/**
 * Same as RETURN_MEMBER but verifies that the property's runtime type matches
 * the method's declared return type. Throws TypeError on mismatch.
 * Used when the method body is `return this->prop` and the method declares
 * a strict scalar return type like `-> string`.
 *
 * A read that already threw (an uninitialized typed property) is returned as
 * is, so the engine's Error is not replaced by a return-type TypeError.
 */
#define RETURN_MEMBER_TYPED(object, member_name, expected_type) \
  do { \
    zephir_return_property(return_value, object, SL(member_name)); \
    if (UNEXPECTED(!EG(exception) && Z_TYPE_P(return_value) != (expected_type))) { \
      zephir_throw_return_type_error((expected_type), return_value); \
      return; \
    } \
    return; \
  } while (0)

/** Memory-grow-aware variant of RETURN_MEMBER_TYPED. */
#define RETURN_MM_MEMBER_TYPED(object, member_name, expected_type) \
  do { \
    zephir_return_property(return_value, object, SL(member_name)); \
    if (UNEXPECTED(!EG(exception) && Z_TYPE_P(return_value) != (expected_type))) { \
      zephir_throw_return_type_error((expected_type), return_value); \
      ZEPHIR_MM_RESTORE(); \
      return; \
    } \
    RETURN_MM(); \
  } while (0)

/**
 * A class or type name in a message, as PHP formats it. PHP 8.6 prints it by
 * its length (GH-25352), so an anonymous class keeps the part of its name
 * after the NUL byte, which earlier versions cut off.
 *
 *   zend_error(E_NOTICE, "... of " ZEPHIR_ZSTR_FMT " ...", ZEPHIR_ZSTR_ARG(ce->name));
 */
#if PHP_VERSION_ID >= 80600
# define ZEPHIR_ZSTR_FMT "%pS"
# define ZEPHIR_ZSTR_ARG(str) (str)
#else
# define ZEPHIR_ZSTR_FMT "%s"
# define ZEPHIR_ZSTR_ARG(str) ZSTR_VAL(str)
#endif

#define RETURN_ON_FAILURE(what) \
	do { \
		if (what == FAILURE) { \
			return; \
		} \
	} while (0)

#define RETURN_MM_ON_FAILURE(what) \
	do { \
		if (what == FAILURE) { \
			return; \
		} \
	} while (0)

/** Return null restoring memory frame */
#define RETURN_MM_NULL()            { RETVAL_NULL(); ZEPHIR_MM_RESTORE(); return; }

/* Globals functions */
int zephir_get_global(zval *arr, const char *global, unsigned int global_length);
int zephir_get_global_fast(zval *arr, zend_string *name);
int zephir_set_global(const char *global, unsigned int global_length, zval *value);
int zephir_set_global_fast(zend_string *name, zval *value);

/* Count */
void zephir_fast_count(zval *result, zval *array);
int zephir_fast_count_ev(zval *array);
int zephir_fast_count_int(zval *value);

int zephir_is_callable(zval *var);
int zephir_verify_callable_arg(zval *arg, uint32_t arg_num, bool nullable);
int zephir_verify_type_arg(zval *arg, uint32_t arg_num, int type, bool nullable);
int zephir_is_scalar(zval *var);

int zephir_function_exists(const zval *function_name);
int zephir_function_exists_ex(const char *func_name, unsigned int func_len);

zend_class_entry* zephir_get_internal_ce(const char *class_name, unsigned int class_name_len);

/* types */
void zephir_gettype(zval *return_value, zval *arg);

/* Utils functions */
static inline int zephir_maybe_separate_zval(zval* z)
{
	if (!Z_REFCOUNTED_P(z) || (Z_REFCOUNT_P(z) > 1 && !Z_ISREF_P(z))) {
		if (!(Z_TYPE_P(z) == IS_ARRAY && !Z_REFCOUNTED_P(z))) {
			Z_DELREF_P(z);
		}
		zval_copy_ctor_func(z);
		return 1;
	}

	return 0;
}

#define ZEPHIR_SET_SYMBOL(symbol_table, name, value) { \
	Z_TRY_ADDREF_P(value); \
	zend_hash_str_update(symbol_table, name, sizeof(name) - 1, value); \
}

/* Fetch Parameters */
int zephir_fetch_parameters(int num_args, int required_args, int optional_args, ...);

/** Low overhead parse/fetch parameters */
#define zephir_fetch_params(memory_grow, required_params, optional_params, ...) \
	if (zephir_fetch_parameters(ZEND_NUM_ARGS(), required_params, optional_params, __VA_ARGS__) == FAILURE) { \
		if (memory_grow) { \
			RETURN_MM_NULL(); \
		} else { \
			RETURN_NULL(); \
		} \
	}

#define zephir_fetch_params_without_memory_grow(required_params, optional_params, ...) \
	if (zephir_fetch_parameters(ZEND_NUM_ARGS(), required_params, optional_params, __VA_ARGS__) == FAILURE) { \
		RETURN_NULL(); \
	}

/* Fetch the fixed (leading) parameters of a variadic method. Unlike
 * zephir_fetch_parameters() this does not reject calls that pass more
 * arguments than declared; the extra arguments are collected separately
 * via zephir_get_args_from(). */
int zephir_fetch_parameters_variadic(int num_args, int required_args, int optional_args, ...);

#define zephir_fetch_params_variadic(memory_grow, required_params, optional_params, ...) \
	if (zephir_fetch_parameters_variadic(ZEND_NUM_ARGS(), required_params, optional_params, __VA_ARGS__) == FAILURE) { \
		if (memory_grow) { \
			RETURN_MM_NULL(); \
		} else { \
			RETURN_NULL(); \
		} \
	}

#define ZEPHIR_CREATE_OBJECT(obj, class_type) \
	{ \
		zend_object *object = zend_objects_new(class_type); \
		ZVAL_UNDEF(obj); \
		ZVAL_OBJ(obj, object); \
		object_properties_init(object, class_type); \
	}

/**
 * Makes a reference of a local for the length of a call. A callee that kept a
 * hold of it, a bound parameter for one, keeps the reference; the local goes
 * back to a plain value either way (#609).
 */
#define ZEPHIR_MAKE_REF(obj) ZVAL_NEW_REF(obj, obj);
#define ZEPHIR_UNREF(obj) do { \
		if (Z_ISREF_P(obj)) { \
			zend_unwrap_reference(obj); \
		} \
	} while (0)

/**
 * Makes a reference of what a PH_WRITE fetch or `&o->p` gave, which already is
 * one unless an ArrayAccess object returned it by value. The temporary owns it
 * either way, and zephir_reference_release() lets go of it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2682
 */
#define ZEPHIR_MAKE_WRITE_REF(obj) do { \
		if (!Z_ISREF_P(obj)) { \
			ZVAL_NEW_REF(obj, obj); \
		} \
	} while (0)

#define ZEPHIR_GET_CONSTANT(return_value, const_name) do { \
	zval *_constant_ptr = zend_get_constant_str(SL(const_name)); \
	if (_constant_ptr == NULL) { \
	    zval _null; \
		ZVAL_NULL(&_null); \
		ZVAL_COPY(return_value, &_null); \
		zval_ptr_dtor(&_null); \
	} else { \
	    ZVAL_COPY(return_value, _constant_ptr); \
	} \
} while(0)

zend_result zephir_default_value(zval *result, const char *code, zend_class_entry *scope, uint32_t type, uint32_t arg_num);

/**
 * A string owned by the module for the life of the process: persistent,
 * hashed, and marked interned so that nothing addrefs or releases it, also
 * when it is made during a request. See kernel/main.c.
 */
zend_string *zephir_persist_string(const char *val, size_t len);

/**
 * The one string of the process that holds `val`, made with
 * zephir_persist_string() the first time any code asks for it. See
 * kernel/main.c.
 */
zend_string *zephir_intern_string(const char *val, size_t len);

/**
 * A literal array key, property name or superglobal name, made once for the
 * process instead of on each use. `site` is a slot of the C function that
 * uses it, declared `ZEND_TLS zend_string *`; the generated code passes the
 * literal itself, so the C compiler measures it, escapes and NUL bytes
 * included.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2794
 */
#define ZEPHIR_INTERNED(site, literal) \
	(EXPECTED((site) != NULL) ? (site) : ((site) = zephir_intern_string((literal), sizeof(literal) - 1)))

/* Declare class constants */
int zephir_declare_class_constant(zend_class_entry *ce, const char *name, size_t name_length, zval *value);
int zephir_declare_class_constant_array(zend_class_entry *ce, const char *name, size_t name_length, zval *value);
int zephir_declare_class_constant_null(zend_class_entry *ce, const char *name, size_t name_length);
int zephir_declare_class_constant_long(zend_class_entry *ce, const char *name, size_t name_length, zend_long value);
int zephir_declare_class_constant_bool(zend_class_entry *ce, const char *name, size_t name_length, zend_bool value);
int zephir_declare_class_constant_double(zend_class_entry *ce, const char *name, size_t name_length, double value);
int zephir_declare_class_constant_stringl(zend_class_entry *ce, const char *name, size_t name_length, const char *value, size_t value_length);
int zephir_declare_class_constant_string(zend_class_entry *ce, const char *name, size_t name_length, const char *value);

/* Declare a class property whose default is an array (persisted immutable, e.g. on a trait ce) */
int zephir_declare_property_array(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type);

/* Declare a class property carrying a PHP type (issue #2608). `type_mask` is a
 * MAY_BE_* bitmask (with MAY_BE_NULL folded in for `?type`); when `class_name`
 * is non-NULL the property is a class type resolved lazily by the engine. */
zend_property_info *zephir_declare_typed_property(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type, uint32_t type_mask, const char *class_name, size_t class_name_length);

/* Declare a union-typed class property (issue #2613), e.g. `int | float` or
 * `<A> | <B> | null`. `type_mask` carries the scalar/null MAY_BE_* bits; the
 * `num_classes` class names (0, 1 or many) form the object part of the union. */
zend_property_info *zephir_declare_typed_property_union(zend_class_entry *ce, const char *name, size_t name_length, zval *value, int access_type, uint32_t type_mask, const char **class_names, uint32_t num_classes);

/* Checks a union-typed argument against the method's own arg-info and coerces
 * it in place the way the engine checks a PHP parameter. Throws the argument
 * TypeError and returns 0 when it does not fit. */
int zephir_verify_union_arg(zval *arg, uint32_t arg_num);
int zephir_verify_variadic_args(uint32_t skip, int type);

/* Four of PHP's own attributes get their behaviour from a compile-time
 * validator in Zend/zend_attributes.c, which only runs while the engine
 * compiles userland code. A Zephir class is registered at MINIT, so the
 * validator never runs and merely attaching the attribute would do nothing:
 * the matching ZEND_ACC_* flag has to be set too. That is what gen_stub.php
 * emits for php-src's own internal classes.
 *
 * Each flag is defined as 0 on the versions where the attribute does not
 * exist, so the generated C stays version-independent and zephir_mark_*_flags()
 * with 0 is a no-op — Zephir must not be more deprecating than the PHP it runs
 * on.
 *
 * `#[\Override]` is deliberately absent: ZEND_ACC_OVERRIDE is checked by a
 * user-class-only path that asserts the function is not internal, so setting it
 * here would trip that assert in a debug build. It is enforced at compile time
 * instead. */
#if PHP_VERSION_ID >= 80200
# define ZEPHIR_ATTR_ALLOW_DYNAMIC_PROPERTIES ZEND_ACC_ALLOW_DYNAMIC_PROPERTIES
#else
# define ZEPHIR_ATTR_ALLOW_DYNAMIC_PROPERTIES 0
#endif

#if PHP_VERSION_ID >= 80400
# define ZEPHIR_ATTR_DEPRECATED ZEND_ACC_DEPRECATED
#else
# define ZEPHIR_ATTR_DEPRECATED 0
#endif

#if PHP_VERSION_ID >= 80500
# define ZEPHIR_ATTR_NODISCARD ZEND_ACC_NODISCARD
#else
# define ZEPHIR_ATTR_NODISCARD 0
#endif

void zephir_mark_class_flags(zend_class_entry *ce, uint32_t flags);
void zephir_mark_method_flags(zend_class_entry *ce, const char *method, size_t method_length, uint32_t flags);
void zephir_mark_class_constant_flags(zend_class_entry *ce, const char *constant, size_t constant_length, uint32_t flags);

/* Attach a PHP attribute (`#[Foo(...)]`) to a class registered at MINIT, or to
 * one of its members (issue #2466).
 *
 * The attribute CLASS is never looked up: the engine stores a plain name and
 * resolves it lazily at reflection time, so an attribute may name a userland
 * class this extension has never seen. `method` is the LOWERCASED method name,
 * as interned in ce->function_table; `offset` is the 0-based declared parameter
 * position (the engine's `+ 1` is applied for us).
 *
 * Every helper tolerates a missing target, warns and returns NULL, which
 * zephir_attribute_set_arg() then absorbs. */
zend_attribute *zephir_add_class_attribute(zend_class_entry *ce, const char *name, size_t name_length, uint32_t argc);
zend_attribute *zephir_add_method_attribute(zend_class_entry *ce, const char *method, size_t method_length, const char *name, size_t name_length, uint32_t argc);
zend_attribute *zephir_add_parameter_attribute(zend_class_entry *ce, const char *method, size_t method_length, uint32_t offset, const char *name, size_t name_length, uint32_t argc);
zend_attribute *zephir_add_property_attribute(zend_class_entry *ce, const char *property, size_t property_length, const char *name, size_t name_length, uint32_t argc);
zend_attribute *zephir_add_class_constant_attribute(zend_class_entry *ce, const char *constant, size_t constant_length, const char *name, size_t name_length, uint32_t argc);

/* Attach a PHP attribute to a module function, or to one of its parameters.
 * `function` is the LOWERCASED name as interned in CG(function_table), which
 * for a namespaced function is `<ns>\<name>`. Safe to call from MINIT: the
 * engine registers a module's functions in zend_register_module_ex(), before
 * zend_startup_module_ex() calls MINIT. */
zend_attribute *zephir_add_function_attribute(const char *function, size_t function_length, const char *name, size_t name_length, uint32_t argc);
zend_attribute *zephir_add_function_parameter_attribute(const char *function, size_t function_length, uint32_t offset, const char *name, size_t name_length, uint32_t argc);
void zephir_mark_function_flags(const char *function, size_t function_length, uint32_t flags);

/* Write one argument of an attribute record. A non-NULL `name` makes it a named
 * argument. `value` is a request-memory zval built by the generated code; it is
 * consumed. */
void zephir_attribute_set_arg(zend_attribute *attr, uint32_t offset, const char *name, size_t name_length, zval *value);

int zephir_is_php_version(unsigned int id);

/** Method declaration for API generation */
#define ZEPHIR_DOC_METHOD(class_name, method)

#ifndef ZEPHIR_RELEASE
#define ZEPHIR_DEBUG_PARAMS , const char *file, int line
#define ZEPHIR_DEBUG_PARAMS_DUMMY , "", 0
#else
#define ZEPHIR_DEBUG_PARAMS , const char *file, int line
#define ZEPHIR_DEBUG_PARAMS_DUMMY , "", 0
#endif

void zephir_get_args(zval* return_value);
void zephir_get_arg(zval* return_value, zend_long idx);

/* Collect the arguments starting at the 0-based index `skip` into an array.
 * Used to populate the array of a variadic parameter from the trailing
 * arguments that follow the fixed (declared) parameters. */
void zephir_get_args_from(zval* return_value, uint32_t skip);
void zephir_get_reference_args_from(zval* return_value, uint32_t skip);

void zephir_module_init();
void zephir_module_shutdown(void);

/**
 * Update handler for an extension global declared as `char` or `uchar`.
 *
 * The engine exports no handler writing a single character: the stock set
 * covers bool, zend_long, double, char* and zend_string* only. ext/soap's
 * OnUpdateCacheMode is the same four lines for the same reason.
 */
ZEND_INI_MH(zephir_OnUpdateChar);

/**
 * Has the engine put the value of a directive back into the global it backs
 * when the request ends, after globals_set() wrote that global.
 *
 * REGISTER_INI_ENTRIES() seeds every INI-backed global at MINIT, and the
 * engine restores whatever ini_set() changed at request shutdown. It cannot
 * see globals_set(), which writes the struct member directly, so that value
 * would survive into the next request (#2449). This hands the entry to the
 * engine the way PHP's own error_reporting() does for EG(error_reporting):
 * listed in EG(modified_ini_directives), with its current value as the one
 * to restore. zend_ini_deactivate() then runs its on_modify handler with that
 * value after every RSHUTDOWN, and ini_restore() does it at once. The
 * directive's value is left alone, so ini_get() keeps reporting it (#2725).
 *
 * An entry already listed, by an earlier call or by ini_set(), needs nothing
 * more. The entry is looked up by name on the first call of the thread only
 * and kept in *entry, so a request that never calls globals_set() pays
 * nothing, and one that does pays a lookup per directive per thread.
 *
 * @param entry  the entry, kept per thread; NULL until the first call
 * @param name   directive name
 * @param length its length
 * @see https://github.com/zephir-lang/zephir/issues/2801
 */
void zephir_ini_mark_modified(zend_ini_entry **entry, const char *name, size_t length);

/**
 * globals_set() for an extension global declared as `string`.
 *
 * The member is a `char *` that OnUpdateString points into its ini entry, and
 * that value belongs to the engine. So the converted value is copied into
 * `*owned`, which is the extension's own, and the member is pointed at the
 * copy. The previous copy is freed here, the last one by
 * zephir_globals_release_string().
 *
 * The copy is persistent because a `module` global keeps it across requests,
 * and a request global must never point at request memory once ZendMM has
 * reclaimed it. A plain buffer rather than a zend_string: refcounting a
 * persistent string during a request trips zend.rc_debug.
 *
 * The value is converted as `(string)` does in PHP. When that throws (an
 * object without __toString(), or a warning an error handler turned into an
 * exception) nothing is written, and the caller checks EG(exception).
 *
 * @see https://github.com/zephir-lang/zephir/issues/2725
 */
void zephir_globals_set_string(char **member, char **owned, zval *value);

/**
 * Frees the copy zephir_globals_set_string() keeps for a `string` global.
 * Called for every such global when the module globals are destroyed.
 */
void zephir_globals_release_string(char **owned);

/**
 * globals_set() for an extension global declared as `hash`.
 *
 * The member is NULL or holds one reference to a request array, which may be
 * shared with PHP variables: C code writing to the table must separate it
 * first when GC_REFCOUNT() > 1, release it with zend_array_release(), and put
 * NULL back when it frees it itself.
 *
 * null puts the member back to NULL, its only valid default. Any other value
 * is converted as `(array)` does in PHP. An immutable table (`[]`, an opcache
 * literal) is copied, so C never receives one it cannot write to.
 *
 * The new table is stored before the old one is released, as PHP assigns
 * before freeing the old value, so a destructor that runs then reads the new
 * one. The caller checks EG(exception): the conversion and that destructor
 * can both throw.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2726
 */
void zephir_globals_set_hash(HashTable **member, zval *value);

/**
 * globals_get() for an extension global declared as `hash`: null while the
 * member is NULL, otherwise the table itself, shared copy-on-write.
 */
void zephir_globals_get_hash(zval *result, HashTable *member);

/**
 * Releases the table a `hash` global holds and puts it back to NULL. Called
 * for every request `hash` global at the end of the request.
 */
void zephir_globals_release_hash(HashTable **member);

/**
 * Z_PARAM_ARRAY(dest) expands to a call to zend_parse_arg_array(_arg, &dest, ...).
 * The inline function has taken `zval **dest` since at least PHP 7.0, so the
 * variable passed to the macro must be a `zval *` for `&dest` to have the
 * correct type. Zephir always emits a `<name>_param` companion of type `zval *`
 * for array parameters; we forward that here.
 *
 * Historical note: previous versions of this header conditionally selected
 * between `dest` (a `zval` value) and `dest_ptr` (a `zval *`) based on a
 * config.m4 autoconf probe (`ZEPHIR_ARRAY_PARAM_DOUBLE_PTR`). The `dest`
 * branch was always wrong — the underlying signature has been `zval **dest`
 * since PHP 7.0 — but it only surfaced as a warning once GCC 14 promoted
 * `-Wincompatible-pointer-types` to default-on. Downstream projects that
 * ship a stale `config.m4` (e.g. cphalcon) didn't get the probe defined and
 * fell into the broken branch, producing hundreds of warnings on PHP 8.5
 * (see https://github.com/zephir-lang/zephir/issues/2462).
 *
 * The probe is no longer needed and has been removed from
 * templates/engine/config.m4. The legacy `ZEPHIR_ARRAY_PARAM_DOUBLE_PTR`
 * macro is now a no-op — if a stale generated `config.m4` still emits it,
 * the definition is harmless.
 */
#define ZEPHIR_Z_PARAM_ARRAY(dest, dest_ptr)              Z_PARAM_ARRAY(dest_ptr)
#define ZEPHIR_Z_PARAM_ARRAY_OR_NULL(dest, dest_ptr)      Z_PARAM_ARRAY_OR_NULL(dest_ptr)

/**
 * Z_PARAM_STR for a parameter the method reads from its zval, because its body
 * assigns the parameter or its default is a class constant. The argument is
 * checked and converted in place, as PHP does it.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
#define ZEPHIR_Z_PARAM_STR_EX(dest_ptr, check_null) \
	{ \
		zend_string *_zephir_str; \
		Z_PARAM_STR_EX(_zephir_str, check_null, 0) \
		dest_ptr = _arg; \
	}

#define ZEPHIR_Z_PARAM_STR(dest_ptr)          ZEPHIR_Z_PARAM_STR_EX(dest_ptr, 0)
#define ZEPHIR_Z_PARAM_STR_OR_NULL(dest_ptr)  ZEPHIR_Z_PARAM_STR_EX(dest_ptr, 1)

/**
 * Checks a `callable` parameter as PHP checks one, see
 * zephir_verify_callable_arg(). Z_PARAM_FUNC is for PHP's own functions, which
 * judge the callable from the code that calls them and word the error
 * differently.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2275
 */
#define ZEPHIR_Z_PARAM_CALLABLE_EX(dest, check_null) \
	Z_PARAM_ZVAL_EX2(dest, check_null, 0, 0) \
	if (dest && UNEXPECTED(!zephir_verify_callable_arg(dest, _i, check_null))) { \
		_error_code = ZPP_ERROR_FAILURE; \
		break; \
	}

#define ZEPHIR_Z_PARAM_CALLABLE(dest)          ZEPHIR_Z_PARAM_CALLABLE_EX(dest, 0)
#define ZEPHIR_Z_PARAM_CALLABLE_OR_NULL(dest)  ZEPHIR_Z_PARAM_CALLABLE_EX(dest, 1)

/**
 * Runs the body of a Zephir function the way PHP runs a function: in no class.
 *
 * The engine takes the scope of a frame without a class from the frame that
 * called it (zend_get_executed_scope() steps over it), so a function called
 * from a method reached that class's protected and private properties.
 * EG(fake_scope) cannot say "no class" with NULL, which means "not set", so the
 * body runs in the Closure class, the stand-in scope PHP itself gives a closure
 * bound to an object without a class: final, with no parent and no properties,
 * it reaches only what code in no class reaches. zephir_get_calling_scope()
 * reads it back as no class. A call the body makes from here gets a clean
 * EG(fake_scope) from zend_call_function().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2784
 */
#define ZEPHIR_RUN_FUNCTION_BODY(body) \
	do { \
		const zend_class_entry *zephir_outer_scope = EG(fake_scope); \
		EG(fake_scope) = zend_ce_closure; \
		body(INTERNAL_FUNCTION_PARAM_PASSTHRU); \
		EG(fake_scope) = (zend_class_entry *) zephir_outer_scope; \
	} while (0)

#endif /* ZEPHIR_KERNEL_MAIN_H */
