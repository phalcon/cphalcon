
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc\Model\MetaData;

use Phalcon\Cache\AdapterFactory;
use Phalcon\Contracts\Storage\StorageTypes;
use Phalcon\Mvc\Model\MetaData;

/**
 * Phalcon\Mvc\Model\MetaData\Apcu
 *
 * Stores model meta-data in the APCu cache. Data will erased if the web server is restarted
 *
 * By default meta-data is stored for 48 hours (172800 seconds)
 *
 * The key of the meta-data is the prefix, `meta-` and the lowercase class name
 * of the model, for example apcu_fetch('ph-mm-apcu-meta-invoices')
 *
 *```php
 * use Phalcon\Cache\AdapterFactory;
 * use Phalcon\Mvc\Model\MetaData\Apcu;
 * use Phalcon\Storage\SerializerFactory;
 *
 * $metaData = new Apcu(
 *     new AdapterFactory(new SerializerFactory()),
 *     [
 *         "prefix"   => "my-app-id",
 *         "lifetime" => 86400,
 *     ]
 * );
 *```
 *
 * @phpstan-import-type storage_adapter_options from StorageTypes
 */
class Apcu extends MetaData
{
    /**
     * Phalcon\Mvc\Model\MetaData\Apcu constructor
     *
     * @param array<string, mixed> $options
     */
    public function __construct(<AdapterFactory> factory,  array options = [])
    {
        let options["prefix"]   = this->getArrVal(options, "prefix", "ph-mm-apcu-"),
            options["lifetime"] = this->getArrVal(options, "lifetime", 172800),
            this->adapter       = factory->newInstance("apcu", options);
    }
}
