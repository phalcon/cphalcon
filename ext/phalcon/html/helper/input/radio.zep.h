
extern zend_class_entry *phalcon_html_helper_input_radio_ce;

ZEPHIR_INIT_CLASS(Phalcon_Html_Helper_Input_Radio);

PHP_METHOD(Phalcon_Html_Helper_Input_Radio, processUnchecked);

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_phalcon_html_helper_input_radio_processunchecked, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_html_helper_input_radio_method_entry) {
	PHP_ME(Phalcon_Html_Helper_Input_Radio, processUnchecked, arginfo_phalcon_html_helper_input_radio_processunchecked, ZEND_ACC_PROTECTED)
	PHP_FE_END
};
