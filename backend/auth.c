#include <stdio.h>
#include <string.h>
#include "auth.h"
#include "models.h"

// Placeholder for user login
int login() {
    char username[50], password[50];

    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;  // Remove newline character

    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;  // Remove newline character

    // Simple check (this should be replaced with proper authentication logic)
    if (strcmp(username, "admin") == 0 && strcmp(password, "admin123") == 0) {
        return 1;  // Successful login
    }

    return 0;  // Failed login
}
