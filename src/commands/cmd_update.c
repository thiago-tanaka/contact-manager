/**
 * @file cmd_update.c
 * @brief Update command implementation
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/core/validator.h"
#include "../../include/utils/error.h"
#include "../../include/utils/string_utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

static const char* get_arg_value(int argc, char* argv[], const char* long_key, const char* short_key) {
    for (int i = 0; i < argc - 1; i++) {
        if (strcmp(argv[i], long_key) == 0 ||
            (short_key && strcmp(argv[i], short_key) == 0)) {
            return argv[i + 1];
        }
    }
    return NULL;
}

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
 * @brief Prints help information for update command
 */
static void print_update_help(void) {
    printf("  -f, --first-name <name>    Update first name\n");
    printf("  -l, --last-name <name>     Update last name\n");
    printf("  -e, --email <email>        Update email\n");
    printf("  -p, --phone <number>       Update phone\n");
    printf("  -a, --address <address>    Update address\n");
    printf("  -n, --notes <text>         Update notes\n");
    printf("  -F, --favorite <val>       Set favorite (0, 1, true, or false)\n");
}

/**
 * @brief Validates that all arguments are recognized
 */
static int validate_arguments(int argc, char* argv[]) {
    const char* valid_args[] = {
        "update",
        "--first-name", "-f",
        "--last-name", "-l",
        "--email", "-e",
        "--phone", "-p",
        "--address", "-a",
        "--notes", "-n",
        "--favorite", "-F",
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
            print_update_help();
            printf("\nRun 'update --help' for more information.\n");
            return ERR_INVALID_ARGS;
        }
    }

    return ERR_SUCCESS;
}

int cmd_update(const int argc, char* argv[]) {
    Repository* repo = NULL;
    Contact* updated_contact = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help", "-h")) {
        printf("Usage: update <id> [OPTIONS]\n\n");
        printf("Options:\n");
        print_update_help();
        printf("  -h, --help                 Show this help message\n");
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
        printf("Usage: update <id> [OPTIONS]\n");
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

    /* Find existing contact */
    const Contact* existing = repository_find_by_id(repo, id);
    if (!existing) {
        error_print("Contact with ID %d not found", id);
        result = ERR_NOT_FOUND;
        goto cleanup;
    }

    /* Duplicate contact for modification */
    updated_contact = contact_duplicate(existing);
    if (!updated_contact) {
        error_print("Failed to duplicate contact");
        result = ERR_MEMORY;
        goto cleanup;
    }

    /* Apply updates */
    bool has_updates = false;

    const char* first_name = get_arg_value(argc, argv, "--first-name", "-f");
    if (first_name) {
        string_safe_copy(updated_contact->first_name, first_name, MAX_FIRST_NAME);
        has_updates = true;
    }

    const char* last_name = get_arg_value(argc, argv, "--last-name", "-l");
    if (last_name) {
        string_safe_copy(updated_contact->last_name, last_name, MAX_LAST_NAME);
        has_updates = true;
    }

    const char* email = get_arg_value(argc, argv, "--email", "-e");
    if (email) {
        string_safe_copy(updated_contact->email, email, MAX_EMAIL);
        has_updates = true;
    }

    const char* phone = get_arg_value(argc, argv, "--phone", "-p");
    if (phone) {
        string_safe_copy(updated_contact->phone, phone, MAX_PHONE);
        has_updates = true;
    }

    const char* address = get_arg_value(argc, argv, "--address", "-a");
    if (address) {
        string_safe_copy(updated_contact->address, address, MAX_ADDRESS);
        has_updates = true;
    }

    const char* notes = get_arg_value(argc, argv, "--notes", "-n");
    if (notes) {
        string_safe_copy(updated_contact->notes, notes, MAX_NOTES);
        has_updates = true;
    }

    const char* favorite_str = get_arg_value(argc, argv, "--favorite", "-F");
    if (favorite_str) {
        /* Accept "1" or "true" as true, anything else as false */
        updated_contact->is_favorite = (strcmp(favorite_str, "1") == 0 ||
                                       strcmp(favorite_str, "true") == 0);
        has_updates = true;
    }

    if (!has_updates) {
        error_print_warning("No fields to update");
        result = ERR_SUCCESS;
        goto cleanup;
    }

    /* Validate updated contact */
    ValidationResult validation = validator_validate_contact(updated_contact);
    if (!validation.is_valid) {
        error_print("%s", validation.error_message);
        result = validation.error_code;
        goto cleanup;
    }

    /* Save updated contact */
    result = repository_update(repo, updated_contact);
    if (result != ERR_SUCCESS) {
        error_print("Failed to update contact: %s", error_get_message(result));
        goto cleanup;
    }

    /* Success message */
    printf("✓ Contact updated successfully\n\n");
    contact_print(updated_contact);

cleanup:
    contact_destroy(updated_contact);
    repository_destroy(repo);
    return result;
}
