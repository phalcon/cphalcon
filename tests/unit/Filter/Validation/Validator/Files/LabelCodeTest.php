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

final class LabelCodeTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17929
     * @since  2027-01-01
     */
    public function testFilterValidationValidatorFilesLabelCode(): void
    {
        $options = [
            'maxSize' => '1M',
            'label'   => 'Profile picture',
            'code'    => 42,
        ];

        $validation = new Validation();
        $validation->add('picture', new Files($options));

        $messages = $validation->validate(['picture' => 'not an upload']);

        $this->assertCount(1, $messages);
        $this->assertSame('Field Profile picture must not be empty', $messages[0]->getMessage());
        $this->assertSame(42, $messages[0]->getCode());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @issue  https://github.com/phalcon/cphalcon/issues/17945
     * @since  2027-01-01
     */
    public function testFilterValidationValidatorFilesSetLabels(): void
    {
        $validation = new Validation();
        $validation->setLabels(['picture' => 'Profile picture']);
        $validation->add('picture', new Files(['maxSize' => '1M']));
        $validation->add('picture', new Files(['maxSize' => '1M', 'label' => 'Avatar']));

        $messages = $validation->validate(['picture' => 'not an upload']);

        $this->assertCount(2, $messages);
        $this->assertSame('Field Profile picture must not be empty', $messages[0]->getMessage());
        $this->assertSame('Field Avatar must not be empty', $messages[1]->getMessage());
    }
}
