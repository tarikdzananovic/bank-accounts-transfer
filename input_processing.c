/**
 * @file input_processing.c
 * @brief Input validation and reading functions implementation
 * @details Implements safe input reading functions with retry logic and validation
 *
 */

#include "input_processing.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ==========================================================================
    Macro definition
   ========================================================================== */

/**
 * @brief Maximum number of retries allowed for input validation
 */
#define MAX_INPUT_RETRIES 5

/* ==========================================================================
    Private function definition
   ========================================================================== */

/**
 * @brief Clear input buffer after failed input
 */
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* ==========================================================================
    Public API definition
   ========================================================================== */

bool input_processing_read_double(const char* prompt, double* value, bool allow_zero) {
    char buffer[256];
    char* endptr;
    int retry_count = 0;

    while (retry_count < MAX_INPUT_RETRIES) {
        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Error reading input. Please try again.\n");
            retry_count++;
            continue;
        }

        // Check for buffer overflow (line too long)
        if (strlen(buffer) == sizeof(buffer) - 1 && buffer[strlen(buffer) - 1] != '\n') {
            printf("Input too long. Please enter a shorter value.\n");
            clear_input_buffer();
            retry_count++;
            continue;
        }

        *value = strtod(buffer, &endptr);

        // Check for conversion errors
        if (endptr == buffer || *endptr != '\n') {
            printf("Invalid input. Please enter a valid number.\n");
            retry_count++;
            continue;
        }

        // Check for valid range
        if (*value < 0.0) {
            printf("Negative values are not allowed. Please enter a non-negative number.\n");
            retry_count++;
            continue;
        }

        if (!allow_zero && *value <= 0.0) {
            printf("Zero is not allowed. Please enter a positive number.\n");
            retry_count++;
            continue;
        }

        if (*value > 1e12) {
            printf("Value too large. Please enter a number less than 1 trillion.\n");
            retry_count++;
            continue;
        }

        // Valid input - return success
        return true;
    }

    // Max retries exceeded
    printf("Maximum number of invalid inputs (%d) reached. Exiting program.\n", MAX_INPUT_RETRIES);
    return false;
}

bool input_processing_read_int(const char* prompt, int* value) {
    char buffer[256];
    char* endptr;
    long temp;
    int retry_count = 0;

    while (retry_count < MAX_INPUT_RETRIES) {
        printf("%s", prompt);
        fflush(stdout);

        if (!fgets(buffer, sizeof(buffer), stdin)) {
            printf("Error reading input. Please try again.\n");
            retry_count++;
            continue;
        }

        // Check for buffer overflow
        if (strlen(buffer) == sizeof(buffer) - 1 && buffer[strlen(buffer) - 1] != '\n') {
            printf("Input too long. Please enter a shorter value.\n");
            clear_input_buffer();
            retry_count++;
            continue;
        }

        temp = strtol(buffer, &endptr, 10);

        // Check for conversion errors
        if (endptr == buffer || *endptr != '\n') {
            printf("Invalid input. Please enter a valid integer.\n");
            retry_count++;
            continue;
        }

        // Check for valid range
        if (temp <= 0) {
            printf("Value must be positive. Please enter a positive integer.\n");
            retry_count++;
            continue;
        }

        if (temp > INT_MAX) {
            printf("Value too large. Please enter a smaller integer.\n");
            retry_count++;
            continue;
        }

        *value = (int)temp;
        // Valid input - return success
        return true;
    }

    // Max retries exceeded
    printf("Maximum number of invalid inputs (%d) reached. Exiting program.\n", MAX_INPUT_RETRIES);
    return false;
}
