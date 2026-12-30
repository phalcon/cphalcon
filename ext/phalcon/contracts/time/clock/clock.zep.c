
#ifdef HAVE_CONFIG_H
#include "../../../../ext_config.h"
#endif

#include <php.h>
#include "../../../../php_ext.h"
#include "../../../../ext.h"

#include <Zend/zend_exceptions.h>

#include "kernel/main.h"


/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by lcobucci/clock
 *
 * @link    https://github.com/lcobucci/clock
 * @license https://github.com/lcobucci/clock/blob/3.7.x/LICENSE
 */
/**
 * Canonical contract for the clocks of Phalcon\Time\Clock.
 */
ZEPHIR_INIT_CLASS(Phalcon_Contracts_Time_Clock_Clock)
{
	ZEPHIR_REGISTER_INTERFACE(Phalcon\\Contracts\\Time\\Clock, Clock, phalcon, contracts_time_clock_clock, phalcon_contracts_time_clock_clock_method_entry);

	return SUCCESS;
}

/**
 * Returns the current time
 */
ZEPHIR_DOC_METHOD(Phalcon_Contracts_Time_Clock_Clock, now);
