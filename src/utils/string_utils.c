/**
 * @file string_utils.c
 * @brief String manipulation utilities implementation
 */

#include "../../include/utils/string_utils.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

char* string_safe_copy(char* dest, const char* src, size_t dest_size) {
    if (!dest || !src || dest_size == 0) {
        return dest;
    }

    /* Copy up to dest_size-1 characters */
    strncpy(dest, src, dest_size - 1);

    /* Always null-terminate */
    dest[dest_size - 1] = '\0';

    return dest;
}

char* string_trim(char* str) {
    if (!str) {
        return NULL;
    }

    /* Trim leading whitespace */
    char* start = str;
    while (*start && isspace((unsigned char)*start)) {
        start++;
    }

    /* If string is all whitespace */
    if (*start == '\0') {
        str[0] = '\0';
        return str;
    }

    /* Trim trailing whitespace */
    char* end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end)) {
        end--;
    }
    end[1] = '\0';

    /* Move trimmed string to beginning if needed */
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }

    return str;
}

char* string_to_lower(char* str) {
    if (!str) {
        return NULL;
    }

    for (char* p = str; *p; p++) {
        *p = tolower((unsigned char)*p);
    }

    return str;
}

char* string_to_upper(char* str) {
    if (!str) {
        return NULL;
    }

    for (char* p = str; *p; p++) {
        *p = toupper((unsigned char)*p);
    }

    return str;
}

int string_compare_ignore_case(const char* s1, const char* s2) {
    if (!s1 || !s2) {
        return (s1 == s2) ? 0 : (s1 ? 1 : -1);
    }

    while (*s1 && *s2) {
        int diff = tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
        if (diff != 0) {
            return diff;
        }
        s1++;
        s2++;
    }

    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

const char* string_contains_ignore_case(const char* haystack, const char* needle) {
    if (!haystack || !needle) {
        return NULL;
    }

    if (*needle == '\0') {
        return haystack;
    }

    /* Convert both strings to lowercase for comparison */
    size_t haystack_len = strlen(haystack);
    size_t needle_len = strlen(needle);

    /* If needle is longer than haystack, can't match */
    if (needle_len > haystack_len) {
        return NULL;
    }

    for (size_t i = 0; i <= haystack_len - needle_len; i++) {
        size_t j;
        for (j = 0; j < needle_len; j++) {
            if (tolower((unsigned char)haystack[i + j]) !=
                tolower((unsigned char)needle[j])) {
                break;
            }
        }
        if (j == needle_len) {
            return &haystack[i];
        }
    }

    return NULL;
}

bool string_is_empty(const char* str) {
    if (!str) {
        return true;
    }

    /* Check if string is only whitespace */
    while (*str) {
        if (!isspace((unsigned char)*str)) {
            return false;
        }
        str++;
    }

    return true;
}

char* string_duplicate(const char* str) {
    if (!str) {
        return NULL;
    }

    size_t len = strlen(str);
    char* copy = (char*)malloc(len + 1);

    if (copy) {
        memcpy(copy, str, len + 1);
    }

    return copy;
}

char* string_format_timestamp(time_t timestamp, char* buffer, size_t buffer_size) {
    if (!buffer || buffer_size == 0) {
        return NULL;
    }

    /* Convert timestamp to local time */
    struct tm* tm_info = localtime(&timestamp);

    if (!tm_info) {
        snprintf(buffer, buffer_size, "Invalid timestamp");
        return buffer;
    }

    /* Format as: YYYY-MM-DD HH:MM:SS */
    strftime(buffer, buffer_size, "%Y-%m-%d %H:%M:%S", tm_info);

    return buffer;
}

bool string_validate_email(const char* email) {
    if (string_is_empty(email)) {
        return false;
    }

    /* Find @ symbol */
    const char* at = strchr(email, '@');
    if (!at || at == email) {
        return false;  /* No @ or @ at start */
    }

    /* Check for second @ */
    if (strchr(at + 1, '@')) {
        return false;  /* Multiple @ symbols */
    }

    /* Check for dot after @ */
    const char* dot = strchr(at + 1, '.');
    if (!dot || dot == at + 1 || *(dot + 1) == '\0') {
        return false;  /* No dot after @, or dot immediately after @, or dot at end */
    }

    return true;
}

bool string_validate_phone(const char* phone) {
    if (string_is_empty(phone)) {
        return false;
    }

    /* Allow digits, spaces, dashes, parentheses, and plus */
    for (const char* p = phone; *p; p++) {
        if (!isdigit((unsigned char)*p) &&
            *p != ' ' &&
            *p != '-' &&
            *p != '(' &&
            *p != ')' &&
            *p != '+') {
            return false;
        }
    }

    /* Must contain at least one digit */
    bool has_digit = false;
    for (const char* p = phone; *p; p++) {
        if (isdigit((unsigned char)*p)) {
            has_digit = true;
            break;
        }
    }

    return has_digit;
}
