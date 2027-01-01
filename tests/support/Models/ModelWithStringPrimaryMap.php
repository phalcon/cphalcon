<?php

/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

declare(strict_types=1);

namespace Phalcon\Tests\Support\Models;

use Phalcon\Mvc\Model;

class ModelWithStringPrimaryMap extends Model
{
    /**
     * @var string
     */
    public $code;

    /**
     * @var int
     */
    public $number;

    public function columnMap()
    {
        return [
            'uuid'      => 'code',
            'int_field' => 'number',
        ];
    }

    public function initialize()
    {
        $this->setSource('table_with_uuid_primary');
    }
}
