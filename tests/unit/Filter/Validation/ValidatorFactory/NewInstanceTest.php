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

namespace Phalcon\Tests\Unit\Filter\Validation\ValidatorFactory;

use Phalcon\Filter\Validation\Exception;
use Phalcon\Filter\Validation\Validator\Alnum;
use Phalcon\Filter\Validation\Validator\Alpha;
use Phalcon\Filter\Validation\Validator\Between;
use Phalcon\Filter\Validation\Validator\Callback;
use Phalcon\Filter\Validation\Validator\Confirmation;
use Phalcon\Filter\Validation\Validator\CreditCard;
use Phalcon\Filter\Validation\Validator\Date;
use Phalcon\Filter\Validation\Validator\Digit;
use Phalcon\Filter\Validation\Validator\Email;
use Phalcon\Filter\Validation\Validator\ExclusionIn;
use Phalcon\Filter\Validation\Validator\File;
use Phalcon\Filter\Validation\Validator\Identical;
use Phalcon\Filter\Validation\Validator\InclusionIn;
use Phalcon\Filter\Validation\Validator\Ip;
use Phalcon\Filter\Validation\Validator\Numericality;
use Phalcon\Filter\Validation\Validator\PresenceOf;
use Phalcon\Filter\Validation\Validator\Regex;
use Phalcon\Filter\Validation\Validator\StringLength;
use Phalcon\Filter\Validation\Validator\Uniqueness;
use Phalcon\Filter\Validation\Validator\Url;
use Phalcon\Filter\Validation\ValidatorFactory;
use Phalcon\Filter\Validation\ValidatorInterface;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class NewInstanceTest extends AbstractUnitTestCase
{
    /**
     * @return array<array-key, array{string, class-string<ValidatorInterface>}>
     */
    public static function getExamples(): array
    {
        return [
            ['alnum', Alnum::class],
            ['alpha', Alpha::class],
            ['between', Between::class],
            ['callback', Callback::class],
            ['confirmation', Confirmation::class],
            ['creditCard', CreditCard::class],
            ['date', Date::class],
            ['digit', Digit::class],
            ['email', Email::class],
            ['exclusionIn', ExclusionIn::class],
            ['file', File::class],
            ['identical', Identical::class],
            ['inclusionIn', InclusionIn::class],
            ['ip', Ip::class],
            ['numericality', Numericality::class],
            ['presenceOf', PresenceOf::class],
            ['regex', Regex::class],
            ['stringLength', StringLength::class],
            ['uniqueness', Uniqueness::class],
            ['url', Url::class],
        ];
    }

    /**
     * @param class-string<ValidatorInterface> $class
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-18
     */
    #[DataProvider('getExamples')]
    public function testFilterValidationValidatorFactoryNewInstance(
        string $name,
        string $class
    ): void {
        $factory = new ValidatorFactory();

        $this->assertInstanceOf($class, $factory->newInstance($name));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2019-05-18
     */
    public function testFilterValidationValidatorFactoryNewInstanceException(): void
    {
        $factory = new ValidatorFactory();
        $name    = 'unknown';

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service unknown is not registered');

        $factory->newInstance($name);
    }

    /**
     * The exception class of the validators is not a validator
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17896
     */
    public function testFilterValidationValidatorFactoryNewInstanceExceptionNoValidator(): void
    {
        $factory = new ValidatorFactory();

        $this->expectException(Exception::class);
        $this->expectExceptionMessage('Service exception is not registered');

        $factory->newInstance('exception');
    }
}
