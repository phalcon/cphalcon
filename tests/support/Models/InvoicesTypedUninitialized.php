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

/**
 * Model with typed properties that have no default value. A property that
 * the code does not set stays uninitialized, and save() must read it as null.
 */
class InvoicesTypedUninitialized extends Model
{
    public ?string $inv_created_at;

    public ?int $inv_cst_id;

    public int $inv_id;

    public ?int $inv_status_flag;

    public ?string $inv_title;

    public ?float $inv_total;

    public function initialize(): void
    {
        $this->setSource('co_invoices');
    }
}
