#include "auth_service.h"
#include "../db/user_db.h" // For user_db_create, user_db_get_by_username, and password utils
#include <stdio.h>
#include <string.h>

bool auth_service_register_user(DBConnection* conn, const char* username, const char* plain_password, const char* role, const char* email, User* created_user_details) {
    if (conn == NULL || username == NULL || plain_password == NULL || role == NULL || email == NULL || created_user_details == NULL) {
        fprintf(stderr, "auth_service_register_user: Invalid arguments.\n");
        return false;
    }

    // Check if user already exists
    User existing_user;
    if (user_db_get_by_username(conn, username, &existing_user)) {
        fprintf(stderr, "Registration failed: Username '%s' already exists.\n", username);
        return false;
    }

    User new_user_data;
    strncpy(new_user_data.username, username, MAX_USERNAME_LEN - 1);
    new_user_data.username[MAX_USERNAME_LEN - 1] = '\0';

    strncpy(new_user_data.role, role, MAX_ROLE_LEN - 1);
    new_user_data.role[MAX_ROLE_LEN - 1] = '\0';

    strncpy(new_user_data.email, email, MAX_EMAIL_LEN - 1);
    new_user_data.email[MAX_EMAIL_LEN - 1] = '\0';

    // Hash the password
    if (!utility_hash_password(plain_password, new_user_data.passwordHash, MAX_PASSWORD_HASH_LEN)) {
        fprintf(stderr, "Registration failed: Password hashing failed for user '%s'.\n", username);
        return false;
    }

    int new_user_id = user_db_create(conn, &new_user_data);
    if (new_user_id != -1) {
        printf("User '%s' registered successfully with ID %d.\n", username, new_user_id);
        // Populate the passed-in struct with details (excluding password hash for security principle)
        created_user_details->userID = new_user_id;
        strncpy(created_user_details->username, new_user_data.username, MAX_USERNAME_LEN);
        strncpy(created_user_details->role, new_user_data.role, MAX_ROLE_LEN);
        strncpy(created_user_details->email, new_user_data.email, MAX_EMAIL_LEN);
        // created_user_details->passwordHash should ideally be cleared or not set here
        memset(created_user_details->passwordHash, 0, MAX_PASSWORD_HASH_LEN);
        // Timestamps would be set by DB, if needed, fetch the full user record.
        // For now, we'll just return the basics.
        // If a full User object is needed, call user_db_get_by_id here.
        return true;
    } else {
        fprintf(stderr, "Registration failed for user '%s'.\n", username);
        return false;
    }
}

bool auth_service_login_user(DBConnection* conn, const char* username, const char* plain_password, User* logged_in_user_details) {
    if (conn == NULL || username == NULL || plain_password == NULL || logged_in_user_details == NULL) {
        fprintf(stderr, "auth_service_login_user: Invalid arguments.\n");
        return false;
    }

    User user_from_db;
    if (!user_db_get_by_username(conn, username, &user_from_db)) {
        fprintf(stderr, "Login failed: User '%s' not found.\n", username);
        return false;
    }

    // Verify the password
    if (utility_verify_password(plain_password, user_from_db.passwordHash)) {
        printf("User '%s' logged in successfully.\n", username);
        // Populate the passed-in struct with details (excluding password hash)
        logged_in_user_details->userID = user_from_db.userID;
        strncpy(logged_in_user_details->username, user_from_db.username, MAX_USERNAME_LEN);
        strncpy(logged_in_user_details->role, user_from_db.role, MAX_ROLE_LEN);
        strncpy(logged_in_user_details->email, user_from_db.email, MAX_EMAIL_LEN);
        strncpy(logged_in_user_details->createdAt, user_from_db.createdAt, MAX_DATETIME_STR_LEN);
        strncpy(logged_in_user_details->updatedAt, user_from_db.updatedAt, MAX_DATETIME_STR_LEN);
        memset(logged_in_user_details->passwordHash, 0, MAX_PASSWORD_HASH_LEN); // Clear password hash
        return true;
    } else {
        fprintf(stderr, "Login failed: Incorrect password for user '%s'.\n", username);
        return false;
    }
}
