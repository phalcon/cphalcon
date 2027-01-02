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

namespace Phalcon\Tests\Unit\Session\Manager;

use Phalcon\Session\Adapter\Noop;
use Phalcon\Session\Manager;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Tests\Support\Traits\DiTrait;
use PHPUnit\Framework\Attributes\BackupGlobals;
use RuntimeException;

use function ini_get;
use function ini_set;
use function session_write_close;

#[BackupGlobals(true)]
final class ResetTest extends AbstractUnitTestCase
{
    use DiTrait;

    private Manager $manager;
    private string $strictMode = '';

    public function setUp(): void
    {
        $this->manager = $this->newManager();
        $this->manager->destroy();

        /**
         * The tests use ids that are not in the storage. PHP 8.6 refuses
         * them by default
         */
        $this->strictMode = (string) ini_get('session.use_strict_mode');
        ini_set('session.use_strict_mode', '0');
    }

    public function tearDown(): void
    {
        $this->manager->start();
        $this->manager->destroy();

        ini_set('session.use_strict_mode', $this->strictMode);
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerReset(): void
    {
        $this->manager->start();
        $this->manager->set('user', 'one');
        $first = $this->manager->getId();

        $this->manager->reset();

        $this->assertFalse($this->manager->exists());
        $this->assertSame('', $this->manager->getId());
        $this->assertSame([], $_SESSION);

        /**
         * The next request has no cookie
         */
        $this->assertTrue($this->manager->start());
        $this->assertNotSame('', $this->manager->getId());
        $this->assertNotSame($first, $this->manager->getId());
        $this->assertFalse($this->manager->has('user'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetCookie(): void
    {
        $name = $this->manager->getName();

        $this->manager->start();
        $this->manager->set('user', 'one');
        $first = $this->manager->getId();
        $this->manager->reset();

        $_COOKIE[$name] = 'second-visitor';
        $this->manager->start();
        $this->assertSame('second-visitor', $this->manager->getId());
        $this->assertFalse($this->manager->has('user'));
        $this->manager->reset();

        /**
         * The data of the first session is on the disk
         */
        $_COOKIE[$name] = $first;
        $this->manager->start();
        $this->assertSame($first, $this->manager->getId());
        $this->assertSame('one', $this->manager->get('user'));
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetCookieNotValid(): void
    {
        $this->manager->start();
        $first = $this->manager->getId();
        $this->manager->reset();

        $_COOKIE[$this->manager->getName()] = 'invalid<value>';
        $this->manager->start();

        $this->assertNotSame('', $this->manager->getId());
        $this->assertNotSame('invalid<value>', $this->manager->getId());
        $this->assertNotSame($first, $this->manager->getId());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetErrorOfAdapter(): void
    {
        $manager = new Manager();
        $manager->setAdapter(
            new class () extends Noop {
                public function write(mixed $id, mixed $data): bool
                {
                    throw new RuntimeException('no connection');
                }
            }
        );

        $manager->start();
        $manager->set('user', 'one');
        $first = $manager->getId();

        try {
            $manager->reset();
            $this->fail('The error must reach the caller');
        } catch (RuntimeException $exception) {
            $this->assertSame('no connection', $exception->getMessage());
        }

        $this->assertSame([], $_SESSION);

        $_COOKIE[$this->manager->getName()] = 'second-visitor';
        $this->manager = $this->newManager();
        $this->manager->start();

        $this->assertNotSame($first, $this->manager->getId());
        $this->assertSame('second-visitor', $this->manager->getId());
        $this->assertFalse($this->manager->has('user'));
    }

    /**
     * A process can make a new manager for each request
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetNewManager(): void
    {
        $this->manager->start();
        $this->manager->set('user', 'one');
        $first = $this->manager->getId();
        $this->manager->reset();

        $this->manager = $this->newManager();
        $this->assertSame('', $this->manager->getId());

        $this->manager->start();
        $this->assertNotSame($first, $this->manager->getId());
        $this->assertFalse($this->manager->has('user'));
    }

    /**
     * The application closed the session before the end of the request
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetSessionClosed(): void
    {
        $this->manager->start();
        $this->manager->set('user', 'one');
        $first = $this->manager->getId();
        session_write_close();

        $this->manager->reset();
        $this->assertSame([], $_SESSION);

        $this->manager->start();
        $this->assertNotSame($first, $this->manager->getId());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetSetId(): void
    {
        $this->manager->start();
        $this->manager->reset();

        $_COOKIE[$this->manager->getName()] = 'from-the-cookie';

        $this->manager->setId('from-the-application');
        $this->assertSame('from-the-application', $this->manager->getId());

        $this->manager->start();
        $this->assertSame('from-the-application', $this->manager->getId());
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2027-01-01
     */
    public function testSessionManagerResetStrictMode(): void
    {
        ini_set('session.use_strict_mode', '1');
        $name = $this->manager->getName();

        $this->manager->start();
        $this->manager->set('user', 'one');
        $first = $this->manager->getId();
        $this->manager->reset();

        $_COOKIE[$name] = 'not-in-the-storage';
        $this->manager->start();
        $this->assertNotSame('not-in-the-storage', $this->manager->getId());
        $this->assertNotSame($first, $this->manager->getId());
        $this->assertFalse($this->manager->has('user'));
        $this->manager->reset();

        $_COOKIE[$name] = $first;
        $this->manager->start();
        $this->assertSame($first, $this->manager->getId());
        $this->assertSame('one', $this->manager->get('user'));
    }

    private function newManager(): Manager
    {
        $manager = new Manager();
        $manager->setAdapter($this->newService('sessionStream'));

        return $manager;
    }
}
