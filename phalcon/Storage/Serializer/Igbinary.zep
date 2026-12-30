
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Storage\Serializer;

use Phalcon\Traits\Php\IgbinaryTrait;
use Throwable;

class Igbinary extends AbstractSerializer
{
    use IgbinaryTrait;

    /**
     * Serializes data
     */
    public function serialize() -> mixed
    {
        var result;

        if (true !== this->isSerializable(this->data)) {
            return this->data;
        }

        let result = this->doSerialize(this->data);

        if unlikely null === result {
            let this->isSuccess = false,
                result          = "";
        } else {
            let this->isSuccess = true;
        }

        return result;
    }

    /**
     * Unserializes data
     */
    public function unserialize(mixed data) -> void
    {
        var ex, result;

        if (true !== this->isSerializable(data)) {
            let this->data = data;
        } else {
            globals_set("warning.enable", false);
            set_error_handler(
                function (number, message, file, line) {
                    globals_set("warning.enable", true);
                },
                E_WARNING
            );

            try {
                /** @var string $data */
                let result = this->doUnserialize(data);
            } catch Throwable, ex {
                restore_error_handler();

                throw ex;
            }

            restore_error_handler();

            if unlikely globals_get("warning.enable") || false === result {
                let this->isSuccess = false,
                    result          = "";
            } else {
                let this->isSuccess = true;
            }

            let this->data = result;
        }
    }

    /**
     * Serialize
     */
    protected function doSerialize(var value) -> string | null
    {
        return this->phpIgbinarySerialize(value);
    }

    /**
     * Unserialize
     *
     * @param string $value
     *
     * @return false|mixed
     */
    protected function doUnserialize(value)
    {
        return this->phpIgbinaryUnserialize(value);
    }
}
