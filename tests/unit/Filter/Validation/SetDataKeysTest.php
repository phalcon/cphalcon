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

namespace Phalcon\Tests\Unit\Filter\Validation;

use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\Validator\PresenceOf;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;

final class SetDataKeysTest extends AbstractUnitTestCase
{
    use DiTrait;

    public function setUp(): void
    {
        $this->setNewFactoryDefault();
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationSetDataKeys(): void
    {
        $validation = new Validation();
        $validation->add('user_email', new PresenceOf());

        $this->assertSame($validation, $validation->setDataKeys(['user_email' => 'email']));

        $this->assertCount(0, $validation->validate(['email' => 'team@phalcon.io']));
        $this->assertSame('team@phalcon.io', $validation->getValue('user_email'));

        $messages = $validation->validate(['user_email' => 'team@phalcon.io']);
        $this->assertCount(1, $messages);
        $this->assertSame('user_email', $messages[0]->getField());

        $validation->setDataKeys([]);
        $this->assertCount(0, $validation->validate(['user_email' => 'team@phalcon.io']));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationSetDataKeysBind(): void
    {
        $entity     = (object) ['email' => '', 'user_email' => ''];
        $validation = new Validation();
        $validation->setFilters('user_email', ['trim']);
        $validation->setDataKeys(['user_email' => 'email']);
        $validation->bind($entity, ['email' => ' new ', 'user_email' => ' old ']);

        $this->assertSame('new', $entity->email);
        $this->assertSame('old', $entity->user_email);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testFilterValidationSetDataKeysEntity(): void
    {
        $entity = (object) ['email' => ' new ', 'user_email' => ' old '];

        $validation = new Validation();
        $validation->setFilters('user_email', ['trim']);
        $validation->setDataKeys(['user_email' => 'email']);
        $validation->setEntity($entity);

        $this->assertSame('new', $validation->getValue('user_email'));
        $this->assertSame('new', $entity->email);
        $this->assertSame(' old ', $entity->user_email);
    }
}
