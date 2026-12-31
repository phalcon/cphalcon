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

namespace Phalcon\Tests\Unit\Assets\Manager;

use Phalcon\Assets\Manager;
use Phalcon\Di\InjectionAwareInterface;
use Phalcon\Html\Escaper;
use Phalcon\Html\Helper\Element;
use Phalcon\Html\Helper\Script;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Html\Fake\FakeTagLocator;

use const PHP_EOL;

final class ConstructTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2020-03-19
     */
    public function testAssetsManagerConstruct(): void
    {
        $manager = new Manager(new TagLocator(new Escaper()));

        $class  = Manager::class;
        $actual = $manager;
        $this->assertInstanceOf($class, $actual);

        $class = InjectionAwareInterface::class;
        $this->assertInstanceOf($class, $actual);
    }

    /**
     * The manager uses only the methods of the contract
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testAssetsManagerConstructTagLocatorContract(): void
    {
        $escaper = new Escaper();
        $manager = new Manager(
            new FakeTagLocator(
                [
                    'element' => new Element($escaper),
                    'script'  => new Script($escaper),
                ]
            )
        );

        $manager->useImplicitOutput(false);
        $manager->addJs('https://phalcon.io/app.js', false);
        $manager->addInlineJs('let one = 1;');

        $expected = '<script type="application/javascript" src="https://phalcon.io/app.js"></script>' . PHP_EOL;
        $this->assertSame($expected, $manager->outputJs());

        $expected = '<script type="application/javascript">let one = 1;</script>' . PHP_EOL;
        $this->assertSame($expected, $manager->outputInlineJs());

        $manager->collection('jsInline')->join(false);
        $manager->collection('jsInline')->addInlineJs('let two = 1 < 2;');
        $manager->collection('jsInline')->addInlineJs('let three = 3;');

        $expected = '<script type="application/javascript">let two = 1 < 2;</script>' . PHP_EOL
            . '<script type="application/javascript">let three = 3;</script>' . PHP_EOL;
        $this->assertSame($expected, $manager->outputInlineJs('jsInline'));
    }
}
