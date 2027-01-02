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

final class LabelCodeTest extends AbstractUnitTestCase
{
    public static function getExamples(): array
    {
        return [
            'aspectRatio'     => [['aspectRatio' => '16x9']],
            'allowedTypes'    => [['allowedTypes' => ['image/png']]],
            'equalResolution' => [['equalResolution' => '800x600']],
            'equalSize'       => [['equalSize' => '1M']],
            'maxResolution'   => [['maxResolution' => '800x600']],
            'maxSize'         => [['maxSize' => '1M']],
            'minResolution'   => [['minResolution' => '800x600']],
            'minSize'         => [['minSize' => '1M']],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17929
     * @since  2027-01-01
     */
    #[DataProvider('getExamples')]
    public function testFilterValidationValidatorFileLabelCode(
        array $options
    ): void {
        $options['label'] = 'Profile picture';
        $options['code']  = 42;

        $validation = new Validation();
        $validation->add('picture', new File($options));

        $messages = $validation->validate(['picture' => 'not an upload']);

        $this->assertCount(1, $messages);
        $this->assertSame('Field Profile picture must not be empty', $messages[0]->getMessage());
        $this->assertSame(42, $messages[0]->getCode());
    }
}
