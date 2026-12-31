
extern zend_class_entry *phalcon_html_taglocator_ce;

ZEPHIR_INIT_CLASS(Phalcon_Html_TagLocator);

PHP_METHOD(Phalcon_Html_TagLocator, __construct);
PHP_METHOD(Phalcon_Html_TagLocator, __call);
PHP_METHOD(Phalcon_Html_TagLocator, getInstance);
PHP_METHOD(Phalcon_Html_TagLocator, has);
PHP_METHOD(Phalcon_Html_TagLocator, set);
PHP_METHOD(Phalcon_Html_TagLocator, getDefaultServices);

ZEND_BEGIN_ARG_INFO_EX(arginfo_phalcon_html_taglocator___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, escaper, Phalcon\\Html\\Escaper\\EscaperInterface, 0)
ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, services, IS_ARRAY, 0, "[]")
	ZEND_ARG_OBJ_TYPE_MASK(0, response, Phalcon\\Http\\ResponseInterface, MAY_BE_NULL, "null")
	ZEND_ARG_OBJ_TYPE_MASK(0, url, Phalcon\\Mvc\\Url\\UrlInterface, MAY_BE_NULL, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_phalcon_html_taglocator___call, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_ARRAY_INFO(0, arguments, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_MASK_EX(arginfo_phalcon_html_taglocator_getinstance, 0, 1, MAY_BE_OBJECT)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_html_taglocator_has, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_html_taglocator_set, 0, 2, IS_VOID, 0)

	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, definition, Closure, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_html_taglocator_getdefaultservices, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_html_taglocator_method_entry) {
	PHP_ME(Phalcon_Html_TagLocator, __construct, arginfo_phalcon_html_taglocator___construct, ZEND_ACC_PUBLIC|ZEND_ACC_CTOR)
	PHP_ME(Phalcon_Html_TagLocator, __call, arginfo_phalcon_html_taglocator___call, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Html_TagLocator, getInstance, arginfo_phalcon_html_taglocator_getinstance, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Html_TagLocator, has, arginfo_phalcon_html_taglocator_has, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Html_TagLocator, set, arginfo_phalcon_html_taglocator_set, ZEND_ACC_PUBLIC)
	PHP_ME(Phalcon_Html_TagLocator, getDefaultServices, arginfo_phalcon_html_taglocator_getdefaultservices, ZEND_ACC_PROTECTED)
	PHP_FE_END
};
