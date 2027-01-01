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

namespace Phalcon\Tests\Unit\Filter\Validation\Validator\StringLength;

use Phalcon\Filter\Validation;
use Phalcon\Filter\Validation\Validator\StringLength;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class LabelCodeTest extends AbstractUnitTestCase
{
    public static function getExamples(): array
    {
        return [
            'min'                => [
                ['min' => 5, 'label' => 'Last name', 'code' => 42],
                'Field Last name must be at least 5 characters long',
                42,
            ],
            'max'                => [
                ['max' => 2, 'label' => 'Last name', 'code' => 42],
                'Field Last name must not exceed 2 characters long',
                42,
            ],
            'options come first' => [
                ['label' => 'Last name', 'code' => 42, 'min' => 1, 'max' => 2],
                'Field Last name must not exceed 2 characters long',
                42,
            ],
            'options per field'  => [
                ['min' => 5, 'label' => ['name' => 'Last name'], 'code' => ['name' => 42]],
                'Field Last name must be at least 5 characters long',
                42,
            ],
            'no options'         => [
                ['min' => 5],
                'Field name must be at least 5 characters long',
                0,
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17929
     * @since  2027-01-01
     */
    #[DataProvider('getExamples')]
    public function testFilterValidationValidatorStringLengthLabelCode(
        array $options,
        string $message,
        int $code
    ): void {
        $validation = new Validation();
        $validation->add('name', new StringLength($options));

        $messages = $validation->validate(['name' => 'abc']);

        $this->assertCount(1, $messages);
        $this->assertSame($message, $messages[0]->getMessage());
        $this->assertSame($code, $messages[0]->getCode());
    }
}
