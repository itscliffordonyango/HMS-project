#ifndef USER_DB_H
#define USER_DB_H

#include "database.h"
#include "../models/models.h" // Assuming models.h is in ../models/
#include <stdbool.h>

/**
 * @brief Creates a new user in the database.
 * The User struct should have Username, PasswordHash (pre-hashed), Role, and Email set.
 * UserID will be ignored as it's auto-generated. Timestamps are auto-generated.
 * @param conn Database connection.
 * @param user Pointer to the User struct containing data for the new user.
 * @return The UserID of the newly created user, or -1 on failure.
 */
int user_db_create(DBConnection* conn, const User* user);

/**
 * @brief Retrieves a user by their UserID.
 * @param conn Database connection.
 * @param userID The ID of the user to retrieve.
 * @param user Pointer to a User struct to be populated with the retrieved data.
 * @return True if the user was found and data populated, false otherwise.
 */
bool user_db_get_by_id(DBConnection* conn, int userID, User* user);

/**
 * @brief Retrieves a user by their username.
 * @param conn Database connection.
 * @param username The username of the user to retrieve.
 * @param user Pointer to a User struct to be populated with the retrieved data.
 * @return True if the user was found and data populated, false otherwise.
 */
bool user_db_get_by_username(DBConnection* conn, const char* username, User* user);

/**
 * @brief Updates an existing user's information.
 * Only Username, PasswordHash, Role, Email can be updated. UserID is used for lookup.
 * @param conn Database connection.
 * @param user Pointer to the User struct containing updated data. UserID must be set.
 * @return True if the update was successful, false otherwise.
 */
bool user_db_update(DBConnection* conn, const User* user);

/**
 * @brief Deletes a user by their UserID.
 * @param conn Database connection.
 * @param userID The ID of the user to delete.
 * @return True if deletion was successful, false otherwise.
 */
bool user_db_delete(DBConnection* conn, int userID);

/**
 * @brief (Placeholder) Hashes a password.
 * In a real application, use a strong hashing library like Argon2 or bcrypt.
 * @param password The plain text password.
 * @param hashedPasswordBuffer Buffer to store the hashed password.
 * @param bufferSize Size of the hashedPasswordBuffer.
 * @return True if hashing was successful.
 */
bool utility_hash_password(const char* password, char* hashedPasswordBuffer, size_t bufferSize);

/**
 * @brief (Placeholder) Verifies a password against a hash.
 * @param password The plain text password.
 * @param hashedPassword The stored hashed password.
 * @return True if the password matches the hash.
 */
bool utility_verify_password(const char* password, const char* hashedPassword);


#endif // USER_DB_H
