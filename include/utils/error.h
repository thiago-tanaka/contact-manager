/**
 * @file error.h
 * @brief Error handling and reporting
 *
 * Provides consistent error codes and error reporting functions
 * used throughout the application.
 */

#ifndef ERROR_H
#define ERROR_H

#include <stdbool.h>

/**
 * @brief Application error codes
 *
 * All functions that can fail should return one of these codes.
 * 0 (ERR_SUCCESS) indicates success, non-zero indicates an error.
 */
typedef enum {
    ERR_SUCCESS = 0,        /**< Operation successful */
    ERR_INVALID_ARGS = 1,   /**< Invalid command-line arguments */
    ERR_FILE_NOT_FOUND = 2, /**< File does not exist */
    ERR_FILE_IO = 3,        /**< File I/O error (read/write failed) */
    ERR_MEMORY = 4,         /**< Memory allocation failed */
    ERR_VALIDATION = 5,     /**< Input validation failed */
    ERR_NOT_FOUND = 6,      /**< Resource not found (e.g., contact ID) */
    ERR_DUPLICATE = 7,      /**< Duplicate entry */
    ERR_PERMISSION = 8,     /**< Permission denied */
    ERR_CORRUPTED = 9,      /**< Data file corrupted */
    ERR_UNKNOWN = 99,       /**< Unknown/unexpected error */
} ErrorCode;

/**
 * @brief Prints an error message to stderr
 *
 * Formats and prints an error message with a red "Error:" prefix.
 *
 * @param format Printf-style format string
 * @param ... Variable arguments for format string
 *
 * @example
 * error_print("Failed to open file: %s", filename);
 * // Output: Error: Failed to open file: contacts.dat
 */
void error_print(const char* format, ...);

/**
 * @brief Prints a warning message to stderr
 *
 * Formats and prints a warning message with a yellow "Warning:" prefix.
 *
 * @param format Printf-style format string
 * @param ... Variable arguments for format string
 */
void error_print_warning(const char* format, ...);

/**
 * @brief Prints an info message to stderr
 *
 * Formats and prints an info message with a blue "Info:" prefix.
 *
 * @param format Printf-style format string
 * @param ... Variable arguments for format string
 */
void error_print_info(const char* format, ...);

/**
 * @brief Gets a human-readable error message for an error code
 *
 * @param code Error code
 * @return Static string describing the error
 *
 * @example
 * int result = some_operation();
 * if (result != ERR_SUCCESS) {
 *     fprintf(stderr, "Error: %s\n", error_get_message(result));
 * }
 */
const char* error_get_message(ErrorCode code);

/**
 * @brief Prints error message and exits program
 *
 * Prints the error message to stderr and exits with the given code.
 * Use this for fatal errors that cannot be recovered from.
 *
 * @param code Exit code
 * @param format Printf-style format string
 * @param ... Variable arguments for format string
 *
 * @example
 * if (!config) {
 *     error_fatal(ERR_FILE_NOT_FOUND, "Config file not found: %s", path);
 *     // Program exits here, code below never runs
 * }
 */
void error_fatal(ErrorCode code, const char* format, ...);

#endif /* ERROR_H */
