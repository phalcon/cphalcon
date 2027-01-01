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

namespace Phalcon\Tests\Unit\Translate\Adapter\NativeArray;

use ArrayAccess;
use Phalcon\Contracts\Translate\Translator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Translate\Fake\TranslateNativeArrayTrait;
use Phalcon\Translate\Adapter\NativeArray;
use Phalcon\Translate\Exceptions\InterpolatorNotRegistered;
use Phalcon\Translate\Exceptions\InvalidDataType;
use Phalcon\Translate\Exceptions\MissingRequiredParameter;
use Phalcon\Translate\InterpolatorFactory;

final class ConstructTest extends AbstractUnitTestCase
{
    use TranslateNativeArrayTrait;

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterNativeArrayConstruct(): void
    {

        $language = $this->getArrayConfig()['en'];

        $translator = new NativeArray(new InterpolatorFactory(), ['content' => $language,]);

        $this->assertInstanceOf(ArrayAccess::class, $translator);

        $this->assertInstanceOf(Translator::class, $translator);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/883
     */
    public function testTranslateAdapterNativeArrayConstructDefaultInterpolatorInt(): void
    {
        $this->expectException(InterpolatorNotRegistered::class);
        $this->expectExceptionMessage('Service 1 is not registered');

        $translator = new NativeArray(
            new InterpolatorFactory(),
            [
                'content'             => ['hi' => 'Hello'],
                'defaultInterpolator' => 1,
            ]
        );
        $translator->query('hi');
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-11-19
     *
     * @issue  https://github.com/phalcon/phalcon/issues/883
     */
    public function testTranslateAdapterNativeArrayConstructValueInt(): void
    {
        $translator = new NativeArray(
            new InterpolatorFactory(),
            ['content' => ['max' => 10]]
        );

        $this->assertSame('10', $translator->query('max'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterNativeArrayContentNotArray(): void
    {

        $this->expectException(InvalidDataType::class);
        $this->expectExceptionMessage('Translation data must be an array');

        (new NativeArray(new InterpolatorFactory(), ['content' => 1234,]));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-09-09
     */
    public function testTranslateAdapterNativeArrayContentParamExist(): void
    {

        $this->expectException(MissingRequiredParameter::class);
        $this->expectExceptionMessage("Parameter 'content' is required");

        (new NativeArray(new InterpolatorFactory(), []));
    }
}
