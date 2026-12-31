
extern zend_class_entry *phalcon_factory_traits_configtrait_ce;

ZEPHIR_INIT_CLASS(Phalcon_Factory_Traits_ConfigTrait);

PHP_METHOD(Phalcon_Factory_Traits_ConfigTrait, checkConfig);
PHP_METHOD(Phalcon_Factory_Traits_ConfigTrait, checkConfigElement);
PHP_METHOD(Phalcon_Factory_Traits_ConfigTrait, getNameAndOptions);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_factory_traits_configtrait_checkconfig, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, config)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_factory_traits_configtrait_checkconfigelement, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, config, 0)
	ZEND_ARG_TYPE_INFO(0, element, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_factory_traits_configtrait_getnameandoptions, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, config)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, element, IS_STRING, 0, "'adapter'")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_factory_traits_configtrait_method_entry) {
	PHP_ME(Phalcon_Factory_Traits_ConfigTrait, checkConfig, arginfo_phalcon_factory_traits_configtrait_checkconfig, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Factory_Traits_ConfigTrait, checkConfigElement, arginfo_phalcon_factory_traits_configtrait_checkconfigelement, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Factory_Traits_ConfigTrait, getNameAndOptions, arginfo_phalcon_factory_traits_configtrait_getnameandoptions, ZEND_ACC_PROTECTED)
	PHP_FE_END
};
