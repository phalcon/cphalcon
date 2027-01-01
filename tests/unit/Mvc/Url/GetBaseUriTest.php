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
use PHPUnit\Framework\Attributes\BackupGlobals;
use PHPUnit\Framework\Attributes\DataProvider;

#[BackupGlobals(true)]
final class GetBaseUriTest extends AbstractUnitTestCase
{
    private const TEXT = '/" onmouseover="alert(1)/x';

    /**
     * The values of PHP-FPM for Nginx and Apache
     *
     * @return array<string, array{array<string, string>, string}>
     */
    public static function providerServer(): array
    {
        return [
            'root'                          => [
                [
                    'PHP_SELF'        => '/index.php',
                    'SCRIPT_FILENAME' => '/srv/www/index.php',
                    'SCRIPT_NAME'     => '/index.php',
                ],
                '/',
            ],
            'folder'                        => [
                [
                    'PHP_SELF'        => '/sub/index.php',
                    'SCRIPT_FILENAME' => '/srv/www/sub/index.php',
                    'SCRIPT_NAME'     => '/sub/index.php',
                ],
                '/sub/',
            ],
            'path info, root'               => [
                [
                    'PHP_SELF'        => '/index.php' . self::TEXT,
                    'SCRIPT_FILENAME' => '/srv/www/index.php',
                    'SCRIPT_NAME'     => '/index.php',
                ],
                '/',
            ],
            'path info, folder'             => [
                [
                    'PHP_SELF'        => '/sub/index.php' . self::TEXT,
                    'SCRIPT_FILENAME' => '/srv/www/sub/index.php',
                    'SCRIPT_NAME'     => '/sub/index.php',
                ],
                '/sub/',
            ],
            'path in the name, root'        => [
                [
                    'PHP_SELF'        => '/index.php' . self::TEXT,
                    'SCRIPT_FILENAME' => '/srv/www/index.php',
                    'SCRIPT_NAME'     => '/index.php' . self::TEXT,
                ],
                '/',
            ],
            'path in the name, folder'      => [
                [
                    'PHP_SELF'        => '/sub/index.php' . self::TEXT,
                    'SCRIPT_FILENAME' => '/srv/www/sub/index.php',
                    'SCRIPT_NAME'     => '/sub/index.php' . self::TEXT,
                ],
                '/sub/',
            ],
            'path ends with the same file'  => [
                [
                    'PHP_SELF'        => '/sub/index.php/text/index.php',
                    'SCRIPT_FILENAME' => '/srv/www/sub/index.php',
                    'SCRIPT_NAME'     => '/sub/index.php/text/index.php',
                ],
                '/sub/',
            ],
            'folder starts with the name'   => [
                [
                    'PHP_SELF'        => '/index.php5/index.php',
                    'SCRIPT_FILENAME' => '/srv/www/index.php5/index.php',
                    'SCRIPT_NAME'     => '/index.php5/index.php',
                ],
                '/index.php5/',
            ],
            'folder ends with the name'     => [
                [
                    'PHP_SELF'        => '/my-index.php/index.php',
                    'SCRIPT_FILENAME' => '/srv/www/my-index.php/index.php',
                    'SCRIPT_NAME'     => '/my-index.php/index.php',
                ],
                '/my-index.php/',
            ],
            'name is not the file'          => [
                [
                    'PHP_SELF'        => '/text/x',
                    'SCRIPT_FILENAME' => '/srv/router.php',
                    'SCRIPT_NAME'     => '/text/x',
                ],
                '/',
            ],
            'no file'                       => [
                [
                    'PHP_SELF'    => '/text/x',
                    'SCRIPT_NAME' => '/text/x',
                ],
                '/',
            ],
            'no file, name is a folder'     => [
                [
                    'PHP_SELF'    => '/text/',
                    'SCRIPT_NAME' => '/text/',
                ],
                '/',
            ],
            'no values'                     => [
                [],
                '/',
            ],
        ];
    }

    /**
     * @param array<string, string> $server
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    #[DataProvider('providerServer')]
    public function testMvcUrlGetBaseUriFromServer(array $server, string $expected): void
    {
        $_SERVER = $server;

        $url = new Url();

        $this->assertSame($expected, $url->getBaseUri());
        $this->assertSame($expected . 'home', $url->get('home'));
    }
}
