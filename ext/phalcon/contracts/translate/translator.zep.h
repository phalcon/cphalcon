
extern zend_class_entry *phalcon_contracts_translate_translator_ce;

ZEPHIR_INIT_CLASS(Phalcon_Contracts_Translate_Translator);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_translate_translator__, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, translateKey, IS_STRING, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, placeholders, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_translate_translator_has, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, index, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_translate_translator_query, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, translateKey, IS_STRING, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, placeholders, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_translate_translator_t, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, translateKey, IS_STRING, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, placeholders, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_contracts_translate_translator_method_entry) {
	PHP_ABSTRACT_ME(Phalcon_Contracts_Translate_Translator, _, arginfo_phalcon_contracts_translate_translator__)
	PHP_ABSTRACT_ME(Phalcon_Contracts_Translate_Translator, has, arginfo_phalcon_contracts_translate_translator_has)
	PHP_ABSTRACT_ME(Phalcon_Contracts_Translate_Translator, query, arginfo_phalcon_contracts_translate_translator_query)
	PHP_ABSTRACT_ME(Phalcon_Contracts_Translate_Translator, t, arginfo_phalcon_contracts_translate_translator_t)
	PHP_FE_END
};
