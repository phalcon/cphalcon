
extern zend_class_entry *phalcon_contracts_html_taglocator_ce;

ZEPHIR_INIT_CLASS(Phalcon_Contracts_Html_TagLocator);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_phalcon_contracts_html_taglocator_getinstance, 0, 1, MAY_BE_OBJECT)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_contracts_html_taglocator_has, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_contracts_html_taglocator_method_entry) {
	PHP_ABSTRACT_ME(Phalcon_Contracts_Html_TagLocator, getInstance, arginfo_phalcon_contracts_html_taglocator_getinstance)
	PHP_ABSTRACT_ME(Phalcon_Contracts_Html_TagLocator, has, arginfo_phalcon_contracts_html_taglocator_has)
	PHP_FE_END
};
