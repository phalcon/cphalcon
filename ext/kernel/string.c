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

#include <ctype.h>

#include <php.h>
#include "php_ext.h"
#include "php_main.h"

#if PHP_VERSION_ID < 80500
#include <ext/standard/php_smart_string.h>
#endif
#include <ext/standard/php_string.h>
#if PHP_VERSION_ID < 80400
#include <ext/standard/php_rand.h>
#include <ext/standard/php_lcg.h>
#endif
#include <ext/standard/php_http.h>
#include <ext/standard/base64.h>
#include <ext/standard/md5.h>
#include <ext/standard/crc32.h>
#include <ext/standard/url.h>
#include <ext/standard/html.h>
#include <ext/date/php_date.h>

#if defined ZEPHIR_USE_PHP_PCRE && ZEPHIR_USE_PHP_PCRE
#include <ext/pcre/php_pcre.h>
#endif

#include "kernel/main.h"
#include "kernel/memory.h"
#include "kernel/string.h"
#include "kernel/operators.h"
#include "kernel/fcall.h"

#include <Zend/zend_exceptions.h>

#define PH_RANDOM_ALNUM 0
#define PH_RANDOM_ALPHA 1
#define PH_RANDOM_HEXDEC 2
#define PH_RANDOM_NUMERIC 3
#define PH_RANDOM_NOZERO 4

/**
 * This function is not external in the Zend API so we redeclare it here in the extension
 */
int zephir_spprintf(char **message, int max_len, char *format, ...)
{
	va_list arg;
	int len;

	va_start(arg, format);
	len = vspprintf(message, max_len, format, arg);
	va_end(arg);
	return len;
}

/**
 * Fast call to php strlen
 */
int zephir_fast_strlen_ev(zval *str)
{
	zval copy;
	int use_copy = 0, length;

	if (Z_TYPE_P(str) != IS_STRING) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	length = Z_STRLEN_P(str);
	if (use_copy) {
		zval_ptr_dtor_nogc(str);
	}

	return length;
}

/**
 * Fast call to php strtolower
 */
void zephir_fast_strtolower(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;
	char *lower_str;
	unsigned int length;

	if (Z_TYPE_P(str) != IS_STRING) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	length = Z_STRLEN_P(str);
	lower_str = estrndup(Z_STRVAL_P(str), length);
#if PHP_VERSION_ID < 80400
	php_strtolower(lower_str, length);
#else
	zend_str_tolower(lower_str, length);
#endif

	if (use_copy) {
		zval_ptr_dtor_nogc(str);
	}

	ZVAL_STRINGL(return_value, lower_str, length);
	efree(lower_str);
}

/**
 * Fast call to PHP strtoupper() function
 */
void zephir_fast_strtoupper(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;
	char *lower_str;
	unsigned int length;

	if (Z_TYPE_P(str) != IS_STRING) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	length = Z_STRLEN_P(str);
	lower_str = estrndup(Z_STRVAL_P(str), length);
#if PHP_VERSION_ID < 80400
	php_strtoupper(lower_str, length);
#else
	zend_str_toupper(lower_str, length);
#endif

	if (use_copy) {
		zval_ptr_dtor_nogc(str);
	}

	ZVAL_STRINGL(return_value, lower_str, length);
	efree(lower_str);
}

/**
 * Checks if a zval string starts with a zval string
 */
int zephir_start_with(const zval *str, const zval *compared, zval *case_sensitive)
{
	int i;
	int sensitive = 0;
	char *op1_cursor, *op2_cursor;

	if (Z_TYPE_P(str) != IS_STRING || Z_TYPE_P(compared) != IS_STRING) {
		return 0;
	}

	if (!Z_STRLEN_P(compared) || !Z_STRLEN_P(str) || Z_STRLEN_P(compared) > Z_STRLEN_P(str)) {
		return 0;
	}

	if (case_sensitive) {
		sensitive = zend_is_true(case_sensitive);
	}

	if (!sensitive) {
		return !memcmp(Z_STRVAL_P(str), Z_STRVAL_P(compared), Z_STRLEN_P(compared));
	}

	op1_cursor = Z_STRVAL_P(str);
	op2_cursor = Z_STRVAL_P(compared);
	for (i = 0; i < Z_STRLEN_P(compared); i++) {
		if (tolower(*op1_cursor) != tolower(*op2_cursor)) {
			return 0;
		}

		op1_cursor++;
		op2_cursor++;
	}

	return 1;
}

/**
 * Checks if a zval string starts with a string
 */
int zephir_start_with_str(const zval *str, char *compared, unsigned int compared_length)
{
	if (Z_TYPE_P(str) != IS_STRING || compared_length > Z_STRLEN_P(str)) {
		return 0;
	}

	return !memcmp(Z_STRVAL_P(str), compared, compared_length);
}

/**
 * Checks if a string starts with other string
 */
int zephir_start_with_str_str(char *str, unsigned int str_length, char *compared, unsigned int compared_length)
{

	if (compared_length > str_length) {
		return 0;
	}

	return !memcmp(str, compared, compared_length);
}

/**
 * Checks if a zval string ends with a zval string
 */
int zephir_end_with(const zval *str, const zval *compared, zval *case_sensitive)
{
	int sensitive = 0;
	int i;
	char *op1_cursor, *op2_cursor;

	if (Z_TYPE_P(str) != IS_STRING || Z_TYPE_P(compared) != IS_STRING) {
		return 0;
	}

	if (!Z_STRLEN_P(compared) || !Z_STRLEN_P(str) || Z_STRLEN_P(compared) > Z_STRLEN_P(str)) {
		return 0;
	}

	if (case_sensitive) {
		sensitive = zend_is_true(case_sensitive);
	}

	if (!sensitive) {
		return !memcmp(Z_STRVAL_P(str) + Z_STRLEN_P(str) - Z_STRLEN_P(compared), Z_STRVAL_P(compared), Z_STRLEN_P(compared));
	}

	op1_cursor = Z_STRVAL_P(str) + Z_STRLEN_P(str) - Z_STRLEN_P(compared);
	op2_cursor = Z_STRVAL_P(compared);

	for (i = 0; i < Z_STRLEN_P(compared); ++i) {

		if (tolower(*op1_cursor) != tolower(*op2_cursor)) {
			return 0;
		}

		++op1_cursor;
		++op2_cursor;
	}

	return 1;
}

/**
 * Checks if a zval string ends with a *char string
 */
int zephir_end_with_str(const zval *str, char *compared, unsigned int compared_length)
{
	if (Z_TYPE_P(str) != IS_STRING) {
		return 0;
	}

	if (!compared_length || !Z_STRLEN_P(str) || compared_length > Z_STRLEN_P(str)) {
		return 0;
	}

	return !memcmp(Z_STRVAL_P(str) + Z_STRLEN_P(str) - compared_length, compared, compared_length);
}

/**
 * Makes a substr like the PHP function. This function SUPPORT negative from and length
 */
void zephir_substr(zval *return_value, zval *str, zend_long f, zend_long l, int flags)
{
	zval copy;
	int use_copy = 0;
	int str_len;

	if (Z_TYPE_P(str) != IS_STRING) {

		if (Z_TYPE_P(str) == IS_NULL || Z_TYPE_P(str) == IS_TRUE || Z_TYPE_P(str) == IS_FALSE) {
			RETURN_FALSE;
		}

		if (Z_TYPE_P(str) != IS_STRING) {
			use_copy = zend_make_printable_zval(str, &copy);
			if (use_copy) {
				str = &copy;
			}
		}
	}

	str_len = Z_STRLEN_P(str);
	if ((flags & ZEPHIR_SUBSTR_NO_LENGTH) == ZEPHIR_SUBSTR_NO_LENGTH) {
		l = str_len;
	}

	if ((l < 0 && -l > str_len)) {
		if (use_copy) {
			zval_ptr_dtor_nogc(str);
		}
		RETURN_FALSE;
	} else {
		if (l > str_len) {
			l = str_len;
		}
	}

	if (f > str_len) {
		if (use_copy) {
			zval_ptr_dtor_nogc(str);
		}
		RETURN_FALSE;
	} else {
		if (f < 0 && -f > str_len) {
			f = 0;
		}
	}

	if (l < 0 && (l + str_len - f) < 0) {
		if (use_copy) {
			zval_ptr_dtor_nogc(str);
		}
		RETURN_FALSE;
	}

	/* if "from" position is negative, count start position from the end
	 * of the string
	 */
	if (f < 0) {
		f = str_len + f;
		if (f < 0) {
			f = 0;
		}
	}

	/* if "length" position is negative, set it to the length
	 * needed to stop that many chars from the end of the string
	 */
	if (l < 0) {
		l = (str_len - f) + l;
		if (l < 0) {
			l = 0;
		}
	}

	if (f >= str_len) {
		if (use_copy) {
			zval_ptr_dtor_nogc(str);
		}
		RETURN_FALSE;
	}

	if ((f + l) > str_len) {
		l = str_len - f;
	}

	if (!l) {
		if (use_copy) {
			zval_ptr_dtor_nogc(str);
		}
		RETURN_EMPTY_STRING();
	}

	ZVAL_STRINGL(return_value, Z_STRVAL_P(str) + f, l);

	if (use_copy) {
		zval_ptr_dtor_nogc(str);
	}

	return;
}

/**
 * Appends to a smart_str a printable version of a zval
 */
static void zephir_append_printable_zval(smart_str *implstr, zval *tmp)
{
	switch (Z_TYPE_P(tmp)) {

		case IS_STRING:
			smart_str_appendl(implstr, Z_STRVAL_P(tmp), Z_STRLEN_P(tmp));
			break;

		default: {
			zend_string *str = zval_get_string_func(tmp);

			smart_str_append(implstr, str);
			zend_string_release(str);
			break;
		}
	}
}

void zephir_append_printable_array(smart_str *implstr, const zval *value)
{
	zend_array *arr;
	unsigned int numelems;

	arr = Z_ARRVAL_P(value);
	numelems = zend_hash_num_elements(arr);

	smart_str_appendc(implstr, '[');

	if (numelems > 0) {
		zval *tmp;
		unsigned int i = 0;

		ZEND_HASH_FOREACH_VAL(arr, tmp) {

			if (Z_TYPE_P(tmp) == IS_OBJECT) {

			} else {
				if (Z_TYPE_P(tmp) == IS_ARRAY) {
					zephir_append_printable_array(implstr, tmp);
				} else {
					zephir_append_printable_zval(implstr, tmp);
				}
			}

			if (++i != numelems) {
				smart_str_appendc(implstr, ',');
			}

		} ZEND_HASH_FOREACH_END();
	}

	smart_str_appendc(implstr, ']');
}

/**
 * Creates a unique key to be used as index in a hash
 */
void zephir_unique_key(zval *return_value, const zval *prefix, zval *value)
{
	smart_str implstr = {0};

	if (Z_TYPE_P(prefix) == IS_STRING) {
		smart_str_appendl(&implstr, Z_STRVAL_P(prefix), Z_STRLEN_P(prefix));
	}

	if (Z_TYPE_P(value) == IS_ARRAY) {
		zephir_append_printable_array(&implstr, value);
	} else {
		zephir_append_printable_zval(&implstr, value);
	}

	smart_str_0(&implstr);

	if (implstr.s) {
		RETURN_STR(implstr.s);
	} else {
		smart_str_free(&implstr);
		RETURN_NULL();
	}
}

/**
 * Fast call to php join  function
 */
void zephir_fast_join(zval *result, zval *glue, zval *pieces)
{
	if (Z_TYPE_P(glue) != IS_STRING || Z_TYPE_P(pieces) != IS_ARRAY) {
		ZVAL_NULL(result);
		zend_error(E_WARNING, "Invalid arguments supplied for join()");
		return;
	}

	php_implode(Z_STR_P(glue), Z_ARRVAL_P(pieces), result);
}

/**
 * Fast join function
 * This function is an adaption of the php_implode function
 *
 */
void zephir_fast_join_str(zval *return_value, char *glue, unsigned int glue_length, zval *pieces)
{
	zval         *tmp;
	int           numelems;
	zend_string  *str;
	char         *cptr;
	size_t        len = 0;
	zend_string **strings, **strptr;
	zend_array *arr;

	if (Z_TYPE_P(pieces) != IS_ARRAY) {
		php_error_docref(NULL, E_WARNING, "Invalid arguments supplied for fast_join()");
		RETURN_EMPTY_STRING();
	}

	arr = Z_ARRVAL_P(pieces);
	numelems = zend_hash_num_elements(arr);

	if (numelems == 0) {
		RETURN_EMPTY_STRING();
	} else if (numelems == 1) {
		/* loop to search the first not undefined element... */
		ZEND_HASH_FOREACH_VAL(arr, tmp) {
			RETURN_STR(zval_get_string(tmp));
		} ZEND_HASH_FOREACH_END();
	}

	strings = emalloc((sizeof(zend_long) + sizeof(zend_string *)) * numelems);
	strptr = strings - 1;

	ZEND_HASH_FOREACH_VAL(arr, tmp) {
		if (Z_TYPE_P(tmp) == IS_LONG) {
			double val = Z_LVAL_P(tmp);
			*++strptr = NULL;
			((zend_long *) (strings + numelems))[strptr - strings] = Z_LVAL_P(tmp);
			if (val < 0) {
				val = -10 * val;
			}
			if (val < 10) {
				len++;
			} else {
				len += (int) log10(10 * (double) val);
			}
		} else {
			*++strptr = zval_get_string(tmp);
			len += ZSTR_LEN(*strptr);
		}
	} ZEND_HASH_FOREACH_END();

	str = zend_string_alloc(len + (numelems - 1) * glue_length, 0);
	cptr = ZSTR_VAL(str) + ZSTR_LEN(str);
	*cptr = 0;

	do {
		if (*strptr) {
			cptr -= ZSTR_LEN(*strptr);
			memcpy(cptr, ZSTR_VAL(*strptr), ZSTR_LEN(*strptr));
			zend_string_release(*strptr);
		} else {
			char *oldPtr = cptr;
			char oldVal = *cptr;
			zend_long val = ((zend_long *) (strings + numelems))[strptr - strings];
			cptr = zend_print_long_to_buf(cptr, val);
			*oldPtr = oldVal;
		}

		cptr -= glue_length;
		memcpy(cptr, glue, glue_length);
	} while (--strptr > strings);

	if (*strptr) {
		memcpy(ZSTR_VAL(str), ZSTR_VAL(*strptr), ZSTR_LEN(*strptr));
		zend_string_release(*strptr);
	} else {
		char *oldPtr = cptr;
		char oldVal = *cptr;
		zend_print_long_to_buf(cptr, ((zend_long *) (strings + numelems))[strptr - strings]);
		*oldPtr = oldVal;
	}

	efree(strings);
	RETURN_NEW_STR(str);
}

/**
 * Convert dash/underscored texts returning camelized
 * (an optional delimiter can be specified as character-mask as for ltrim)
 */
void zephir_camelize(zval *return_value, const zval *str, const zval *delimiter)
{
	int i, len, delim_len, pre_del = 1;
	smart_str camelize_str = {0};
	char *marker, ch, *delim;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		zend_error(E_WARNING, "Invalid arguments supplied for camelize()");
		RETURN_EMPTY_STRING();
	}

	if (delimiter == NULL || Z_TYPE_P(delimiter) == IS_NULL) {
		delim = "_-";
		delim_len = 2;
	} else if (Z_TYPE_P(delimiter) == IS_STRING && Z_STRLEN_P(delimiter) > 0) {
		delim = Z_STRVAL_P(delimiter);
		delim_len = Z_STRLEN_P(delimiter);
	} else {
		zend_error(E_WARNING, "The second argument passed to the camelize() must be a string containing at least one character");
		RETURN_EMPTY_STRING();
	}

	marker = Z_STRVAL_P(str);
	len    = Z_STRLEN_P(str);

	for (i = 0; i < len; i++) {
		ch = marker[i];

		if (memchr(delim, ch, delim_len)) {
			pre_del = 1;
			continue;
		}
		if (pre_del == 1) {
			smart_str_appendc(&camelize_str, toupper(ch));
			pre_del = 0;
		} else {
			smart_str_appendc(&camelize_str, tolower(ch));
		}
	}

	smart_str_0(&camelize_str);

	if (camelize_str.s) {
		RETURN_STR(camelize_str.s);
	} else {
		RETURN_EMPTY_STRING();
	}
}

/**
 * Convert a camelized to a dash/underscored texts (a single-character optional delimiter can be specified)
 */
void zephir_uncamelize(zval *return_value, const zval *str, const zval *delimiter)
{
	unsigned int i;
	smart_str uncamelize_str = {0};
	char *marker, ch, delim;

	if (Z_TYPE_P(str) != IS_STRING) {
		zend_error(E_WARNING, "Invalid arguments supplied for uncamelize()");
		RETURN_EMPTY_STRING();
	}

	if (delimiter == NULL || Z_TYPE_P(delimiter) == IS_NULL) {
		delim = '_';
	} else if (Z_TYPE_P(delimiter) == IS_STRING && Z_STRLEN_P(delimiter) == 1) {
		delim = *(Z_STRVAL_P(delimiter));
	} else {
		zend_error(E_WARNING, "Second argument passed to the uncamelize() must be a string of one character");
		RETURN_EMPTY_STRING();
	}

	marker = Z_STRVAL_P(str);
	for (i = 0; i < Z_STRLEN_P(str); i++) {
		ch = *marker;
		if (ch == '\0') {
			break;
		}
		if (ch >= 'A' && ch <= 'Z') {
			if (i > 0) {
				smart_str_appendc(&uncamelize_str, delim);
			}
			smart_str_appendc(&uncamelize_str, (*marker) + 32);
		} else {
			smart_str_appendc(&uncamelize_str, (*marker));
		}
		marker++;
	}
	smart_str_0(&uncamelize_str);

	if (uncamelize_str.s) {
		RETURN_STR(uncamelize_str.s);
	} else {
		RETURN_EMPTY_STRING();
	}
}

/**
 * Check if a string is contained into another
 */
int zephir_memnstr(const zval *haystack, const zval *needle ZEPHIR_DEBUG_PARAMS)
{
	if (Z_TYPE_P(haystack) != IS_STRING || Z_TYPE_P(needle) != IS_STRING) {
		#ifndef ZEPHIR_RELEASE
		zend_error(E_WARNING, "Invalid arguments supplied for memnstr in %s on line %d", file, line);
		#else
		zend_error(E_WARNING, "Invalid arguments supplied for memnstr()");
		#endif
		return 0;
	}

	if (Z_STRLEN_P(haystack) >= Z_STRLEN_P(needle)) {
		return php_memnstr(Z_STRVAL_P(haystack), Z_STRVAL_P(needle), Z_STRLEN_P(needle), Z_STRVAL_P(haystack) + Z_STRLEN_P(haystack)) ? 1 : 0;
	}

	return 0;
}

/**
 * Check if a string is contained into another
 */
int zephir_memnstr_str(const zval *haystack, char *needle, unsigned int needle_length ZEPHIR_DEBUG_PARAMS)
{
	if (Z_TYPE_P(haystack) != IS_STRING) {
		#ifndef ZEPHIR_RELEASE
		zend_error(E_WARNING, "Invalid arguments supplied for memnstr in %s on line %d", file, line);
		#else
		zend_error(E_WARNING, "Invalid arguments supplied for memnstr()");
		#endif
		return 0;
	}

	if (Z_STRLEN_P(haystack) >= needle_length) {
		return php_memnstr(Z_STRVAL_P(haystack), needle, needle_length, Z_STRVAL_P(haystack) + Z_STRLEN_P(haystack)) ? 1 : 0;
	}

	return 0;
}

/**
 * Port of php_explode_negative_limit() from ext/standard/string.c, which is
 * PHPAPI but carries no prototype in any php-src header and so cannot be
 * linked against.
 *
 * A negative limit drops the last abs(limit) chunks. PHP records every chunk
 * start in a grown array and then emits the first limit + found of them; two
 * passes reach the same answer without the allocation.
 */
static void zephir_explode_negative_limit(const zend_string *delim, zend_string *str, zval *return_value, zend_long limit)
{
	const char *p1   = ZSTR_VAL(str);
	const char *endp = ZSTR_VAL(str) + ZSTR_LEN(str);
	const char *p2   = php_memnstr(p1, ZSTR_VAL(delim), ZSTR_LEN(delim), endp);
	zend_long found  = 1, to_return, i;
	zval tmp;

	/* One chunk, and limit <= -1, so 1 + limit <= 0: PHP returns an empty array. */
	if (p2 == NULL) {
		return;
	}

	while (p2 != NULL) {
		++found;
		p2 = php_memnstr(p2 + ZSTR_LEN(delim), ZSTR_VAL(delim), ZSTR_LEN(delim), endp);
	}

	/* to_return <= found - 1, so the loop always stops on a delimiter. */
	to_return = limit + found;
	for (i = 0; i < to_return; i++) {
		p2 = php_memnstr(p1, ZSTR_VAL(delim), ZSTR_LEN(delim), endp);
		if (UNEXPECTED(p2 == NULL)) {
			break;
		}

		ZVAL_STRINGL(&tmp, p1, p2 - p1);
		zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), &tmp);
		p1 = p2 + ZSTR_LEN(delim);
	}
}

/**
 * The body of PHP_FUNCTION(explode): php_explode() implements only the
 * limit > 1 case, a negative limit drops trailing chunks, and a limit of 0 or
 * 1 returns the subject whole.
 *
 * An empty separator is a ValueError. Its wording changed in PHP 8.4, and
 * throwing it here rather than through zend_argument_value_error() keeps the
 * "explode():" prefix that PHP prints, instead of naming the Zephir method
 * that inlined the call.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2674
 */
static void zephir_explode_into(zval *return_value, zend_string *delimiter, zend_string *str, zend_long limit)
{
	zval tmp;

	if (UNEXPECTED(ZSTR_LEN(delimiter) == 0)) {
#if PHP_VERSION_ID >= 80600
		zend_throw_error(zend_ce_value_error, "explode(): Argument #1 ($separator) must not be empty, use str_split() to split a string into characters");
#elif PHP_VERSION_ID >= 80400
		zend_throw_error(zend_ce_value_error, "explode(): Argument #1 ($separator) must not be empty");
#else
		zend_throw_error(zend_ce_value_error, "explode(): Argument #1 ($separator) cannot be empty");
#endif
		return;
	}

	array_init(return_value);

	if (limit > 1) {
		php_explode(delimiter, str, return_value, limit);
	} else if (limit < 0) {
		zephir_explode_negative_limit(delimiter, str, return_value, limit);
	} else {
		ZVAL_STR_COPY(&tmp, str);
		zend_hash_index_add_new(Z_ARRVAL_P(return_value), 0, &tmp);
	}
}

/**
 * The TypeError PHP's parameter parsing throws for explode(). It is spelled out
 * here rather than raised through zend_wrong_parameter_type_error(), which
 * would name the Zephir method that inlined the call. A failed __toString()
 * already left its own exception, which wins.
 */
static ZEND_COLD void zephir_explode_type_error(uint32_t num, const char *name, const char *type, const zval *arg)
{
	if (EG(exception)) {
		return;
	}

	zend_type_error("explode(): Argument #%" PRIu32 " ($%s) must be of type %s, %s given", num, name, type,
#if PHP_VERSION_ID >= 80300
		zend_zval_value_name(arg)
#else
		zend_zval_type_name(arg)
#endif
	);
}

/**
 * Null coerces silently on PHP 8.0 and with a deprecation from 8.1. Returns
 * false when an error handler turned the deprecation into an exception.
 */
static bool zephir_explode_null_arg(uint32_t num, const char *name, const char *type)
{
#if PHP_VERSION_ID >= 80100
	zend_error(E_DEPRECATED, "explode(): Passing null to parameter #%" PRIu32 " ($%s) of type %s is deprecated", num, name, type);
	return !EG(exception);
#else
	return 1;
#endif
}

/**
 * Z_PARAM_STR in weak mode: Zephir code is never a strict_types file.
 * zend_parse_arg_str_weak() converts its argument in place, so it works on a
 * copy and the caller's variable keeps its type. Returns a string the caller
 * releases, or NULL with an exception pending.
 */
static zend_string *zephir_explode_arg_str(zval *arg, uint32_t num, const char *name)
{
	zend_string *dest;
	zval tmp;

	ZVAL_DEREF(arg);

	if (EXPECTED(Z_TYPE_P(arg) == IS_STRING)) {
		return zend_string_copy(Z_STR_P(arg));
	}

	if (Z_TYPE_P(arg) == IS_NULL) {
		return zephir_explode_null_arg(num, name, "string") ? ZSTR_EMPTY_ALLOC() : NULL;
	}

	ZVAL_COPY(&tmp, arg);
	if (zephir_parse_arg_str_weak(&tmp, &dest, num)) {
		return dest;
	}

	zval_ptr_dtor(&tmp);
	zephir_explode_type_error(num, name, "string", arg);

	return NULL;
}

/**
 * Z_PARAM_LONG in weak mode for the limit. Returns false with an exception
 * pending.
 */
static bool zephir_explode_arg_limit(zval *arg, zend_long *dest)
{
	ZVAL_DEREF(arg);

	if (EXPECTED(Z_TYPE_P(arg) == IS_LONG)) {
		*dest = Z_LVAL_P(arg);
		return 1;
	}

	if (Z_TYPE_P(arg) == IS_NULL) {
		*dest = 0;
		return zephir_explode_null_arg(3, "limit", "int");
	}

	if (zephir_parse_arg_long_weak(arg, dest, 3)) {
		return 1;
	}

	zephir_explode_type_error(3, "limit", "int", arg);

	return 0;
}

/**
 * Parses the subject and the limit after the separator, stopping at the first
 * argument PHP would reject, then explodes. A NULL limit means none was given.
 * On failure return_value is left untouched with the exception pending.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2684
 */
static void zephir_explode_args(zval *return_value, zend_string *delimiter, zval *str, zval *limit)
{
	zend_string *subject = zephir_explode_arg_str(str, 2, "string");
	zend_long    lim     = ZEND_LONG_MAX;

	if (UNEXPECTED(subject == NULL)) {
		return;
	}

	if (limit == NULL || zephir_explode_arg_limit(limit, &lim)) {
		zephir_explode_into(return_value, delimiter, subject, lim);
	}

	zend_string_release(subject);
}

/**
 * Fast call to explode php function
 */
void zephir_fast_explode(zval *return_value, zval *delimiter, zval *str, zval *limit)
{
	zend_string *delimiter_str = zephir_explode_arg_str(delimiter, 1, "separator");

	if (UNEXPECTED(delimiter_str == NULL)) {
		return;
	}

	zephir_explode_args(return_value, delimiter_str, str, limit);
	zend_string_release(delimiter_str);
}

/**
 * Fast call to explode php function with a literal separator
 */
void zephir_fast_explode_str(zval *return_value, const char *delim, int delim_length, zval *str, zval *limit)
{
	zend_string *delimiter = zend_string_init(delim, delim_length, 0);

	zephir_explode_args(return_value, delimiter, str, limit);
	zend_string_release(delimiter);
}

/**
 * Immediate function resolution for strpos function
 */
void zephir_fast_strpos(zval *return_value, const zval *haystack, const zval *needle, unsigned int offset)
{
	const char *found = NULL;

	if (UNEXPECTED(Z_TYPE_P(haystack) != IS_STRING || Z_TYPE_P(needle) != IS_STRING)) {
		ZVAL_NULL(return_value);
		zend_error(E_WARNING, "Invalid arguments supplied for strpos()");
		return;
	}

	if (offset > Z_STRLEN_P(haystack)) {
		ZVAL_NULL(return_value);
		zend_error(E_WARNING, "Offset not contained in string");
		return;
	}

	if (!Z_STRLEN_P(needle)) {
		ZVAL_NULL(return_value);
		zend_error(E_WARNING, "Empty delimiter");
		return;
	}

	found = php_memnstr(Z_STRVAL_P(haystack)+offset, Z_STRVAL_P(needle), Z_STRLEN_P(needle), Z_STRVAL_P(haystack) + Z_STRLEN_P(haystack));

	if (found) {
		ZVAL_LONG(return_value, found - Z_STRVAL_P(haystack));
	} else {
		ZVAL_BOOL(return_value, 0);
	}
}

/**
 * Immediate function resolution for strpos function
 */
void zephir_fast_strpos_str(zval *return_value, const zval *haystack, char *needle, unsigned int needle_length)
{
	const char *found = NULL;

	if (UNEXPECTED(Z_TYPE_P(haystack) != IS_STRING)) {
		ZVAL_NULL(return_value);
		zend_error(E_WARNING, "Invalid arguments supplied for strpos()");
		return;
	}

	found = php_memnstr(Z_STRVAL_P(haystack), needle, needle_length, Z_STRVAL_P(haystack) + Z_STRLEN_P(haystack));

	if (found) {
		ZVAL_LONG(return_value, found - Z_STRVAL_P(haystack));
	} else {
		ZVAL_BOOL(return_value, 0);
	}
}

/**
 * Fast call to PHP trim() function
 */
void zephir_fast_trim(zval *return_value, zval *str, zval *charlist, int where)
{
	zval copy;
	int use_copy = 0;
	zend_string *trimmed;

	if (Z_TYPE_P(str) != IS_STRING) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	if (charlist && Z_TYPE_P(charlist) == IS_STRING) {
		trimmed = php_trim(Z_STR_P(str), Z_STRVAL_P(charlist), Z_STRLEN_P(charlist), where);
	} else {
		trimmed = php_trim(Z_STR_P(str), NULL, 0, where);
	}
	ZVAL_STR(return_value, trimmed);

	if (use_copy) {
		zval_ptr_dtor_nogc(&copy);
	}
}

/* {{{ php_char_to_str_ex This function is subject to version 3.01 of the PHP license
 */
static zend_string* php_char_to_str_ex(zend_string *str, char from, char *to, size_t to_len, int case_sensitivity, zend_long *replace_count)
{
	zend_string *result;
	size_t char_count = 0;
	char lc_from = 0;
	char *source, *target, *source_end= ZSTR_VAL(str) + ZSTR_LEN(str);

	if (case_sensitivity) {
		char *p = ZSTR_VAL(str), *e = p + ZSTR_LEN(str);
		while ((p = memchr(p, from, (e - p)))) {
			char_count++;
			p++;
		}
	} else {
		lc_from = tolower(from);
		for (source = ZSTR_VAL(str); source < source_end; source++) {
			if (tolower(*source) == lc_from) {
				char_count++;
			}
		}
	}

	if (char_count == 0) {
		return zend_string_copy(str);
	}

	if (to_len > 0) {
		result = zend_string_safe_alloc(char_count, to_len - 1, ZSTR_LEN(str), 0);
	} else {
		result = zend_string_alloc(ZSTR_LEN(str) - char_count, 0);
	}
	target = ZSTR_VAL(result);

	if (case_sensitivity) {
		char *p = ZSTR_VAL(str), *e = p + ZSTR_LEN(str), *s = ZSTR_VAL(str);
		while ((p = memchr(p, from, (e - p)))) {
			memcpy(target, s, (p - s));
			target += p - s;
			memcpy(target, to, to_len);
			target += to_len;
			p++;
			s = p;
			if (replace_count) {
				*replace_count += 1;
			}
		}
		if (s < e) {
			memcpy(target, s, (e - s));
			target += e - s;
		}
	} else {
		for (source = ZSTR_VAL(str); source < source_end; source++) {
			if (tolower(*source) == lc_from) {
				if (replace_count) {
					*replace_count += 1;
				}
				memcpy(target, to, to_len);
				target += to_len;
			} else {
				*target = *source;
				target++;
			}
		}
	}

	*target = 0;
	return result;
}
/* }}} */

/* {{{ php_str_to_str_ex This function is subject to version 3.01 of the PHP license
 */
static zend_string *php_str_to_str_ex(zend_string *haystack,
	char *needle, size_t needle_len, char *str, size_t str_len, zend_long *replace_count)
{
	zend_string *new_str;

	if (needle_len < ZSTR_LEN(haystack)) {
		char *end;
		char *e, *s, *p, *r;

		if (needle_len == str_len) {
			new_str = NULL;
			end = ZSTR_VAL(haystack) + ZSTR_LEN(haystack);
			for (p = ZSTR_VAL(haystack); (r = (char*)php_memnstr(p, needle, needle_len, end)); p = r + needle_len) {
				if (!new_str) {
					new_str = zend_string_init(ZSTR_VAL(haystack), ZSTR_LEN(haystack), 0);
				}
				memcpy(ZSTR_VAL(new_str) + (r - ZSTR_VAL(haystack)), str, str_len);
				(*replace_count)++;
			}
			if (!new_str) {
				goto nothing_todo;
			}
			return new_str;
		} else {
			size_t count = 0;
			char *o = ZSTR_VAL(haystack);
			char *n = needle;
			char *endp = o + ZSTR_LEN(haystack);

			while ((o = (char*)php_memnstr(o, n, needle_len, endp))) {
				o += needle_len;
				count++;
			}
			if (count == 0) {
				/* Needle doesn't occur, shortcircuit the actual replacement. */
				goto nothing_todo;
			}
			new_str = zend_string_alloc(count * (str_len - needle_len) + ZSTR_LEN(haystack), 0);

			e = s = ZSTR_VAL(new_str);
			end = ZSTR_VAL(haystack) + ZSTR_LEN(haystack);
			for (p = ZSTR_VAL(haystack); (r = (char*)php_memnstr(p, needle, needle_len, end)); p = r + needle_len) {
				memcpy(e, p, r - p);
				e += r - p;
				memcpy(e, str, str_len);
				e += str_len;
				(*replace_count)++;
			}

			if (p < end) {
				memcpy(e, p, end - p);
				e += end - p;
			}

			*e = '\0';
			return new_str;
		}
	} else if (needle_len > ZSTR_LEN(haystack) || memcmp(ZSTR_VAL(haystack), needle, ZSTR_LEN(haystack))) {
nothing_todo:
		return zend_string_copy(haystack);
	} else {
		new_str = zend_string_init(str, str_len, 0);
		(*replace_count)++;
		return new_str;
	}
}
/* }}} */

/**
 * Immediate function resolution for str_replace function
 */
void zephir_fast_str_replace(zval *return_value_ptr, zval *search, zval *replace, zval *subject)
{
	zval replace_copy, search_copy;
	int copy_replace = 0, copy_search = 0;
	zend_long replace_count = 0;

	if (Z_TYPE_P(subject) != IS_STRING) {
		ZVAL_NULL(return_value_ptr);
		zend_error(E_WARNING, "Invalid arguments supplied for str_replace()");
		return;
	}

	/**
	 * Fallback to userland function if the first parameter is an array
	 */
	if (Z_TYPE_P(search) == IS_ARRAY) {
		do {
			ZEND_TLS zephir_builtin_function_cache str_replace_func;
			zval *params[] = { search, replace, subject };
			ZVAL_NULL(return_value_ptr);
			zephir_call_builtin_func_aparams(return_value_ptr, "str_replace", sizeof("str_replace")-1, &str_replace_func, 3, params);
			return;
		} while(0);
	}

	if (Z_TYPE_P(replace) != IS_STRING) {
		copy_replace = zend_make_printable_zval(replace, &replace_copy);
		if (copy_replace) {
			replace = &replace_copy;
		}
	}

	if (Z_TYPE_P(search) != IS_STRING) {
		copy_search = zend_make_printable_zval(search, &search_copy);
		if (copy_search) {
			search = &search_copy;
		}
	}

	if (Z_STRLEN_P(subject) == 0) {
		ZVAL_STRINGL(return_value_ptr, "", 0);
		return;
	}

	if (Z_STRLEN_P(search) == 1) {
		ZVAL_STR(return_value_ptr, php_char_to_str_ex(Z_STR_P(subject),
			Z_STRVAL_P(search)[0],
			Z_STRVAL_P(replace),
			Z_STRLEN_P(replace),
			1,
			&replace_count));
	} else {
		if (Z_STRLEN_P(search) > 1) {
			ZVAL_STR(return_value_ptr, php_str_to_str_ex(Z_STR_P(subject),
				Z_STRVAL_P(search), Z_STRLEN_P(search),
				Z_STRVAL_P(replace), Z_STRLEN_P(replace), &replace_count));
		} else {
			ZVAL_STR_COPY(return_value_ptr, Z_STR_P(subject));
		}
	}

	if (copy_replace) {
		zval_ptr_dtor_nogc(replace);
	}

	if (copy_search) {
		zval_ptr_dtor_nogc(search);
	}
}

/**
 * Stores the captures in `matches` as PHP assigns a by-reference argument:
 * the new value goes in first, then the old one is released.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2788
 */
static void zephir_preg_set_matches(zval *matches, zval *value)
{
	zval old;

	ZVAL_COPY_VALUE(&old, matches);
	ZVAL_COPY(matches, value);
	zval_ptr_dtor(&old);
}

/**
 * Calls PHP's own preg_match() or preg_match_all() with the arguments as they
 * are, so that each is coerced, deprecated or rejected as PHP does it.
 * `matches` goes by reference holding its value, which it keeps when the call
 * never reaches the match.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2804
 */
static void zephir_preg_match_call(zval *return_value, zval *regex, zval *subject, zval *matches, int global, zval *flags, zval *offset)
{
	ZEND_TLS zephir_builtin_function_cache preg_match_all_func, preg_match_func;
	zval zero, captures, *captured;
	zval *params[5];

	ZVAL_LONG(&zero, 0);
	ZVAL_COPY(&captures, matches);
	ZVAL_MAKE_REF(&captures);

	params[0] = regex;
	params[1] = subject;
	params[2] = &captures;
	params[3] = flags ? flags : &zero;
	params[4] = offset ? offset : &zero;

	if (global) {
		zephir_call_builtin_func_aparams(return_value, SL("preg_match_all"), &preg_match_all_func, 5, params);
	} else {
		zephir_call_builtin_func_aparams(return_value, SL("preg_match"), &preg_match_func, 5, params);
	}

	captured = &captures;
	ZVAL_DEREF(captured);
	zephir_preg_set_matches(matches, captured);
	zval_ptr_dtor(&captures);
}

#if defined ZEPHIR_USE_PHP_PCRE && ZEPHIR_USE_PHP_PCRE

/* The subpattern orders of preg_match_all(), as ext/pcre numbers them. */
#define ZEPHIR_PREG_PATTERN_ORDER 1
#define ZEPHIR_PREG_SET_ORDER     2

/**
 * Whether PHP's preg_match() takes these arguments as they are: a string
 * pattern and subject, int flags with an order php_pcre_match_impl() accepts,
 * and an int offset above ZEND_LONG_MIN, which recent PHP releases reject.
 */
static zend_always_inline bool zephir_preg_exact_arguments(zval *regex, zval *subject, int global, zval *flags, zval *offset)
{
	zend_long order;

	if (Z_TYPE_P(regex) != IS_STRING || Z_TYPE_P(subject) != IS_STRING) {
		return false;
	}

	if (flags) {
		if (Z_TYPE_P(flags) != IS_LONG) {
			return false;
		}

		order = Z_LVAL_P(flags) & 0xff;
		if (order && (!global || order < ZEPHIR_PREG_PATTERN_ORDER || order > ZEPHIR_PREG_SET_ORDER)) {
			return false;
		}
	}

	return !offset || (Z_TYPE_P(offset) == IS_LONG && Z_LVAL_P(offset) != ZEND_LONG_MIN);
}

/**
 * php_do_pcre_match() without the function call: the arguments are already
 * what its parameter parsing would make of them.
 */
static void zephir_preg_match_direct(zval *return_value, zend_string *regex, zend_string *subject, zval *matches, int global, zend_long flags, zend_long offset)
{
	pcre_cache_entry *pce;
	zval captures;

	/* Compile regex or get it from cache */
	if ((pce = pcre_get_compiled_regex_cache(regex)) == NULL) {
		RETURN_FALSE;
	}

	ZVAL_UNDEF(&captures);

	php_pcre_pce_incref(pce);
#if PHP_VERSION_ID < 80400
	php_pcre_match_impl(pce, subject, return_value, &captures, global, 1, flags, offset);
#else
	php_pcre_match_impl(pce, subject, return_value, &captures, global, flags, offset);
#endif
	php_pcre_pce_decref(pce);

	zephir_preg_set_matches(matches, &captures);
	zval_ptr_dtor(&captures);
}

#endif /* ZEPHIR_USE_PHP_PCRE */

/**
 * preg_match() and, when `global`, preg_match_all(). `flags` and `offset`
 * are NULL when not passed. Arguments of the types PHP's parameter parsing
 * expects match through PCRE directly; any other goes through PHP's own
 * function, for its coercions, deprecations and errors.
 */
void zephir_preg_match(zval *return_value, zval *regex, zval *subject, zval *matches, int global, zval *flags, zval *offset)
{
#if defined ZEPHIR_USE_PHP_PCRE && ZEPHIR_USE_PHP_PCRE
	if (EXPECTED(zephir_preg_exact_arguments(regex, subject, global, flags, offset))) {
		zephir_preg_match_direct(
			return_value,
			Z_STR_P(regex),
			Z_STR_P(subject),
			matches,
			global,
			flags ? Z_LVAL_P(flags) : 0,
			offset ? Z_LVAL_P(offset) : 0
		);

		return;
	}
#endif

	zephir_preg_match_call(return_value, regex, subject, matches, global, flags, offset);
}

void zephir_md5(zval *return_value, zval *str)
{
	PHP_MD5_CTX ctx;
	unsigned char digest[16];
	char hexdigest[33];
	zval copy;

	if (Z_TYPE_P(str) != IS_STRING) {
		int use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	PHP_MD5Init(&ctx);
	PHP_MD5Update(&ctx, Z_STRVAL_P(str), Z_STRLEN_P(str));
	PHP_MD5Final(digest, &ctx);

	make_digest(hexdigest, digest);

	ZVAL_STRINGL(return_value, hexdigest, 32);
}

void zephir_crc32(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;
	size_t nr;
	char *p;
	uint32_t crc;
	uint32_t crcinit = 0;

	if (Z_TYPE_P(str) != IS_STRING) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	p = Z_STRVAL_P(str);
	nr = Z_STRLEN_P(str);

	crc = crcinit^0xFFFFFFFF;
	for (; nr--; ++p) {
		crc = ((crc >> 8) & 0x00FFFFFF) ^ crc32tab[(crc ^ (*p)) & 0xFF];
	}

	if (use_copy) {
		zval_ptr_dtor_nogc(str);
	}

	RETVAL_LONG(crc ^ 0xFFFFFFFF);
}

void zephir_ucfirst(zval *return_value, zval *s)
{
	zval copy;
	int use_copy = 0;

	if (UNEXPECTED(Z_TYPE_P(s) != IS_STRING)) {
		use_copy = zend_make_printable_zval(s, &copy);
		if (use_copy) {
			s = &copy;
		}
	}

	if (!Z_STRLEN_P(s)) {
		ZVAL_EMPTY_STRING(return_value);
	} else {
		char *c;
		ZVAL_STRINGL(return_value, Z_STRVAL_P(s), Z_STRLEN_P(s));
		c = Z_STRVAL_P(return_value);
		*c = toupper((unsigned char)*c);
	}

	if (UNEXPECTED(use_copy)) {
		zval_ptr_dtor_nogc(&copy);
	}
}

void zephir_addslashes(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

    ZVAL_STR(return_value, php_addslashes(Z_STR_P(str)));

	if (UNEXPECTED(use_copy)) {
		zval_ptr_dtor_nogc(&copy);
	}
}

void zephir_stripslashes(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	ZVAL_STRINGL(return_value, Z_STRVAL_P(str), Z_STRLEN_P(str));
	php_stripslashes(Z_STR_P(return_value));

	if (UNEXPECTED(use_copy)) {
		zval_ptr_dtor_nogc(&copy);
	}
}

void zephir_stripcslashes(zval *return_value, zval *str)
{
	zval copy;
	int use_copy = 0;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		use_copy = zend_make_printable_zval(str, &copy);
		if (use_copy) {
			str = &copy;
		}
	}

	ZVAL_STRINGL(return_value, Z_STRVAL_P(str), Z_STRLEN_P(str));
	php_stripcslashes(Z_STR_P(return_value));

	if (UNEXPECTED(use_copy)) {
		zval_ptr_dtor_nogc(&copy);
	}
}

/**
 * Compares two strings using the same time whether they're equal or not.
 * A difference in length will leak
 */
int zephir_hash_equals(const zval *known_zval, const zval *user_zval)
{
	char *known_str, *user_str;
	int result = 0;
	size_t j;

	if (Z_TYPE_P(known_zval) != IS_STRING || Z_TYPE_P(user_zval) != IS_STRING) {
		return 0;
	}

	if (Z_STRLEN_P(known_zval) != Z_STRLEN_P(user_zval)) {
		return 0;
	}

	known_str = Z_STRVAL_P(known_zval);
	user_str = Z_STRVAL_P(user_zval);

	for (j = 0; j < Z_STRLEN_P(known_zval); j++) {
		result |= known_str[j] ^ user_str[j];
	}

	return (int) (result == 0);
}

void zephir_string_to_hex(zval *return_value, zval *var)
{
	int use_copy = 0;
	zval copy;
	size_t i;
	char *s;
	zend_string *res;

	if (Z_TYPE_P(var) != IS_STRING) {
		use_copy = zend_make_printable_zval(var, &copy);
		if (use_copy) {
			var = &copy;
		}
	}

	res = zend_string_alloc(2*Z_STRLEN_P(var) + 1, 0);
	s   = Z_STRVAL_P(var);
	for (i=0; i<Z_STRLEN_P(var); ++i) {
		sprintf(res->val + 2*i, "%hhX", (unsigned char) s[i]);
	}

	res->val[2*Z_STRLEN_P(var)] = 0;
	res->len = 2*Z_STRLEN_P(var);
	zend_string_forget_hash_val(res);
	ZVAL_STR(return_value, res);

	if (use_copy) {
		zval_ptr_dtor_nogc(var);
	}
}

/* ---------------------------------------------------------------------------
 * String offsets.
 *
 * PHP's `$str[$off]` is a byte offset into the string, not a hash lookup, and
 * it has its own set of diagnostics. The functions below mirror
 * `zend_fetch_dimension_address_read()`'s string branch in
 * `Zend/zend_execute.c` so a compiled extension behaves exactly like PHP.
 *
 * `flags` carries `PH_NOISY`: with it set the helpers behave like PHP's
 * `BP_VAR_R` (warn, yield ""), without it like `BP_VAR_IS` (silent, yield
 * NULL). That is the same distinction Zephir already draws between a plain
 * read and one guarded by `isset`/`fetch`.
 *
 * One deliberate departure: PHP raises the illegal-offset `TypeError` even
 * under `BP_VAR_IS`, because there `BP_VAR_IS` still means `??`. In Zephir a
 * silent read only ever comes from `isset`/`fetch`, which PHP answers with its
 * silent handler, so the `TypeError` is raised only when PH_NOISY is set.
 * ------------------------------------------------------------------------ */

/**
 * A userland error handler can unset the variable an offset is being read
 * from, freeing the string under our feet. PHP brackets every string-offset
 * diagnostic with these two; `release` returns 0 when the string did not
 * survive, and the caller must then bail out instead of dereferencing it.
 */
static zend_always_inline void zephir_string_offset_hold(zend_string *str)
{
	if (!(GC_FLAGS(str) & IS_STR_INTERNED)) {
		GC_ADDREF(str);
	}
}

static zend_always_inline int zephir_string_offset_release(zend_string *str)
{
	if (!(GC_FLAGS(str) & IS_STR_INTERNED) && UNEXPECTED(GC_DELREF(str) == 0)) {
		zend_string_efree(str);

		return 0;
	}

	return 1;
}

static int zephir_string_offset_normalize(zend_long *offset, zval *str, zval *dim, int flags)
{
	zend_string *s = Z_STR_P(str);

try_string_offset:
	if (EXPECTED(Z_TYPE_P(dim) == IS_LONG)) {
		*offset = Z_LVAL_P(dim);
		return SUCCESS;
	}

	switch (Z_TYPE_P(dim)) {
		case IS_STRING: {
			bool trailing_data = false;

			/* For BC reasons PHP allows errors here so it can warn on a
			 * leading numeric string such as "2abc". */
			if (IS_LONG == is_numeric_string_ex(Z_STRVAL_P(dim), Z_STRLEN_P(dim), offset,
					NULL, /* allow errors */ true, NULL, &trailing_data)) {
				if (UNEXPECTED(trailing_data)) {
					zephir_string_offset_hold(s);
					zend_error(E_WARNING, "Illegal string offset \"%s\"", Z_STRVAL_P(dim));

					if (!zephir_string_offset_release(s)) {
						return FAILURE;
					}
				}

				return SUCCESS;
			}

			if ((flags & PH_NOISY) == PH_NOISY) {
				zend_type_error("Cannot access offset of type %s on string", zend_zval_type_name(dim));
			}

			return FAILURE;
		}

		case IS_DOUBLE:
		case IS_NULL:
		case IS_FALSE:
		case IS_TRUE:
			if ((flags & PH_NOISY) == PH_NOISY) {
				zephir_string_offset_hold(s);
				zend_error(E_WARNING, "String offset cast occurred");

				if (!zephir_string_offset_release(s)) {
					return FAILURE;
				}
			}

#if PHP_VERSION_ID >= 80500
			/* 8.5 warns on non-representable float-to-int casts. PHP routes
			 * string offsets around it to avoid a second warning. */
			if (Z_TYPE_P(dim) == IS_DOUBLE) {
				*offset = zend_dval_to_lval_silent(Z_DVAL_P(dim));

				return SUCCESS;
			}
#endif
			break;

		case IS_REFERENCE:
			dim = Z_REFVAL_P(dim);
			goto try_string_offset;

		default:
			if ((flags & PH_NOISY) == PH_NOISY) {
				zend_type_error("Cannot access offset of type %s on string", zend_zval_type_name(dim));
			}

			return FAILURE;
	}

	*offset = zval_get_long(dim);

	return SUCCESS;
}

void zephir_string_offset_read(zval *return_value, zval *str, zend_long offset, int flags)
{
	zend_string *s;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		ZVAL_NULL(return_value);

		return;
	}

	s = Z_STR_P(str);

	if (UNEXPECTED(ZSTR_LEN(s) < ((offset < 0) ? -(size_t) offset : ((size_t) offset + 1)))) {
		if ((flags & PH_NOISY) != PH_NOISY) {
			ZVAL_NULL(return_value);

			return;
		}

		zephir_string_offset_hold(s);
		zend_error(E_WARNING, "Uninitialized string offset " ZEND_LONG_FMT, offset);

		if (zephir_string_offset_release(s)) {
			ZVAL_EMPTY_STRING(return_value);
		} else {
			ZVAL_NULL(return_value);
		}

		return;
	}

	ZVAL_CHAR(return_value, (zend_uchar) ZSTR_VAL(s)[(offset < 0) ? (zend_long) ZSTR_LEN(s) + offset : offset]);
}

void zephir_string_offset_read_zval(zval *return_value, zval *str, zval *dim, int flags)
{
	zend_long offset;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)
		|| FAILURE == zephir_string_offset_normalize(&offset, str, dim, flags)) {
		ZVAL_NULL(return_value);

		return;
	}

	zephir_string_offset_read(return_value, str, offset, flags);
}

unsigned char zephir_string_offset_byte_zval(zval *str, zval *dim, int flags)
{
	zend_long offset;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)
		|| FAILURE == zephir_string_offset_normalize(&offset, str, dim, flags)) {
		return '\0';
	}

	return zephir_string_offset_byte(str, offset, flags);
}

unsigned char zephir_string_offset_byte(zval *str, zend_long offset, int flags)
{
	zend_string *s;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		return '\0';
	}

	s = Z_STR_P(str);

	if (UNEXPECTED(ZSTR_LEN(s) < ((offset < 0) ? -(size_t) offset : ((size_t) offset + 1)))) {
		/* A native char cannot hold PHP's "" result, so it stays NUL. The
		 * diagnostic still matches so the two paths report the same thing. */
		if ((flags & PH_NOISY) == PH_NOISY) {
			zephir_string_offset_hold(s);
			zend_error(E_WARNING, "Uninitialized string offset " ZEND_LONG_FMT, offset);
			zephir_string_offset_release(s);
		}

		return '\0';
	}

	return (unsigned char) ZSTR_VAL(s)[(offset < 0) ? (zend_long) ZSTR_LEN(s) + offset : offset];
}

/**
 * `isset($str[$off])`.
 *
 * PHP does not reuse the read path here: `zend_isset_dim_slow()` is silent for
 * every illegal offset and coerces with `is_strict = true`, which is where the
 * 8.1 float-precision deprecation comes from. Calling the engine's own
 * converter keeps that version-dependent diagnostic without restating it.
 */
int zephir_string_offset_isset(const zval *str, zend_long offset)
{
	if (offset < 0) {
		offset += (zend_long) Z_STRLEN_P(str);
	}

	return offset >= 0 && (size_t) offset < Z_STRLEN_P(str);
}

int zephir_string_offset_isset_zval(const zval *str, zval *dim)
{
	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		return 0;
	}

	if (EXPECTED(Z_TYPE_P(dim) == IS_LONG)) {
		return zephir_string_offset_isset(str, Z_LVAL_P(dim));
	}

	ZVAL_DEREF(dim);

	if (Z_TYPE_P(dim) < IS_STRING
		|| (Z_TYPE_P(dim) == IS_STRING
			&& IS_LONG == is_numeric_string(Z_STRVAL_P(dim), Z_STRLEN_P(dim), NULL, NULL, 0))) {
#if PHP_VERSION_ID >= 80100
		return zephir_string_offset_isset(str, zval_get_long_ex(dim, /* is_strict */ true));
#else
		return zephir_string_offset_isset(str, zval_get_long(dim));
#endif
	}

	return 0;
}

/**
 * `$str[$off] = $value`, mirroring `zend_assign_to_string_offset()`.
 *
 * The string is separated first, so a shared `zend_string` is never mutated in
 * place. Writing past the end extends the string and pads with spaces, not
 * NULs; only the first byte of the value is stored.
 */
void zephir_string_offset_write(zval *str, zend_long offset, zval *value)
{
	zend_string *s;
	zend_uchar   c;
	size_t       length;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		return;
	}

	if (Z_REFCOUNTED_P(str) && Z_REFCOUNT_P(str) == 1) {
		s = Z_STR_P(str);
	} else {
		s         = zend_string_init(Z_STRVAL_P(str), Z_STRLEN_P(str), 0);
		ZSTR_H(s) = ZSTR_H(Z_STR_P(str));

		if (Z_REFCOUNTED_P(str)) {
			GC_DELREF(Z_STR_P(str));
		}

		ZVAL_NEW_STR(str, s);
	}

	if (UNEXPECTED(offset < -(zend_long) ZSTR_LEN(s))) {
		zend_error(E_WARNING, "Illegal string offset " ZEND_LONG_FMT, offset);

		return;
	}

	if (offset < 0) {
		offset += (zend_long) ZSTR_LEN(s);
	}

	if (UNEXPECTED(Z_TYPE_P(value) != IS_STRING)) {
		zend_string *tmp;

		zephir_string_offset_hold(s);
		tmp = zval_try_get_string_func(value);

		if (!zephir_string_offset_release(s)) {
			if (tmp) {
				zend_string_release_ex(tmp, 0);
			}

			return;
		}

		if (UNEXPECTED(!tmp)) {
			return;
		}

		length = ZSTR_LEN(tmp);
		c      = (zend_uchar) ZSTR_VAL(tmp)[0];
		zend_string_release_ex(tmp, 0);
	} else {
		length = Z_STRLEN_P(value);
		c      = (zend_uchar) Z_STRVAL_P(value)[0];
	}

	if (UNEXPECTED(length != 1)) {
		if (length == 0) {
			zend_throw_error(NULL, "Cannot assign an empty string to a string offset");

			return;
		}

		zephir_string_offset_hold(s);
		zend_error(E_WARNING, "Only the first byte will be assigned to the string offset");

		if (!zephir_string_offset_release(s) || UNEXPECTED(EG(exception) != NULL)) {
			return;
		}
	}

	if ((size_t) offset >= ZSTR_LEN(s)) {
		size_t old_len = ZSTR_LEN(s);

		ZVAL_NEW_STR(str, zend_string_extend(s, (size_t) offset + 1, 0));
		memset(Z_STRVAL_P(str) + old_len, ' ', offset - old_len);
		Z_STRVAL_P(str)[offset + 1] = 0;
	} else {
		zend_string_forget_hash_val(Z_STR_P(str));
	}

	Z_STRVAL_P(str)[offset] = c;
}

void zephir_string_offset_write_zval(zval *str, zval *dim, zval *value)
{
	zend_long offset;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)
		|| FAILURE == zephir_string_offset_normalize(&offset, str, dim, PH_NOISY)) {
		return;
	}

	zephir_string_offset_write(str, offset, value);
}

/**
 * Raises what PHP's `zend_check_string_offset()` raises for `dim` on a string,
 * and nothing else. A write that must then fail anyway, such as
 * `s[i] .= v`, reports the offset first, exactly as PHP does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2747
 */
void zephir_string_offset_check(zval *str, zval *dim)
{
	zend_long offset;

	if (EXPECTED(Z_TYPE_P(str) == IS_STRING)) {
		zephir_string_offset_normalize(&offset, str, dim, PH_NOISY);
	}
}

/**
 * Splits a string into an array of its bytes, each a 1-character string.
 *
 * `for c in s` is Zephir syntax with no PHP counterpart: PHP's foreach rejects
 * strings outright. Materialising the bytes lets a dynamically typed source
 * reuse the ordinary array traversal rather than emitting the loop body a
 * second time for a different container. The characters are the permanent
 * interned one-byte strings, so the array costs one allocation, not one per
 * character.
 */
void zephir_string_to_char_array(zval *return_value, zval *str)
{
	size_t i, length;

	if (UNEXPECTED(Z_TYPE_P(str) != IS_STRING)) {
		array_init(return_value);

		return;
	}

	length = Z_STRLEN_P(str);
	array_init_size(return_value, length);

	if (length == 0) {
		return;
	}

	zend_hash_real_init_packed(Z_ARRVAL_P(return_value));

	for (i = 0; i < length; i++) {
		zval character;

		ZVAL_CHAR(&character, (zend_uchar) Z_STRVAL_P(str)[i]);
		zend_hash_next_index_insert_new(Z_ARRVAL_P(return_value), &character);
	}
}
