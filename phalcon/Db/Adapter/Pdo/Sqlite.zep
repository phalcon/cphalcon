
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Db\Adapter\Pdo;

use Phalcon\Contracts\Db\DbTypes;
use Phalcon\Db\Adapter\Pdo\AbstractPdo as PdoAdapter;
use Phalcon\Db\Column;
use Phalcon\Db\ColumnInterface;
use Phalcon\Db\Enum;
use Phalcon\Db\Exception;
use Phalcon\Db\Exceptions\MissingSqliteDatabase;
use Phalcon\Db\Index;
use Phalcon\Db\IndexInterface;
use Phalcon\Db\RawValue;
use Phalcon\Db\Reference;
use Phalcon\Db\ReferenceInterface;

/**
 * Specific functions for the SQLite database system
 *
 * ```php
 * use Phalcon\Db\Adapter\Pdo\Sqlite;
 *
 * $connection = new Sqlite(
 *     [
 *         "dbname" => "/tmp/test.sqlite",
 *     ]
 * );
 * ```
 *
 * @phpstan-import-type db_dsn_defaults from DbTypes
 */
class Sqlite extends PdoAdapter
{
    protected string dialectType = "sqlite";
    protected string type = "sqlite";

    /**
     * Constructor for Phalcon\Db\Adapter\Pdo\Sqlite
     */
    public function __construct(array descriptor)
    {
        if isset descriptor["charset"] {
            trigger_error(
                "SQLite does not allow the charset to be changed in the DSN."
            );
        }

        parent::__construct(descriptor);
    }

    /**
     * This method is automatically called in Phalcon\Db\Adapter\Pdo
     * constructor. Call it when you need to restore a database connection.
     */
    public function connect(array descriptor = []) -> void
    {
        var dbname;

        if empty descriptor {
            let descriptor = this->descriptor;
        }

        if fetch dbname, descriptor["dbname"] {
            let descriptor["dsn"] = dbname;

            unset descriptor["dbname"];
        } elseif unlikely !isset descriptor["dsn"] {
            throw new MissingSqliteDatabase();
        }

        parent::connect(descriptor);
    }

    /**
     * Returns an array of Phalcon\Db\Column objects describing a table
     *
     * ```php
     * print_r(
     *     $connection->describeColumns("posts")
     * );
     * ```
     */
    public function describeColumns(string table,  string schema = null) -> <ColumnInterface[]>
    {
        var columns, columnType, fields, field, definition, oldColumn,
            sizePattern, matches, matchOne, matchTwo, columnName, hiddenFlag;
        bool compositeKey;

        let oldColumn = null,
            sizePattern = "#\\(([0-9]+)(?:,\\s*([0-9]+))*\\)#";

        let columns = [];

        /**
         * We're using FETCH_NUM to fetch the columns
         */
        let fields = this->fetchAll(
            this->dialect->describeColumns(table, schema),
            Enum::FETCH_NUM
        );

        /**
         * field[5] is the position of the column in the primary key (1, 2,
         * ...). A position above 1 means a composite primary key. SQLite
         * does not generate the columns of a composite primary key.
         */
        let compositeKey = false;

        for field in fields {
            if field[5] > 1 {
                let compositeKey = true;

                break;
            }
        }

        for field in fields {
            /**
             * By default the bind types is two
             */
            let definition = [
                "bindType": Column::BIND_PARAM_STR
            ];

            /**
             * By checking every column type we convert it to a
             * Phalcon\Db\Column
             */
            let columnType = field[2];
            let columnType = strtolower(columnType);

            /**
             * The order of these IF statements matters. Since we are using
             * memstr to figure out whether a particular string exists in the
             * columnType we will end up with false positives if the order
             * changes.
             *
             * For instance if we have a `varchar` column and we check for
             * `char` first, then that will match. Therefore we have firs the IF
             * statements that are "unique" and further down the ones that can
             * appear a substrings of the columnType above them.
             *
             * BIGINT/INT
             */
            if memstr(columnType, "bigint") {
                /**
                 * Bigint are int
                 */
                let definition["type"] = Column::TYPE_BIGINTEGER,
                    definition["isNumeric"] = true,
                    definition["bindType"] = Column::BIND_PARAM_STR;
            } elseif memstr(columnType, "tinyint(1)") {
                /**
                 * Tinyint(1) is boolean
                 */
                let definition["type"] = Column::TYPE_BOOLEAN,
                    definition["bindType"] = Column::BIND_PARAM_BOOL,
                    columnType = "boolean"; // Change column type to skip size check
            } elseif memstr(columnType, "int") {
                /**
                 * Smallint/Integers/Int are int
                 */
                let definition["type"] = Column::TYPE_INTEGER,
                    definition["isNumeric"] = true,
                    definition["bindType"] = Column::BIND_PARAM_INT;

                if !compositeKey && field[5] {
                    let definition["autoIncrement"] = true;
                }

            /**
             * ENUM
             */
            } elseif memstr(columnType, "enum") {
                /**
                 * Enum are treated as char
                 */
                let definition["type"] = Column::TYPE_CHAR;

            /**
             * DATE/DATETIME
             */
            } elseif memstr(columnType, "datetime") {
                /**
                 * Special type for datetime
                 */
                let definition["type"] = Column::TYPE_DATETIME;
            } elseif memstr(columnType, "date") {
                /**
                 * Date/Datetime are varchars
                 */
                let definition["type"] = Column::TYPE_DATE;

            /**
             * FLOAT/DECIMAL/DOUBLE
             */
            } elseif memstr(columnType, "decimal") {
                /**
                 * Decimals are floats
                 */
                let definition["type"] = Column::TYPE_DECIMAL,
                    definition["isNumeric"] = true,
                    definition["bindType"] = Column::BIND_PARAM_DECIMAL;
            } elseif memstr(columnType, "float") {
                /**
                 * Float/Smallfloats/Decimals are float
                 */
                let definition["type"] = Column::TYPE_FLOAT,
                    definition["isNumeric"] = true,
                    definition["bindType"] = Column::BIND_PARAM_DECIMAL;
            } elseif memstr(columnType, "real") {
                /**
                 * Real are float
                 */
                let definition["type"] = Column::TYPE_FLOAT,
                    definition["isNumeric"] = true,
                    definition["bindType"] = Column::BIND_PARAM_DECIMAL;

            /**
             * TIMESTAMP
             */
            } elseif memstr(columnType, "timestamp") {
                /**
                 * Timestamp as date
                 */
                let definition["type"] = Column::TYPE_TIMESTAMP;

            /**
             * TEXT/VARCHAR/CHAR
             */
            } elseif memstr(columnType, "varchar") {
                /**
                 * Varchar are varchars
                 */
                let definition["type"] = Column::TYPE_VARCHAR;
            } elseif memstr(columnType, "char") {
                /**
                 * Chars are chars
                 */
                let definition["type"] = Column::TYPE_CHAR;
            } elseif memstr(columnType, "text") {
                /**
                 * Text are varchars
                 */
                let definition["type"] = Column::TYPE_TEXT;

            /**
             * TINYBLOB/MEDIUMBLOB/LONGBLOB/BLOB
             *
             * The `blob` check must be last because the other names contain it.
             */
            } elseif memstr(columnType, "tinyblob") {
                let definition["type"] = Column::TYPE_TINYBLOB;
            } elseif memstr(columnType, "mediumblob") {
                let definition["type"] = Column::TYPE_MEDIUMBLOB;
            } elseif memstr(columnType, "longblob") {
                let definition["type"] = Column::TYPE_LONGBLOB;
            } elseif memstr(columnType, "blob") {
                let definition["type"] = Column::TYPE_BLOB;

            } else {
                /**
                 * By default is string
                 */
                let definition["type"] = Column::TYPE_VARCHAR;
            }

            /**
             * If the column type has a parentheses we try to get the column
             * size from it
             */
            if memstr(columnType, "(") {
                let matches = null;

                if preg_match(sizePattern, columnType, matches) {
                    if fetch matchOne, matches[1] {
                        let definition["size"] = (int) matchOne;
                    }
                    if fetch matchTwo, matches[2] {
                        let definition["scale"] = (int) matchTwo;
                    }
                }
            }

            /**
             * Check if the column is unsigned, only MySQL support this
             */
            if memstr(columnType, "unsigned") {
                let definition["unsigned"] = true;
            }

            /**
             * Positions
             */
            if oldColumn === null {
                let definition["first"] = true;
            } else {
                let definition["after"] = oldColumn;
            }

            /**
             * Check if the field is primary key
             */
            if field[5] {
                let definition["primary"] = true;
            }

            /**
             * Check if the column allows null values
             */
            if field[3] == 0 {
                let definition["notNull"] = false;
            }

            /**
             * Detect a generated/computed column from the `table_xinfo`
             * `hidden` flag (field index 6). 2 = VIRTUAL, 3 = STORED.
             * SQLite does not expose the expression through any pragma, so
             * `getGenerationExpression()` round-trips as an empty string
             * (documented limitation - cphalcon issue [#14719] umbrella).
             */
            let hiddenFlag = 0;
            if isset field[6] {
                let hiddenFlag = (int) field[6];
            }

            if hiddenFlag === 2 || hiddenFlag === 3 {
                let definition["generated"] = "";
                let definition["generationStored"] = (hiddenFlag === 3);
            } else {
                /**
                 * Check if the column is default values
                 * When field is empty default value is null. Do not use
                 * empty(): it is true for the default "0".
                 */
                if field[4] !== null && field[4] !== "" && strcasecmp(field[4], "null") !== 0 {
                    let definition["default"] = preg_replace(
                        "/(?:^')|(?:'$)/",
                        "",
                        field[4]
                    );
                }
            }

            /**
             * Every route is stored as a Phalcon\Db\Column
             */
            let columnName = field[1],
                columns[] = new Column(columnName, definition),
                oldColumn = columnName;
        }

        return columns;
    }

    /**
     * Lists table indexes
     *
     * ```php
     * print_r(
     *     $connection->describeIndexes("co_orders_x_products")
     * );
     * ```
     */
    public function describeIndexes(string table,  string schema = null) -> <IndexInterface[]>
    {
        var indexes, index, keyName, indexObjects, name, columns,
            describeIndexes, describeIndex, indexSql;

        let indexes = [];

        for index in this->fetchAll(this->dialect->describeIndexes(table, schema), Enum::FETCH_ASSOC) {
            let keyName = index["name"];

            if !isset indexes[keyName] {
                let indexes[keyName] = [];
            }

            if !isset indexes[keyName]["columns"] {
                let columns = [];
            } else {
                let columns = indexes[keyName]["columns"];
            }

            let describeIndexes = this->fetchAll(
                this->dialect->describeIndex(keyName),
                Enum::FETCH_ASSOC
            );

            for describeIndex in describeIndexes {
                let columns[] = describeIndex["name"];
            }

            let indexes[keyName]["columns"] = columns;

            let indexSql = this->fetchColumn(
                this->dialect->listIndexesSql(table, schema, keyName)
            );

            if index["unique"] {
                if preg_match("# UNIQUE #i", indexSql) {
                    let indexes[keyName]["type"] = "UNIQUE";
                } else {
                    let indexes[keyName]["type"] = "PRIMARY";
                }
            } else {
                let indexes[keyName]["type"] = "";
            }
        }

        let indexObjects = [];

        for name, index in indexes {
            let indexObjects[name] = new Index(
                name,
                index["columns"],
                index["type"]
            );
        }

        return indexObjects;
    }

    /**
     * Lists table references
     */
    public function describeReferences(string table,  string schema = null) -> <ReferenceInterface[]>
    {
        var references, reference, arrayReference, constraintName,
            referenceObjects, name, referencedSchema, referencedTable, columns,
            referencedColumns, referencedColumn, primaryKeys, primaryKey, column;
        int position;

        let references = [],
            primaryKeys = [];

        /**
         * PRAGMA foreign_key_list gives one row for each column of a key. The
         * rows of one key have the same id (column 0), in the order of the
         * key columns (column 1).
         */
        for reference in this->fetchAll(this->dialect->describeReferences(table, schema), Enum::FETCH_NUM) {
            let constraintName = "foreign_key_" . reference[0];

            if !isset references[constraintName] {
                let referencedSchema = null;
                let referencedTable = reference[2];
                let columns = [];
                let referencedColumns = [];
            } else {
                let referencedSchema = references[constraintName]["referencedSchema"];
                let referencedTable = references[constraintName]["referencedTable"];
                let columns = references[constraintName]["columns"];
                let referencedColumns = references[constraintName]["referencedColumns"];
            }

            let referencedColumn = reference[4];

            /**
             * A key with no referenced columns references the primary key of
             * the referenced table, and its rows have null in column 4. The
             * primary key columns come in the order of pk (column 5 of
             * PRAGMA table_xinfo), and match the key columns by position.
             */
            if referencedColumn === null {
                if !fetch primaryKey, primaryKeys[referencedTable] {
                    let primaryKey = [];

                    for column in this->fetchAll(this->dialect->describeColumns(referencedTable), Enum::FETCH_NUM) {
                        let position = (int) column[5];

                        if position > 0 {
                            let primaryKey[position - 1] = column[1];
                        }
                    }

                    let primaryKeys[referencedTable] = primaryKey;
                }

                let position = (int) reference[1];

                if !fetch referencedColumn, primaryKey[position] {
                    let referencedColumn = null;
                }
            }

            let columns[] = reference[3],
                referencedColumns[] = referencedColumn;

            let references[constraintName] = [
                "referencedSchema"  : referencedSchema,
                "referencedTable"   : referencedTable,
                "columns"           : columns,
                "referencedColumns" : referencedColumns
            ];
        }

        let referenceObjects = [];

        for name, arrayReference in references {
            let referenceObjects[name] = new Reference(
                name,
                [
                    "referencedSchema"  : arrayReference["referencedSchema"],
                    "referencedTable"   : arrayReference["referencedTable"],
                    "columns"           : arrayReference["columns"],
                    "referencedColumns" : arrayReference["referencedColumns"]
                ]
            );
        }

        return referenceObjects;
    }

    /**
     * Returns the default value to make the RBDM use the default value declared
     * in the table definition
     *
     *```php
     * // Inserting a new invoice with a valid default value for the column 'inv_total'
     * $success = $connection->insert(
     *     "co_invoices",
     *     [
     *         "Test Invoice",
     *         $connection->getDefaultValue(),
     *     ],
     *     [
     *         "inv_title",
     *         "inv_total",
     *     ]
     * );
     *```
     */
    public function getDefaultValue() -> <RawValue>
    {
        return new RawValue("NULL");
    }

    /**
     * Check whether the database system requires an explicit value for identity
     * columns
     */
    public function useExplicitIdValue() -> bool
    {
        return true;
    }

    /**
     * SQLite does not support the DEFAULT keyword
     *
     * @deprecated Will re removed in the next version
     */
    public function supportsDefaultValue() -> bool {
        return false;
    }

    /**
     * Returns PDO adapter DSN defaults as a key-value map.
     *
     * @phpstan-return db_dsn_defaults
     */
    protected function getDsnDefaults() -> array
    {
        return [];
    }
}
