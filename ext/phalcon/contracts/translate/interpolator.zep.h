
extern zend_class_entry *phalcon_contracts_translate_interpolator_ce;

ZEPHIR_INIT_CLASS(Phalcon_Contracts_Translate_Interpolator);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_translate_interpolator_replaceplaceholders, 0, 1, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, translation, IS_STRING, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, placeholders, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_contracts_translate_interpolator_method_entry) {
	PHP_ABSTRACT_ME(Phalcon_Contracts_Translate_Interpolator, replacePlaceholders, arginfo_phalcon_contracts_translate_interpolator_replaceplaceholders)
	PHP_FE_END
};
