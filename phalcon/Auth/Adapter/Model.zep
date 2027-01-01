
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

use Phalcon\Auth\Adapter\Config\ModelAdapterConfig;
use Phalcon\Auth\Exception;
use Phalcon\Auth\Exceptions\DoesNotImplement;
use Phalcon\Auth\Exceptions\InvalidCredentialKey;
use Phalcon\Auth\Internal\Options;
use Phalcon\Contracts\Auth\Adapter\RememberAdapter;
use Phalcon\Contracts\Auth\AuthRemember;
use Phalcon\Contracts\Auth\AuthTypes;
use Phalcon\Contracts\Auth\AuthUser;
use Phalcon\Contracts\Auth\RememberToken;
use Phalcon\Contracts\Encryption\Security\Security;
use Phalcon\Contracts\Mvc\MvcTypes;
use Phalcon\Mvc\ModelInterface;

/**
 * Phalcon Model-backed adapter.
 *
 * @phpstan-import-type auth_credentials from AuthTypes
 * @phpstan-import-type mvc_model_find_parameters from MvcTypes
 *
 * @extends AbstractAdapter<ModelAdapterConfig>
 */
class Model extends AbstractAdapter implements RememberAdapter
{
    public function __construct(<Security> hasher, <ModelAdapterConfig> config)
    {
        parent::__construct(hasher, config);
    }

    public static function fromOptions(<Security> hasher, array options) -> <static>
    {
        var idColumn;
        let idColumn = Options::stringOrNull(options, "idColumn");

        return new static(
            hasher,
            new ModelAdapterConfig(
                Options::requireString(options, "model", "model adapter"),
                idColumn !== null ? idColumn : "id"
            )
        );
    }

    /**
     * Create and persist a new remember token for the user.
     *
     * @throws Exception
     */
    public function createRememberToken(<AuthUser> user) -> <RememberToken>
    {
        DoesNotImplement::assert(
            user,
            AuthRemember::class,
            "User model",
            "AuthRemember"
        );

        return user->createRememberToken(bin2hex(random_bytes(30)));
    }

    /**
     * Find a user matching the given credentials (excluding 'password' key).
     *
     * @phpstan-param auth_credentials $credentials
     */
    public function retrieveByCredentials(array credentials) -> <AuthUser> | null
    {
        var key, value, found;
        array bind, conditions;

        let conditions = [];
        let bind       = [];

        for key, value in credentials {
            if (key === "password") {
                continue;
            }

            /**
             * The key becomes a PHQL column and a placeholder name, so it
             * must be a plain identifier. The "D" modifier stops "$" from
             * matching before a newline at the end.
             */
            if unlikely !preg_match("/^[a-zA-Z_][a-zA-Z0-9_]*$/D", key) {
                throw new InvalidCredentialKey(key);
            }

            let conditions[] = "[" . key . "] = :" . key . ":";
            let bind[key]    = value;
        }

        if (empty(conditions)) {
            return null;
        }

        let found = this->findFirstAsAuthUser(
            [
                "conditions" : implode(" AND ", conditions),
                "bind"       : bind
            ]
        );

        if (found === null && array_key_exists("password", credentials)) {
            this->burnHash();
        }

        return found;
    }

    /**
     * @param int|string $id
     */
    public function retrieveById(var id) -> <AuthUser> | null
    {
        return this->findFirstAsAuthUser(
            [
                "conditions" : "[" . this->config->getIdColumn() . "] = :id:",
                "bind"       : ["id" : id]
            ]
        );
    }

    /**
     * Retrieve a user by the remember-me cookie payload.
     *
     * @param int|string $id
     */
    public function retrieveByToken(
        var id,
        string token,
        string userAgent = null
    ) -> <AuthUser> | null {
        var tokenRow, user;

        let user = this->retrieveById(id);

        if (user === null) {
            return null;
        }

        if (!(user instanceof AuthRemember)) {
            return null;
        }

        /** @var AuthUser&AuthRemember $user */
        let tokenRow = user->getRememberToken(token);

        if (tokenRow === null) {
            return null;
        }

        if (userAgent !== null && tokenRow->getUserAgent() !== userAgent) {
            return null;
        }

        return user;
    }

    /**
     * Runs findFirst() with the given parameters and normalizes the result to
     * an ?AuthUser: a missing record yields null, a record that is not an
     * AuthUser throws.
     *
     * @phpstan-param mvc_model_find_parameters $parameters
     *
     * @throws DoesNotImplement
     */
    private function findFirstAsAuthUser(array parameters) -> <AuthUser> | null
    {
        var found, modelClass;

        /** @var class-string<ModelInterface> $modelClass */
        let modelClass = this->config->getModel();

        let found = {modelClass}::findFirst(parameters);

        if (found === false || found === null) {
            return null;
        }

        DoesNotImplement::assert(
            found,
            AuthUser::class,
            "User model",
            "AuthUser"
        );

        return found;
    }
}
