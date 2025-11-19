/**
 * @file cmd_search.c
 * @brief Search command implementation
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

static bool has_flag(int argc, char* argv[], const char* flag) {
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], flag) == 0) {
            return true;
        }
    }
    return false;
}

int cmd_search(int argc, char* argv[]) {
    Repository* repo = NULL;
    Contact** contacts = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help") || has_flag(argc, argv, "-h")) {
        printf("Usage: search <query>\n\n");
        printf("Searches for contacts matching the query in all fields.\n");
        printf("Search is case-insensitive.\n");
        return ERR_SUCCESS;
    }

    /* Get search query */
    if (argc < 2) {
        error_print("Search query is required");
        printf("Usage: search <query>\n");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    const char* query = argv[1];

    /* Open repository */
    repo = repository_create(DATA_FILE);
    if (!repo) {
        error_print("Failed to open repository");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Search contacts */
    int count;
    contacts = repository_search(repo, query, &count);

    if (!contacts || count == 0) {
        printf("No contacts found matching '%s'.\n", query);
        result = ERR_SUCCESS;
        goto cleanup;
    }

    /* Print header */
    printf("\n");
    printf("Found %d match(es) for '%s':\n\n", count, query);
    printf("ID   | Name                           | Email                          | Phone          \n");
    printf("─────┼────────────────────────────────┼────────────────────────────────┼────────────────\n");

    /* Print contacts */
    for (int i = 0; i < count; i++) {
        contact_print_compact(contacts[i]);
    }

    printf("\n");

cleanup:
    free(contacts);
    repository_destroy(repo);
    return result;
}
