#include <stdio.h>
#include "core/server.h"
#include "core/auth_service.h" // Include the new auth_service header
#include "db/database.h"
#include "db/user_db.h"
#include "models/models.h"
#include "api/handlers.h"

// Database connection string - make this configurable later
const char* DB_CONN_INFO = "dbname=plainsview_test_db user=test_user password=test_password host=localhost";

void test_auth_service_operations(DBConnection* conn) {
    if (!conn) return;

    printf("\n--- Testing Auth Service Operations ---\n");
    User registered_user_details;
    User logged_in_user_details;

    // Test Registration
    const char* test_username = "auth_test_user";
    const char* test_password = "Password123!";
    const char* test_role = "patient";
    const char* test_email = "auth_test@example.com";

    printf("Attempting to register user: %s\n", test_username);
    // Clean up user if they exist from a previous failed run
    User existing_user_check;
    if(user_db_get_by_username(conn, test_username, &existing_user_check)){
        printf("Pre-test cleanup: Deleting existing user %s (ID: %d)\n", test_username, existing_user_check.userID);
        user_db_delete(conn, existing_user_check.userID);
    }


    if (auth_service_register_user(conn, test_username, test_password, test_role, test_email, &registered_user_details)) {
        printf("User '%s' registered successfully via auth_service. UserID: %d, Role: %s\n",
               registered_user_details.username, registered_user_details.userID, registered_user_details.role);

        // Test Login - Successful
        printf("Attempting to log in user: %s\n", test_username);
        if (auth_service_login_user(conn, test_username, test_password, &logged_in_user_details)) {
            printf("User '%s' logged in successfully via auth_service. UserID: %d, Role: %s\n",
                   logged_in_user_details.username, logged_in_user_details.userID, logged_in_user_details.role);
            if (logged_in_user_details.userID != registered_user_details.userID) {
                printf("ERROR: Logged in UserID (%d) does not match registered UserID (%d)\n",
                       logged_in_user_details.userID, registered_user_details.userID);
            }
        } else {
            printf("ERROR: Login failed for user '%s' with correct password.\n", test_username);
        }

        // Test Login - Failed (wrong password)
        printf("Attempting to log in user: %s with wrong password\n", test_username);
        if (auth_service_login_user(conn, test_username, "WrongPassword!", &logged_in_user_details)) {
            printf("ERROR: Login succeeded for user '%s' with incorrect password.\n", test_username);
        } else {
            printf("Login correctly failed for user '%s' with wrong password.\n", test_username);
        }

        // Clean up: Delete the test user
        printf("Cleaning up: Deleting user '%s' (ID: %d)\n", test_username, registered_user_details.userID);
        if (user_db_delete(conn, registered_user_details.userID)) {
            printf("User '%s' deleted successfully.\n", test_username);
        } else {
            printf("ERROR: Failed to delete user '%s'.\n", test_username);
        }

    } else {
        printf("ERROR: User registration failed for '%s'. Check logs.\n", test_username);
        printf("Ensure PostgreSQL is running, DB '%s' exists, user '%s' has rights, and tables from 'sql/init_db.sql' are created.\n", "plainsview_test_db", "test_user");
    }

    // Test Login - Failed (non-existent user)
    printf("Attempting to log in non-existent user: NonExistentUser\n");
    if (auth_service_login_user(conn, "NonExistentUser", "anypassword", &logged_in_user_details)) {
        printf("ERROR: Login succeeded for non-existent user 'NonExistentUser'.\n");
    } else {
        printf("Login correctly failed for non-existent user 'NonExistentUser'.\n");
    }

    printf("--- End of Auth Service Test Operations ---\n\n");
}


int main() {
    printf("Starting PlainsView Hospital Backend...\n");

    DBConnection* db_conn = db_connect(DB_CONN_INFO);

    if (db_conn) {
        printf("Database connection successful.\n");
        // test_user_db_operations(db_conn); // Can be commented out if focusing on auth_service
        test_auth_service_operations(db_conn);
    } else {
        fprintf(stderr, "Database connection failed. Please check connection string, PostgreSQL server status, and database/user existence.\n");
        fprintf(stderr, "Connection string used: %s\n", DB_CONN_INFO);
    }

    start_api_server(); // Placeholder
    example_api_handler(); // Placeholder

    printf("PlainsView Hospital Backend setup complete. Run 'make' to build.\n");

    if(db_conn) {
        db_disconnect(db_conn);
    }

    printf("PlainsView Hospital Backend Shutting Down.\n");
    return 0;
}
