
extern zend_class_entry *phalcon_support_helperlocator_ce;

ZEPHIR_INIT_CLASS(Phalcon_Support_HelperLocator);

PHP_METHOD(Phalcon_Support_HelperLocator, __construct);
PHP_METHOD(Phalcon_Support_HelperLocator, __call);
PHP_METHOD(Phalcon_Support_HelperLocator, getInstance);
PHP_METHOD(Phalcon_Support_HelperLocator, getExceptionClass);
PHP_METHOD(Phalcon_Support_HelperLocator, getServices);
PHP_METHOD(Phalcon_Support_HelperLocator, init);

ZEND_BEGIN_ARG_INFO_EX(arginfo_phalcon_support_helperlocator___construct, 0, 0, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, services, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_phalcon_support_helperlocator___call, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_ARRAY_INFO(0, arguments, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_phalcon_support_helperlocator_getinstance, 0, 1, MAY_BE_OBJECT)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_support_helperlocator_getexceptionclass, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_support_helperlocator_getservices, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_support_helperlocator_init, 0, 0, IS_VOID, 0)

ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, services, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_support_helperlocator_method_entry) {
	PHP_ME(Phalcon_Support_HelperLocator, __construct, arginfo_phalcon_support_helperlocator___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Phalcon_Support_HelperLocator, __call, arginfo_phalcon_support_helperlocator___call, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Support_HelperLocator, getInstance, arginfo_phalcon_support_helperlocator_getinstance, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Support_HelperLocator, getExceptionClass, arginfo_phalcon_support_helperlocator_getexceptionclass, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Support_HelperLocator, getServices, arginfo_phalcon_support_helperlocator_getservices, ZEND_ACC_PROTECTED)
	PHP_ME(Phalcon_Support_HelperLocator, init, arginfo_phalcon_support_helperlocator_init, ZEND_ACC_PROTECTED)
	PHP_FE_END
};
