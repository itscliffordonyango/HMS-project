// utils.c
#include <stdio.h>
#include <time.h>
#include "models.h"
#include "utils.h"

// ✅ Correct definition — keep this only
void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

// Clears remaining characters in the input buffer (e.g., newline after scanf)
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Pause until user hits Enter
void pauseScreen() {
    printf("Press Enter to continue...");
    getchar();
}
