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

namespace Phalcon\Tests\Unit\Filter\Validation\Validator\File;

use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\Validator\File;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

use const UPLOAD_ERR_NO_FILE;
use const UPLOAD_ERR_OK;
use const UPLOAD_ERR_PARTIAL;

final class AllowEmptyTest extends AbstractUnitTestCase
{
    public static function getExamples(): array
    {
        $noFile  = self::getFile(UPLOAD_ERR_NO_FILE);
        $partial = self::getFile(UPLOAD_ERR_PARTIAL);
        $notSent = self::getFile(UPLOAD_ERR_OK);

        return [
            'no file, true'               => [['allowEmpty' => true], $noFile, 0],
            'no file, false'              => [['allowEmpty' => false], $noFile, 1],
            'no file, no option'          => [[], $noFile, 1],
            'no file, field set to true'  => [['allowEmpty' => ['picture' => true]], $noFile, 0],
            'no file, field set to false' => [['allowEmpty' => ['picture' => false]], $noFile, 1],
            'no file, list with null'     => [['allowEmpty' => [null]], $noFile, 0],
            'missing field, true'         => [['allowEmpty' => true], null, 0],
            'partial upload, true'        => [['allowEmpty' => true], $partial, 1],
            'not an uploaded file, true'  => [['allowEmpty' => true], $notSent, 1],
        ];
    }

    private static function getFile(int $error): array
    {
        return [
            'name'     => '',
            'type'     => '',
            'tmp_name' => '',
            'error'    => $error,
            'size'     => 0,
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17948
     * @since  2027-01-02
     */
    #[DataProvider('getExamples')]
    public function testFilterValidationValidatorFileAllowEmpty(
        array $options,
        mixed $value,
        int $expected
    ): void {
        $validation = new Validation();
        $validation->add('picture', new File(['maxSize' => '1M'] + $options));

        $messages = $validation->validate(['picture' => $value]);

        $this->assertCount($expected, $messages);
    }
}
