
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

namespace Phalcon\Auth\Adapter;

use Phalcon\Auth\AuthUser;
use Phalcon\Auth\Exceptions\DoesNotImplement;
use Phalcon\Contracts\Auth\Adapter\AdapterConfig;
use Phalcon\Contracts\Auth\AuthTypes;
use Phalcon\Contracts\Auth\AuthUser as AuthUserContract;

/**
 * Common base for adapters whose user records come from an in-memory list
 * (Memory and Stream). Subclasses provide the row source via loadUsers();
 * everything else - credentials matching, hydration, the empty-credentials
 * guard, and a default linear retrieveById - is shared here.
 *
 * @phpstan-import-type auth_credentials from AuthTypes
 * @phpstan-import-type auth_user_row from AuthTypes
 *
 * @template TConfig of AdapterConfig
 * @extends AbstractAdapter<TConfig>
 */
abstract class AbstractArrayAdapter extends AbstractAdapter
{
    /**
     * Walks the user list and returns the first row whose non-'password'
     * keys all match strictly. Returns null when no row matches or when
     * $credentials carries no identifying field at all (only 'password',
     * or empty) - protects callers from the silent "first row wins" footgun.
     *
     * @phpstan-param auth_credentials $credentials
     */
    public function retrieveByCredentials(array credentials) -> <AuthUserContract> | null
    {
        var row;

        if (!this->hasIdentifyingField(credentials)) {
            return null;
        }

        for row in this->loadUsers() {
            if (this->matchesRow(row, credentials)) {
                return this->hydrate(row);
            }
        }

        if array_key_exists("password", credentials) {
            this->burnHash();
        }

        return null;
    }

    /**
     * Default linear-scan implementation. Memory overrides this for an O(1)
     * id-keyed lookup; Stream uses this as-is.
     */
    public function retrieveById(int | string id) -> <AuthUserContract> | null
    {
        var row;

        for row in this->loadUsers() {
            if (isset(row["id"]) && row["id"] === id) {
                return this->hydrate(row);
            }
        }

        return null;
    }

    /**
     * Tests whether a credentials payload carries at least one identifying
     * field (i.e. anything other than 'password'). An empty payload - or a
     * payload that only contains 'password' - is treated as "no lookup".
     *
     * @phpstan-param auth_credentials $credentials
     */
    protected function hasIdentifyingField(array credentials) -> bool
    {
        var key, value;

        for key, value in credentials {
            if (key !== "password") {
                return true;
            }
        }

        return false;
    }

    /**
     * Hydrates a raw user row into either the configured model class or a
     * Phalcon\Auth\AuthUser value object.
     *
     * @phpstan-param auth_user_row $row
     *
     * @throws DoesNotImplement
     */
    protected function hydrate(array row) -> <AuthUserContract>
    {
        var instance, modelClass;

        let modelClass = this->config->getModel();

        if (modelClass !== null) {
            let instance = new {modelClass}();

            DoesNotImplement::assert(
                instance,
                AuthUserContract::class,
                "User model",
                "AuthUser"
            );

            if (method_exists(instance, "assign")) {
                instance->assign(row);
            }

            return instance;
        }

        return new AuthUser(row);
    }

    /**
     * Returns the source list of user rows. Concrete subclasses decide
     * where they come from (config array, JSON file, etc.).
     *
     * @phpstan-return list<auth_user_row>
     */
    abstract protected function loadUsers() -> array;

    /**
     * Per-key match of a row against credentials, skipping 'password'. Values
     * are compared as strings so typed row values (e.g. int id, bool active)
     * match the string input that arrives from an HTTP request.
     *
     * @phpstan-param auth_user_row     $row
     * @phpstan-param auth_credentials $credentials
     */
    protected function matchesRow(array row, array credentials) -> bool
    {
        var key, value;

        for key, value in credentials {
            if (key === "password") {
                continue;
            }

            /**
             * Compare in constant time so a non-password credential (for
             * example a bearer token) cannot be recovered byte by byte through
             * response timing (CWE-208).
             */
            if (!isset(row[key]) || !hash_equals((string) row[key], (string) value)) {
                return false;
            }
        }

        return true;
    }
}
