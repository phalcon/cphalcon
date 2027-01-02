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

namespace Phalcon\Tests\Unit\Filter\Validation\Validator\Files;

use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\Validator\Files;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;

use const UPLOAD_ERR_INI_SIZE;
use const UPLOAD_ERR_NO_FILE;

final class AllowEmptyTest extends AbstractUnitTestCase
{
    /**
     * An empty slot is skipped, and the other files are still checked.
     *
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17948
     * @since  2027-01-02
     */
    public function testFilterValidationValidatorFilesAllowEmptyOneSlot(): void
    {
        $validation = new Validation();
        $validation->add(
            'photos',
            new Files(
                [
                    'allowEmpty'     => true,
                    'maxSize'        => '1M',
                    'messageIniSize' => 'File is too large',
                ]
            )
        );

        $messages = $validation->validate(
            [
                'photos' => [
                    'name'     => ['', 'b.png'],
                    'type'     => ['', ''],
                    'tmp_name' => ['', ''],
                    'error'    => [UPLOAD_ERR_NO_FILE, UPLOAD_ERR_INI_SIZE],
                    'size'     => [0, 0],
                ],
            ]
        );

        $this->assertCount(1, $messages);
        $this->assertSame('File is too large', $messages[0]->getMessage());
    }
}
