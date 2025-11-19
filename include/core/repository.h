/**
 * @file repository.h
 * @brief Repository Pattern for contact storage
 *
 * Provides an abstraction layer for contact persistence.
 * The internal structure is opaque (encapsulated) - only the
 * interface is exposed.
 *
 * This pattern allows changing the storage implementation
 * (file, database, etc.) without affecting client code.
 */

#ifndef REPOSITORY_H
#define REPOSITORY_H

#include "contact.h"

/**
 * @brief Opaque repository structure
 *
 * The internal implementation is hidden (defined in repository.c).
 * Clients can only access via provided functions.
 * This is encapsulation in C - similar to private class members in OOP.
 */
typedef struct Repository Repository;

/**
 * @brief Creates a new repository
 *
 * Opens or creates the data file at the specified path.
 * Loads existing contacts into memory for fast access.
 *
 * @param data_file Path to data file (e.g., "data/contacts.dat")
 * @return Pointer to repository, or NULL on error
 * @note Caller must free with repository_destroy()
 *
 * @example
 * Repository* repo = repository_create("data/contacts.dat");
 * if (!repo) {
 *     fprintf(stderr, "Failed to open repository\n");
 *     return 1;
 * }
 * // ... use repository ...
 * repository_destroy(repo);
 */
Repository* repository_create(const char* data_file);

/**
 * @brief Destroys a repository and frees memory
 *
 * Saves any pending changes to disk and frees all resources.
 * Safe to call with NULL pointer (no-op).
 *
 * @param repo Repository to destroy (can be NULL)
 */
void repository_destroy(Repository* repo);

/**
 * @brief Saves a new contact to the repository
 *
 * Automatically assigns a unique ID and sets timestamps.
 * Changes are persisted to disk immediately.
 *
 * @param repo Repository instance
 * @param contact Contact to save (will be modified with new ID)
 * @return 0 on success, error code on failure
 * @note The contact's ID field will be updated with the new ID
 *
 * @example
 * Contact* c = contact_create();
 * strcpy(c->first_name, "John");
 * if (repository_save(repo, c) == 0) {
 *     printf("Saved with ID: %d\n", c->id);
 * }
 */
int repository_save(Repository* repo, Contact* contact);

/**
 * @brief Updates an existing contact
 *
 * Updates the contact with the specified ID.
 * Updates the updated_at timestamp automatically.
 *
 * @param repo Repository instance
 * @param contact Contact with updated data (ID must match existing)
 * @return 0 on success, error code on failure
 */
int repository_update(Repository* repo, const Contact* contact);

/**
 * @brief Finds a contact by ID
 *
 * @param repo Repository instance
 * @param id Contact ID to search for
 * @return Pointer to contact (owned by repository), or NULL if not found
 * @warning Returned pointer is NOT owned by caller - do not free it
 * @warning Pointer may be invalidated by save/delete operations
 *
 * @example
 * const Contact* c = repository_find_by_id(repo, 1);
 * if (c) {
 *     contact_print(c);  // OK - read-only access
 *     // contact_destroy(c);  // WRONG - don't free repository-owned pointers
 * }
 */
const Contact* repository_find_by_id(Repository* repo, int id);

/**
 * @brief Gets all contacts
 *
 * Returns an array of pointers to all contacts in the repository.
 *
 * @param repo Repository instance
 * @param count Output parameter - will be set to number of contacts
 * @return Array of Contact pointers (caller must free the array, NOT the contacts)
 * @note Caller must free the returned array with free(), but NOT the contact pointers
 *
 * @example
 * int count;
 * Contact** contacts = repository_find_all(repo, &count);
 * for (int i = 0; i < count; i++) {
 *     contact_print(contacts[i]);  // OK - read-only
 * }
 * free(contacts);  // Free array only, NOT contacts[i]
 */
Contact** repository_find_all(Repository* repo, int* count);

/**
 * @brief Searches for contacts matching a query
 *
 * Performs case-insensitive search across all contact fields.
 *
 * @param repo Repository instance
 * @param query Search string
 * @param count Output parameter - will be set to number of matches
 * @return Array of Contact pointers (caller must free array)
 * @note Caller must free the returned array with free()
 *
 * @example
 * int count;
 * Contact** results = repository_search(repo, "john", &count);
 * printf("Found %d matches\n", count);
 * for (int i = 0; i < count; i++) {
 *     contact_print_compact(results[i]);
 * }
 * free(results);
 */
Contact** repository_search(Repository* repo, const char* query, int* count);

/**
 * @brief Gets all favorite contacts
 *
 * @param repo Repository instance
 * @param count Output parameter - will be set to number of favorites
 * @return Array of Contact pointers (caller must free array)
 * @note Caller must free the returned array with free()
 */
Contact** repository_find_favorites(Repository* repo, int* count);

/**
 * @brief Deletes a contact by ID
 *
 * Removes the contact from the repository and persists changes to disk.
 *
 * @param repo Repository instance
 * @param id Contact ID to delete
 * @return 0 on success, error code on failure
 */
int repository_delete(Repository* repo, int id);

/**
 * @brief Gets the total number of contacts
 *
 * @param repo Repository instance
 * @return Number of contacts in the repository
 */
int repository_count(Repository* repo);

/**
 * @brief Checks if a contact with the given ID exists
 *
 * @param repo Repository instance
 * @param id Contact ID to check
 * @return true if contact exists, false otherwise
 */
bool repository_exists(Repository* repo, int id);

/**
 * @brief Forces a write of all data to disk
 *
 * Normally data is written automatically on save/delete.
 * This function can be used to ensure data is persisted
 * (e.g., before a long-running operation).
 *
 * @param repo Repository instance
 * @return 0 on success, error code on failure
 */
int repository_flush(Repository* repo);

/**
 * @brief Gets the path to the data file
 *
 * @param repo Repository instance
 * @return Path to data file (owned by repository, do not free)
 */
const char* repository_get_data_file(Repository* repo);

#endif /* REPOSITORY_H */
