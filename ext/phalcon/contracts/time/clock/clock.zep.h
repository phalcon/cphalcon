
extern zend_class_entry *phalcon_contracts_time_clock_clock_ce;

ZEPHIR_INIT_CLASS(Phalcon_Contracts_Time_Clock_Clock);

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_phalcon_contracts_time_clock_clock_now, 0, 0, DateTimeImmutable, 0)
ZEND_END_ARG_INFO()

ZEPHIR_INIT_FUNCS(phalcon_contracts_time_clock_clock_method_entry) {
	PHP_ABSTRACT_ME(Phalcon_Contracts_Time_Clock_Clock, now, arginfo_phalcon_contracts_time_clock_clock_now)
	PHP_FE_END
};
