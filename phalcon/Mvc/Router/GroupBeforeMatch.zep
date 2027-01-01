
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc\Router;

use Closure;
use Phalcon\Mvc\Router\Exceptions\BeforeMatchNotCallable;
use Phalcon\Mvc\RouterInterface;

/**
 * The before-match condition of a route that is in a group with its own
 * condition. Both conditions must accept the request.
 */
final class GroupBeforeMatch
{
    /**
     * @var mixed
     */
    private group;
    /**
     * @var mixed
     */
    private route;

    /**
     * @param mixed group The condition of the group
     * @param mixed route The condition of the route
     */
    public function __construct(var group, var route)
    {
        let this->group = group,
            this->route = route;
    }

    /**
     * @throws BeforeMatchNotCallable
     */
    public function __invoke(string uri, <RouteInterface> route, <RouterInterface> router) -> bool
    {
        var beforeMatch, conditions;

        let conditions = [this->group, this->route];

        for beforeMatch in conditions {
            if unlikely !is_callable(beforeMatch) {
                throw new BeforeMatchNotCallable();
            }

            if !{beforeMatch}(uri, route, router) {
                return false;
            }
        }

        return true;
    }

    /**
     * The router writes its cache file with `var_export()`
     *
     * @phpstan-param array{group: mixed, route: mixed} $data
     */
    public static function __set_state(array data) -> <GroupBeforeMatch>
    {
        return new GroupBeforeMatch(data["group"], data["route"]);
    }

    /**
     * Returns the condition of the route
     */
    public function getRouteCondition() -> var
    {
        return this->route;
    }

    /**
     * Checks if one of the conditions is a closure. A closure cannot be cached.
     */
    public function hasClosure() -> bool
    {
        return this->group instanceof Closure || this->route instanceof Closure;
    }
}
