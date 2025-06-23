#include "database.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> // For strncpy, strlen

DBConnection* db_connect(const char* conn_info) {
    DBConnection* conn = PQconnectdb(conn_info);

    if (PQstatus(conn) != CONNECTION_OK) {
        fprintf(stderr, "Connection to database failed: %s\n", PQerrorMessage(conn));
        PQfinish(conn);
        return NULL;
    }

    printf("Connected to database successfully.\n");
    return conn;
}

void db_disconnect(DBConnection* conn) {
    if (conn) {
        PQfinish(conn);
        printf("Disconnected from database.\n");
    }
}

PGresult* db_execute_query(DBConnection* conn, const char* query) {
    if (!conn) {
        fprintf(stderr, "No database connection.\n");
        return NULL;
    }
    return PQexec(conn, query);
}

PGresult* db_execute_params(DBConnection* conn, const char* command,
                            int nParams, const char* const* paramValues,
                            const int* paramLengths, const int* paramFormats,
                            int resultFormat) {
    if (!conn) {
        fprintf(stderr, "No database connection.\n");
        return NULL;
    }
    return PQexecParams(conn, command, nParams, NULL, paramValues, paramLengths, paramFormats, resultFormat);
}

bool db_command_successful(PGresult* res) {
    if (!res) return false;
    ExecStatusType status = PQresultStatus(res);
    return (status == PGRES_COMMAND_OK || status == PGRES_TUPLES_OK);
}


void db_get_string_value(PGresult* res, int row, int col, char* buffer, size_t buffer_len) {
    if (buffer == NULL || buffer_len == 0) return;
    buffer[0] = '\0'; // Initialize to empty string

    if (PQgetisnull(res, row, col)) {
        return; // Leave buffer as empty string if DB value is NULL
    }

    const char* value = PQgetvalue(res, row, col);
    if (value) {
        strncpy(buffer, value, buffer_len - 1);
        buffer[buffer_len - 1] = '\0'; // Ensure null termination
    }
}

int db_get_int_value(PGresult* res, int row, int col) {
    if (PQgetisnull(res, row, col)) {
        // Consider how to handle NULLs. Return 0, a specific error code, or use a pointer to an int.
        // For now, returning 0 for NULL.
        return 0;
    }
    const char* value_str = PQgetvalue(res, row, col);
    if (value_str) {
        return atoi(value_str);
    }
    return 0; // Or some error indicator
}

double db_get_double_value(PGresult* res, int row, int col) {
    if (PQgetisnull(res, row, col)) {
        // Similar to int, decide NULL handling. Returning 0.0 for now.
        return 0.0;
    }
    const char* value_str = PQgetvalue(res, row, col);
    if (value_str) {
        return atof(value_str);
    }
    return 0.0; // Or some error indicator
}
