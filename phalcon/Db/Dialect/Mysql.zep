
/**
 * This file is part of the Phalcon Framework.
 *
 * (c) Phalcon Team <team@phalcon.io>
 *
 * For the full copyright and license information, please view the LICENSE
 * file that was distributed with this source code.
 */

namespace Phalcon\Db\Dialect;

use Phalcon\Contracts\Db\DbTypes;
use Phalcon\Db\CheckInterface;
use Phalcon\Db\Column;
use Phalcon\Db\ColumnInterface;
use Phalcon\Db\Dialect;
use Phalcon\Db\DialectInterface;
use Phalcon\Db\Exception;
use Phalcon\Db\Exceptions\MissingDefinitionKey;
use Phalcon\Db\Exceptions\MysqlOnConflictNotSupported;
use Phalcon\Db\Exceptions\UnrecognizedDataType;
use Phalcon\Db\IndexInterface;
use Phalcon\Db\RawValue;
use Phalcon\Db\ReferenceInterface;

/**
 * Generates database specific SQL for the MySQL RDBMS
 *
 * @phpstan-import-type db_table_options from DbTypes
 */
class Mysql extends Dialect
{
    /**
     * @var string
     */
    protected escapeChar = "`";

    /**
     * @var array
     *
     * @phpstan-var list<string>
     */
    protected supportedOperators = ["->", "->>"];

    /**
     * Generates SQL to add a column to a table
     */
    public function addColumn(string tableName,  string schemaName, <ColumnInterface> column) -> string
    {
        var afterPosition, defaultValue, upperDefaultValue;
        string sql;

        let sql = "ALTER TABLE " . this->prepareTable(tableName, schemaName)
                . " ADD `" . column->getName() . "` "
                . this->getColumnDefinition(column)
                . this->getGeneratedClause(column);

        if column->isNotNull() {
            let sql .= " NOT NULL";
        } else {
            // This is required for some types like TIMESTAMP
            // Query won't be executed if NULL wasn't specified
            // Even if DEFAULT NULL was specified
            let sql .= " NULL";
        }

        if column->isInvisible() {
            let sql .= " INVISIBLE";
        }

        if !column->isGenerated() {
            if column->hasDefault() {
                let defaultValue = column->getDefault();

                if typeof defaultValue == "object" && defaultValue instanceof RawValue {
                    let sql .= " DEFAULT " . defaultValue->getValue();
                } else {
                    let upperDefaultValue = strtoupper(defaultValue);

                    if memstr(upperDefaultValue, "CURRENT_TIMESTAMP") || memstr(upperDefaultValue, "NULL") || is_int(defaultValue) || is_float(defaultValue) {
                        let sql .= " DEFAULT " . defaultValue;
                    } else {
                        let sql .= " DEFAULT '" . this->escapeStringLiteral(defaultValue) . "'";
                    }
                }
            }

            if column->isAutoIncrement() {
                let sql .= " AUTO_INCREMENT";
            }
        }

        if column->isFirst() {
            let sql .= " FIRST";
        } else {
            let afterPosition = column->getAfterPosition();

            if afterPosition {
                let sql .=  " AFTER `" . afterPosition . "`";
            }
        }

        return sql;
    }

    /**
     * Generates SQL to add a CHECK constraint to an existing table.
     * Enforced by MySQL 8.0.16+.
     */
    public function addCheck(string tableName,  string schemaName, <CheckInterface> check) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName)
            . " ADD " . this->getCheckClause(check, "`");
    }

    /**
     * Generates SQL to add an index to a table
     */
    public function addForeignKey(string tableName,  string schemaName, <ReferenceInterface> reference) -> string
    {
        var onDelete, onUpdate;
        string sql;

        let sql = "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " ADD";
        if reference->getName() {
            let sql .= " CONSTRAINT `" . reference->getName() . "`";
        }

        let sql .= " FOREIGN KEY (" . this->getColumnList(reference->getColumns()) . ") REFERENCES " . this->prepareTable(reference->getReferencedTable(), reference->getReferencedSchema()) . "(" . this->getColumnList(reference->getReferencedColumns()) . ")";

        let onDelete = reference->getOnDelete();
        if !empty onDelete {
            let sql .= " ON DELETE " . onDelete;
        }

        let onUpdate = reference->getOnUpdate();
        if !empty onUpdate {
            let sql .= " ON UPDATE " . onUpdate;
        }

        return sql;
    }

    /**
     * Generates SQL to add an index to a table
     */
    public function addIndex(string tableName,  string schemaName, <IndexInterface> index) -> string
    {
        var indexType;
        string sql;

        let sql = "ALTER TABLE " . this->prepareTable(tableName, schemaName);

        let indexType = index->getType();

        if !empty indexType {
            let sql .= " ADD " . indexType . " INDEX ";
        } else {
            let sql .= " ADD INDEX ";
        }

        let sql .= "`" . index->getName() . "` ("
            . this->getIndexColumnList(index) . ")";

        if index->isInvisible() {
            let sql .= " INVISIBLE";
        }

        return sql;
    }

    /**
     * Generates SQL to add the primary key to a table
     */
    public function addPrimaryKey(string tableName,  string schemaName, <IndexInterface> index) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " ADD PRIMARY KEY (" . this->getColumnList(index->getColumns()) . ")";
    }

    /**
     * Generates SQL to create a table
     */
    public function createTable(string tableName,  string schemaName,  array definition) -> string
    {
        var temporary, options, table, columns, column, indexes, index,
            reference, references, indexName, columnLine, indexType, onDelete,
            onUpdate, defaultValue, upperDefaultValue, checks, check;
        array createLines;
        string indexSql, referenceSql, sql;

        if unlikely !fetch columns, definition["columns"] {
            throw new MissingDefinitionKey("columns");
        }

        let table = this->prepareTable(tableName, schemaName);

        let temporary = false;
        if fetch options, definition["options"] {
            fetch temporary, options["temporary"];
        }

        /**
         * Create a temporary or normal table
         */
        if temporary {
            let sql = "CREATE TEMPORARY TABLE " . table . " (\n\t";
        } else {
            let sql = "CREATE TABLE " . table . " (\n\t";
        }

        let createLines = [];

        for column in columns {
            let columnLine = "`" . column->getName() . "` "
                . this->getColumnDefinition(column)
                . this->getGeneratedClause(column);

            /**
             * Add a NOT NULL clause
             */
            if column->isNotNull() {
                let columnLine .= " NOT NULL";
            } else {
                // This is required for some types like TIMESTAMP
                // Query won't be executed if NULL wasn't specified
                // Even if DEFAULT NULL was specified
                let columnLine .= " NULL";
            }

            if column->isInvisible() {
                let columnLine .= " INVISIBLE";
            }

            if !column->isGenerated() {
                /**
                 * Add a Default clause
                 */
                if column->hasDefault() {
                    let defaultValue = column->getDefault();

                    if typeof defaultValue == "object" && defaultValue instanceof RawValue {
                        let columnLine .= " DEFAULT " . defaultValue->getValue();
                    } else {
                        let upperDefaultValue = strtoupper(defaultValue);

                        if memstr(upperDefaultValue, "CURRENT_TIMESTAMP") || memstr(upperDefaultValue, "NULL") || is_int(defaultValue) || is_float(defaultValue) {
                            let columnLine .= " DEFAULT " . defaultValue;
                        } else {
                            let columnLine .= " DEFAULT '" . this->escapeStringLiteral(defaultValue) . "'";
                        }
                    }
                }

                /**
                 * Add an AUTO_INCREMENT clause
                 */
                if column->isAutoIncrement() {
                    let columnLine .= " AUTO_INCREMENT";
                }
            }

            /**
             * Mark the column as primary key
             */
            if column->isPrimary() {
                let columnLine .= " PRIMARY KEY";
            }

            /**
             * Add a COMMENT clause
             */
             if column->getComment() {
                let columnLine .= " COMMENT '" . this->escapeStringLiteral(column->getComment()) . "'";
            }

            let createLines[] = columnLine;
        }

        /**
         * Create related indexes
         */
        if fetch indexes, definition["indexes"] {
            for index in indexes {
                let indexName = index->getName();
                let indexType = index->getType();

                /**
                 * If the index name is primary we add a primary key
                 */
                if indexName == "PRIMARY" {
                    let indexSql = "PRIMARY KEY (" . this->getIndexColumnList(index) . ")";
                } else {
                    if !empty indexType {
                        let indexSql = indexType . " KEY `" . indexName . "` (" . this->getIndexColumnList(index) . ")";
                    } else {
                        let indexSql = "KEY `" . indexName . "` (" . this->getIndexColumnList(index) . ")";
                    }

                    if index->isInvisible() {
                        let indexSql .= " INVISIBLE";
                    }
                }

                let createLines[] = indexSql;
            }
        }

        /**
         * Create related references
         */
        if fetch references, definition["references"] {
            for reference in references {
                let referenceSql = "CONSTRAINT `" . reference->getName() . "` FOREIGN KEY (" . this->getColumnList(reference->getColumns()) . ")"
                    . " REFERENCES " . this->prepareTable(reference->getReferencedTable(), reference->getReferencedSchema()) . " (" . this->getColumnList(reference->getReferencedColumns()) . ")";

                let onDelete = reference->getOnDelete();
                if !empty onDelete {
                    let referenceSql .= " ON DELETE " . onDelete;
                }

                let onUpdate = reference->getOnUpdate();
                if !empty onUpdate {
                    let referenceSql .= " ON UPDATE " . onUpdate;
                }

                let createLines[] = referenceSql;
            }
        }

        /**
         * Create CHECK constraints
         */
        if fetch checks, definition["checks"] {
            for check in checks {
                let createLines[] = this->getCheckClause(check, "`");
            }
        }

        let sql .= join(",\n\t", createLines) . "\n)";

        if isset definition["options"] {
            let sql .= " " . this->getTableOptions(definition);
        }

        return sql;
    }

    /**
     * Generates SQL to create a view
     */
    public function createView(string viewName,  array definition, string schemaName = null) -> string
    {
        var viewSql;

        if unlikely !fetch viewSql, definition["sql"] {
            throw new MissingDefinitionKey("sql");
        }

        return "CREATE VIEW " . this->prepareTable(viewName, schemaName) . " AS " . viewSql;
    }

    /**
     * Generates SQL describing a table
     *
     * ```php
     * print_r(
     *     $dialect->describeColumns("posts")
     * );
     * ```
     */
    public function describeColumns(string table, string schema = null) -> string
    {
        string sql, schemaClause;

        if schema {
            let schemaClause = "'" . this->escapeStringLiteral(schema) . "'";
        } else {
            let schemaClause = "DATABASE()";
        }

        /**
         * The result-set shape mirrors `SHOW FULL COLUMNS FROM ...` so the
         * adapter loop continues to read by ordinal index:
         *
         *   0:Field, 1:Type, 2:Collation, 3:Null, 4:Key, 5:Default, 6:Extra,
         *   7:Privileges, 8:Comment
         *
         * Position 9 - GenerationExpression - is appended for the generated
         * column round-trip (cphalcon issue [#14719] umbrella).
         */
        let sql = "SELECT COLUMN_NAME AS `Field`, COLUMN_TYPE AS `Type`, "
                . "COLLATION_NAME AS `Collation`, IS_NULLABLE AS `Null`, "
                . "COLUMN_KEY AS `Key`, COLUMN_DEFAULT AS `Default`, "
                . "EXTRA AS `Extra`, PRIVILEGES AS `Privileges`, "
                . "COLUMN_COMMENT AS `Comment`, "
                . "GENERATION_EXPRESSION AS `GenerationExpression` "
                . "FROM `INFORMATION_SCHEMA`.`COLUMNS` "
                . "WHERE `TABLE_SCHEMA` = " . schemaClause . " "
                . "AND `TABLE_NAME` = '" . this->escapeStringLiteral(table) . "' "
                . "ORDER BY `ORDINAL_POSITION`";

        return sql;
    }

    /**
     * Generates SQL to query indexes on a table
     */
    public function describeIndexes(string table, string schema = null) -> string
    {
        return "SHOW INDEXES FROM " . this->prepareTable(table, schema);
    }

    /**
     * Generates SQL to query foreign keys on a table
     */
    public function describeReferences(string table, string schema = null) -> string
    {
        string sql;

        let sql = "SELECT DISTINCT KCU.TABLE_NAME, KCU.COLUMN_NAME, KCU.CONSTRAINT_NAME, KCU.REFERENCED_TABLE_SCHEMA, KCU.REFERENCED_TABLE_NAME, KCU.REFERENCED_COLUMN_NAME, RC.UPDATE_RULE, RC.DELETE_RULE FROM INFORMATION_SCHEMA.KEY_COLUMN_USAGE AS KCU LEFT JOIN INFORMATION_SCHEMA.REFERENTIAL_CONSTRAINTS AS RC ON RC.CONSTRAINT_NAME = KCU.CONSTRAINT_NAME AND RC.CONSTRAINT_SCHEMA = KCU.CONSTRAINT_SCHEMA WHERE KCU.REFERENCED_TABLE_NAME IS NOT NULL AND ";

        if schema {
            let sql .= "KCU.CONSTRAINT_SCHEMA = '" . this->escapeStringLiteral(schema) . "' AND KCU.TABLE_NAME = '" . this->escapeStringLiteral(table) . "'";
        } else {
            let sql .= "KCU.CONSTRAINT_SCHEMA = DATABASE() AND KCU.TABLE_NAME = '" . this->escapeStringLiteral(table) . "'";
        }

        return sql;
    }

    /**
     * Generates SQL to delete a column from a table
     */
    public function dropColumn(string tableName,  string schemaName,  string columnName) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " DROP COLUMN `" . columnName . "`";
    }

    /**
     * Generates SQL to delete a CHECK constraint from a table
     */
    public function dropCheck(string tableName,  string schemaName,  string checkName) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName)
            . " DROP CHECK `" . checkName . "`";
    }

    /**
     * Generates SQL to delete a foreign key from a table
     */
    public function dropForeignKey(string tableName,  string schemaName,  string referenceName) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " DROP FOREIGN KEY `" . referenceName . "`";
    }

    /**
     * Generates SQL to delete an index from a table
     */
    public function dropIndex(string tableName,  string schemaName,  string indexName) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " DROP INDEX `" . indexName . "`";
    }

    /**
     * Generates SQL to delete primary key from a table
     */
    public function dropPrimaryKey(string tableName,  string schemaName) -> string
    {
        return "ALTER TABLE " . this->prepareTable(tableName, schemaName) . " DROP PRIMARY KEY";
    }

    /**
     * Generates SQL to drop a table
     */
    public function dropTable(string tableName, string schemaName = null,  bool ifExists = true) -> string
    {
        var table;

        let table = this->prepareTable(tableName, schemaName);

        if ifExists {
            return "DROP TABLE IF EXISTS " . table;
        }

        return "DROP TABLE " . table;
    }

    /**
     * Generates SQL to drop a view
     */
    public function dropView(string viewName, string schemaName = null,  bool ifExists = true) -> string
    {
        var view;

        let view = this->prepareTable(viewName, schemaName);

        if ifExists {
            return "DROP VIEW IF EXISTS " . view;
        }

        return "DROP VIEW " . view;
    }

    /**
     * Gets the column name in MySQL
     */
    public function getColumnDefinition(<ColumnInterface> column) -> string
    {
        var columnType, columnSql, typeValues;

        let columnSql  = this->checkColumnTypeSql(column);
        let columnType = this->checkColumnType(column);

        switch columnType {

            case Column::TYPE_BIGINTEGER:
                if empty columnSql {
                    let columnSql .= "BIGINT";
                }

                let columnSql .= this->getColumnSize(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_BIT:
                if empty columnSql {
                    let columnSql .= "BIT";
                }

                let columnSql .= this->getColumnSize(column);

                break;

            case Column::TYPE_BLOB:
                if empty columnSql {
                    let columnSql .= "BLOB";
                }

                break;

            case Column::TYPE_BOOLEAN:
                if empty columnSql {
                    let columnSql .= "TINYINT(1)";
                }

                break;

            case Column::TYPE_CHAR:
                if empty columnSql {
                    let columnSql .= "CHAR";
                }

                let columnSql .= this->getColumnSize(column);

                break;

            case Column::TYPE_DATE:
                if empty columnSql {
                    let columnSql .= "DATE";
                }

                break;

            case Column::TYPE_DATETIME:
                if empty columnSql {
                    let columnSql .= "DATETIME";
                }

                if column->getSize() > 0 {
                    let columnSql .= this->getColumnSize(column);
                }

                break;

            case Column::TYPE_DECIMAL:
                if empty columnSql {
                    let columnSql .= "DECIMAL";
                }

                let columnSql .= this->getColumnSizeAndScale(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_DOUBLE:
                if empty columnSql {
                    let columnSql .= "DOUBLE";
                }

                let columnSql .= this->checkColumnSizeAndScale(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_ENUM:
                if empty columnSql {
                    let columnSql .= "ENUM";
                }

                let columnSql .= this->getColumnSize(column);

                break;

            case Column::TYPE_FLOAT:
                if empty columnSql {
                    let columnSql .= "FLOAT";
                }

                let columnSql .= this->checkColumnSizeAndScale(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_INTEGER:
                if empty columnSql {
                    let columnSql .= "INT";
                }

                let columnSql .= this->getColumnSize(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_JSON:
                if empty columnSql {
                    let columnSql .= "JSON";
                }

                break;

            case Column::TYPE_LONGBLOB:
                if empty columnSql {
                    let columnSql .= "LONGBLOB";
                }

                break;

            case Column::TYPE_LONGTEXT:
                if empty columnSql {
                    let columnSql .= "LONGTEXT";
                }

                break;

            case Column::TYPE_MEDIUMBLOB:
                if empty columnSql {
                    let columnSql .= "MEDIUMBLOB";
                }

                break;

            case Column::TYPE_MEDIUMINTEGER:
                if empty columnSql {
                    let columnSql .= "MEDIUMINT";
                }

                let columnSql .= this->getColumnSize(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_MEDIUMTEXT:
                if empty columnSql {
                    let columnSql .= "MEDIUMTEXT";
                }

                break;

            case Column::TYPE_SMALLINTEGER:
                if empty columnSql {
                    let columnSql .= "SMALLINT";
                }

                let columnSql .= this->getColumnSize(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_TEXT:
                if empty columnSql {
                    let columnSql .= "TEXT";
                }

                break;

            case Column::TYPE_TIME:
                if empty columnSql {
                    let columnSql .= "TIME";
                }

                if column->getSize() > 0 {
                    let columnSql .= this->getColumnSize(column);
                }

                break;

            case Column::TYPE_TIMESTAMP:
                if empty columnSql {
                    let columnSql .= "TIMESTAMP";
                }

                if column->getSize() > 0 {
                    let columnSql .= this->getColumnSize(column);
                }

                break;

            case Column::TYPE_TINYBLOB:
                if empty columnSql {
                    let columnSql .= "TINYBLOB";
                }

                break;

            case Column::TYPE_TINYINTEGER:
                if empty columnSql {
                    let columnSql .= "TINYINT";
                }

                let columnSql .= this->getColumnSize(column) . this->checkColumnUnsigned(column);

                break;

            case Column::TYPE_TINYTEXT:
                if empty columnSql {
                    let columnSql .= "TINYTEXT";
                }

                break;

            case Column::TYPE_VARCHAR:
                if empty columnSql {
                    let columnSql .= "VARCHAR";
                }

                let columnSql .= this->getColumnSize(column);

                break;

            case Column::TYPE_GEOMETRY:
                if empty columnSql {
                    let columnSql .= "GEOMETRY";
                }

                break;

            case Column::TYPE_POINT:
                if empty columnSql {
                    let columnSql .= "POINT";
                }

                break;

            case Column::TYPE_LINESTRING:
                if empty columnSql {
                    let columnSql .= "LINESTRING";
                }

                break;

            case Column::TYPE_POLYGON:
                if empty columnSql {
                    let columnSql .= "POLYGON";
                }

                break;

            case Column::TYPE_MULTIPOINT:
                if empty columnSql {
                    let columnSql .= "MULTIPOINT";
                }

                break;

            case Column::TYPE_MULTILINESTRING:
                if empty columnSql {
                    let columnSql .= "MULTILINESTRING";
                }

                break;

            case Column::TYPE_MULTIPOLYGON:
                if empty columnSql {
                    let columnSql .= "MULTIPOLYGON";
                }

                break;

            case Column::TYPE_GEOMETRYCOLLECTION:
                if empty columnSql {
                    let columnSql .= "GEOMETRYCOLLECTION";
                }

                break;

            default:
                if unlikely empty columnSql {
                    throw new UnrecognizedDataType("MySQL", column->getName());
                }

                let typeValues = column->getTypeValues();
                if !empty typeValues {
                    if typeof typeValues == "array" {
                        var value, valueSql;

                        let valueSql = "";

                        for value in typeValues {
                            let valueSql .= "'" . this->escapeStringLiteral(value) . "', ";
                        }

                        let columnSql .= "(" . substr(valueSql, 0, -2) . ")";
                    } else {
                        let columnSql .= "('" . this->escapeStringLiteral(typeValues) . "')";
                    }
                }
        }

        return columnSql;
    }

    /**
     * Generates SQL to check DB parameter FOREIGN_KEY_CHECKS.
     */
    public function getForeignKeyChecks() -> string
    {
        return "SELECT @@foreign_key_checks";
    }

    /**
     * List all tables in database
     *
     * ```php
     * print_r(
     *     $dialect->listTables("blog")
     * );
     * ```
     */
    public function listTables(string schemaName = null) -> string
    {
        /**
         * MariaDB lists sequences in SHOW TABLES. Remove them.
         */
        if schemaName {
            return "SHOW FULL TABLES FROM " . this->escape(schemaName) . " WHERE Table_type <> 'SEQUENCE'";
        }

        return "SHOW FULL TABLES WHERE Table_type <> 'SEQUENCE'";
    }

    /**
     * Generates the SQL to list all views of a schema or user
     */
    public function listViews(string schemaName = null) -> string
    {
        if schemaName {
            return "SELECT `TABLE_NAME` AS view_name FROM `INFORMATION_SCHEMA`.`VIEWS` WHERE `TABLE_SCHEMA` = '" . this->escapeStringLiteral(schemaName) . "' ORDER BY view_name";
        }

        return "SELECT `TABLE_NAME` AS view_name FROM `INFORMATION_SCHEMA`.`VIEWS` WHERE `TABLE_SCHEMA` = DATABASE() ORDER BY view_name";
    }

    /**
     * Generates SQL to modify a column in a table
     */
    public function modifyColumn(string tableName,  string schemaName, <ColumnInterface> column, <ColumnInterface> currentColumn = null) -> string
    {
        var afterPosition, defaultValue, upperDefaultValue, columnDefinition;
        string sql;

        let columnDefinition = this->getColumnDefinition(column)
            . this->getGeneratedClause(column),
            sql = "ALTER TABLE " . this->prepareTable(tableName, schemaName);

        if typeof currentColumn != "object" {
            let currentColumn = column;
        }

        if column->getName() !== currentColumn->getName() {
            let sql .= " CHANGE COLUMN `" . currentColumn->getName() . "` `" . column->getName() . "` " . columnDefinition;
        } else {
            let sql .= " MODIFY `" . column->getName() . "` " . columnDefinition;
        }

        if column->isNotNull() {
            let sql .= " NOT NULL";
        } else {
            // This is required for some types like TIMESTAMP
            // Query won't be executed if NULL wasn't specified
            // Even if DEFAULT NULL was specified
            let sql .= " NULL";
        }

        if column->isInvisible() {
            let sql .= " INVISIBLE";
        }

        if !column->isGenerated() {
            if column->hasDefault() {
                let defaultValue = column->getDefault();

                if typeof defaultValue == "object" && defaultValue instanceof RawValue {
                    let sql .= " DEFAULT " . defaultValue->getValue();
                } else {
                    let upperDefaultValue = strtoupper(defaultValue);

                    if memstr(upperDefaultValue, "CURRENT_TIMESTAMP") || memstr(upperDefaultValue, "NULL") || is_int(defaultValue) || is_float(defaultValue) {
                        let sql .= " DEFAULT " . defaultValue;
                    }  else {
                        let sql .= " DEFAULT '" . this->escapeStringLiteral(defaultValue) . "'";
                    }
                }
            }

            if column->isAutoIncrement() {
                let sql .= " AUTO_INCREMENT";
            }
        }

        /**
        * Add a COMMENT clause
        */
        if column->getComment() {
            let sql .= " COMMENT '" . this->escapeStringLiteral(column->getComment()) . "'";
        }

        if column->isFirst() {
            let sql .= " FIRST";
        } else {
            let afterPosition = column->getAfterPosition();

            if afterPosition {
                let sql .=  " AFTER `" . afterPosition . "`";
            }
        }

        return sql;
    }

    /**
     * MySQL does not support the SQL-standard `ON CONFLICT DO UPDATE`
     * upsert syntax - it has its own `INSERT ... ON DUPLICATE KEY UPDATE`
     * which requires PHQL grammar work (deferred). The base helper is
     * overridden here to throw, preventing accidental emission of invalid
     * SQL on MySQL connections.
     */
    public function onConflictUpdate(string sqlQuery,  array conflictColumns,  array updateColumns) -> string
    {
        throw new MysqlOnConflictNotSupported();
    }

    /**
     * MySQL does not support the SQL-standard `ON CONFLICT (...) DO UPDATE`
     * upsert clause; `onConflictUpdate()` throws.
     */
    public function supportsOnConflictUpdate() -> bool
    {
        return false;
    }

    /**
     * Returns a SQL modified with a LOCK IN SHARE MODE clause. The `modifier`
     * argument is accepted for signature parity with the contract but is
     * silently ignored on MySQL - its legacy `LOCK IN SHARE MODE` syntax has
     * no `NOWAIT` / `SKIP LOCKED` variant. Callers needing those modifiers
     * should target PostgreSQL or stay on `forUpdate()`.
     *
     *```php
     * $sql = $dialect->sharedLock("SELECT * FROM co_invoices");
     *
     * echo $sql; // SELECT * FROM co_invoices LOCK IN SHARE MODE
     *```
     */
    public function sharedLock(string sqlQuery, string modifier = "") -> string
    {
        return sqlQuery . " LOCK IN SHARE MODE";
    }

    /**
     * Generates SQL checking for the existence of a schema.table
     *
     * ```php
     * echo $dialect->tableExists("posts", "blog");
     *
     * echo $dialect->tableExists("posts");
     * ```
     */
    public function tableExists(string tableName, string schemaName = null) -> string
    {
        if schemaName {
            return "SELECT IF(COUNT(*) > 0, 1, 0) FROM `INFORMATION_SCHEMA`.`TABLES` WHERE `TABLE_NAME`= '"
                . this->escapeStringLiteral(tableName) . "' AND `TABLE_SCHEMA` = '" . this->escapeStringLiteral(schemaName) . "'";
        }

        return "SELECT IF(COUNT(*) > 0, 1, 0) FROM `INFORMATION_SCHEMA`.`TABLES` WHERE `TABLE_NAME` = '"
            . this->escapeStringLiteral(tableName) . "' AND `TABLE_SCHEMA` = DATABASE()";
    }

    /**
     * Generates the SQL to describe the table creation options
     */
    public function tableOptions(string table, string schema = null) -> string
    {
        string sql;

        let sql = "SELECT TABLES.TABLE_TYPE AS table_type,TABLES.AUTO_INCREMENT AS auto_increment,"
            . "TABLES.ENGINE AS engine,TABLES.TABLE_COLLATION AS table_collation,"
            . "TABLES.TABLE_COMMENT AS table_comment FROM INFORMATION_SCHEMA.TABLES WHERE ";

        if schema {
            return sql . "TABLES.TABLE_SCHEMA = '" . this->escapeStringLiteral(schema) . "' AND TABLES.TABLE_NAME = '" . this->escapeStringLiteral(table) . "'";
        }

        return sql . "TABLES.TABLE_SCHEMA = DATABASE() AND TABLES.TABLE_NAME = '" . this->escapeStringLiteral(table) . "'";
    }

    /**
     * Generates SQL to truncate a table
     */
    public function truncateTable(string tableName,  string schemaName) -> string
    {
        string table;

        /**
         * Double the backtick in the names, so that a name cannot end the
         * identifier
         */
        let table = "`" . str_replace("`", "``", tableName) . "`";

        if schemaName {
            let table = "`" . str_replace("`", "``", schemaName) . "`." . table;
        }

        return "TRUNCATE TABLE " . table;
    }

    /**
     * Generates SQL checking for the existence of a schema.view
     */
    public function viewExists(string viewName, string schemaName = null) -> string
    {
        if schemaName {
            return "SELECT IF(COUNT(*) > 0, 1, 0) FROM `INFORMATION_SCHEMA`.`VIEWS` WHERE `TABLE_NAME`= '"
                . this->escapeStringLiteral(viewName) . "' AND `TABLE_SCHEMA`='" . this->escapeStringLiteral(schemaName) . "'";
        }

        return "SELECT IF(COUNT(*) > 0, 1, 0) FROM `INFORMATION_SCHEMA`.`VIEWS` WHERE `TABLE_NAME`='"
            . this->escapeStringLiteral(viewName) . "' AND `TABLE_SCHEMA` = DATABASE()";
    }

    /**
     * Escape a string literal for a single quoted SQL string. MySQL treats the
     * backslash as an escape character, so it must be doubled together with the
     * single quote.
     */
    protected function escapeStringLiteral(string value) -> string
    {
        return str_replace(
            ["\\", "'"],
            ["\\\\", "''"],
            value
        );
    }

    /**
     * Generates SQL to add the table creation options. The caller emits the
     * clause only when the definition carries the options, so the shape
     * below is narrower than `db_table_definition`.
     *
     * @phpstan-param array{options: db_table_options} $definition
     */
    protected function getTableOptions(array definition) -> string
    {
        var options, engine, autoIncrement, tableCollation, collationParts, tableComment;
        array tableOptions;

        if !fetch options, definition["options"] {
            return "";
        }

        let tableOptions = [];

        /**
         * Check if there is an ENGINE option
         */
        if fetch engine, options["ENGINE"] {
            if engine {
                let tableOptions[] = "ENGINE=" . engine;
            }
        }

        /**
         * Check if there is an AUTO_INCREMENT option
         */
        if fetch autoIncrement, options["AUTO_INCREMENT"] {
            if autoIncrement {
                let tableOptions[] = "AUTO_INCREMENT=" . autoIncrement;
            }
        }

        /**
         * Check if there is a TABLE_COLLATION option
         */
        if fetch tableCollation, options["TABLE_COLLATION"] {
            if tableCollation {
                let collationParts = explode("_", tableCollation),
                    tableOptions[] = "DEFAULT CHARSET=" . collationParts[0],
                    tableOptions[] = "COLLATE=" . tableCollation;
            }
        }

        /**
         * Check if there is a TABLE_COMMENT option
         */
        if fetch tableComment, options["TABLE_COMMENT"] {
            if tableComment {
                let tableOptions[] = "COMMENT='" . this->escapeStringLiteral(tableComment) . "'";
            }
        }

        return join(" ", tableOptions);
    }

    /**
     * Checks if the size and/or scale are present and encloses those values
     * in parentheses if need be
     */
    private function checkColumnSizeAndScale(<ColumnInterface> column) -> string
    {
        string columnSql = "";

        if column->getSize() {
            let columnSql .= "(" . column->getSize();

            if column->getScale() {
                let columnSql .= "," . column->getScale() . ")";
            } else {
                let columnSql .= ")";
            }
        }

        return columnSql;
    }

    /**
     * Checks if a column is unsigned or not and returns the relevant SQL syntax
     */
    private function checkColumnUnsigned(<ColumnInterface> column) -> string
    {
        if column->isUnsigned() {
            return " UNSIGNED";
        }

        return "";
    }
}
