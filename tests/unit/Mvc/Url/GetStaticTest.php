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

namespace Phalcon\Tests\Unit\Mvc\Url;

use Phalcon\Mvc\Url;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use PHPUnit\Framework\Attributes\DataProvider;

final class GetStaticTest extends AbstractUnitTestCase
{
    /**
     * @return array<string, array{string, string, string}>
     */
    public static function getSchemelessBaseUri(): array
    {
        return [
            'relative path'     => ['//cdn.example.com/', 'js/app.js', '//cdn.example.com/js/app.js'],
            'path with slash'   => ['//cdn.example.com/', '/js/app.js', '//cdn.example.com/js/app.js'],
            'duplicate slashes' => ['//cdn.example.com/', 'js//app.js', '//cdn.example.com/js/app.js'],
            'slashes only'      => ['//', 'js/app.js', '/js/app.js'],
            'three slashes'     => ['///static/', 'js/app.js', '/static/js/app.js'],
            'local base'        => ['/static/', '/js/app.js', '/static/js/app.js'],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2018-11-13
     */
    public function testMvcUrlGetStatic(): void
    {
        $url = new Url();

        $url->setStaticBaseUri('https://phalcon.io');

        $expected = 'https://phalcon.io/en/team';
        $actual   = $url->getStatic('/en/team');
        $this->assertEquals($expected, $actual);
    }

    /**
     * @issue  https://github.com/phalcon/cphalcon/issues/17924
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('getSchemelessBaseUri')]
    public function testMvcUrlGetStaticSchemelessBaseUri(
        string $baseUri,
        string $uri,
        string $expected
    ): void {
        $url = new Url();

        $url->setStaticBaseUri($baseUri);

        $this->assertSame($expected, $url->getStatic($uri));
    }
}
