/**
 * @file cmd_delete.c
 * @brief Delete command implementation
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

static bool has_flag(int argc, char* argv[], const char* long_flag, const char* short_flag) {
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], long_flag) == 0 ||
            (short_flag && strcmp(argv[i], short_flag) == 0)) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Prints help information for delete command
 */
static void print_delete_help(void) {
    printf("  -f, --force    Skip confirmation prompt\n");
}

/**
 * @brief Validates that all arguments are recognized
 */
static int validate_arguments(int argc, char* argv[]) {
    const char* valid_args[] = {
        "delete",
        "--force", "-f",
        "--help", "-h"
    };
    int num_valid = sizeof(valid_args) / sizeof(valid_args[0]);

    for (int i = 0; i < argc; i++) {
        /* Skip if it doesn't look like a flag */
        if (argv[i][0] != '-') {
            continue;
        }

        /* Check if this argument is valid */
        bool is_valid = false;
        for (int j = 0; j < num_valid; j++) {
            if (strcmp(argv[i], valid_args[j]) == 0) {
                is_valid = true;
                break;
            }
        }

        if (!is_valid) {
            error_print("Unknown option: %s", argv[i]);
            printf("\nValid options:\n");
            print_delete_help();
            printf("\nRun 'delete --help' for more information.\n");
            return ERR_INVALID_ARGS;
        }
    }

    return ERR_SUCCESS;
}

int cmd_delete(int argc, char* argv[]) {
    Repository* repo = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help", "-h")) {
        printf("Usage: delete <id> [OPTIONS]\n\n");
        printf("Options:\n");
        print_delete_help();
        printf("  -h, --help     Show this help message\n");
        return ERR_SUCCESS;
    }

    /* Validate all arguments */
    result = validate_arguments(argc, argv);
    if (result != ERR_SUCCESS) {
        return result;
    }

    /* Get contact ID */
    if (argc < 2) {
        error_print("Contact ID is required");
        printf("Usage: delete <id>\n");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    int id = atoi(argv[1]);
    if (id <= 0) {
        error_print("Invalid contact ID: %s", argv[1]);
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
        result = ERR_NOT_FOUND;
        goto cleanup;
    }

    /* Show contact */
    printf("\n");
    contact_print(contact);
    printf("\n");

    /* Confirmation unless --force */
    bool force = has_flag(argc, argv, "--force", "-f");
    if (!force) {
        printf("Are you sure you want to delete this contact? (y/n): ");
        fflush(stdout);

        char response[10];
        if (fgets(response, sizeof(response), stdin)) {
            if (response[0] != 'y' && response[0] != 'Y') {
                printf("Deletion cancelled.\n");
                result = ERR_SUCCESS;
                goto cleanup;
            }
        }
    }

    /* Delete contact */
    result = repository_delete(repo, id);
    if (result != ERR_SUCCESS) {
        error_print("Failed to delete contact: %s", error_get_message(result));
        goto cleanup;
    }

    printf("✓ Contact deleted successfully\n");

cleanup:
    repository_destroy(repo);
    return result;
}
