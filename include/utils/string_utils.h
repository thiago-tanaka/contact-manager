/**
 * @file string_utils.h
 * @brief String manipulation utilities
 *
 * Provides safe and convenient string manipulation functions.
 */

#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <time.h>

/**
 * @brief Safely copies a string with null-termination guarantee
 *
 * Like strncpy, but always null-terminates the destination.
 * Prevents buffer overflow vulnerabilities.
 *
 * @param dest Destination buffer
 * @param src Source string
 * @param dest_size Size of destination buffer
 * @return Pointer to dest
 *
 * @example
 * char name[50];
 * string_safe_copy(name, user_input, sizeof(name));
 * // name is guaranteed to be null-terminated
 */
char* string_safe_copy(char* dest, const char* src, size_t dest_size);

/**
 * @brief Trims whitespace from both ends of a string
 *
 * Modifies the string in-place.
 *
 * @param str String to trim
 * @return Pointer to trimmed string (same as input)
 *
 * @example
 * char str[] = "  hello  ";
 * string_trim(str);
 * // str is now "hello"
 */
char* string_trim(char* str);

/**
 * @brief Converts a string to lowercase
 *
 * Modifies the string in-place.
 *
 * @param str String to convert
 * @return Pointer to lowercased string (same as input)
 */
char* string_to_lower(char* str);

/**
 * @brief Converts a string to uppercase
 *
 * Modifies the string in-place.
 *
 * @param str String to convert
 * @return Pointer to uppercased string (same as input)
 */
char* string_to_upper(char* str);

/**
 * @brief Case-insensitive string comparison
 *
 * @param s1 First string
 * @param s2 Second string
 * @return 0 if equal, <0 if s1 < s2, >0 if s1 > s2
 */
int string_compare_ignore_case(const char* s1, const char* s2);

/**
 * @brief Case-insensitive substring search
 *
 * @param haystack String to search in
 * @param needle Substring to search for
 * @return Pointer to first occurrence, or NULL if not found
 *
 * @example
 * if (string_contains_ignore_case("john@gmail.com", "GMAIL")) {
 *     printf("Gmail address!\n");
 * }
 */
const char* string_contains_ignore_case(const char* haystack, const char* needle);

/**
 * @brief Checks if a string is empty or only whitespace
 *
 * @param str String to check
 * @return true if string is NULL, empty, or contains only whitespace
 */
bool string_is_empty(const char* str);

/**
 * @brief Duplicates a string (allocates new memory)
 *
 * @param str String to duplicate
 * @return Newly allocated copy of string, or NULL on error
 * @note Caller must free returned pointer
 *
 * @example
 * char* copy = string_duplicate("hello");
 * // ... use copy ...
 * free(copy);
 */
char* string_duplicate(const char* str);

/**
 * @brief Formats a timestamp to a human-readable string
 *
 * @param timestamp Unix timestamp
 * @param buffer Buffer to store formatted string
 * @param buffer_size Size of buffer
 * @return Pointer to buffer
 *
 * @example
 * char buf[64];
 * string_format_timestamp(contact->created_at, buf, sizeof(buf));
 * printf("Created: %s\n", buf);  // "Created: 2024-01-15 14:30:25"
 */
char* string_format_timestamp(time_t timestamp, char* buffer, size_t buffer_size);

/**
 * @brief Validates an email address (basic check)
 *
 * Performs basic validation:
 * - Contains exactly one @
 * - Has characters before and after @
 * - Has a dot after @
 *
 * @param email Email address to validate
 * @return true if email appears valid, false otherwise
 *
 * @note This is not RFC-compliant validation, just basic sanity checking
 */
bool string_validate_email(const char* email);

/**
 * @brief Validates a phone number (basic check)
 *
 * Checks if string contains only digits, spaces, dashes, parentheses, and plus.
 *
 * @param phone Phone number to validate
 * @return true if phone appears valid, false otherwise
 */
bool string_validate_phone(const char* phone);

#endif /* STRING_UTILS_H */
