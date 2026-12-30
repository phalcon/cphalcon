
#ifdef HAVE_CONFIG_H
#include "../../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../../php_ext.h"
#include "../../../../../ext.h"

#include <Zend/zend_operators.h>
#include <Zend/zend_exceptions.h>
#include <Zend/zend_interfaces.h>

#include "kernel/main.h"
#include "kernel/object.h"
#include "kernel/memory.h"
#include "kernel/concat.h"
#include "kernel/fcall.h"
#include "kernel/array.h"
#include "kernel/iterator.h"
#include "kernel/operators.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */
/**
 * Token Class.
 *
 * A container for Token related data. It stores the claims, headers, signature
 * and payload. It also calculates and returns the token string.
 *
 * @property Item      $claims
 * @property Item      $headers
 * @property Signature $signature
 *
 * @link https://tools.ietf.org/html/rfc7519
 *
 * @phpstan-import-type encryption_jwt_errors from EncryptionTypes
 */
ZEPHIR_INIT_CLASS(Phalcon_Encryption_Security_JWT_Token_Token)
{
	ZEPHIR_REGISTER_CLASS(Phalcon\\Encryption\\Security\\JWT\\Token, Token, phalcon, encryption_security_jwt_token_token, phalcon_encryption_security_jwt_token_token_method_entry, 0);

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_encryption_security_jwt_token_token_ce, SL("claims"), &_zc0, ZEND_ACC_PRIVATE, 0, SL("Phalcon\\Encryption\\Security\\JWT\\Token\\Item"));
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_encryption_security_jwt_token_token_ce, SL("headers"), &_zc0, ZEND_ACC_PRIVATE, 0, SL("Phalcon\\Encryption\\Security\\JWT\\Token\\Item"));
	}

	{
		zval _zc0;
		ZVAL_UNDEF(&_zc0);
		zephir_declare_typed_property(phalcon_encryption_security_jwt_token_token_ce, SL("signature"), &_zc0, ZEND_ACC_PRIVATE, 0, SL("Phalcon\\Encryption\\Security\\JWT\\Token\\Signature"));
	}

	return SUCCESS;
}

/**
 * Token constructor.
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, __construct)
{
	zval *headers, headers_sub, *claims, claims_sub, *signature, signature_sub;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&headers_sub);
	ZVAL_UNDEF(&claims_sub);
	ZVAL_UNDEF(&signature_sub);
	ZEND_TLS zend_string *_zephir_interned[3];
	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(headers, phalcon_encryption_security_jwt_token_item_ce)
		Z_PARAM_OBJECT_OF_CLASS(claims, phalcon_encryption_security_jwt_token_item_ce)
		Z_PARAM_OBJECT_OF_CLASS(signature, phalcon_encryption_security_jwt_token_signature_ce)
	ZEND_PARSE_PARAMETERS_END();
	zephir_fetch_params_without_memory_grow(3, 0, &headers, &claims, &signature);
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "headers"), 741, headers);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "claims"), 742, claims);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
	zephir_update_property_zval_cached(this_ptr, ZEPHIR_INTERNED(_zephir_interned[2], "signature"), 743, signature);
	if (UNEXPECTED(EG(exception))) {
		return;
	}
}

/**
 * Return the registered claims
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, getClaims)
{

	RETURN_MEMBER(getThis(), "claims");
}

/**
 * Return the registered headers
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, getHeaders)
{

	RETURN_MEMBER(getThis(), "headers");
}

/**
 * Return the payload
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, getPayload)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[4];
	zval _0, _1, _2, _3;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZEND_TLS zend_string *_zephir_interned[2];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 4, __func__);

	zephir_read_property_cached(&_0, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "headers"), 741, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_1, &_0, "getEncoded", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_2, this_ptr, ZEPHIR_INTERNED(_zephir_interned[1], "claims"), 742, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_3, &_2, "getEncoded", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSV(return_value, &_1, ".", &_3);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Return the signature
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, getSignature)
{

	RETURN_MEMBER(getThis(), "signature");
}

/**
 * Return the token
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, getToken)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[3];
	zval _0, _1, _2;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[2];
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 3, __func__);

	ZEPHIR_CALL_METHOD_CACHED(&_0, this_ptr, "getPayload", &_zephir_call_cache[0]);
	zephir_check_call_status();
	zephir_read_property_cached(&_1, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "signature"), 743, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "getEncoded", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_CONCAT_VSV(return_value, &_0, ".", &_2);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	RETURN_MM();
}

/**
 * Validate the token against the claims registered in the validator.
 *
 * Only claims that have a value in the validator are checked. A claim left
 * as null expresses no expectation and is skipped.
 *
 * Security note: this method checks the claims only. It does not verify
 * the signature. A token accepted by validate() alone is unauthenticated.
 * Always also call verify() (or Validator::validateSignature()) and treat
 * an empty error array as valid only after the signature check passes.
 * A signature-aware default is planned for a future major version.
 *
 * @phpstan-return encryption_jwt_errors
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, validate)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[7];
	zephir_foreach_cursor _5;
	HashPosition _2;
	zval methods;
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zval *validator, validator_sub, claimValue, method, _0, _1, *_3, _4;

	ZVAL_UNDEF(&validator_sub);
	ZVAL_UNDEF(&claimValue);
	ZVAL_UNDEF(&method);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&methods);
	ZEND_TLS zend_string *_zephir_interned[7];
	ZEND_TLS zephir_method_cache _zephir_call_cache[8];
	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(validator, phalcon_encryption_security_jwt_validator_ce)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 7, __func__);
	zephir_fetch_params(1, 1, 0, &validator);
	ZEPHIR_INIT_VAR(&methods);
	zephir_create_array(&methods, 7, 0);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_1);
	ZVAL_STRING(&_1, "aud");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[0], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[0], "validateAudience"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "exp");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[1], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[1], "validateExpiration"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "jti");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[2], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[2], "validateId"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[3]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "iat");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[3], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[3], "validateIssuedAt"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "iss");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[4], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[4], "validateIssuer"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "nbf");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[5], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[5], "validateNotBefore"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_RESOLVE_METHOD_CACHED(validator, "get", &_zephir_call_cache[6]);
	zephir_check_call_status();
	ZEPHIR_INIT_NVAR(&_1);
	ZVAL_STRING(&_1, "sub");
	ZEPHIR_CALL_METHOD_CACHED(&_0, validator, "get", &_zephir_call_cache[6], &_1);
	zephir_check_call_status();
	zephir_array_update_key(&methods, ZEPHIR_INTERNED(_zephir_interned[6], "validateSubject"), &_0, PH_COPY | PH_SEPARATE);
	ZEPHIR_INIT_NVAR(&_1);
	_2 = zephir_foreach_init(&_1, &methods, 0);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	_5 = zephir_foreach_cursor_at(&_1, _2, 0);
	while (1) {
		_3 = zephir_foreach_next(&_1, &_5, 0, &_4);
		if (!_3) {
			break;
		}
		ZEPHIR_INIT_NVAR(&claimValue);
		ZVAL_COPY_DEREF(&claimValue, _3);
		ZEPHIR_INIT_NVAR(&method);
		ZVAL_COPY_VALUE(&method, &_4);
			if (Z_TYPE_P(&claimValue) != IS_NULL) {
				ZEPHIR_CALL_METHOD_ZVAL(NULL, validator, &method, NULL, 0, &claimValue);
				zephir_check_call_status();
			}
	}
	ZEPHIR_INIT_NVAR(&_1);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_RETURN_CALL_METHOD_CACHED(validator, "getErrors", &_zephir_call_cache[7]);
	zephir_check_call_status();
	RETURN_MM();
}

/**
 * Verify the signature
 */
PHP_METHOD(Phalcon_Encryption_Security_JWT_Token_Token, verify)
{
	zephir_method_globals ZEPHIR_METHOD_GLOBALS;
	zval *ZEPHIR_METHOD_SLOTS[9];
	zephir_method_globals *ZEPHIR_METHOD_GLOBALS_PTR = NULL;
	zend_long ZEPHIR_LAST_CALL_STATUS;
	zend_string *key = NULL;
	zval *signer, signer_sub, key_zv, _0, _1, _2, _3, _4, _5, _6;
	zval *this_ptr = getThis();

	ZVAL_UNDEF(&signer_sub);
	ZVAL_UNDEF(&key_zv);
	ZVAL_UNDEF(&_0);
	ZVAL_UNDEF(&_1);
	ZVAL_UNDEF(&_2);
	ZVAL_UNDEF(&_3);
	ZVAL_UNDEF(&_4);
	ZVAL_UNDEF(&_5);
	ZVAL_UNDEF(&_6);
	ZEND_TLS zend_string *_zephir_interned[1];
	ZEND_TLS zephir_method_cache _zephir_call_cache[6];
	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(signer, phalcon_encryption_security_jwt_signer_signerinterface_ce)
		Z_PARAM_STR(key)
	ZEND_PARSE_PARAMETERS_END();
	ZEPHIR_METHOD_GLOBALS_PTR = &ZEPHIR_METHOD_GLOBALS;
	zephir_memory_grow_stack(ZEPHIR_METHOD_GLOBALS_PTR, ZEPHIR_METHOD_SLOTS, 9, __func__);
	signer = ZEND_CALL_ARG(execute_data, 1);
	zephir_memory_observe(&key_zv);
	ZVAL_STR_COPY(&key_zv, key);
	ZEPHIR_CALL_METHOD_CACHED(&_0, signer, "getAlgHeader", &_zephir_call_cache[0]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_1, this_ptr, "getHeaders", &_zephir_call_cache[1]);
	zephir_check_call_status();
	ZEPHIR_RESOLVE_METHOD_CACHED(&_1, "get", &_zephir_call_cache[2]);
	zephir_check_call_status();
	ZEPHIR_INIT_VAR(&_3);
	ZVAL_STRING(&_3, "alg");
	ZEPHIR_CALL_METHOD_CACHED(&_2, &_1, "get", &_zephir_call_cache[2], &_3);
	zephir_check_call_status();
	if (!ZEPHIR_IS_IDENTICAL(&_0, &_2)) {
		RETURN_MM_BOOL(0);
	}
	ZEPHIR_RESOLVE_METHOD_CACHED(signer, "verify", &_zephir_call_cache[3]);
	zephir_check_call_status();
	zephir_read_property_cached(&_4, this_ptr, ZEPHIR_INTERNED(_zephir_interned[0], "signature"), 743, PH_NOISY_CC | PH_READONLY);
	if (UNEXPECTED(EG(exception))) {
		ZEPHIR_MM_RESTORE();
		return;
	}
	ZEPHIR_CALL_METHOD_CACHED(&_5, &_4, "getHash", &_zephir_call_cache[4]);
	zephir_check_call_status();
	ZEPHIR_CALL_METHOD_CACHED(&_6, this_ptr, "getPayload", &_zephir_call_cache[5]);
	zephir_check_call_status();
	ZEPHIR_RETURN_CALL_METHOD_CACHED(signer, "verify", &_zephir_call_cache[3], &_5, &_6, &key_zv);
	zephir_check_call_status();
	RETURN_MM();
}

