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

namespace Phalcon\Tests\Unit\Forms\Form;

use Phalcon\Forms\Element\Text;
use Phalcon\Forms\Form;
use Phalcon\Html\Escaper;
use Phalcon\Html\TagLocator;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Unit\Html\Fake\FakeTagLocator;

final class GetSetTagFactoryTest extends AbstractUnitTestCase
{
    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2021-12-30
     */
    public function testFormsFormGetSetTagFactory(): void
    {
        $escaper       = new Escaper();
        $tagFactoryOne = new TagLocator($escaper);

        $form = new Form();

        /**
         * Initial
         */
        $actual = $form->getTagFactory();
        $this->assertNull($actual);

        $form->setTagFactory($tagFactoryOne);

        $expected = $tagFactoryOne;
        $actual   = $form->getTagFactory();
        $this->assertSame($expected, $actual);
    }

    /**
     * The form accepts the contract and gives it to its elements
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17893
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-30
     */
    public function testFormsFormGetSetTagFactoryLocatorContract(): void
    {
        $locator = new FakeTagLocator([]);
        $element = new Text('name');
        $form    = new Form();

        $form->setTagFactory($locator);
        $form->add($element);

        $this->assertSame($locator, $form->getTagFactory());
        $this->assertSame($locator, $element->getTagFactory());
    }
}
