
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by sinbadxiii/cphalcon-auth
 * @link    https://github.com/sinbadxiii/cphalcon-auth
 */

namespace Phalcon\Auth\Guard;

use Phalcon\Auth\Exception;
use Phalcon\Contracts\Auth\Guard\Guard;
use Phalcon\Support\AbstractLocator;

/**
 * Service locator for Phalcon\Auth guards. It gives the class name of a
 * guard; Phalcon\Auth\ManagerFactory creates the object with its options.
 *
 * @extends AbstractLocator<Guard>
 */
class GuardLocator extends AbstractLocator
{
    /**
     * @return class-string<\Throwable>
     */
    protected function getExceptionClass() -> string
    {
        return Exception::class;
    }

    /**
     * @return class-string
     */
    protected function getInterfaceClass() -> string
    {
        return Guard::class;
    }

    /**
     * @return array<string, class-string<Guard>>
     */
    protected function getServices() -> array
    {
        return [
            "session" : Session::class,
            "token"   : Token::class
        ];
    }
}
