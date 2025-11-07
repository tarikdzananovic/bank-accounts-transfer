/**
 * @file input_processing.h
 * @brief Input validation and reading functions
 * @details Provides safe input reading functions with retry logic and validation
 *
 * @date 2025-11-07
 */

#ifndef INPUT_PROCESSING_H
#define INPUT_PROCESSING_H

#include <stdbool.h>

/* ==========================================================================
    Public API declaration
   ========================================================================== */

/**
 * @brief Safely read a positive double value with retry loop
 * @param prompt The prompt to display to user
 * @param value Pointer to store the read value
 * @param allow_zero Whether to allow zero values
 * @return true if successful, false if max retries exceeded
 */
bool input_processing_read_double(const char* prompt, double* value, bool allow_zero);

/**
 * @brief Safely read a positive integer value with retry loop
 * @param prompt The prompt to display to user
 * @param value Pointer to store the read value
 * @return true if successful, false if max retries exceeded
 */
bool input_processing_read_int(const char* prompt, int* value);

#endif  // INPUT_PROCESSING_H
