/**
 * @file cmd_show.c
 * @brief Show command implementation - Display detailed contact information
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

static bool has_flag(const int argc, char* argv[], const char* flag) {
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], flag) == 0) {
            return true;
        }
    }
    return false;
}

int cmd_show(const int argc, char* argv[]) {
    Repository* repo = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help") || has_flag(argc, argv, "-h")) {
        printf("Usage: show <id>\n\n");
        printf("Displays detailed information about a specific contact.\n\n");
        printf("Example:\n");
        printf("  show 1          # Show details of contact with ID 1\n");
        return ERR_SUCCESS;
    }

    /* Get contact ID */
    if (argc < 2) {
        error_print("Contact ID is required");
        printf("Usage: show <id>\n");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    int id = atoi(argv[1]);
    if (id <= 0) {
        error_print("Invalid contact ID: %s", argv[1]);
        printf("ID must be a positive number.\n");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    /* Open repository */
    repo = repository_create(DATA_FILE);
    if (!repo) {
        error_print("Failed to open repository");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Find contact */
    const Contact* contact = repository_find_by_id(repo, id);
    if (!contact) {
        error_print("Contact with ID %d not found", id);
        printf("\nTip: Use 'list' to see all contacts and their IDs.\n");
        result = ERR_NOT_FOUND;
        goto cleanup;
    }

    /* Display contact details */
    printf("\n");
    contact_print(contact);

cleanup:
    repository_destroy(repo);
    return result;
}
