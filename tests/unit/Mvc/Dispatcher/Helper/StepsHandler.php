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

namespace Phalcon\Tests\Unit\Mvc\Dispatcher\Helper;

use ArrayObject;
use Closure;
use Phalcon\Mvc\ControllerInterface;

/**
 * A handler that records its steps. The closures run in its methods.
 */
final class StepsHandler implements ControllerInterface
{
    public function __construct(
        private ArrayObject $steps,
        private string $name,
        private ?Closure $action = null,
        private ?Closure $initialize = null
    ) {
    }

    public function indexAction(): mixed
    {
        $this->steps->append($this->name . ':index');

        return null === $this->action ? null : ($this->action)();
    }

    public function initialize(): void
    {
        $this->steps->append($this->name . ':initialize');

        if (null !== $this->initialize) {
            ($this->initialize)();
        }
    }

    public function otherAction(): void
    {
        $this->steps->append($this->name . ':other');
    }
}
