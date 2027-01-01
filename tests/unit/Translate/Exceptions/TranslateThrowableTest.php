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

namespace Phalcon\Tests\Unit\Translate\Exceptions;

use Phalcon\Contracts\Translate\TranslateThrowable;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Translate\Exceptions\InterpolatorNotRegistered;
use Phalcon\Translate\Exceptions\KeyNotFound;
use Phalcon\Translate\Exceptions\TranslatorNotRegistered;
use Phalcon\Translate\InterpolatorFactory;
use Phalcon\Translate\TranslateFactory;
use Throwable;

use function array_keys;
use function is_subclass_of;

final class TranslateThrowableTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-31
     *
     * @link   https://github.com/phalcon/cphalcon/issues/17918
     */
    public function testTranslateExceptionsTranslateThrowable(): void
    {
        $factory = new TranslateFactory(new InterpolatorFactory());
        $options = ['content' => ['hi' => 'Hello'], 'triggerError' => true];
        $calls   = [
            InterpolatorNotRegistered::class => static fn () => (new InterpolatorFactory())->newInstance('unknown'),
            KeyNotFound::class               => static fn () => $factory->newInstance('array', $options)->t('bye'),
            TranslatorNotRegistered::class   => static fn () => $factory->newInstance('unknown'),
        ];

        $actual = [];
        foreach ($calls as $call) {
            try {
                $call();
            } catch (TranslateThrowable $ex) {
                $actual[] = $ex::class;
            }
        }

        $this->assertSame(array_keys($calls), $actual);
        $this->assertTrue(is_subclass_of(TranslateThrowable::class, Throwable::class));
    }
}
