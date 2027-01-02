
extern zend_class_entry *phalcon_mvc_router_groupbeforematch_ce;

ZEPHIR_INIT_CLASS(Phalcon_Mvc_Router_GroupBeforeMatch);

PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, __construct);
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, __invoke);
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, hasClosure);
PHP_METHOD(Phalcon_Mvc_Router_GroupBeforeMatch, toArray);

ZEND_BEGIN_ARG_INFO_EX(arginfo_phalcon_mvc_router_groupbeforematch___construct, 0, 0, 2)
	ZEND_ARG_INFO(0, group)
	ZEND_ARG_INFO(0, route)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_groupbeforematch___invoke, 0, 3, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, uri, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, route, Phalcon\\Mvc\\Router\\RouteInterface, 0)
	ZEND_ARG_OBJ_INFO(0, router, Phalcon\\Mvc\\RouterInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_groupbeforematch_hasclosure, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_mvc_router_groupbeforematch_toarray, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_mvc_router_groupbeforematch_method_entry) {
	PHP_ME(Phalcon_Mvc_Router_GroupBeforeMatch, __construct, arginfo_phalcon_mvc_router_groupbeforematch___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Phalcon_Mvc_Router_GroupBeforeMatch, __invoke, arginfo_phalcon_mvc_router_groupbeforematch___invoke, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Mvc_Router_GroupBeforeMatch, hasClosure, arginfo_phalcon_mvc_router_groupbeforematch_hasclosure, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Mvc_Router_GroupBeforeMatch, toArray, arginfo_phalcon_mvc_router_groupbeforematch_toarray, ZEND_ACC_PUBLIC)
	PHP_FE_END
};
