
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Mvc;

use Closure;
use Phalcon\Di\DiInterface;
use Phalcon\Di\Injectable;
use Phalcon\Events\EventsAwareInterface;
use Phalcon\Events\ManagerInterface;
use Phalcon\Mvc\View\Engine\EngineInterface;
use Phalcon\Mvc\View\Engine\Php as PhpEngine;
use Phalcon\Mvc\View\Exception;
use Phalcon\Mvc\View\Exceptions\InvalidEngineRegistration;
use Phalcon\Mvc\View\Exceptions\InvalidViewsDirType;
use Phalcon\Mvc\View\Exceptions\ViewNotFound;
use Phalcon\Mvc\View\Exceptions\ViewServicesUnavailable;
use Phalcon\Mvc\View\Exceptions\ViewsDirItemMustBeString;
use Phalcon\Mvc\View\Traits\ViewParamsTrait;
use Phalcon\Traits\Php\FileTrait;
use Phalcon\Traits\Support\Helper\Str\DirSeparatorTrait;

/**
 * Phalcon\Mvc\View is a class for working with the "view" portion of the
 * model-view-controller pattern. That is, it exists to help keep the view
 * script separate from the model and controller scripts. It provides a system
 * of helpers, output filters, and variable escaping.
 *
 * ```php
 * use Phalcon\Mvc\View;
 *
 * $view = new View();
 *
 * // Setting views directory
 * $view->setViewsDir("app/views/");
 *
 * $view->start();
 *
 * // Shows recent posts view (app/views/posts/recent.phtml)
 * $view->render("posts", "recent");
 * $view->finish();
 *
 * // Printing views output
 * echo $view->getContent();
 * ```
 */
class View extends Injectable implements ViewInterface, EventsAwareInterface
{
    use DirSeparatorTrait;
    use FileTrait;
    use ViewParamsTrait;

    /**
     * Render Level: To the action view
     *
     * @var int
     */
    const LEVEL_ACTION_VIEW = 1;

    /**
     * Render Level: Render to the templates "after"
     *
     * @var int
     */
    const LEVEL_AFTER_TEMPLATE = 4;

    /**
     * Render Level: To the templates "before"
     *
     * @var int
     */
    const LEVEL_BEFORE_TEMPLATE = 2;

    /**
     * Render Level: To the controller layout
     *
     * @var int
     */
    const LEVEL_LAYOUT = 3;

    /**
     * Render Level: To the main layout
     *
     * @var int
     */
    const LEVEL_MAIN_LAYOUT = 5;

    /**
     * Render Level: No render any view
     *
     * @var int
     */
    const LEVEL_NO_RENDER = 0;

    /**
     * @var string
     */
    protected actionName;

    /**
     * @var array
     *
     * @phpstan-var list<string>
     */
    protected activeRenderPaths;

    /**
     * @var string
     */
    protected string basePath = "";

    /**
     * @var string
     */
    protected controllerName;

    protected int currentRenderLevel = 0;

    protected bool disabled = false;

    /**
     * @phpstan-var array<int, bool|int>
     */
    protected array disabledLevels = [];

    /**
     * @var array|bool
     *
     * @phpstan-var array<string, EngineInterface>|false
     */
    protected engines = false; // TODO: Make always array

    protected ?<ManagerInterface> eventsManager = null;

    /**
     * @var string|null
     */
    protected layout = null;

    protected string layoutsDir = "";

    protected string mainView = "index";

    protected array options = [];

    /**
     * @phpstan-var array<string, mixed>
     */
    protected array params = [];

    protected string partialsDir = "";

    /**
     * @var array|null
     *
     * @phpstan-var array{0: string, 1?: string|null}|null
     */
    protected pickView; // TODO: Make always array

    protected int renderLevel = 5;

    /**
     * @phpstan-var list<string>
     */
    protected array templatesAfter = [];

    /**
     * @phpstan-var list<string>
     */
    protected array templatesBefore = [];

    /**
     * @var array
     *
     * @phpstan-var list<string>|string
     */
    protected viewsDirs = [];

    /**
     * Phalcon\Mvc\View constructor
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
     */
    public function __get(string key) -> var | null
    {
        return this->getVar(key);
    }

    /**
     * Magic method to retrieve if a variable is set in the view
     *
     *```php
     * echo isset($this->view->products);
     *```
     */
    public function __isset(string key) -> bool
    {
        return isset this->viewParams[key];
    }

    /**
     * Magic method to pass variables to the views
     *
     *```php
     * $this->view->products = $products;
     *```
     */
    public function __set(string key, var value)
    {
        this->setVar(key, value);
    }

    /**
     * Resets any template before layouts
     */
    public function cleanTemplateAfter() -> <static>
    {
        let this->templatesAfter = [];

        return this;
    }

    /**
     * Resets any "template before" layouts
     */
    public function cleanTemplateBefore() -> <static>
    {
        let this->templatesBefore = [];

        return this;
    }

    /**
     * Disables the auto-rendering process
     */
    public function disable() -> <static>
    {
        let this->disabled = true;

        return this;
    }

    /**
     * Disables a specific level of rendering
     *
     *```php
     * // Render all levels except ACTION level
     * $this->view->disableLevel(
     *     View::LEVEL_ACTION_VIEW
     * );
     *```
     *
     * @phpstan-return static
     */
    public function disableLevel(var level) -> <static>
    {
        if typeof level == "array" {
            let this->disabledLevels = level;
        } else {
            let this->disabledLevels[level] = true;
        }

        return this;
    }

    /**
     * Enables the auto-rendering process
     */
    public function enable() -> <static>
    {
        let this->disabled = false;

        return this;
    }

    /**
     * Checks whether view exists
     * @deprecated
     */
    public function exists(string view) -> bool
    {
        return this->has(view);
    }

    /**
     * Finishes the render process by stopping the output buffering
     */
    public function finish() -> <static>
    {
        ob_end_clean();

        return this;
    }

    /**
     * Gets the name of the action rendered
     */
    public function getActionName() -> string
    {
        return this->actionName;
    }

    /**
     * Returns the path (or paths) of the views that are currently rendered
     *
     * @phpstan-return list<string>|string
     */
    public function getActiveRenderPath() -> string | array
    {
        var activeRenderPath;

        let activeRenderPath = this->activeRenderPaths;

        if typeof activeRenderPath === "array" {
            if count(activeRenderPath) === 1 {
                let activeRenderPath = activeRenderPath[0];
            } elseif empty activeRenderPath {
                let activeRenderPath = "";
            }
        }

        if activeRenderPath === null {
            let activeRenderPath = "";
        }

        return activeRenderPath;
    }

    /**
     * Gets base path
     */
    public function getBasePath() -> string
    {
        return this->basePath;
    }

    /**
     * Gets the name of the controller rendered
     */
    public function getControllerName() -> string
    {
        return this->controllerName;
    }

    /**
     * @return int
     */
    public function getCurrentRenderLevel() -> int
    {
        return this->currentRenderLevel;
    }

    /**
     * Returns the internal event manager
     */
    public function getEventsManager() -> <ManagerInterface> | null
    {
        return this->eventsManager;
    }

    /**
     * Returns the name of the main view
     */
    public function getLayout() -> string | null
    {
        return this->layout;
    }

    /**
     * Gets the current layouts sub-directory
     */
    public function getLayoutsDir() -> string
    {
        return this->layoutsDir;
    }

    /**
     * Returns the name of the main view
     */
    public function getMainView() -> string
    {
        return this->mainView;
    }

    /**
     * Renders a partial view
     *
     * ```php
     * // Retrieve the contents of a partial
     * echo $this->getPartial("shared/footer");
     * ```
     *
     * ```php
     * // Retrieve the contents of a partial with arguments
     * echo $this->getPartial(
     *     "shared/footer",
     *     [
     *         "content" => $html,
     *     ]
     * );
     * ```
     */
    public function getPartial(string partialPath, var params = null) -> string
    {
        // not liking the ob_* functions here, but it will greatly reduce the
        // amount of double code.
        ob_start();

        this->partial(partialPath, params);

        return ob_get_clean();
    }

    /**
     * Gets the current partials sub-directory
     */
    public function getPartialsDir() -> string
    {
        return this->partialsDir;
    }

    /**
     * Perform the automatic rendering returning the output as a string
     *
     * ```php
     * $template = $this->view->getRender(
     *     "products",
     *     "show",
     *     [
     *         "products" => $products,
     *     ]
     * );
     * ```
     *
     * @param mixed configCallback
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function getRender(string controllerName,  string actionName, array params = [], configCallback = null) -> string
    {
        var view;

        /**
         * We must to clone the current view to keep the old state
         */
        let view = clone this;

        /**
         * The component must be reset to its defaults
         */
        view->reset();

        /**
         * Set the render variables
         */
        view->setVars(params);

        /**
         * Perform extra configurations over the cloned object
         */
        if typeof configCallback === "object" {
            call_user_func_array(configCallback, [view]);
        }

        /**
         * Start the output buffering
         */
        view->start();

        /**
         * Perform the render passing only the controller and action
         */
        view->render(controllerName, actionName);

        /**
         * Stop the output buffering
         */
        view->finish();

        /**
         * Get the processed content
         */
        return view->getContent();
    }

    public function getRenderLevel() -> int
    {
        return this->renderLevel;
    }

    /**
     * Gets views directory
     *
     * @phpstan-return list<string>|string
     */
    public function getViewsDir() -> array | string
    {
        return this->viewsDirs;
    }

    /**
     * Checks whether view exists
     */
    public function has(string view) -> bool
    {
        var basePath, viewsDir, engines, extension;

        let basePath = this->basePath,
            engines  = this->registeredEngines;

        if empty engines {
            let engines = [
                ".phtml": PhpEngine::class
            ];

            this->registerEngines(engines);
        }

        for viewsDir in this->getViewsDirs() {
            for extension, _ in engines {
                if this->phpFileExists(basePath . viewsDir . view . extension) {
                    return true;
                }
            }
        }

        return false;
    }

    /**
     * Whether automatic rendering is enabled
     */
    public function isDisabled() -> bool
    {
        return this->disabled;
    }

    /**
     * Checks if `pick()` selected a view
     */
    public function isPicked() -> bool
    {
        return this->pickView !== null;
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
     */
    public function partial(string partialPath, var params = null)
    {
        var segment, segments,
            viewParams = [];

        /**
         * If the developer pass an array of variables we create a new virtual
         * symbol table
         */
        if typeof params === "array" {
            /**
             * Merge the new params as parameters
             */
            let viewParams = this->viewParams;
            let this->viewParams = array_merge(viewParams, params);

            /**
             * Create a virtual symbol table
             */
            create_symbol_table();
        }

        /**
         * Partials are looked up under the partials directory
         * We need to check if the engines are loaded first, this method could
         * be called outside of 'render'
         * Call engine render, this checks in every registered engine for the
         * partial
         */
        /**
         * Resolve "." and ".." path segments so a crafted partial path cannot
         * climb out of the partials directory, while still allowing
         * sub-directories and absolute paths (CWE-22). A ".." removes the
         * previous segment. At the top level, or at the root of an absolute
         * path, the ".." is dropped. Backslashes are separators on Windows,
         * so they are normalized first. A path with no "." and no backslash
         * has no segment to resolve, and it does not change.
         */
        if memstr(partialPath, ".") || memstr(partialPath, "\\") {
            let segments = [];
            for segment in explode("/", str_replace("\\", "/", partialPath)) {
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

            let partialPath = implode("/", segments);
        }

        this->engineRender(
            this->loadTemplateEngines(),
            this->partialsDir . partialPath,
            false,
            false
        );

        /**
         * Now we need to restore the original view parameters
         */
        if typeof params === "array" {
            /**
             * Restore the original view params
             */
            let this->viewParams = viewParams;
        }
    }

    /**
     * Choose a different view to render instead of last-controller/last-action
     *
     * ```php
     * use Phalcon\Mvc\Controller;
     *
     * class ProductsController extends Controller
     * {
     *     public function saveAction()
     *     {
     *         // Do some save stuff...
     *
     *         // Then show the list view
     *         $this->view->pick("products/list");
     *     }
     * }
     * ```
     */
    public function pick(var renderView) -> <static>
    {
        var pickView, layout, parts;

        if typeof renderView === "array" {
            let pickView = renderView;
        } else {
            let layout = null;

            if memstr(renderView, "/") {
                let parts = explode("/", renderView),
                    layout = parts[0];
            }

            let pickView = [renderView];

            if layout !== null {
                let pickView[] = layout;
            }
        }

        let this->pickView = pickView;

        return this;
    }

    /**
     * Processes the view and templates; Fires events if needed
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function processRender(
         string controllerName,
         string actionName,
        array params = [],
        bool fireEvents = true
    ) -> bool
    {
        bool silence;
        int renderLevel;
        var layoutsDir, layout, pickView, layoutName, engines, renderView,
            pickViewAction, eventsManager, disabledLevels, templatesBefore,
            templatesAfter, templateBefore, templateAfter;

        let this->currentRenderLevel = 0;

        /**
         * If the view is disabled we simply update the buffer from any output
         * produced in the controller
         */
        if this->disabled !== false {
            let this->content = ob_get_contents();

            return false;
        }

        let this->controllerName = controllerName,
            this->actionName     = actionName;

        this->setVars(params);

        /**
         * Check if there is a layouts directory set
         */
        let layoutsDir = this->layoutsDir;

        if !layoutsDir {
            let layoutsDir = "layouts/";
        }

        /**
         * Check if the user has defined a custom layout
         */
        let layout = this->layout;

        if layout {
            let layoutName = layout;
        } else {
            let layoutName = controllerName;
        }

        /**
         * Load the template engines
         */
        let engines = this->loadTemplateEngines();

        /**
         * Check if the user has picked a view different than the automatic
         */
        let pickView = this->pickView;

        if pickView === null {
            let renderView = controllerName . "/" . actionName;
        } else {
            /**
             * The 'picked' view is an array, where the first element is
             * controller and the second the action
             */
            let renderView = pickView[0];

            if layoutName === null {
                if fetch pickViewAction, pickView[1] {
                    let layoutName = pickViewAction;
                }
            }
        }

        let eventsManager = <ManagerInterface> this->eventsManager;

        /**
         * Create a virtual symbol table.
         * Variables are shared across symbol tables in PHP5
         */
        create_symbol_table();

        /**
         * Call beforeRender if there is an events manager
         */
        if fireEvents && typeof eventsManager === "object" {
            if eventsManager->fire("view:beforeRender", this) === false {
                return false;
            }
        }

        /**
         * Get the current content in the buffer maybe some output from the
         * controller?
         */
        let this->content = ob_get_contents(),
            silence       = true;

        /**
         * Disabled levels allow to avoid an specific level of rendering
         */
        let disabledLevels = this->disabledLevels;

        /**
         * Render level will tell use when to stop
         */
        let renderLevel = (int) this->renderLevel;

        if renderLevel {
            /**
             * Inserts view related to action
             */
            if renderLevel >= self::LEVEL_ACTION_VIEW {
                if !isset disabledLevels[self::LEVEL_ACTION_VIEW] {
                    let this->currentRenderLevel = self::LEVEL_ACTION_VIEW;

                    this->engineRender(
                        engines,
                        renderView,
                        silence
                    );
                }
            }

            /**
             * Inserts templates before layout
             */
            if renderLevel >= self::LEVEL_BEFORE_TEMPLATE  {
                if !isset disabledLevels[self::LEVEL_BEFORE_TEMPLATE] {
                    let this->currentRenderLevel = self::LEVEL_BEFORE_TEMPLATE,
                        templatesBefore          = this->templatesBefore,
                        silence                  = false;

                    for templateBefore in templatesBefore {
                        this->engineRender(
                            engines,
                            layoutsDir . templateBefore,
                            silence
                        );
                    }

                    let silence = true;
                }
            }

            /**
             * Inserts controller layout
             */
            if renderLevel >= self::LEVEL_LAYOUT {
                if !isset disabledLevels[self::LEVEL_LAYOUT] {
                    let this->currentRenderLevel = self::LEVEL_LAYOUT;

                    this->engineRender(
                        engines,
                        layoutsDir . layoutName,
                        silence
                    );
                }
            }

            /**
             * Inserts templates after layout
             */
            if renderLevel >= self::LEVEL_AFTER_TEMPLATE {
                if !isset disabledLevels[self::LEVEL_AFTER_TEMPLATE] {
                    let this->currentRenderLevel = self::LEVEL_AFTER_TEMPLATE,
                        templatesAfter           = this->templatesAfter,
                        silence                  = false;

                    for templateAfter in templatesAfter {
                        this->engineRender(
                            engines,
                            layoutsDir . templateAfter,
                            silence
                        );
                    }

                    let silence = true;
                }
            }

            /**
             * Inserts main view
             */
            if renderLevel >= self::LEVEL_MAIN_LAYOUT {
                if !isset disabledLevels[self::LEVEL_MAIN_LAYOUT] {
                    let this->currentRenderLevel = self::LEVEL_MAIN_LAYOUT;

                    this->engineRender(
                        engines,
                        this->mainView,
                        silence
                    );
                }
            }

            let this->currentRenderLevel = 0;
        }

        /**
         * Call afterRender event
         */
        if fireEvents && typeof eventsManager === "object" {
            eventsManager->fire("view:afterRender", this);
        }

        return true;
    }

    /**
     * Register templating engines
     *
     * ```php
     * $this->view->registerEngines(
     *     [
     *         ".phtml" => \Phalcon\Mvc\View\Engine\Php::class,
     *         ".volt"  => \Phalcon\Mvc\View\Engine\Volt::class,
     *         ".mhtml" => \MyCustomEngine::class,
     *     ]
     * );
     * ```
     *
     * @phpstan-param array<string, mixed> $engines
     */
    public function registerEngines(array engines) -> <static>
    {
        let this->registeredEngines = engines;

        return this;
    }

    /**
     * Executes render process from dispatching data
     *
     *```php
     * // Shows recent posts view (app/views/posts/recent.phtml)
     * $view->start()->render("posts", "recent")->finish();
     *```
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function render(
         string controllerName,
         string actionName,
        array params = []
    ) -> <static> | false
    {
        var result;

        let result = this->processRender(controllerName, actionName, params);

        if !result {
            return false;
        }

        return this;
    }

    /**
     * Resets the view component to its factory default values
     */
    public function reset() -> <static>
    {
        let this->disabled        = false,
            this->disabledLevels  = [],
            this->engines         = false,
            this->renderLevel     = self::LEVEL_MAIN_LAYOUT,
            this->content         = "",
            this->pickView        = null,
            this->templatesBefore = [],
            this->templatesAfter  = [];

        return this;
    }

    /**
     * Sets base path. Depending of your platform, always add a trailing slash
     * or backslash
     *
     * ```php
     * $view->setBasePath(__DIR__ . "/");
     * ```
     */
    public function setBasePath(string basePath) -> <static>
    {
        let this->basePath = basePath;

        return this;
    }

    /**
     * Sets the events manager
     */
    public function setEventsManager(<ManagerInterface> eventsManager) -> void
    {
        let this->eventsManager = eventsManager;
    }

    /**
     * Change the layout to be used instead of using the name of the latest
     * controller name
     *
     * ```php
     * $this->view->setLayout("main");
     * ```
     */
    public function setLayout(string layout) -> <static>
    {
        let this->layout = layout;

        return this;
    }

    /**
     * Sets the layouts sub-directory. Must be a directory under the views
     * directory. Depending of your platform, always add a trailing slash or
     * backslash
     *
     *```php
     * $view->setLayoutsDir("../common/layouts/");
     *```
     */
    public function setLayoutsDir(string layoutsDir) -> <static>
    {
        let this->layoutsDir = layoutsDir;

        return this;
    }

    /**
     * Sets default view name. Must be a file without extension in the views
     * directory
     *
     * ```php
     * // Renders as main view views-dir/base.phtml
     * $this->view->setMainView("base");
     * ```
     */
    public function setMainView(string viewPath) -> <static>
    {
        let this->mainView = viewPath;

        return this;
    }

    /**
     * Adds parameters to views (alias of setVar)
     *
     *```php
     * $this->view->setParamToView("products", $products);
     *```
     *
     * @phpstan-return static
     */
    public function setParamToView(string key, var value) -> <static>
    {
        let this->viewParams[key] = value;

        return this;
    }

    /**
     * Sets a partials sub-directory. Must be a directory under the views
     * directory. Depending of your platform, always add a trailing slash or
     * backslash
     *
     *```php
     * $view->setPartialsDir("../common/partials/");
     *```
     */
    public function setPartialsDir(string partialsDir) -> <static>
    {
        let this->partialsDir = partialsDir;

        return this;
    }

    /**
     * Sets the render level for the view
     *
     * ```php
     * // Render the view related to the controller only
     * $this->view->setRenderLevel(
     *     View::LEVEL_LAYOUT
     * );
     * ```
     */
    public function setRenderLevel(int level) -> <static>
    {
        let this->renderLevel = level;

        return this;
    }

    /**
     * Sets a "template after" controller layout
     */
    public function setTemplateAfter(var templateAfter) -> <static>
    {
        if typeof templateAfter !== "array" {
            let this->templatesAfter = [templateAfter];
        } else {
            let this->templatesAfter = templateAfter;
        }

        return this;
    }

    /**
     * Sets a template before the controller layout
     */
    public function setTemplateBefore(var templateBefore) -> <static>
    {
        if typeof templateBefore !== "array" {
            let this->templatesBefore = [templateBefore];
        } else {
            let this->templatesBefore = templateBefore;
        }

        return this;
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
     * @phpstan-param array<string, mixed> $params
     */
    public function setVars(array params, bool merge = true) -> <static>
    {
        if merge {
            let this->viewParams = array_merge(this->viewParams, params);
        } else {
            let this->viewParams = params;
        }

        return this;
    }

    /**
     * Sets the views directory. Depending of your platform,
     * always add a trailing slash or backslash
     */
    public function setViewsDir(var viewsDir) -> <static>
    {
        var position, directory, newViewsDir;

        if typeof viewsDir !== "string" && typeof viewsDir !== "array" {
            throw new InvalidViewsDirType();
        }

        if typeof viewsDir == "string" {
            let this->viewsDirs = this->toDirSeparator(viewsDir);
        } else {
            let newViewsDir = [];

            for position, directory in viewsDir {
                if typeof directory != "string" {
                    throw new ViewsDirItemMustBeString();
                }

                let newViewsDir[position] = this->toDirSeparator(directory);
            }

            let this->viewsDirs = newViewsDir;
        }

        return this;
    }

    /**
     * Starts rendering process enabling the output buffering
     */
    public function start() -> <static>
    {
        ob_start();

        let this->content = "";

        return this;
    }

    /**
     * Renders the view and returns it as a string
     *
     * @phpstan-param array<string, mixed> $params
     */
    public function toString(
         string controllerName,
         string actionName,
        array params = []
    ) -> string
    {
        var result;

        this->start();

        let result = this->processRender(
            controllerName,
            actionName,
            params,
            false
        );

        this->finish();

        if !result {
            return "";
        }

        return this->getContent();
    }

    /**
     * Checks whether view exists on registered extensions and render it
     *
     * @phpstan-param array<string, EngineInterface> $engines
     */
    protected function engineRender(
        array engines,
        string viewPath,
        bool silence,
        bool mustClean = true
    ) {
        var basePath, engine, eventsManager, extension, viewsDir, viewsDirPath,
            viewParams,
            viewEnginePath  = "",
            viewEnginePaths = [];

        let basePath        = this->basePath,
            viewParams      = this->viewParams,
            eventsManager   = <ManagerInterface> this->eventsManager;

        for viewsDir in this->getViewsDirs() {
            if !this->isAbsolutePath(viewPath) {
                let viewsDirPath = basePath . viewsDir . viewPath;
            } else {
                let viewsDirPath = viewPath;
            }

            /**
             * Views are rendered in each engine
             */
            for extension, engine in engines {
                let viewEnginePath = viewsDirPath . extension;

                if this->phpFileExists(viewEnginePath) {
                    /**
                     * Call beforeRenderView if there is an events manager
                     * available
                     */
                    if typeof eventsManager === "object" {
                        let this->activeRenderPaths = [viewEnginePath];

                        if eventsManager->fire("view:beforeRenderView", this, viewEnginePath) === false {
                            continue;
                        }
                    }

                    engine->render(viewEnginePath, viewParams, mustClean);

                    if typeof eventsManager === "object" {
                        eventsManager->fire("view:afterRenderView", this);
                    }

                    return;
                }

                let viewEnginePaths[] = viewEnginePath;
            }
        }

        /**
         * Notify about not found views
         */
        if typeof eventsManager === "object" {
            let this->activeRenderPaths = viewEnginePaths;

            eventsManager->fire("view:notFoundView", this, viewEnginePath);
        }

        if !silence {
            throw new ViewNotFound(viewPath);
        }
    }

    /**
     * Gets views directories
     *
     * @phpstan-return list<string>
     */
    protected function getViewsDirs() -> array
    {
        if typeof this->viewsDirs === "string" {
            return [this->viewsDirs];
        }

        return this->viewsDirs;
    }

    /**
     * Checks if a path is absolute or not
     */
    final protected function isAbsolutePath(string path)
    {
        if PHP_OS === "WINNT" {
            return strlen(path) >= 3
                && (substr(path, 1, 2) === ":\\" || substr(path, 1, 2) === ":/");
        }

        return starts_with(path, "/");
    }

    /**
     * Loads registered template engines, if none is registered it will use
     * Phalcon\Mvc\View\Engine\Php
     *
     * @phpstan-return array<string, EngineInterface>
     */
    protected function loadTemplateEngines() -> array
    {
        var engines, di, registeredEngines, engineService, extension;

        let engines = this->engines;

        /**
         * If the engines aren't initialized 'engines' is false
         */
        if engines === false {
            let di = <DiInterface> this->container;

            let engines = [];
            let registeredEngines = this->registeredEngines;

            if empty registeredEngines {
                /**
                 * We use Phalcon\Mvc\View\Engine\Php as default
                 */
                let engines[".phtml"] = new PhpEngine(this, di);
            } else {
                if typeof di != "object" {
                    throw new ViewServicesUnavailable();
                }

                for extension, engineService in registeredEngines {
                    if typeof engineService == "object" {
                        /**
                         * Engine can be a closure
                         */
                        if engineService instanceof Closure {
                            let engineService = Closure::bind(
                                engineService,
                                di
                            );

                            let engines[extension] = call_user_func(
                                engineService,
                                this
                            );
                        } else {
                            let engines[extension] = engineService;
                        }
                    } else {
                        /**
                         * Engine can be a string representing a service in the DI
                         */
                        if typeof engineService != "string" {
                            throw new InvalidEngineRegistration(extension);
                        }

                        let engines[extension] = di->get(
                            engineService,
                            [this]
                        );
                    }
                }
            }

            let this->engines = engines;
        }

        return engines;
    }
}
