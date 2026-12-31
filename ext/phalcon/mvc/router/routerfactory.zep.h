
extern zend_class_entry *phalcon_mvc_router_routerfactory_ce;

ZEPHIR_INIT_CLASS(Phalcon_Mvc_Router_RouterFactory);

PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, load);
PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, newInstance);
PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, getExceptionClass);
PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, checkConfig);
PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, checkConfigElement);
PHP_METHOD(Phalcon_Mvc_Router_RouterFactory, getNameAndOptions);

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_load, 0, 1, Phalcon\\Mvc\\RouterInterface, 0)
	ZEND_ARG_INFO(0, config)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_newinstance, 0, 0, Phalcon\\Mvc\\RouterInterface, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, defaultRoutes, _IS_BOOL, 0, "true")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_getexceptionclass, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_checkconfig, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, config)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_checkconfigelement, 0, 2, IS_ARRAY, 0)
	ZEND_ARG_ARRAY_INFO(0, config, 0)
	ZEND_ARG_TYPE_INFO(0, element, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_routerfactory_getnameandoptions, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_INFO(0, config)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, element, IS_STRING, 0, "'adapter'")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_mvc_router_routerfactory_method_entry) {
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, load, arginfo_phalcon_mvc_router_routerfactory_load, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, newInstance, arginfo_phalcon_mvc_router_routerfactory_newinstance, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, getExceptionClass, arginfo_phalcon_mvc_router_routerfactory_getexceptionclass, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, checkConfig, arginfo_phalcon_mvc_router_routerfactory_checkconfig, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, checkConfigElement, arginfo_phalcon_mvc_router_routerfactory_checkconfigelement, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Mvc_Router_RouterFactory, getNameAndOptions, arginfo_phalcon_mvc_router_routerfactory_getnameandoptions, ZEND_ACC_PROTECTED)
	PHP_FE_END
};
