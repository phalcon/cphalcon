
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

use Phalcon\Contracts\Auth\Adapter\Adapter;
use Phalcon\Contracts\Auth\Adapter\AdapterConfig;
use Phalcon\Contracts\Auth\AuthTypes;
use Phalcon\Contracts\Auth\AuthUser;
use Phalcon\Contracts\Encryption\Security\Security;

/**
 * @phpstan-import-type auth_credentials from AuthTypes
 *
 * @template TConfig of AdapterConfig
 */
abstract class AbstractAdapter implements Adapter
{
    protected <AdapterConfig> config;
    protected <Security> hasher;

    /**
     * @phpstan-param TConfig $config
     */
    public function __construct(<Security> hasher, <AdapterConfig> config)
    {
        let this->hasher = hasher;
        let this->config = config;
    }

    /**
     * Returns the adapter configuration object.
     *
     * @phpstan-return TConfig
     */
    public function getConfig() -> <AdapterConfig>
    {
        return this->config;
    }

    /**
     * Returns the model class name, if configured.
     */
    public function getModel() -> string | null
    {
        return this->config->getModel();
    }

    /**
     * Validates the supplied plaintext password against the user's stored hash.
     * Concrete adapters share this implementation; if your data source needs
     * a different verification strategy, override it.
     *
     * @phpstan-param auth_credentials $credentials
     */
    public function validateCredentials(<AuthUser> user, array credentials) -> bool
    {
        var password;

        if !array_key_exists("password", credentials) {
            return false;
        }

        let password = credentials["password"];

        if typeof password !== "string" {
            this->burnHash();

            return false;
        }

        return this->hasher->checkHash(password, user->getAuthPassword());
    }

    /**
     * Makes a throwaway hash, which costs the same as a password check, so the
     * user-not-found path performs the same hash work as a found path. Call it
     * when a credential lookup with a password misses to keep response time
     * constant.
     */
    protected function burnHash() -> void
    {
        this->hasher->hash("phalcon-auth-timing");
    }
}
