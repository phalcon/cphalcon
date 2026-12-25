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

namespace Phalcon\Tests\Unit\Mvc\View\Engine\Volt\Compiler;

use Phalcon\Mvc\View\Engine\Volt\Compiler;
use Phalcon\Talon\PHPUnit\AbstractUnitTestCase;
use Phalcon\Talon\Talon;
use PHPUnit\Framework\Attributes\DataProvider;

class CompileFileTest extends AbstractUnitTestCase
{
    public static function defaultFilterProvider(): array
    {
        return [
            [
                'default',
                "<?= (empty(\$robot->price) ? (10.0) : (\$robot->price)) ?>\n",
            ],

            [
                'default_json_encode',
                "<?= json_encode((empty(\$preparedParams) ? ([]) : (\$preparedParams))) ?>\n",
            ],
        ];
    }

    /**
     * @author Phalcon Team <team@phalcon.io>
     * @since  2017-01-17
     */
    public function testMvcViewEngineVoltCompilerCompileFile(): void
    {
        $viewFile    = Talon::settings()->supportPath('assets/views/layouts/compiler.volt');
        $compileFile = $viewFile . '.php';

        $expected = '<?php if ($some_eval) { ?>
Clearly, the song is: <?= $this->getContent() ?>.
<?php } ?>';

        $volt = new Compiler();

        $volt->compileFile($viewFile, $compileFile);
        $this->assertFileContentsEqual($compileFile, $expected);

        $this->safeDeleteFile($compileFile);
    }

    /**
     * @issue https://github.com/phalcon/cphalcon/issues/13242
     * @author       Phalcon Team <team@phalcon.io>
     * @since        2018-11-13
     */
    #[DataProvider('defaultFilterProvider')]
    public function testMvcViewEngineVoltCompilerCompileFileDefaultFilter(
        string $view,
        string $expected
    ): void {
        $volt = new Compiler();

        $viewFile = sprintf(
            '%sassets/views/filters/%s.volt',
            Talon::settings()->supportPath() . '/',
            $view
        );

        $compiledFile = $viewFile . '.php';

        $volt->compileFile($viewFile, $compiledFile);

        $this->assertFileContentsEqual($compiledFile, $expected);

        $this->safeDeleteFile($compiledFile);
    }

    /**
     * The template is compiled to a temporary file that is then renamed to
     * the compiled file. The compiled file that exists is replaced and no
     * temporary file stays in the directory.
     *
     * @issue  https://github.com/phalcon/cphalcon/issues/17839
     *
     * @author Phalcon Team <team@phalcon.io>
     * @since  2026-12-18
     */
    public function testMvcViewEngineVoltCompilerCompileFileNoTemporaryFile(): void
    {
        $viewFile    = Talon::settings()->supportPath('assets/views/layouts/compiler.volt');
        $compileFile = $viewFile . '.php';

        file_put_contents($compileFile, 'stale');

        $volt = new Compiler();

        $volt->compileFile($viewFile, $compileFile);

        $actual    = file_get_contents($compileFile);
        $temporary = glob($compileFile . '.tmp.*');

        $this->safeDeleteFile($compileFile);

        $expected = '<?php if ($some_eval) { ?>
Clearly, the song is: <?= $this->getContent() ?>.
<?php } ?>';

        $this->assertSame($expected, $actual);
        $this->assertSame([], $temporary);
    }
}
