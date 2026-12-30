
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
use Phalcon\Auth\Exceptions\DoesNotImplement;
use Phalcon\Auth\Guard\Config\SessionGuardConfig;
use Phalcon\Auth\Internal\ContainerResolver;
use Phalcon\Auth\Internal\Options;
use Phalcon\Contracts\Auth\Adapter\Adapter;
use Phalcon\Contracts\Auth\Adapter\RememberAdapter;
use Phalcon\Contracts\Auth\AuthRemember;
use Phalcon\Contracts\Auth\AuthTypes;
use Phalcon\Contracts\Auth\AuthUser;
use Phalcon\Contracts\Auth\Guard\BasicAuth;
use Phalcon\Contracts\Auth\Guard\GuardStateful;
use Phalcon\Contracts\Auth\RememberToken;
use Phalcon\Contracts\Time\Clock\Clock;
use Phalcon\Http\RequestInterface;
use Phalcon\Http\Response\CookiesInterface;
use Phalcon\Session\ManagerInterface as SessionManagerInterface;
use Phalcon\Support\Helper\Json\Encode;
use Phalcon\Time\Clock\SystemClock;

/**
 * @phpstan-import-type auth_credentials from AuthTypes
 *
 * @extends AbstractGuard<SessionGuardConfig>
 */
class Session extends AbstractGuard implements GuardStateful, BasicAuth
{
    protected <Clock> clock;
    protected <CookiesInterface> cookies;
    protected <RequestInterface> request;
    protected <SessionManagerInterface> session;
    protected bool viaRemember = false;

    public function __construct(
        <Adapter> adapter,
        <RequestInterface> request,
        <CookiesInterface> cookies,
        <SessionManagerInterface> session,
        <SessionGuardConfig> config = null,
        <Clock> clock = null
    ) {
        let this->request = request;
        let this->cookies = cookies;
        let this->session = session;

        if (config === null) {
            let config = new SessionGuardConfig();
        }

        if (clock === null) {
            let clock = SystemClock::fromUTC();
        }

        let this->clock = clock;

        parent::__construct(adapter, config);
    }

    /**
     * @param array<string, mixed> $options
     */
    public static function fromOptions(
        <Adapter> adapter,
        var container,
        array options
    ) -> <static> {
        var clock, config;

        let config = new SessionGuardConfig(
            Options::stringOrNull(options, "suffix"),
            Options::stringOrNull(options, "name"),
            Options::stringOrNull(options, "rememberName"),
            isset(options["rememberTtl"]) ? (int) options["rememberTtl"] : null,
            isset(options["rememberSecure"]) ? (bool) options["rememberSecure"] : true
        );

        let clock = ContainerResolver::resolveOptional(
            container,
            options,
            "clock",
            Clock::class,
            "Session guard"
        );

        return new static(
            adapter,
            ContainerResolver::resolveCandidate(
                container,
                options,
                "request",
                RequestInterface::class,
                "request",
                "Session guard"
            ),
            ContainerResolver::resolveCandidate(
                container,
                options,
                "cookies",
                CookiesInterface::class,
                "cookies",
                "Session guard"
            ),
            ContainerResolver::resolveCandidate(
                container,
                options,
                "session",
                SessionManagerInterface::class,
                "session",
                "Session guard"
            ),
            config,
            clock
        );
    }

    /**
     * @phpstan-param auth_credentials $credentials
     *
     * @throws Exception
     */
    public function attempt(array credentials = [], bool remember = false) -> bool
    {
        if (!this->validate(credentials)) {
            return false;
        }

        this->login(this->lastUserAttempted, remember);

        return true;
    }

    /**
     * @param array<string, mixed> $extraConditions
     *
     * @throws Exception
     */
    public function basic(string field = "email", array extraConditions = []) -> bool
    {
        if (this->check()) {
            return true;
        }

        return this->attemptBasic(field, extraConditions);
    }

    public function getName() -> string
    {
        return this->config->getName();
    }

    public function getRememberName() -> string
    {
        return this->config->getRememberName();
    }

    /**
     * @throws Exception
     */
    public function login(<AuthUser> user, bool remember = false) -> void
    {
        this->fireManagerEvent("auth:beforeLogin", null, false);

        /**
         * Rotate the session id when the privilege level changes
         * (anonymous -> authenticated) to defeat session fixation (CWE-384).
         */
        this->session->regenerateId();

        this->session->set(this->getName(), user->getAuthIdentifier());

        if (remember) {
            DoesNotImplement::assert(
                this->adapter,
                RememberAdapter::class,
                "Adapter",
                "RememberAdapter"
            );
            this->rememberUser(user);
        }

        this->setUser(user);

        this->fireManagerEvent("auth:afterLogin", null, false);
    }

    /**
     * @throws Exception
     */
    public function loginById(int | string id, bool remember = false) -> <AuthUser> | false
    {
        var resolved;

        let resolved = this->adapter->retrieveById(id);
        if (resolved === null) {
            return false;
        }

        this->login(resolved, remember);

        return resolved;
    }

    public function logout() -> void
    {
        var current, recaller, token, tokenRow;

        let current = this->user();

        this->fireManagerEvent("auth:beforeLogout", ["user" : current], false);

        let recaller = this->recaller();
        if (recaller !== null) {
            if (current instanceof AuthRemember) {
                let token    = recaller->getToken();
                let tokenRow = current->getRememberToken(token);
                if (typeof tokenRow === "object") {
                    tokenRow->delete();
                }
            }

            /**
             * The cookie can belong to another account (account switch).
             * Remove it whatever the current user is, so the next request
             * cannot promote it back into a session.
             */
            if (this->cookies->has(this->getRememberName())) {
                this->cookies->delete(this->getRememberName());
            }
        }

        this->session->remove(this->getName());

        /**
         * Rotate the session id on logout so the id that was authenticated
         * cannot be reused after sign-out (session fixation / reuse). Matches
         * the rotation done in login().
         */
        this->session->regenerateId();

        this->fireManagerEvent("auth:afterLogout", ["user" : current], false);

        let this->user = null;
    }

    /**
     * @phpstan-param auth_credentials $credentials
     */
    public function once(array credentials = []) -> bool
    {
        this->fireManagerEvent("auth:beforeLogin", null, false);

        if (this->validate(credentials)) {
            this->setUser(this->lastUserAttempted);
            this->fireManagerEvent("auth:afterLogin", null, false);

            return true;
        }

        return false;
    }

    /**
     * @param array<string, mixed> $extraConditions
     */
    public function onceBasic(
        string field = "email",
        array extraConditions = []
    ) -> <AuthUser> | false {
        var credentials, user;

        let credentials = this->basicCredentials(field);
        if (credentials === null) {
            return false;
        }

        if (this->once(array_merge(credentials, extraConditions))) {
            /** @var AuthUser $user (non-null after successful once()) */
            let user = this->user;

            return user;
        }

        return false;
    }

    public function user() -> <AuthUser> | null
    {
        var fromRecaller, id, recaller;

        if (this->user !== null) {
            return this->user;
        }

        let id = this->session->get(this->getName());
        if (typeof id === "int" || typeof id === "string") {
            let this->user = this->adapter->retrieveById(id);
        }

        let recaller = this->recaller();
        if (this->user === null && recaller !== null) {
            let fromRecaller = this->userFromRecaller(recaller);
            if (fromRecaller !== null) {
                let this->user = fromRecaller;

                /**
                 * Promotion from the remember cookie is also a privilege
                 * change, so rotate the session id here too (CWE-384).
                 */
                this->session->regenerateId();
                this->session->set(this->getName(), fromRecaller->getAuthIdentifier());
            }
        }

        return this->user;
    }

    /**
     * @phpstan-param auth_credentials $credentials
     *
     * @phpstan-assert-if-true !null $this->lastUserAttempted
     */
    public function validate(array credentials = []) -> bool
    {
        var resolved;

        let resolved                = this->adapter->retrieveByCredentials(credentials);
        let this->lastUserAttempted = resolved;

        return this->hasValidCredentials(resolved, credentials);
    }

    public function viaRemember() -> bool
    {
        return this->viaRemember;
    }

    /**
     * @param array<string, mixed> $extraConditions
     *
     * @throws Exception
     */
    protected function attemptBasic(string field, array extraConditions = []) -> bool
    {
        var credentials;

        let credentials = this->basicCredentials(field);
        if (credentials === null) {
            return false;
        }

        return this->attempt(array_merge(credentials, extraConditions));
    }

    /**
     * @return array<string, mixed>|null
     */
    protected function basicCredentials(string field) -> array | null
    {
        var basic;

        let basic = this->request->getBasicAuth();
        if (basic === null) {
            return null;
        }

        return [
            field      : basic["username"],
            "password" : basic["password"]
        ];
    }

    protected function createRememberToken(<AuthUser> user) -> <RememberToken>
    {
        var adapter;
        /** @var RememberAdapter $adapter */
        let adapter = this->adapter;

        return adapter->createRememberToken(user);
    }

    protected function recaller() -> <UserRemember> | null
    {
        var raw;

        if (!this->cookies->has(this->getRememberName())) {
            return null;
        }

        let raw = this->cookies->get(this->getRememberName())->getValue();
        if (empty(raw)) {
            return null;
        }

        if (typeof raw === "string") {
            return new UserRemember(raw);
        }

        if (typeof raw !== "array") {
            return null;
        }

        /** @var array<string, mixed> $raw */
        return new UserRemember(raw);
    }

    protected function rememberUser(<AuthUser> user) -> void
    {
        var agent, payload, token;

        let token = this->createRememberToken(user);

        let agent   = (string) this->request->getUserAgent();
        let payload = (new Encode())->__invoke(
            [
                "id"         : user->getAuthIdentifier(),
                "token"      : token->getToken(),
                "user_agent" : agent
            ],
            JSON_THROW_ON_ERROR
        );

        /**
         * The remember cookie is a bearer credential: keep it off JavaScript
         * (httpOnly) and off plaintext transports (secure) (CWE-1004 /
         * CWE-614). The Secure flag comes from the configuration, not from
         * the request scheme, so a TLS-terminating proxy that reports plain
         * HTTP to the backend cannot downgrade it.
         */
        this->cookies->set(
            this->getRememberName(),
            payload,
            this->clock->now()->getTimestamp() + this->config->getRememberTtl(),
            "/",
            this->config->getRememberSecure(),
            "",
            true
        );
    }

    protected function userFromRecaller(<UserRemember> recaller) -> <AuthUser> | null
    {
        var id, resolved;

        if (!(this->adapter instanceof RememberAdapter)) {
            return null;
        }

        let id = recaller->getId();
        if (id === null) {
            return null;
        }

        /**
         * Compare the stored user agent with the one of the current request,
         * not with the value carried by the cookie itself.
         */
        let resolved = this->adapter->retrieveByToken(
            id,
            recaller->getToken(),
            (string) this->request->getUserAgent()
        );

        let this->viaRemember = resolved !== null;

        return resolved;
    }
}
