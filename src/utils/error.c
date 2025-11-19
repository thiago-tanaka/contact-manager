/**
 * @file error.c
 * @brief Error handling implementation
 */

#include "../../include/utils/error.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

/* ANSI color codes for terminal output */
#define COLOR_RED     "\x1b[31m"
#define COLOR_YELLOW  "\x1b[33m"
#define COLOR_BLUE    "\x1b[34m"
#define COLOR_RESET   "\x1b[0m"

void error_print(const char* format, ...) {
    /* Print error prefix with red color */
    fprintf(stderr, COLOR_RED "Error: " COLOR_RESET);

    /* Print formatted message */
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fprintf(stderr, "\n");
}

void error_print_warning(const char* format, ...) {
    /* Print warning prefix with yellow color */
    fprintf(stderr, COLOR_YELLOW "Warning: " COLOR_RESET);

    /* Print formatted message */
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fprintf(stderr, "\n");
}

void error_print_info(const char* format, ...) {
    /* Print info prefix with blue color */
    fprintf(stderr, COLOR_BLUE "Info: " COLOR_RESET);

    /* Print formatted message */
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fprintf(stderr, "\n");
}

const char* error_get_message(ErrorCode code) {
    /* Return human-readable message for each error code */
    switch (code) {
        case ERR_SUCCESS:
            return "Success";
        case ERR_INVALID_ARGS:
            return "Invalid command-line arguments";
        case ERR_FILE_NOT_FOUND:
            return "File not found";
        case ERR_FILE_IO:
            return "File I/O error";
        case ERR_MEMORY:
            return "Memory allocation failed";
        case ERR_VALIDATION:
            return "Input validation failed";
        case ERR_NOT_FOUND:
            return "Resource not found";
        case ERR_DUPLICATE:
            return "Duplicate entry";
        case ERR_PERMISSION:
            return "Permission denied";
        case ERR_CORRUPTED:
            return "Data file corrupted";
        case ERR_UNKNOWN:
        default:
            return "Unknown error";
    }
}

void error_fatal(ErrorCode code, const char* format, ...) {
    /* Print error message */
    fprintf(stderr, COLOR_RED "Fatal Error: " COLOR_RESET);

    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);

    fprintf(stderr, "\n");

    /* Exit with error code */
    exit(code);
}
