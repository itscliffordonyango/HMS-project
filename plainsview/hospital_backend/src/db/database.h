#ifndef DATABASE_H
#define DATABASE_H

#include <stdbool.h>
#include <libpq-fe.h> // PostgreSQL C library

// DBConnection is now PGconn*
typedef PGconn DBConnection;

/**
 * @brief Establishes a connection to the PostgreSQL database.
 * @param conn_info Connection string (e.g., "dbname=mydb user=myuser password=mypass host=localhost port=5432")
 * @return Pointer to PGconn object on success, NULL on failure.
 */
DBConnection* db_connect(const char* conn_info);

/**
 * @brief Closes the database connection.
 * @param conn Pointer to the PGconn object.
 */
void db_disconnect(DBConnection* conn);

/**
 * @brief Executes a SQL query that does not return data (e.g., INSERT, UPDATE, DELETE).
 * Uses PQexec. For queries with parameters, consider a wrapper around PQexecParams.
 * @param conn Pointer to the PGconn object.
 * @param query The SQL query string.
 * @return PGresult object. The caller is responsible for clearing this result using PQclear().
 *         Returns NULL if the command failed to be sent or some other fatal error.
 *         Check PQresultStatus on the result.
 */
PGresult* db_execute_query(DBConnection* conn, const char* query);

/**
 * @brief Executes a SQL query with parameters that may or may not return data.
 * This is generally safer as it helps prevent SQL injection.
 * @param conn Pointer to the PGconn object.
 * @param command The SQL query string with placeholders ($1, $2, etc.).
 * @param nParams The number of parameters.
 * @param paramValues Array of C-strings representing parameter values.
 * @param paramLengths Array of integers representing lengths of parameter values (can be NULL for null-terminated strings).
 * @param paramFormats Array of integers representing format of parameters (0 for text, 1 for binary).
 * @param resultFormat Desired format for result columns (0 for text, 1 for binary).
 * @return PGresult object. The caller is responsible for clearing this result using PQclear().
 *         Returns NULL if the command failed to be sent or some other fatal error.
 */
PGresult* db_execute_params(DBConnection* conn, const char* command,
                            int nParams, const char* const* paramValues,
                            const int* paramLengths, const int* paramFormats,
                            int resultFormat);

/**
 * @brief Checks if a command executed successfully (e.g. INSERT, UPDATE, CREATE TABLE)
 * @param res The PGresult from an executed command.
 * @return True if successful, false otherwise.
 */
bool db_command_successful(PGresult* res);

/**
 * @brief Safely get a string value from a PGresult.
 * @param res The PGresult object.
 * @param row The row number.
 * @param col The column number.
 * @param buffer The buffer to copy the string into.
 * @param buffer_len The length of the buffer.
 */
void db_get_string_value(PGresult* res, int row, int col, char* buffer, size_t buffer_len);

/**
 * @brief Safely get an integer value from a PGresult.
 * @param res The PGresult object.
 * @param row The row number.
 * @param col The column number.
 * @return The integer value, or 0 if NULL or conversion error (improve error handling).
 */
int db_get_int_value(PGresult* res, int row, int col);

/**
 * @brief Safely get a double value from a PGresult.
 * @param res The PGresult object.
 * @param row The row number.
 * @param col The column number.
 * @return The double value, or 0.0 if NULL or conversion error (improve error handling).
 */
double db_get_double_value(PGresult* res, int row, int col);


#endif // DATABASE_H
