#include "user_db.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h> // For atoi, atof if not using db_get_int_value etc. directly always

// Placeholder for password hashing - REPLACE with a strong hashing library (Argon2, bcrypt)
bool utility_hash_password(const char* password, char* hashedPasswordBuffer, size_t bufferSize) {
    if (strlen(password) + 7 > bufferSize) { // "hashed_" + password + null terminator
        fprintf(stderr, "Password buffer too small for placeholder hash.\n");
        return false;
    }
    snprintf(hashedPasswordBuffer, bufferSize, "hashed_%s", password);
    // In a real scenario:
    // if (crypto_pwhash_str(hashedPasswordBuffer, password, strlen(password),
    //                       crypto_pwhash_OPSLIMIT_INTERACTIVE,
    //                       crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0) {
    //     fprintf(stderr, "Password hashing failed.\n");
    //     return false;
    // }
    return true;
}

// Placeholder for password verification
bool utility_verify_password(const char* password, const char* hashedPassword) {
    char tempHash[MAX_PASSWORD_HASH_LEN];
    if (!utility_hash_password(password, tempHash, sizeof(tempHash))) {
        return false;
    }
    return strcmp(tempHash, hashedPassword) == 0;
    // In a real scenario:
    // if (crypto_pwhash_str_verify(hashedPassword, password, strlen(password)) != 0) {
    //     return false; // Verification failed (wrong password or other error)
    // }
    // return true; // Password matches
}


int user_db_create(DBConnection* conn, const User* user) {
    const char* sql = "INSERT INTO Users (Username, PasswordHash, Role, Email) VALUES ($1, $2, $3, $4) RETURNING UserID;";
    const char* paramValues[4];

    paramValues[0] = user->username;
    paramValues[1] = user->passwordHash; // Assume this is already hashed
    paramValues[2] = user->role;
    paramValues[3] = user->email;

    PGresult* res = db_execute_params(conn, sql, 4, paramValues, NULL, NULL, 0);

    int newUserID = -1;
    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        newUserID = db_get_int_value(res, 0, 0); // PQgetvalue(res, 0, 0) then atoi
    } else {
        fprintf(stderr, "User creation failed or no UserID returned: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return newUserID;
}

static void populate_user_from_row(PGresult* res, int row, User* user) {
    user->userID = db_get_int_value(res, row, PQfnumber(res, "userid"));
    db_get_string_value(res, row, PQfnumber(res, "username"), user->username, MAX_USERNAME_LEN);
    db_get_string_value(res, row, PQfnumber(res, "passwordhash"), user->passwordHash, MAX_PASSWORD_HASH_LEN);
    db_get_string_value(res, row, PQfnumber(res, "role"), user->role, MAX_ROLE_LEN);
    db_get_string_value(res, row, PQfnumber(res, "email"), user->email, MAX_EMAIL_LEN);
    db_get_string_value(res, row, PQfnumber(res, "createdat"), user->createdAt, MAX_DATETIME_STR_LEN);
    db_get_string_value(res, row, PQfnumber(res, "updatedat"), user->updatedAt, MAX_DATETIME_STR_LEN);
}

bool user_db_get_by_id(DBConnection* conn, int userID, User* user) {
    const char* sql = "SELECT UserID, Username, PasswordHash, Role, Email, CreatedAt, UpdatedAt FROM Users WHERE UserID = $1;";
    char userID_str[12];
    snprintf(userID_str, sizeof(userID_str), "%d", userID);
    const char* paramValues[] = {userID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_user_from_row(res, 0, user);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get user by ID: %s\n", PQerrorMessage(conn));
    }
    // If PQntuples(res) == 0, user not found, found remains false.

    PQclear(res);
    return found;
}

bool user_db_get_by_username(DBConnection* conn, const char* username, User* user) {
    const char* sql = "SELECT UserID, Username, PasswordHash, Role, Email, CreatedAt, UpdatedAt FROM Users WHERE Username = $1;";
    const char* paramValues[] = {username};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool found = false;

    if (PQresultStatus(res) == PGRES_TUPLES_OK && PQntuples(res) == 1) {
        populate_user_from_row(res, 0, user);
        found = true;
    } else if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get user by username: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return found;
}

bool user_db_update(DBConnection* conn, const User* user) {
    // Consider which fields are updatable. Password update should involve re-hashing.
    // For simplicity, this example updates username, role, email, and password hash directly.
    // A real app might have separate functions for password change.
    const char* sql = "UPDATE Users SET Username = $1, PasswordHash = $2, Role = $3, Email = $4, UpdatedAt = CURRENT_TIMESTAMP WHERE UserID = $5;";
    char userID_str[12];
    snprintf(userID_str, sizeof(userID_str), "%d", user->userID);

    const char* paramValues[5];
    paramValues[0] = user->username;
    paramValues[1] = user->passwordHash; // Assume new hash is provided if password changed
    paramValues[2] = user->role;
    paramValues[3] = user->email;
    paramValues[4] = userID_str;

    PGresult* res = db_execute_params(conn, sql, 5, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true; // Check if one row was affected
    } else {
        fprintf(stderr, "User update failed: %s\n", PQerrorMessage(conn));
        if (res) fprintf(stderr, "CmdStatus: %s, CmdTuples: %s\n", PQcmdStatus(res), PQcmdTuples(res));
    }

    PQclear(res);
    return success;
}

bool user_db_delete(DBConnection* conn, int userID) {
    const char* sql = "DELETE FROM Users WHERE UserID = $1;";
    char userID_str[12];
    snprintf(userID_str, sizeof(userID_str), "%d", userID);
    const char* paramValues[] = {userID_str};

    PGresult* res = db_execute_params(conn, sql, 1, paramValues, NULL, NULL, 0);
    bool success = false;

    if (db_command_successful(res) && PQcmdTuples(res) != NULL && atoi(PQcmdTuples(res)) == 1) {
        success = true; // Check if one row was affected
    } else {
        fprintf(stderr, "User deletion failed or user not found: %s\n", PQerrorMessage(conn));
    }

    PQclear(res);
    return success;
}
