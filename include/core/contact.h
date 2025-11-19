/**
 * @file contact.h
 * @brief Contact data structure and operations
 *
 * Defines the Contact structure and provides functions for
 * creating, manipulating, and destroying contacts.
 */

#ifndef CONTACT_H
#define CONTACT_H

#include <stdbool.h>
#include <time.h>

/* Maximum field lengths */
#define MAX_FIRST_NAME 50
#define MAX_LAST_NAME 50
#define MAX_EMAIL 100
#define MAX_PHONE 20
#define MAX_ADDRESS 200
#define MAX_NOTES 500

/**
 * @brief Contact structure
 *
 * Represents a single contact with all associated information.
 * All string fields are null-terminated.
 */
typedef struct {
    int id;                             /**< Unique identifier (auto-increment) */
    char first_name[MAX_FIRST_NAME];    /**< First name */
    char last_name[MAX_LAST_NAME];      /**< Last name */
    char email[MAX_EMAIL];              /**< Email address */
    char phone[MAX_PHONE];              /**< Phone number */
    char address[MAX_ADDRESS];          /**< Physical address */
    char notes[MAX_NOTES];              /**< Additional notes */
    bool is_favorite;                   /**< Favorite flag */
    time_t created_at;                  /**< Creation timestamp */
    time_t updated_at;                  /**< Last update timestamp */
} Contact;

/**
 * @brief Creates a new contact with default values
 *
 * Allocates memory for a new contact and initializes all fields
 * to default values (empty strings, id=0, timestamps=current time).
 *
 * @return Pointer to newly created contact, or NULL on memory error
 * @note Caller must free returned pointer using contact_destroy()
 *
 * @example
 * Contact* c = contact_create();
 * if (c) {
 *     string_safe_copy(c->first_name, "John", MAX_FIRST_NAME);
 *     contact_destroy(c);
 * }
 */
Contact* contact_create(void);

/**
 * @brief Creates a contact with specified fields
 *
 * Allocates and initializes a contact with the provided information.
 * Any NULL parameters are set to empty strings.
 * Timestamps are initialized to current time.
 *
 * @param first_name First name (can be NULL - becomes empty string)
 * @param last_name Last name (can be NULL - becomes empty string)
 * @param email Email address (can be NULL - becomes empty string)
 * @param phone Phone number (can be NULL - becomes empty string)
 * @param address Physical address (can be NULL - becomes empty string)
 * @param notes Additional notes (can be NULL - becomes empty string)
 * @param is_favorite Favorite flag (true or false)
 * @return Pointer to newly created contact with id=0, or NULL on memory error
 * @note ID will be assigned by repository_save() when saving to repository
 * @note Timestamps will be set to current time
 * @note Caller must free returned pointer using contact_destroy()
 */
Contact* contact_create_full(
    const char* first_name,
    const char* last_name,
    const char* email,
    const char* phone,
    const char* address,
    const char* notes,
    bool is_favorite
);

/**
 * @brief Duplicates a contact
 *
 * Creates a deep copy of the provided contact.
 * The new contact will have the same data but a different memory address.
 *
 * @param contact Contact to duplicate
 * @return Pointer to new contact copy, or NULL on error
 * @note Caller must free returned pointer using contact_destroy()
 */
Contact* contact_duplicate(const Contact* contact);

/**
 * @brief Destroys a contact and frees memory
 *
 * Frees all memory associated with the contact.
 * Safe to call with NULL pointer (no-op).
 *
 * @param contact Contact to destroy (can be NULL)
 *
 * @example
 * Contact* c = contact_create();
 * // ... use contact ...
 * contact_destroy(c);  // Always pair create/destroy
 */
void contact_destroy(Contact* contact);

/**
 * @brief Gets the full name of a contact
 *
 * Formats the full name as "FirstName LastName".
 * The returned string is stored in a static buffer of size
 * MAX_FIRST_NAME + MAX_LAST_NAME + 2 = 102 bytes.
 *
 * @param contact Contact to get name from
 * @return Pointer to static buffer containing full name
 * @warning Return value is NOT thread-safe and will be overwritten on next call
 * @warning Maximum length is MAX_FIRST_NAME + MAX_LAST_NAME + 1 (101 chars + null)
 *
 * @example
 * printf("Name: %s\n", contact_get_full_name(contact));
 */
const char* contact_get_full_name(const Contact* contact);

/**
 * @brief Updates the updated_at timestamp
 *
 * Sets the updated_at field to the current time.
 * Should be called whenever contact data is modified.
 *
 * @param contact Contact to update
 */
void contact_touch(Contact* contact);

/**
 * @brief Checks if a contact matches a search query
 *
 * Performs case-insensitive search across all text fields
 * (first_name, last_name, email, phone, address, notes).
 *
 * @param contact Contact to search
 * @param query Search string
 * @return true if query is found in any field, false otherwise
 */
bool contact_matches_query(const Contact* contact, const char* query);

/**
 * @brief Prints a contact to stdout
 *
 * Displays contact information in a human-readable format.
 *
 * @param contact Contact to print
 */
void contact_print(const Contact* contact);

/**
 * @brief Prints a contact in compact format
 *
 * Displays contact as a single line (suitable for lists).
 *
 * @param contact Contact to print
 */
void contact_print_compact(const Contact* contact);

/**
 * @brief Comparison function for sorting by name
 *
 * Compatible with qsort() for sorting an array of Contact pointers.
 * Compares by first name first, then last name.
 *
 * @param a Pointer to first Contact pointer
 * @param b Pointer to second Contact pointer
 * @return Negative if a < b, 0 if equal, positive if a > b
 *
 * @example
 * Contact* contacts[100];
 * qsort(contacts, count, sizeof(Contact*), contact_compare_by_name);
 */
int contact_compare_by_name(const void* a, const void* b);

/**
 * @brief Comparison function for sorting by email
 *
 * Compatible with qsort() for sorting an array of Contact pointers.
 *
 * @param a Pointer to first Contact pointer
 * @param b Pointer to second Contact pointer
 * @return Negative if a < b, 0 if equal, positive if a > b
 */
int contact_compare_by_email(const void* a, const void* b);

/**
 * @brief Comparison function for sorting by creation date
 *
 * Compatible with qsort() for sorting an array of Contact pointers.
 *
 * @param a Pointer to first Contact pointer
 * @param b Pointer to second Contact pointer
 * @return Negative if a < b, 0 if equal, positive if a > b
 */
int contact_compare_by_created(const void* a, const void* b);

#endif /* CONTACT_H */
