
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 *
 * Implementation of this file has been influenced by AtlasPHP
 *
 * @link    https://github.com/atlasphp/Atlas.Query
 * @license https://github.com/atlasphp/Atlas.Query/blob/1.x/LICENSE.md
 */

namespace Phalcon\DataMapper\Query;

use Phalcon\Contracts\DataMapper\DataMapperTypes;
use Phalcon\DataMapper\Pdo\Connection;
use Phalcon\DataMapper\Pdo\Exception\InnerSelectHasValues;

/**
 * Class AbstractQuery
 *
 * @phpstan-import-type datamapper_bind_store from DataMapperTypes
 * @phpstan-import-type datamapper_bind_values from DataMapperTypes
 * @phpstan-import-type datamapper_clauses from DataMapperTypes
 * @phpstan-import-type datamapper_query_store from DataMapperTypes
 */
abstract class AbstractQuery
{
    protected <Bind> bind;
    protected <Connection> connection;

    /**
     * @var array
     *
     * @phpstan-var datamapper_query_store
     * @psalm-suppress InvalidPropertyAssignmentValue
     */
    protected array store = [];

    /**
     * The columns that have a value from `column()`. A value of `bindValue()`
     * is not in this list.
     *
     * @var array
     */
    private array boundColumns = [];

    /**
     * AbstractQuery constructor.
     *
     * @param Connection $connection
     * @param Bind       $bind
     */
    public function __construct(<Connection> connection, <Bind> bind)
    {
        let this->bind           = bind,
            this->connection     = connection,
            this->store["UNION"] = [];

        this->reset();
    }

    /**
     * Binds a value inline
     *
     * @throws InnerSelectHasValues
     */
    public function bindInline(var value, int type = -1) -> string
    {
        if typeof value === "object" && value instanceof Select {
            if value->bind !== this->bind && !empty value->getBindValues() {
                throw new InnerSelectHasValues();
            }
        }

        return this->bind->bindInline(value, type);
    }

    /**
     * Binds a value - auto-detects the type if necessary
     *
     * @param string $key
     * @param mixed  $value
     * @param int    $type
     *
     * @return AbstractQuery
     */
    public function bindValue(
        string key,
        var value,
        int type = -1
    ) -> <AbstractQuery> {
        this->bind->setValue(key, value, type);

        let this->boundColumns = array_diff_key(this->boundColumns, [key : true]);

        return this;
    }

    /**
     * Binds an array of values
     *
     * @param array $values
     *
     * @return AbstractQuery
     *
     * @phpstan-param datamapper_bind_values $values
     */
    public function bindValues(array values) -> <AbstractQuery>
    {
        this->bind->setValues(values);

        let this->boundColumns = array_diff_key(this->boundColumns, values);

        return this;
    }

    /**
     * Returns all the bound values
     *
     * @phpstan-return datamapper_bind_store
     */
    public function getBindValues() -> array
    {
        return this->bind->toArray();
    }

    /**
     * Return the generated statement
     */
    abstract public function getStatement() -> string;

    /**
     * Performs a statement in the connection
     *
     * @return \PDOStatement
     */
    public function perform()
    {
        return this->connection->perform(
            this->getStatement(),
            this->getBindValues()
        );
    }

    /**
     * Quotes the identifier
     */
    public function quoteIdentifier(
        string name,
        int type = \PDO::PARAM_STR
    ) -> string {
        return this->connection->quote(name, type);
    }

    /**
     * Resets the internal array
     */
    public function reset() -> void
    {
        let this->store["COLUMNS"] = [],
            this->store["FLAGS"]   = [],
            this->store["FROM"]    = [],
            this->store["GROUP"]   = [],
            this->store["HAVING"]  = [],
            this->store["LIMIT"]   = 0,
            this->store["ORDER"]   = [],
            this->store["OFFSET"]  = 0,
            this->store["WHERE"]   = [];
    }

    /**
     * Resets the columns
     */
    public function resetColumns() -> void
    {
        let this->store["COLUMNS"] = [];
    }

    /**
     * Resets the flags
     */
    public function resetFlags() -> void
    {
        let this->store["FLAGS"] = [];
    }

    /**
     * Resets the from
     */
    public function resetFrom() -> void
    {
        let this->store["FROM"] = [];
    }

    /**
     * Resets the group by
     */
    public function resetGroupBy() -> void
    {
        let this->store["GROUP"] = [];
    }

    /**
     * Resets the having
     */
    public function resetHaving() -> void
    {
        let this->store["HAVING"] = [];
    }

    /**
     * Resets the limit and offset
     */
    public function resetLimit() -> void
    {
        let this->store["LIMIT"]  = 0,
            this->store["OFFSET"] = 0;
    }

    /**
     * Resets the order by
     */
    public function resetOrderBy() -> void
    {
        let this->store["ORDER"] = [];
    }

    /**
     * Resets the where
     */
    public function resetWhere() -> void
    {
        let this->store["WHERE"] = [];
    }

    /**
     * Sets a flag for the query such as "DISTINCT"
     */
    public function setFlag(string flag, bool enable = true) -> void
    {
        var flags;

        if enable {
            let this->store["FLAGS"][flag] = true;
        } else {
            let flags = this->store["FLAGS"];

            unset flags[flag];

            let this->store["FLAGS"] = flags;
        }
    }

    /**
     * Start a sub-select
     */
    public function subSelect() -> <Select>
    {
        return new Select(this->connection, this->bind);
    }

    /**
     * Binds the value of a column. Without a value, the one of the last row
     * does not stay.
     */
    protected function bindColumn(string column, var value, int type) -> void
    {
        var values;

        if null === value {
            let values = this->getBindValues();

            if !isset this->boundColumns[column] || !isset values[column] {
                return;
            }
        }

        this->bind->setValue(column, value, type);

        let this->boundColumns[column] = true;
    }

    /**
     * Builds the flags statement(s)
     *
     * @return string
     */
    protected function buildFlags()
    {
        if  empty this->store["FLAGS"] {
            return "";
        }

        return " " . implode(" ", array_keys(this->store["FLAGS"]));
    }

    /**
     * Builds the `RETURNING` clause
     */
    protected function buildReturning() -> string
    {
        if empty this->store["RETURNING"] {
            return "";
        }

        return " RETURNING" . this->indent(this->store["RETURNING"], ",");
    }

    /**
     * Indents a collection
     *
     * @phpstan-param datamapper_clauses $collection
     */
    protected function indent(array collection, string glue = "") -> string
    {
        if empty collection {
            return "";
        }

        return " " . implode(glue . " ", collection);
    }
}
