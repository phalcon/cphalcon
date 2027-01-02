
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Session;

use InvalidArgumentException;
use Phalcon\Contracts\Session\SessionTypes;
use Phalcon\Di\AbstractInjectionAware;
use Phalcon\Di\DiInterface;
use Phalcon\Session\Exceptions\InvalidSessionAdapter;
use Phalcon\Session\Exceptions\InvalidSessionId;
use Phalcon\Session\Exceptions\InvalidSessionName;
use Phalcon\Session\Exceptions\SessionAlreadyStarted;
use Phalcon\Session\Exceptions\SessionModificationDenied;
use Phalcon\Traits\Php\HeaderTrait;
use Phalcon\Traits\Support\Helper\Arr\GetTrait;
use SessionHandlerInterface;
use Throwable;

/**
 * Session manager class
 *
 * @phpstan-import-type session_options from SessionTypes
 */
class Manager extends AbstractInjectionAware implements ManagerInterface
{
    use GetTrait;
    use HeaderTrait;

    /**
     * The id of the last request is not valid after reset(). The session
     * belongs to the process, so the mark is the same for all managers.
     */
    private static bool isReset = false;
    private ?<SessionHandlerInterface> adapter = null;
    private string name = "";
    /**
     * @var array<string, mixed>
     *
     * @phpstan-var session_options
     */
    private array options = [];
    private string uniqueId = "";

    /**
     * Manager constructor.
     *
     * @phpstan-param session_options $options
     */
    public function __construct(array options = [])
    {
        this->setOptions(options);
    }

    /**
     * Alias: Gets a session variable from an application context
     *
     * @param string $key
     *
     * @return mixed
     */
    public function __get(string key) -> var
    {
        return this->get(key);
    }

    /**
     * Alias: Check whether a session variable is set in an application context
     *
     * @param string $key
     *
     * @return bool
     */
    public function __isset(string key) -> bool
    {
        return this->has(key);
    }

    /**
     * Alias: Sets a session variable in an application context
     *
     * @param string $key
     * @param mixed  $value
     */
    public function __set(string key, var value) -> void
    {
        this->set(key, value);
    }

    /**
     * Alias: Removes a session variable from an application context
     *
     * @param string $key
     */
    public function __unset(string key) -> void
    {
        this->remove(key);
    }

    /**
     * Destroy/end a session
     */
    public function destroy() -> void
    {
        if (true === this->exists()) {
            session_unset();
            session_destroy();
        }
    }

    /**
     * Check whether the session has been started
     *
     * @return bool
     */
    public function exists() -> bool
    {
        return (session_status() === self::SESSION_ACTIVE);
    }

    /**
     * Gets a session variable from an application context
     *
     * @param string     $key
     * @param mixed|null $defaultValue
     * @param bool       $remove
     *
     * @return mixed|null
     */
    public function get(
        string key,
        var defaultValue = null,
        bool remove = false
    ) -> var {
        var value, uniqueKey;

        let value = null;

        if (false === this->exists()) {
            // To use $_SESSION variable we need to start session first
            return value;
        }

        let uniqueKey = this->getUniqueKey(key),
            value     = this->getArrVal(_SESSION, uniqueKey, defaultValue);

        if remove {
            unset(_SESSION[uniqueKey]);
        }

        return value;
    }

    /**
     * Returns the stored session adapter
     */
    public function getAdapter() -> <SessionHandlerInterface> | null
    {
        return this->adapter;
    }

    /**
     * Returns the session id
     */
    public function getId() -> string
    {
        if self::isReset {
            return "";
        }

        return session_id();
    }

    /**
     * Returns the name of the session
     */
    public function getName() -> string
    {
        if "" === this->name {
            let this->name = session_name();
        }

        return this->name;
    }

    /**
     * Get internal options
     *
     * @phpstan-return session_options
     */
    public function getOptions() -> array
    {
        return this->options;
    }

    /**
     * Check whether a session variable is set in an application context
     */
    public function has(string key) -> bool
    {
        var uniqueKey;

        if false === this->exists() {
            // To use $_SESSION variable we need to start session first
            return false;
        }

        let uniqueKey = this->getUniqueKey(key);

        return isset _SESSION[uniqueKey];
    }

    /**
     * Regenerates the session id via `session_regenerate_id()` (when the
     * session is active). The registered save handler persists the data
     * under the new id.
     */
    public function regenerateId(bool deleteOldSession = true) -> <ManagerInterface>
    {
        if true === this->exists() {
            session_regenerate_id(deleteOldSession);
        }

        return this;
    }

    /**
     * Removes a session variable from an application context
     */
    public function remove(string key) -> void
    {
        var uniqueKey;

        // To use $_SESSION variable we need to start session first
        if true === this->exists() {
            let uniqueKey = this->getUniqueKey(key);

            unset _SESSION[uniqueKey];
        }
    }

    /**
     * Ends the session of a request, in a process that serves more than one
     * request. It writes and closes the session. The next start() uses the id
     * of the cookie of the next request, or a new id.
     */
    public function reset() -> void
    {
        var error, exception, key;

        let error = null;

        try {
            session_write_close();
        } catch Throwable, exception {
            // The data is not for the next request, also after an error
            let error = exception;
        }

        if typeof _SESSION == "array" {
            for key in array_keys(_SESSION) {
                unset _SESSION[key];
            }
        }

        let self::isReset = true;

        if error !== null {
            throw error;
        }
    }

    /**
     * Sets a session variable in an application context
     */
    public function set(string key, var value) -> void
    {
        var uniqueKey;

        // To use $_SESSION variable we need to start session first
        if true === this->exists() {
            let uniqueKey = this->getUniqueKey(key);

            let _SESSION[uniqueKey] = value;
        }
    }

    /**
     * Set the adapter for the session
     */
    public function setAdapter(<SessionHandlerInterface> adapter) -> <ManagerInterface>
    {
        let this->adapter = adapter;

        return this;
    }

    /**
     * Set session Id
     *
     * @return ManagerInterface
     * @throws InvalidSessionId
     * @throws SessionAlreadyStarted
     */
    public function setId(string sessionId) -> <ManagerInterface>
    {
        if unlikely (true === this->exists()) {
            throw new SessionAlreadyStarted();
        }

        if unlikely !preg_match("/^[a-zA-Z0-9,-]+$/D", sessionId) {
            throw new InvalidSessionId();
        }

        session_id(sessionId);

        let self::isReset = false;

        return this;
    }

    /**
     * Set the session name. Throw exception if the session has started
     * and do not allow poop names
     *
     * @param string $name
     *
     * @return ManagerInterface
     * @throws InvalidSessionName
     * @throws SessionModificationDenied
     */
    public function setName(string name) -> <ManagerInterface>
    {
        if unlikely true === this->exists() {
            throw new SessionModificationDenied();
        }

        if unlikely (
            !preg_match("/^[\p{L}\p{N}_-]+$/u", name) ||
            preg_match("/^[0-9]+$/", name)
        ) {
            throw new InvalidSessionName();
        }

        let this->name = name;

        session_name(name);

        return this;
    }

    /**
     * Sets session's options
     *
     * @phpstan-param session_options $options
     */
    public function setOptions(array options) -> void
    {
        let this->uniqueId = this->getArrVal(options, "uniqueId", ""),
            this->options  = options;
    }

    /**
     * Starts the session (if headers are already sent the session will not be
     * started)
     */
    public function start() -> bool
    {
        var name, sessionId, value;

        /**
         * Check if the session exists
         */
        if true === this->exists() {
            return true;
        }

        /**
         * Cannot start this - headers already sent
         */
        if (true === this->phpHeadersSent()) {
            return false;
        }

        /**
         * Verify that the session cookie value uses the PHP session ID
         * alphabet ([a-zA-Z0-9,-], depending on session.sid_bits_per_character),
         * otherwise we unset the cookie to allow it to be created by
         * session_start().
         */
        let name = this->getName();

        if fetch value, _COOKIE[name] {
            if !preg_match("/^[a-zA-Z0-9,-]+$/D", value) {
                unset _COOKIE[name];
            }
        }

        if unlikely !(this->adapter instanceof SessionHandlerInterface) {
            throw new InvalidSessionAdapter();
        }

        /**
         * Register the adapter
         */
        session_set_save_handler(this->adapter);

        /**
         * PHP keeps the id of the last request of this process
         */
        if self::isReset {
            if !fetch sessionId, _COOKIE[name] {
                let sessionId = "";
            }

            session_id(sessionId);

            let self::isReset = false;
        }

        /**
         * Start the session
         */
        return session_start();
    }

    /**
     * Returns the status of the current session.
     */
    public function status() -> int
    {
        var status;

        let status = session_status();

        switch status {
            case PHP_SESSION_DISABLED:
                return self::SESSION_DISABLED;

            case PHP_SESSION_ACTIVE:
                return self::SESSION_ACTIVE;
        }

        return self::SESSION_NONE;
    }

    /**
     * Returns the key prefixed
     *
     * @param string $key
     *
     * @return string
     */
    private function getUniqueKey(string key) -> string
    {
        var prefix;

        let prefix = (true !== empty(this->uniqueId)) ? this->uniqueId . "#" : "";

        return prefix . key;
    }
}
