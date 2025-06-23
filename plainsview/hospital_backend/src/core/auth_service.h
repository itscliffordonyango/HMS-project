#ifndef AUTH_SERVICE_H
#define AUTH_SERVICE_H

#include "../db/database.h"   // For DBConnection
#include "../models/models.h"  // For User struct
#include <stdbool.h>

/**
 * @brief Registers a new user in the system.
 * Hashes the password before storing it.
 *
 * @param conn Active database connection.
 * @param username The desired username.
 * @param plain_password The user's plain text password.
 * @param role The role for the new user (e.g., "patient", "doctor", "admin").
 * @param email The user's email address.
 * @param created_user Pointer to a User struct that will be populated with the created user's details (excluding password hash for security, or including it if needed for other ops). UserID will be filled.
 * @return True if registration is successful, false otherwise.
 */
bool auth_service_register_user(DBConnection* conn, const char* username, const char* plain_password, const char* role, const char* email, User* created_user_details);

/**
 * @brief Logs in a user.
 * Verifies the username and password against the database.
 *
 * @param conn Active database connection.
 * @param username The username to log in with.
 * @param plain_password The user's plain text password.
 * @param logged_in_user Pointer to a User struct that will be populated with the logged-in user's details upon successful login (excluding password hash).
 * @return True if login is successful, false otherwise.
 */
bool auth_service_login_user(DBConnection* conn, const char* username, const char* plain_password, User* logged_in_user_details);

// Note: Session management (tokens, etc.) would typically be part of an auth service
// but will be handled more directly in the API layer for now (Step 5).

#endif // AUTH_SERVICE_H
