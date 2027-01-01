
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc\View;

use Closure;
use Phalcon\Contracts\View\Renderer;
use Phalcon\Di\DiInterface;
use Phalcon\Di\Injectable;
use Phalcon\Events\EventsAwareInterface;
use Phalcon\Events\ManagerInterface;
use Phalcon\Mvc\View\Engine\EngineInterface;
use Phalcon\Mvc\View\Engine\Php as PhpEngine;
use Phalcon\Mvc\View\Exceptions\InvalidEngineRegistration;
use Phalcon\Mvc\View\Exceptions\SimpleViewNotFound;
use Phalcon\Mvc\View\Exceptions\SimpleViewServicesUnavailable;
use Phalcon\Mvc\View\Traits\ViewParamsTrait;
use Phalcon\Mvc\ViewBaseInterface;
use Phalcon\Traits\Php\FileTrait;
use Phalcon\Traits\Support\Helper\Str\DirSeparatorTrait;

/**
 * This component allows to render views without hierarchical levels
 *
 *```php
 * use Phalcon\Mvc\View\Simple as View;
 *
 * $view = new View();
 *
 * // Render a view
 * echo $view->render(
 *     "templates/my-view",
 *     [
 *         "some" => $param,
 *     ]
 * );
 *
 * // Or with filename with extension
 * echo $view->render(
 *     "templates/my-view.volt",
 *     [
 *         "parameter" => $here,
 *     ]
 * );
 *```
 */
class Simple extends Injectable implements ViewBaseInterface, EventsAwareInterface, Renderer
{
    use DirSeparatorTrait;
    use FileTrait;
    use ViewParamsTrait;

    /**
     * @var string
     */
    protected activeRenderPath;

    /**
     * @var EngineInterface[]|false
     *
     * @phpstan-var array<string, EngineInterface>|false
     */
    protected engines = false; // TODO: Change to default null or empty array

    protected ?<ManagerInterface> eventsManager = null;

    /**
     * @var array
     */
    protected options = [];

    /**
     * @var string
     */
    protected viewsDir;

    /**
     * Phalcon\Mvc\View\Simple constructor
     *
     * @param array options
     *
     * @phpstan-param array<string, mixed> $options
     */
    public function __construct(array options = [])
    {
        let this->options           = options,
            this->registeredEngines = [],
            this->viewParams        = [];
    }

    /**
     * Magic method to retrieve a variable passed to the view
     *
     *```php
     * echo $this->view->products;
     *```
     *
     * @return mixed|null
     */
    public function __get(string key) -> var | null
    {
        var value;

        if !fetch value, this->viewParams[key] {
            return null;
        }

        return value;
    }

    /**
     * Magic method to pass variables to the views
     *
     *```php
     * $this->view->products = $products;
     *```
     *
     * @return void
     */
    public function __set(string key, var value) -> void
    {
        let this->viewParams[key] = value;
    }

    /**
     * Returns the path of the view that is currently rendered
     *
     * @return string
     */
    public function getActiveRenderPath() -> string
    {
        return this->activeRenderPath;
    }

    /**
     * Returns the internal event manager
     *
     * @return ManagerInterface|null
     */
    public function getEventsManager()  -> <ManagerInterface> | null
    {
        return this->eventsManager;
    }

    /**
     * Gets views directory
     *
     * @return string
     */
    public function getViewsDir() -> string
    {
        return this->viewsDir;
    }

    /**
     * Renders a partial view
     *
     * ```php
     * // Show a partial inside another view
     * $this->partial("shared/footer");
     * ```
     *
     * ```php
     * // Show a partial inside another view with parameters
     * $this->partial(
     *     "shared/footer",
     *     [
     *         "content" => $html,
     *     ]
     * );
     * ```
     *
     * @return void
     */
    public function partial(string partialPath, var params = null) -> void
    {
        var mergedParams,
            viewParams = [];

        /**
         * Start output buffering
         */
        ob_start();

        /**
         * If the developer pass an array of variables we create a new virtual
         * symbol table
         */
        if typeof params == "array" {
            let viewParams = this->viewParams;

            /**
             * Merge or assign the new params as parameters
             */
            let mergedParams = array_merge(viewParams, params);

            /**
             * Create a virtual symbol table
             */
            create_symbol_table();
        } else {
            let mergedParams = params;
        }

        /**
         * Call engine render, this checks in every registered engine for the partial
         */
        this->internalRender(partialPath, mergedParams);

        /**
         * Now we need to restore the original view parameters
         */
        if typeof params == "array" {
            /**
             * Restore the original view params
             */
            let this->viewParams = viewParams;
        }

        ob_end_clean();

        /**
         * Content is output to the parent view
         */
        echo this->content;
    }

    /**
     * Register templating engines
     *
     *```php
     * $this->view->registerEngines(
     *     [
     *         ".phtml" => \Phalcon\Mvc\View\Engine\Php::class,
     *         ".volt"  => \Phalcon\Mvc\View\Engine\Volt::class,
     *         ".mhtml" => \MyCustomEngine::class,
     *     ]
     * );
     *```
     *
     * @return void
     *
     * @phpstan-param array<string, mixed> $engines
     */
    public function registerEngines(array engines) -> void
    {
        let this->registeredEngines = engines;
    }

    /**
     * Renders a view
     *
     * @return string
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function render(string path, array params = []) -> string
    {
        var mergedParams, viewParams;

        /**
         * Create a virtual symbol table
         */
        create_symbol_table();

        ob_start();

        let viewParams = this->viewParams;

        /**
         * Merge parameters
         */
        let mergedParams = array_merge(viewParams, params);

        /**
         * internalRender is also reused by partials
         */
        this->internalRender(path, mergedParams);

        ob_end_clean();

        return this->content;
    }

    /**
     * Sets the events manager
     *
     * @return void
     */
    public function setEventsManager(<ManagerInterface> eventsManager) -> void
    {
        let this->eventsManager = eventsManager;
    }

    /**
     * Adds parameters to views (alias of setVar)
     *
     *```php
     * $this->view->setParamToView("products", $products);
     *```
     *
     * @return static
     *
     * @phpstan-return static
     */
    public function setParamToView(string key, var value) -> <static>
    {
        return this->setVar(key, value);
    }

    /**
     * Set all the render params
     *
     *```php
     * $this->view->setVars(
     *     [
     *         "products" => $products,
     *     ]
     * );
     *```
     *
     * @return static
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function setVars(array params, bool merge = true) -> <static>
    {
        if merge {
            let params = array_merge(this->viewParams, params);
        }

        let this->viewParams = params;

        return this;
    }

    /**
     * Sets views directory
     *
     * @return void
     */
    public function setViewsDir(string viewsDir) -> void
    {
        let this->viewsDir = this->toDirSeparator(viewsDir);
    }

    /**
     * Loads registered template engines, if none are registered it will use
     * Phalcon\Mvc\View\Engine\Php
     *
     * @return array
     *
     * @phpstan-return array<string, EngineInterface>
     */
    protected function loadTemplateEngines() -> array
    {
        var engines, di, registeredEngines, extension, engineService,
            engineObject = null;

        /**
         * If the engines aren't initialized 'engines' is false
         */
        let engines = this->engines;

        if engines === false {
            let di = this->container;

            let engines = [];

            let registeredEngines = this->registeredEngines;

            if empty registeredEngines {
                /**
                 * We use Phalcon\Mvc\View\Engine\Php as default
                 * Use .phtml as extension for the PHP engine
                 */
                let engines[".phtml"] = new PhpEngine(this, di);
            } else {
                if typeof di != "object" {
                    throw new SimpleViewServicesUnavailable();
                }

                for extension, engineService in registeredEngines {
                    if typeof engineService == "object" {
                        /**
                         * Engine can be a closure
                         */
                        if engineService instanceof Closure {
                            let engineService = Closure::bind(engineService, di);

                            let engineObject = call_user_func(engineService, this);
                        } else {
                            let engineObject = engineService;
                        }
                    } elseif typeof engineService == "string" {
                        /**
                         * Engine can be a string representing a service in the DI
                         */
                        let engineObject = di->getShared(
                            engineService,
                            [
                                this
                            ]
                        );
                    } else {
                        throw new InvalidEngineRegistration(extension);
                    }

                    let engines[extension] = engineObject;
                }
            }

            let this->engines = engines;
        } else {
            let engines = this->engines;
        }

        return engines;
    }

    /**
     * Tries to render the view with every engine registered in the component
     *
     * @param string path
     * @param array  params
     *
     * @return void
     */
    final protected function internalRender(string path, params) -> void
    {
        var eventsManager, engines, extension, engine, segment, segments;
        bool notExists, mustClean;
        string viewEnginePath = "", viewsDirPath;

        let eventsManager = this->eventsManager;

        if typeof eventsManager == "object" {
            let this->activeRenderPath = path;
        }

        /**
         * Call beforeRender if there is an events manager
         */
        if typeof eventsManager == "object" {
            if eventsManager->fire("view:beforeRender", this) === false {
                let this->content = "";

                return;
            }
        }

        let notExists = true,
            mustClean = true;

        /**
         * Resolve "." and ".." path segments so a crafted view path cannot
         * climb out of the views directory, while still allowing
         * sub-directories and absolute paths (CWE-22). A ".." removes the
         * previous segment. At the top level, or at the root of an absolute
         * path, the ".." is dropped. Backslashes are separators on Windows,
         * so they are normalized first.
         */
        let segments = [];
        for segment in explode("/", str_replace("\\", "/", path)) {
            if segment === "." {
                continue;
            }

            if segment === ".." {
                if count(segments) > 0 && segments[count(segments) - 1] !== "" {
                    array_pop(segments);
                }

                continue;
            }

            let segments[] = segment;
        }

        let path = implode("/", segments);

        let viewsDirPath = this->viewsDir . path;

        /**
         * Load the template engines
         */
        let engines = this->loadTemplateEngines();

        /**
         * Views are rendered in each engine
         */
        for extension, engine in engines {
            if this->phpFileExists(viewsDirPath . extension) {
                let viewEnginePath = viewsDirPath . extension;
            } elseif substr(viewsDirPath, -strlen(extension)) == extension && this->phpFileExists(viewsDirPath) {
                /**
                 * if passed filename with engine extension
                 */

                let viewEnginePath = viewsDirPath;
            } else {
                continue;
            }

            /**
             * Call beforeRenderView if there is an events manager available
             */
            if typeof eventsManager == "object" {
                if eventsManager->fire("view:beforeRenderView", this, viewEnginePath) === false {
                    continue;
                }
            }

            engine->render(viewEnginePath, params, mustClean);

            let notExists = false;

            /**
             * Call afterRenderView if there is an events manager available
             */
            if typeof eventsManager == "object" {
                eventsManager->fire("view:afterRenderView", this);
            }

            break;
        }

        /**
         * Always throw an exception if the view does not exist
         */
        if notExists {
            throw new SimpleViewNotFound(viewsDirPath);
        }

        /**
         * Call afterRender event
         */
        if typeof eventsManager == "object" {
            eventsManager->fire("view:afterRender", this);
        }
    }
}
