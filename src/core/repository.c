/**
 * @file repository.c
 * @brief Repository Pattern implementation with file storage
 *
 * This implements the "Repository Pattern" - an abstraction layer between
 * business logic and data storage. Benefits:
 * - Business logic doesn't know about file format
 * - Can swap file storage for database later
 * - Easy to test (mock repository)
 * - Single Responsibility (storage concerns separated)
 */

#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include "../../include/utils/string_utils.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* File format magic header */
#define MAGIC_HEADER "CTMG"  /* Contact Manager */
#define FILE_VERSION 1

/**
 * @brief Internal repository structure (opaque)
 *
 * This is the actual definition of Repository struct.
 * It's defined in the .c file (not the .h file) so it's HIDDEN from clients.
 * This is "Opaque Pointer Pattern" - encapsulation in C.
 */
struct Repository {
    char data_file[256];        /* Path to data file */
    Contact** contacts;         /* Array of contact pointers (dynamic) */
    int count;                  /* Number of contacts */
    int capacity;               /* Capacity of contacts array */
    int next_id;                /* Next ID to assign */
};

/* Forward declarations of private helper functions */
static int repository_load(Repository* repo);
static int repository_save_to_disk(Repository* repo);
static int repository_grow(Repository* repo);

/* Initial capacity for contacts array */
#define INITIAL_CAPACITY 16

Repository* repository_create(const char* data_file) {
    if (!data_file) {
        error_print("Data file path is NULL");
        return NULL;
    }

    /* Allocate repository structure */
    Repository* repo = (Repository*)calloc(1, sizeof(Repository));
    if (!repo) {
        error_print("Failed to allocate repository");
        return NULL;
    }

    /* Copy data file path */
    string_safe_copy(repo->data_file, data_file, sizeof(repo->data_file));

    /* Allocate initial contacts array */
    repo->capacity = INITIAL_CAPACITY;
    repo->contacts = (Contact**)calloc(repo->capacity, sizeof(Contact*));
    if (!repo->contacts) {
        error_print("Failed to allocate contacts array");
        free(repo);
        return NULL;
    }

    repo->count = 0;
    repo->next_id = 1;

    /* Try to load existing data */
    if (repository_load(repo) != ERR_SUCCESS) {
        /* File doesn't exist or is corrupted - start fresh */
        error_print_info("Starting with empty repository");
    }

    return repo;
}

void repository_destroy(Repository* repo) {
    if (!repo) {
        return;
    }

    /* Save any pending changes */
    repository_flush(repo);

    /* Free all contacts */
    for (int i = 0; i < repo->count; i++) {
        contact_destroy(repo->contacts[i]);
    }

    /* Free contacts array */
    free(repo->contacts);

    /* Free repository struct */
    free(repo);
}

int repository_save(Repository* repo, Contact* contact) {
    if (!repo || !contact) {
        return ERR_INVALID_ARGS;
    }

    /* Grow array if needed */
    if (repo->count >= repo->capacity) {
        int result = repository_grow(repo);
        if (result != ERR_SUCCESS) {
            return result;
        }
    }

    /* Assign ID and timestamps */
    contact->id = repo->next_id++;
    contact->created_at = time(NULL);
    contact->updated_at = contact->created_at;

    /* Duplicate contact and add to array */
    Contact* copy = contact_duplicate(contact);
    if (!copy) {
        return ERR_MEMORY;
    }

    repo->contacts[repo->count++] = copy;

    /* Persist to disk */
    return repository_save_to_disk(repo);
}

int repository_update(Repository* repo, const Contact* contact) {
    if (!repo || !contact) {
        return ERR_INVALID_ARGS;
    }

    /* Find contact by ID */
    for (int i = 0; i < repo->count; i++) {
        if (repo->contacts[i]->id == contact->id) {
            /* Update contact data */
            Contact* existing = repo->contacts[i];

            /* Copy all fields except id */
            string_safe_copy(existing->first_name, contact->first_name, MAX_FIRST_NAME);
            string_safe_copy(existing->last_name, contact->last_name, MAX_LAST_NAME);
            string_safe_copy(existing->email, contact->email, MAX_EMAIL);
            string_safe_copy(existing->phone, contact->phone, MAX_PHONE);
            string_safe_copy(existing->address, contact->address, MAX_ADDRESS);
            string_safe_copy(existing->notes, contact->notes, MAX_NOTES);
            existing->is_favorite = contact->is_favorite;

            /* Update timestamp */
            contact_touch(existing);

            /* Persist to disk */
            return repository_save_to_disk(repo);
        }
    }

    return ERR_NOT_FOUND;
}

const Contact* repository_find_by_id(Repository* repo, int id) {
    if (!repo) {
        return NULL;
    }

    /* Linear search for ID */
    for (int i = 0; i < repo->count; i++) {
        if (repo->contacts[i]->id == id) {
            return repo->contacts[i];
        }
    }

    return NULL;
}

Contact** repository_find_all(Repository* repo, int* count) {
    if (!repo || !count) {
        return NULL;
    }

    *count = repo->count;

    /* Allocate array of pointers */
    Contact** result = (Contact**)malloc(repo->count * sizeof(Contact*));
    if (!result) {
        return NULL;
    }

    /* Copy pointers (NOT contacts themselves) */
    memcpy(result, repo->contacts, repo->count * sizeof(Contact*));

    return result;
}

Contact** repository_search(Repository* repo, const char* query, int* count) {
    if (!repo || !query || !count) {
        return NULL;
    }

    *count = 0;

    /* First pass: count matches */
    for (int i = 0; i < repo->count; i++) {
        if (contact_matches_query(repo->contacts[i], query)) {
            (*count)++;
        }
    }

    if (*count == 0) {
        return NULL;
    }

    /* Allocate result array */
    Contact** result = (Contact**)malloc(*count * sizeof(Contact*));
    if (!result) {
        *count = 0;
        return NULL;
    }

    /* Second pass: collect matches */
    int index = 0;
    for (int i = 0; i < repo->count; i++) {
        if (contact_matches_query(repo->contacts[i], query)) {
            result[index++] = repo->contacts[i];
        }
    }

    return result;
}

Contact** repository_find_favorites(Repository* repo, int* count) {
    if (!repo || !count) {
        return NULL;
    }

    *count = 0;

    /* Count favorites */
    for (int i = 0; i < repo->count; i++) {
        if (repo->contacts[i]->is_favorite) {
            (*count)++;
        }
    }

    if (*count == 0) {
        return NULL;
    }

    /* Allocate result array */
    Contact** result = (Contact**)malloc(*count * sizeof(Contact*));
    if (!result) {
        *count = 0;
        return NULL;
    }

    /* Collect favorites */
    int index = 0;
    for (int i = 0; i < repo->count; i++) {
        if (repo->contacts[i]->is_favorite) {
            result[index++] = repo->contacts[i];
        }
    }

    return result;
}

int repository_delete(Repository* repo, int id) {
    if (!repo) {
        return ERR_INVALID_ARGS;
    }

    /* Find and remove contact */
    for (int i = 0; i < repo->count; i++) {
        if (repo->contacts[i]->id == id) {
            /* Free contact */
            contact_destroy(repo->contacts[i]);

            /* Shift remaining contacts down */
            for (int j = i; j < repo->count - 1; j++) {
                repo->contacts[j] = repo->contacts[j + 1];
            }

            repo->count--;

            /* Persist to disk */
            return repository_save_to_disk(repo);
        }
    }

    return ERR_NOT_FOUND;
}

int repository_count(Repository* repo) {
    return repo ? repo->count : 0;
}

bool repository_exists(Repository* repo, int id) {
    return repository_find_by_id(repo, id) != NULL;
}

int repository_flush(Repository* repo) {
    if (!repo) {
        return ERR_INVALID_ARGS;
    }

    return repository_save_to_disk(repo);
}

const char* repository_get_data_file(Repository* repo) {
    return repo ? repo->data_file : NULL;
}

/* ========== Private Helper Functions ========== */

/**
 * @brief Loads contacts from disk
 *
 * File format:
 * - Magic header (4 bytes): "CTMG"
 * - Version (4 bytes): FILE_VERSION
 * - Count (4 bytes): number of contacts
 * - Next ID (4 bytes): next ID to assign
 * - Contacts (sizeof(Contact) * count bytes): contact structs
 */
static int repository_load(Repository* repo) {
    FILE* file = fopen(repo->data_file, "rb");
    if (!file) {
        return ERR_FILE_NOT_FOUND;
    }

    int result = ERR_SUCCESS;

    /* Read and verify magic header */
    char magic[5] = {0};
    if (fread(magic, 1, 4, file) != 4 || strcmp(magic, MAGIC_HEADER) != 0) {
        error_print("Invalid file format (bad magic header)");
        result = ERR_CORRUPTED;
        goto cleanup;
    }

    /* Read and verify version */
    int version;
    if (fread(&version, sizeof(int), 1, file) != 1 || version != FILE_VERSION) {
        error_print("Unsupported file version: %d", version);
        result = ERR_CORRUPTED;
        goto cleanup;
    }

    /* Read count */
    int count;
    if (fread(&count, sizeof(int), 1, file) != 1) {
        error_print("Failed to read contact count");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Read next_id */
    if (fread(&repo->next_id, sizeof(int), 1, file) != 1) {
        error_print("Failed to read next ID");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Ensure capacity */
    while (repo->capacity < count) {
        if (repository_grow(repo) != ERR_SUCCESS) {
            result = ERR_MEMORY;
            goto cleanup;
        }
    }

    /* Read contacts */
    for (int i = 0; i < count; i++) {
        Contact* contact = contact_create();
        if (!contact) {
            result = ERR_MEMORY;
            goto cleanup;
        }

        if (fread(contact, sizeof(Contact), 1, file) != 1) {
            error_print("Failed to read contact %d", i);
            contact_destroy(contact);
            result = ERR_FILE_IO;
            goto cleanup;
        }

        repo->contacts[repo->count++] = contact;
    }

    error_print_info("Loaded %d contacts from %s", count, repo->data_file);

cleanup:
    fclose(file);
    return result;
}

/**
 * @brief Saves all contacts to disk
 */
static int repository_save_to_disk(Repository* repo) {
    FILE* file = fopen(repo->data_file, "wb");
    if (!file) {
        error_print("Failed to open file for writing: %s", repo->data_file);
        return ERR_FILE_IO;
    }

    int result = ERR_SUCCESS;

    /* Write magic header */
    if (fwrite(MAGIC_HEADER, 1, 4, file) != 4) {
        error_print("Failed to write magic header");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Write version */
    const int version = FILE_VERSION;
    if (fwrite(&version, sizeof(int), 1, file) != 1) {
        error_print("Failed to write version");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Write count */
    if (fwrite(&repo->count, sizeof(int), 1, file) != 1) {
        error_print("Failed to write count");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Write next_id */
    if (fwrite(&repo->next_id, sizeof(int), 1, file) != 1) {
        error_print("Failed to write next ID");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Write contacts */
    for (int i = 0; i < repo->count; i++) {
        if (fwrite(repo->contacts[i], sizeof(Contact), 1, file) != 1) {
            error_print("Failed to write contact %d", i);
            result = ERR_FILE_IO;
            goto cleanup;
        }
    }

cleanup:
    fclose(file);
    return result;
}

/**
 * @brief Doubles the capacity of the contacts array
 */
static int repository_grow(Repository* repo) {
    int new_capacity = repo->capacity * 2;

    Contact** new_contacts = (Contact**)realloc(
        repo->contacts,
        new_capacity * sizeof(Contact*)
    );

    if (!new_contacts) {
        error_print("Failed to grow contacts array");
        return ERR_MEMORY;
    }

    repo->contacts = new_contacts;
    repo->capacity = new_capacity;

    return ERR_SUCCESS;
}
