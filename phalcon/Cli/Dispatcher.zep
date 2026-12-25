
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Cli;

use Phalcon\Cli\Dispatcher\Exception;
use Phalcon\Contracts\Cli\CliTypes;
use Phalcon\Dispatcher\AbstractDispatcher as CliDispatcher;
use Phalcon\Events\ManagerInterface;
use Phalcon\Filter\FilterInterface;
use ReflectionMethod;

/**
 * Dispatching is the process of taking the command-line arguments, extracting
 * the module name, task name, action name, and optional parameters contained in
 * it, and then instantiating a task and calling an action on it.
 *
 * ```php
 * use Phalcon\Di\Di;
 * use Phalcon\Cli\Dispatcher;
 *
 * $di = new Di();
 *
 * $dispatcher = new Dispatcher();
 *
 * $dispatcher->setDi($di);
 *
 * $dispatcher->setTaskName("posts");
 * $dispatcher->setActionName("index");
 * $dispatcher->setParams([]);
 *
 * $handle = $dispatcher->dispatch();
 * ```
 *
 * @phpstan-import-type cli_options from CliTypes
 */
class Dispatcher extends CliDispatcher implements DispatcherInterface
{
    protected string defaultAction = "main";
    protected string defaultHandler = "main";
    protected string handlerSuffix = "Task";
    /**
     * @phpstan-var cli_options
     */
    protected array options = [];

    /**
     * Calls the action method.
     *
     * The CLI options collected by the dispatcher are appended to the
     * positional `parameters` before the call, so a task action receives any
     * options as trailing arguments after its declared parameters.
     *
     * An option with an integer key goes after the parameters, by position.
     * An option with a name goes to the parameter with the same name. The
     * dispatcher removes each option that the action cannot accept by name.
     */
    public function callActionMethod(
        handler,
        string actionMethod,
        array params = []
    ) -> var {
        var accepted, isAccepted, localOptions, localParams, name, option,
            parameter, reflection;
        bool isVariadic = false;

        // This is to make sure that the parameters are zero-indexed and
        // their order isn't overriden by any options when we merge the array.
        let localOptions = [],
            localParams  = array_values(params);

        // Since PHP 8, call_user_func_array() sends a string key as a named
        // argument, and all positional arguments must come before the named
        // arguments. Thus, put the options with an integer key after the
        // parameters, and keep the options with a name for the end.
        for name, option in this->options {
            if typeof name === "string" {
                let localOptions[name] = option;
            } else {
                let localParams[] = option;
            }
        }

        // PHP stops with an error for a name that the action does not declare,
        // or for a name that a positional argument fills. Remove these
        // options. A variadic action accepts the unknown names, and an action
        // that __call() handles accepts all names.
        if !empty localOptions && method_exists(handler, actionMethod) {
            let accepted   = [],
                reflection = new ReflectionMethod(handler, actionMethod);

            for parameter in reflection->getParameters() {
                if parameter->isVariadic() {
                    let isVariadic = true;

                    continue;
                }

                let accepted[parameter->getName()] = parameter->getPosition() >= count(localParams);
            }

            for name in array_keys(localOptions) {
                if !fetch isAccepted, accepted[name] {
                    let isAccepted = isVariadic;
                }

                if !isAccepted {
                    unset localOptions[name];
                }
            }
        }

        let localParams = array_merge(localParams, localOptions);

        return call_user_func_array(
            [handler, actionMethod],
            localParams
        );
    }

    /**
     * Returns the active task in the dispatcher
     */
    public function getActiveTask() -> <TaskInterface>
    {
        return this->activeHandler;
    }

    /**
     * Returns the latest dispatched controller
     */
    public function getLastTask() -> <TaskInterface>
    {
        return this->lastHandler;
    }

    /**
     * Gets an option by its name or numeric index
     *
     * @param int|string   $option
     * @param array|string $filters
     * @param mixed        $defaultValue
     *
     * @phpstan-param array-key $option
     * @phpstan-param mixed     $filters
     * @phpstan-param mixed     $defaultValue
     */
    public function getOption(
        option,
        filters = null,
        defaultValue = null
    ) -> var {
        var options, filter, optionValue, container;

        let options = this->options;

        if !fetch optionValue, options[option] {
            return defaultValue;
        }

        if filters === null {
            return optionValue;
        }

        let container = this->container;

        if container === null {
            this->{"throwDispatchException"}(
                "A dependency injection container is required to access the 'filter' service",
                Exception::EXCEPTION_NO_DI
            );
        }

        let filter = <FilterInterface> container->getShared("filter");

        return filter->sanitize(optionValue, filters);
    }

    /**
     * Get dispatched options
     *
     * @phpstan-return cli_options
     */
    public function getOptions() -> array
    {
        return this->options;
    }

    /**
     * Gets last dispatched task name
     */
    public function getTaskName() -> string
    {
        return this->handlerName;
    }

    /**
     * Gets the default task suffix
     */
    public function getTaskSuffix() -> string
    {
        return this->handlerSuffix;
    }

    /**
     * Check if an option exists
     *
     * @phpstan-param array-key $option
     */
    public function hasOption(var option) -> bool
    {
        return isset this->options[option];
    }

    /**
     * Sets the default task name
     */
    public function setDefaultTask(string taskName) -> void
    {
        let this->defaultHandler = taskName;
    }

    /**
     * Set the options to be dispatched
     *
     * @phpstan-param cli_options $options
     */
    public function setOptions(array options) -> void
    {
        let this->options = options;
    }

    /**
     * Sets the task name to be dispatched
     */
    public function setTaskName(string taskName) -> void
    {
        let this->handlerName = taskName;
    }

    /**
     * Sets the default task suffix
     */
    public function setTaskSuffix(string taskSuffix) -> void
    {
        let this->handlerSuffix = taskSuffix;
    }

    /**
     * Handles a user exception
     */
    protected function handleException(<\Exception> exception)
    {
        var eventsManager;

        let eventsManager = <ManagerInterface> this->eventsManager;

        if eventsManager !== null {
            if eventsManager->fire("dispatch:beforeException", this, exception) === false {
                return false;
            }
        }
    }

    /**
     * Throws an internal exception
     */
    protected function throwDispatchException(string message, int exceptionCode = 0)
    {
        var exception;

        let exception = new Exception(message, exceptionCode);

        if this->handleException(exception) === false {
            return false;
        }

        throw exception;
    }
}
