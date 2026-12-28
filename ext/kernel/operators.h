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

#ifndef ZEPHIR_KERNEL_OPERATORS_H
#define ZEPHIR_KERNEL_OPERATORS_H

#include <php.h>
#include <Zend/zend.h>
#include "kernel/main.h"

#define zephir_make_printable_zval(expr, expr_copy) zend_make_printable_zval(expr, expr_copy);

/** Strict comparing */
#define ZEPHIR_IS_LONG(op1, op2)   ((Z_TYPE_P(op1) == IS_LONG && Z_LVAL_P(op1) == op2) || zephir_compare_strict_long(op1, op2))
#define ZEPHIR_IS_DOUBLE(op1, op2) ((Z_TYPE_P(op1) == IS_DOUBLE && Z_DVAL_P(op1) == op2) || zephir_compare_strict_double(op1, op2))
#define ZEPHIR_IS_STRING(op1, op2) zephir_is_equal_string(op1, op2, strlen(op2))

#define ZEPHIR_IS_LONG_IDENTICAL(op1, op2)   (Z_TYPE_P(op1) == IS_LONG && Z_LVAL_P(op1) == op2)
#define ZEPHIR_IS_DOUBLE_IDENTICAL(op1, op2) (Z_TYPE_P(op1) == IS_DOUBLE && Z_DVAL_P(op1) == op2)
#define ZEPHIR_IS_STRING_IDENTICAL(op1, op2) (Z_TYPE_P(op1) == IS_STRING && zephir_compare_strict_string(op1, op2, strlen(op2)))
#define ZEPHIR_IS_BOOL_IDENTICAL(op1, op2) ((Z_TYPE_P(op1) == IS_FALSE || Z_TYPE_P(op1) == IS_TRUE) && zephir_compare_strict_bool(op1, op2))

#define ZEPHIR_IS_NULL(var) (Z_TYPE_P(var) == IS_NULL)
#define ZEPHIR_IS_EQUAL_NULL(var) (Z_TYPE_P(var) <= IS_FALSE || zephir_is_equal_null(var))

/** strict boolean comparison */
#define ZEPHIR_IS_FALSE(var)       ((Z_TYPE_P(var) == IS_FALSE) || zephir_compare_strict_bool(var, 0))
#define ZEPHIR_IS_TRUE(var)        ((Z_TYPE_P(var) == IS_TRUE) || zephir_compare_strict_bool(var, 1))
#define ZEPHIR_IS_FALSE_IDENTICAL(var)       (Z_TYPE_P(var) == IS_FALSE)
#define ZEPHIR_IS_TRUE_IDENTICAL(var)        (Z_TYPE_P(var) == IS_TRUE)

#define ZEPHIR_IS_NOT_FALSE(var)   ((Z_TYPE_P(var) != IS_TRUE && Z_TYPE_P(var) != IS_FALSE) || Z_TYPE_P(var) == IS_TRUE)
#define ZEPHIR_IS_NOT_TRUE(var)    ((Z_TYPE_P(var) != IS_TRUE && Z_TYPE_P(var) != IS_FALSE) || Z_TYPE_P(var) == IS_FALSE)
#define ZEPHIR_IS_BOOL(op1, op2) zephir_compare_strict_bool(op1, op2)
#define ZEPHIR_IS_BOOL_VALUE(op1, op2) zephir_compare_strict_bool(op1, op2)

/** SQL null empty **/
#define ZEPHIR_IS_EMPTY(var)       (Z_TYPE_P(var) == IS_NULL || ZEPHIR_IS_FALSE(var) || (Z_TYPE_P(var) == IS_STRING && !Z_STRLEN_P(var)) || !zend_is_true(var))
#define ZEPHIR_IS_NOT_EMPTY(var)   (!ZEPHIR_IS_EMPTY(var))

/**
 * Truthiness of a native double, as PHP's zend_is_true() gives it: PHP 8.5
 * and later warn when a NAN is coerced to bool.
 */
static zend_always_inline zend_bool zephir_is_true_double(double value)
{
#if PHP_VERSION_ID >= 80500
	if (UNEXPECTED(zend_isnan(value))) {
		zend_nan_coerced_to_type_warning(_IS_BOOL);
	}
#endif
	return value != 0.0;
}

/** Is scalar */
#define ZEPHIR_IS_SCALAR(var)      (!ZEPHIR_IS_NOT_SCALAR(var))
#define ZEPHIR_IS_NOT_SCALAR(var)  (Z_TYPE_P(var) == IS_NULL || Z_TYPE_P(var) == IS_ARRAY || Z_TYPE_P(var) == IS_OBJECT || Z_TYPE_P(var) == IS_RESOURCE)

/** Equals/Identical */
#define ZEPHIR_IS_EQUAL(op1, op2)      zephir_is_equal(op1, op2)
#define ZEPHIR_IS_IDENTICAL(op1, op2)  zephir_is_identical(op1, op2)

/** Greater/Smaller equals */
#define ZEPHIR_LE(op1, op2)       zephir_less_equal(op1, op2)
#define ZEPHIR_LE_LONG(op1, op2)  ((Z_TYPE_P(op1) == IS_LONG && Z_LVAL_P(op1) <= op2) || zephir_less_equal_long(op1, op2))
#define ZEPHIR_LE_DOUBLE(op1, op2)  ((Z_TYPE_P(op1) == IS_DOUBLE && Z_DVAL_P(op1) <= op2) || zephir_less_equal_double(op1, op2))
#define ZEPHIR_GE(op1, op2)       zephir_greater_equal(op1, op2)
#define ZEPHIR_GE_LONG(op1, op2)  zephir_greater_equal_long(op1, op2)
#define ZEPHIR_GE_DOUBLE(op1, op2)  zephir_greater_equal_double(op1, op2)
#define ZEPHIR_LT(op1, op2)       ((Z_TYPE_P(op1) == IS_LONG && Z_TYPE_P(op2) == IS_LONG) ? Z_LVAL_P(op1) < Z_LVAL_P(op2) : zephir_less(op1, op2))
#define ZEPHIR_LT_LONG(op1, op2)  ((Z_TYPE_P(op1) == IS_LONG && Z_LVAL_P(op1) < op2) || zephir_less_long(op1, op2))
#define ZEPHIR_LT_DOUBLE(op1, op2)  ((Z_TYPE_P(op1) == IS_DOUBLE && Z_DVAL_P(op1) < op2) || zephir_less_double(op1, op2))
#define ZEPHIR_GT(op1, op2)       zephir_greater(op1, op2)
#define ZEPHIR_GT_LONG(op1, op2)  ((Z_TYPE_P(op1) == IS_LONG && Z_LVAL_P(op1) > op2) || zephir_greater_long(op1, op2))
#define ZEPHIR_GT_DOUBLE(op1, op2)  ((Z_TYPE_P(op1) == IS_DOUBLE && Z_DVAL_P(op1) > op2) || zephir_greater_double(op1, op2))

/*
 * A char compared with a string is that 1-character string, as PHP's
 * `$s[$i] == "c"`; compared with any other value it is its byte (#2773).
 */
#define ZEPHIR_IS_CHAR(op1, op2)            zephir_is_equal_char(op1, op2)
#define ZEPHIR_IS_CHAR_IDENTICAL(op1, op2)  zephir_is_identical_char(op1, op2)
#define ZEPHIR_LT_CHAR(op1, op2)            zephir_less_char(op1, op2)
#define ZEPHIR_LE_CHAR(op1, op2)            zephir_less_equal_char(op1, op2)
#define ZEPHIR_GT_CHAR(op1, op2)            zephir_greater_char(op1, op2)
#define ZEPHIR_GE_CHAR(op1, op2)            zephir_greater_equal_char(op1, op2)

#define ZEPHIR_STRING_OFFSET(op1, index) ((index >= 0 && index < Z_STRLEN_P(op1)) ? Z_STRVAL_P(op1)[index] : '\0')

/*
 * A PHP integer is a `zend_long`, i.e. `int64_t` on every 64-bit target. A C
 * `long` is 64-bit under LP64 (Linux, macOS) but 32-bit under LLP64 (Windows
 * x64), so a prototype spelling `long` truncates every value the compiler
 * routes through it -- and does so only on Windows, where no CI leg of this
 * repo can see it.
 *
 * Keep `zend_long`/`zend_ulong` in every signature that carries a PHP integer.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2666
 */

/* concatenation */
void zephir_concat_self(zval *left, zval *right);
void zephir_concat_self_str(zval *left, const char *right, int right_length);
void zephir_concat_self_long(zval *left, const zend_long right);
void zephir_concat_self_char(zval *left, unsigned char right);
void zephir_concat_self_double(zval *left, const double right);
void zephir_concat_self_bool(zval *left, const zend_bool right);

/** Strict comparing */
int zephir_compare_strict_string(zval *op1, const char *op2, int op2_length);
int zephir_compare_strict_long(zval *op1, zend_long op2);

/** Operator functions */
int zephir_add_function_ex(zval *result, zval *op1, zval *op2);
int zephir_and_function(zval *result, zval *left, zval *right);
int zephir_negate(zval *result, zval *op);

/** Bitwise functions */
int zephir_bitwise_and_function(zval *result, zval *op1, zval *op2);
int zephir_bitwise_or_function(zval *result, zval *op1, zval *op2);
int zephir_bitwise_xor_function(zval *result, zval *op1, zval *op2);
int zephir_shift_left_function(zval *result, zval *op1, zval *op2);
int zephir_shift_right_function(zval *result, zval *op1, zval *op2);

/** Strict comparing */
int zephir_compare_strict_string(zval *op1, const char *op2, int op2_length);
int zephir_compare_strict_long(zval *op1, zend_long op2);
int zephir_compare_strict_double(zval *op1, double op2);
int zephir_compare_strict_bool(zval *op1, zend_bool op2);

void zephir_cast(zval *result, zval *var, uint32_t type);
void zephir_convert_to_object(zval *op);
zend_long zephir_get_intval_ex(const zval *op);
zend_long zephir_get_charval_ex(const zval *op);
double zephir_get_doubleval_ex(const zval *op);
zend_bool zephir_get_boolval_ex(zval *op);

int zephir_is_numeric_ex(const zval *op);

int zephir_is_equal(zval *op1, zval *op2);
int zephir_is_equal_null(zval *op);
int zephir_is_identical(zval *op1, zval *op2);

int zephir_less(zval *op1, zval *op2);
int zephir_less_long(zval *op1, zend_long op2);
int zephir_less_double(zval *op1, double op2);

int zephir_greater(zval *op1, zval *op2);
int zephir_greater_long(zval *op1, zend_long op2);
int zephir_greater_double(zval *op1, double op2);

int zephir_less_equal(zval *op1, zval *op2);
int zephir_less_equal_long(zval *op1, zend_long op2);
int zephir_less_equal_double(zval *op1, double op2);

int zephir_greater_equal(zval *op1, zval *op2);
int zephir_greater_equal_long(zval *op1, zend_long op2);
int zephir_greater_equal_double(zval *op1, double op2);

int zephir_is_equal_string(zval *op1, const char *op2, size_t op2_length);

int zephir_is_equal_char(zval *op1, zend_long op2);
int zephir_is_identical_char(zval *op1, zend_long op2);
int zephir_less_char(zval *op1, zend_long op2);
int zephir_less_equal_char(zval *op1, zend_long op2);
int zephir_greater_char(zval *op1, zend_long op2);
int zephir_greater_equal_char(zval *op1, zend_long op2);

/*
 * PHP's `/`: an exact integer quotient is an int, anything else a float. The
 * zval operand variants go through div_function(), so a TypeError or a
 * DivisionByZeroError is the one PHP throws.
 */
void zephir_div_long_long(zval *result, zend_long op1, zend_long op2);
void zephir_div_zval_long(zval *result, zval *op1, zend_long op2);
void zephir_div_long_zval(zval *result, zend_long op1, zval *op2);
void zephir_div_zval_double(zval *result, zval *op1, double op2);
void zephir_div_double_zval(zval *result, double op1, zval *op2);

/*
 * `/` for a C double result: a double operand, or two integers whose consumer
 * is a C double. A zero divisor throws DivisionByZeroError, as PHP 8 does; the
 * helper still returns 0 because it has no way to abort its caller, so the
 * generated code checks for the exception right after the call.
 */
double zephir_safe_div_long_long(zend_long op1, zend_long op2);
double zephir_safe_div_long_double(zend_long op1, double op2);
double zephir_safe_div_double_long(double op1, zend_long op2);
double zephir_safe_div_double_double(double op1, double op2);

/*
 * PHP's `%` converts both operands to `zend_long` and yields a `zend_long`.
 * A `-1` divisor short-circuits to 0: `PHP_INT_MIN % -1` overflows and raises
 * SIGFPE on x86, which is why php-src special-cases it in mod_function().
 */
zend_long zephir_safe_mod_long_long(zend_long op1, zend_long op2);
zend_long zephir_safe_mod_long_double(zend_long op1, double op2);
zend_long zephir_safe_mod_double_long(double op1, zend_long op2);
zend_long zephir_safe_mod_double_double(double op1, double op2);

/*
 * PHP's `<<` and `>>` on native integers: a count of the integer width or more
 * yields 0 (or -1 for a negative `>>`) and a negative count throws
 * ArithmeticError, where a C shift is undefined.
 */
zend_long zephir_safe_shift_left_long(zend_long op1, zend_long op2);
zend_long zephir_safe_shift_right_long(zend_long op1, zend_long op2);

/*
 * `%` with a zval operand goes through mod_function(), so a TypeError or a
 * DivisionByZeroError is the one PHP throws.
 */
void zephir_mod_zval_long(zval *result, zval *op1, zend_long op2);
void zephir_mod_long_zval(zval *result, zend_long op1, zval *op2);
void zephir_mod_zval_double(zval *result, zval *op1, double op2);
void zephir_mod_double_zval(zval *result, double op1, zval *op2);

#define zephir_get_numberval(z) (Z_TYPE_P(z) == IS_LONG ? Z_LVAL_P(z) : zephir_get_doubleval(z))
#define zephir_get_intval(z) (Z_TYPE_P(z) == IS_LONG ? Z_LVAL_P(z) : zephir_get_intval_ex(z))
#define zephir_get_doubleval(z) (Z_TYPE_P(z) == IS_DOUBLE ? Z_DVAL_P(z) : zephir_get_doubleval_ex(z))
#define zephir_get_boolval(z) (Z_TYPE_P(z) == IS_TRUE ? 1 : (Z_TYPE_P(z) == IS_FALSE ? 0 : zephir_get_boolval_ex(z)))
#define zephir_get_charval(z) (Z_TYPE_P(z) == IS_LONG ? Z_LVAL_P(z) : zephir_get_charval_ex(z))

#if PHP_VERSION_ID >= 80300
#define zephir_add_function(result, left, right) add_function(result, left, right)
#else
#define zephir_add_function(result, left, right) fast_add_function(result, left, right)
#endif
#define zephir_sub_function(result, left, right) sub_function(result, left, right)
#define zephir_pow_function(result, op1, op2) pow_function(result, op1, op2)

/**
 * `+`, `-` and `*` of two ints as PHP computes them: an overflow gives the
 * float of the exact result. The integers are passed by value, so the result
 * may be the zval one of them was read from.
 *
 * `+` and `-` compare op1 with the limit op2 leaves before they compute, so
 * no step can overflow. The engine's portable path computes first and tests
 * the sign of the result, and MSVC 19.29 (VS 2019) drops that test once an
 * operand is a known constant, in the signed form of the engine headers
 * before PHP 8.3.18 as well as in the unsigned form of php-src GH-17666.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2800
 */
static zend_always_inline void zephir_add_long_long(zval *result, zend_long op1, zend_long op2)
{
	if (UNEXPECTED(op2 > 0 ? op1 > ZEND_LONG_MAX - op2 : op1 < ZEND_LONG_MIN - op2)) {
		ZVAL_DOUBLE(result, (double) op1 + (double) op2);
		return;
	}

	ZVAL_LONG(result, op1 + op2);
}

static zend_always_inline void zephir_sub_long_long(zval *result, zend_long op1, zend_long op2)
{
	if (UNEXPECTED(op2 > 0 ? op1 < ZEND_LONG_MIN + op2 : op1 > ZEND_LONG_MAX + op2)) {
		ZVAL_DOUBLE(result, (double) op1 - (double) op2);
		return;
	}

	ZVAL_LONG(result, op1 - op2);
}

static zend_always_inline void zephir_mul_long_long(zval *result, zend_long op1, zend_long op2)
{
	zend_long overflow;

	ZEND_SIGNED_MULTIPLY_LONG(op1, op2, Z_LVAL_P(result), Z_DVAL_P(result), overflow);
	Z_TYPE_INFO_P(result) = overflow ? IS_DOUBLE : IS_LONG;
}

/**
 * `+`, `-` and `*` of a zval and a native integer. A zval holding an int is
 * computed inline as above. Any other value goes to PHP's operator with the
 * operands in the same order, which throws or warns as PHP does.
 */
static zend_always_inline void zephir_add_zval_long(zval *result, zval *op1, zend_long op2)
{
	zval right;

	if (EXPECTED(Z_TYPE_P(op1) == IS_LONG)) {
		zephir_add_long_long(result, Z_LVAL_P(op1), op2);
		return;
	}

	ZVAL_LONG(&right, op2);
	zephir_add_function(result, op1, &right);
}

static zend_always_inline void zephir_add_long_zval(zval *result, zend_long op1, zval *op2)
{
	zval left;

	if (EXPECTED(Z_TYPE_P(op2) == IS_LONG)) {
		zephir_add_long_long(result, op1, Z_LVAL_P(op2));
		return;
	}

	ZVAL_LONG(&left, op1);
	zephir_add_function(result, &left, op2);
}

static zend_always_inline void zephir_sub_zval_long(zval *result, zval *op1, zend_long op2)
{
	zval right;

	if (EXPECTED(Z_TYPE_P(op1) == IS_LONG)) {
		zephir_sub_long_long(result, Z_LVAL_P(op1), op2);
		return;
	}

	ZVAL_LONG(&right, op2);
	zephir_sub_function(result, op1, &right);
}

static zend_always_inline void zephir_sub_long_zval(zval *result, zend_long op1, zval *op2)
{
	zval left;

	if (EXPECTED(Z_TYPE_P(op2) == IS_LONG)) {
		zephir_sub_long_long(result, op1, Z_LVAL_P(op2));
		return;
	}

	ZVAL_LONG(&left, op1);
	zephir_sub_function(result, &left, op2);
}

static zend_always_inline void zephir_mul_zval_long(zval *result, zval *op1, zend_long op2)
{
	zval right;

	if (EXPECTED(Z_TYPE_P(op1) == IS_LONG)) {
		zephir_mul_long_long(result, Z_LVAL_P(op1), op2);
		return;
	}

	ZVAL_LONG(&right, op2);
	mul_function(result, op1, &right);
}

static zend_always_inline void zephir_mul_long_zval(zval *result, zend_long op1, zval *op2)
{
	zval left;

	if (EXPECTED(Z_TYPE_P(op2) == IS_LONG)) {
		zephir_mul_long_long(result, op1, Z_LVAL_P(op2));
		return;
	}

	ZVAL_LONG(&left, op1);
	mul_function(result, &left, op2);
}

/**
 * `++` and `--` of a zval: an int in place, as the engine's own handlers do,
 * anything else through PHP's increment_function() / decrement_function().
 *
 * @see https://github.com/zephir-lang/zephir/issues/2800
 */
static zend_always_inline zend_result zephir_increment(zval *var)
{
	if (EXPECTED(Z_TYPE_P(var) == IS_LONG)) {
		fast_long_increment_function(var);
		return SUCCESS;
	}

	return increment_function(var);
}

static zend_always_inline zend_result zephir_decrement(zval *var)
{
	if (EXPECTED(Z_TYPE_P(var) == IS_LONG)) {
		fast_long_decrement_function(var);
		return SUCCESS;
	}

	return decrement_function(var);
}

/* `z += v`, matching PHP's `+` for every operand type.
   - array + array: in-place union (SEPARATE_ARRAY for copy-on-write, then merge
     without overwriting existing keys). This is PHP's own array-union algorithm
     and stays O(n) amortized when accumulating, instead of duplicating z each step.
   - anything else: compute into a separate tmp then replace z, so the numeric
     writeback covers all result types without add_function result==op1 aliasing. */
#define ZEPHIR_ADD_ASSIGN(z, v)  \
	{  \
		if (Z_TYPE_P(z) == IS_ARRAY && Z_TYPE_P(v) == IS_ARRAY) {  \
			SEPARATE_ARRAY(z);  \
			zend_hash_merge(Z_ARRVAL_P(z), Z_ARRVAL_P(v), (copy_ctor_func_t) zval_add_ref, 0);  \
		} else {  \
			zval tmp;  \
			ZVAL_NULL(&tmp);  \
			if (add_function(&tmp, z, v) == SUCCESS) {  \
				zval_ptr_dtor(z);  \
				ZVAL_COPY_VALUE(z, &tmp);  \
			}  \
		}  \
	}

/**
 * The result replaces the whole value: it can change type (int overflow to
 * float, a numeric string to a number), and a failed operation has thrown
 * and leaves the operand untouched.
 */
#define ZEPHIR_SUB_ASSIGN(z, v)  \
	{  \
		zval tmp;  \
		if (sub_function(&tmp, z, v) == SUCCESS) {  \
			zval_ptr_dtor(z);  \
			ZVAL_COPY_VALUE(z, &tmp);  \
		}  \
	}

#define ZEPHIR_MUL_ASSIGN(z, v)  \
	{  \
		zval tmp;  \
		if (mul_function(&tmp, z, v) == SUCCESS) {  \
			zval_ptr_dtor(z);  \
			ZVAL_COPY_VALUE(z, &tmp);  \
		}  \
	}

/**
 * This is previous version of zephir_get_strval()
 *
 * TODO: Find more native solution to cast a string
 */
#define zephir_cast_to_string(left, right) \
    { \
        int use_copy_right; \
        zval right_tmp; \
        if (Z_TYPE_P(right) == IS_STRING) { \
            ZEPHIR_CPY_WRT(left, right); \
        } else { \
            use_copy_right = zephir_make_printable_zval(right, &right_tmp); \
            if (use_copy_right) { \
                ZEPHIR_INIT_NVAR(left); \
                ZVAL_STRINGL(left, Z_STRVAL(right_tmp), Z_STRLEN(right_tmp)); \
                zval_ptr_dtor(&right_tmp); \
            } \
        } \
    }

/**
 * TODO: Re-visit IS_NULL check, when ZEND_PARSE_PARAMETERS_* will be in better condition in Zephir
 */
#define zephir_get_strval(left, right) \
	{ \
		int use_copy_right; \
		zval right_tmp; \
		if (Z_TYPE_P(right) == IS_STRING) { \
			ZEPHIR_CPY_WRT(left, right); \
		} else if (Z_TYPE_P(right) == IS_NULL) { \
		    ZEPHIR_INIT_VAR(left); \
		} else { \
			use_copy_right = zephir_make_printable_zval(right, &right_tmp); \
			if (use_copy_right) { \
				ZEPHIR_INIT_NVAR(left); \
				ZVAL_STRINGL(left, Z_STRVAL(right_tmp), Z_STRLEN(right_tmp)); \
				zval_ptr_dtor(&right_tmp); \
			} \
		} \
	}

#define zephir_get_arrval(returnValue, passValue) \
	{ \
		if (Z_TYPE_P(passValue) == IS_ARRAY) { \
			ZEPHIR_CPY_WRT(returnValue, passValue); \
		} else if (Z_ISNULL_P(passValue) || Z_ISUNDEF_P(passValue)) { \
			ZEPHIR_INIT_NVAR(returnValue); \
			array_init_size(returnValue, 0); \
		} else { \
			convert_to_array(passValue); \
			ZEPHIR_CPY_WRT(returnValue, passValue); \
		} \
	}

#define zephir_is_numeric(value) (Z_TYPE_P(value) == IS_LONG || Z_TYPE_P(value) == IS_DOUBLE || zephir_is_numeric_ex(value))

#define zephir_is_true(value) \
	(Z_TYPE_P(value) == IS_TRUE ? 1 : \
		(Z_TYPE_P(value) == IS_FALSE ? 0 : \
			(Z_TYPE_P(value) == IS_NULL ? 0 : \
				(Z_TYPE_P(value) == IS_LONG ? (Z_LVAL_P(value) ? 1 : 0) : \
					zend_is_true(value) \
				) \
			) \
		) \
	)


#endif
