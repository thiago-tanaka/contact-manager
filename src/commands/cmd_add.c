/**
 * @file cmd_add.c
 * @brief Add command implementation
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

/* Default data file */
#define DATA_FILE "data/contacts.dat"

/**
 * @brief Parses --key or -k value arguments (supports both long and short forms)
 */
static const char* get_arg_value(int argc, char* argv[], const char* long_key, const char* short_key) {
    for (int i = 0; i < argc - 1; i++) {
        if (strcmp(argv[i], long_key) == 0 ||
            (short_key && strcmp(argv[i], short_key) == 0)) {
            return argv[i + 1];
        }
    }
    return NULL;
}

/**
 * @brief Checks if flag is present (supports both long and short forms)
 */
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
 * @brief Prints help information for add command
 */
static void print_add_help(void) {
    printf("  -f, --first-name <name>    First name (required)\n");
    printf("  -l, --last-name <name>     Last name (required)\n");
    printf("  -e, --email <email>        Email address\n");
    printf("  -p, --phone <number>       Phone number\n");
    printf("  -a, --address <address>    Physical address\n");
    printf("  -n, --notes <text>         Additional notes\n");
    printf("  -F, --favorite             Mark as favorite\n");
}

/**
 * @brief Validates that all arguments are recognized
 */
static int validate_arguments(int argc, char* argv[]) {
    /* List of valid arguments for add command */
    const char* valid_args[] = {
        "add",           /* command name */
        "--first-name", "-f",
        "--last-name", "-l",
        "--email", "-e",
        "--phone", "-p",
        "--address", "-a",
        "--notes", "-n",
        "--favorite", "-F",
        "--help", "-h"
    };
    const int num_valid = sizeof(valid_args) / sizeof(valid_args[0]);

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
            print_add_help();
            printf("\nRun 'add --help' for more information.\n");
            return ERR_INVALID_ARGS;
        }
    }

    return ERR_SUCCESS;
}

int cmd_add(int argc, char* argv[]) {
    Repository* repo = NULL;
    Contact* contact = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help", "-h")) {
        printf("Usage: add [OPTIONS]\n\n");
        printf("Options:\n");
        print_add_help();
        printf("  -h, --help                 Show this help message\n");
        return ERR_SUCCESS;
    }

    /* Validate all arguments */
    result = validate_arguments(argc, argv);
    if (result != ERR_SUCCESS) {
        return result;
    }

    /* Parse arguments */
    const char* first_name = get_arg_value(argc, argv, "--first-name", "-f");
    const char* last_name = get_arg_value(argc, argv, "--last-name", "-l");
    const char* email = get_arg_value(argc, argv, "--email", "-e");
    const char* phone = get_arg_value(argc, argv, "--phone", "-p");
    const char* address = get_arg_value(argc, argv, "--address", "-a");
    const char* notes = get_arg_value(argc, argv, "--notes", "-n");
    bool is_favorite = has_flag(argc, argv, "--favorite", "-F");

    /* Validate required fields */
    if (!first_name) {
        error_print("--first-name is required");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    if (!last_name) {
        error_print("--last-name is required");
        result = ERR_INVALID_ARGS;
        goto cleanup;
    }

    /* Create contact */
    contact = contact_create_full(
        first_name,
        last_name,
        email,
        phone,
        address,
        notes,
        is_favorite
    );

    if (!contact) {
        error_print("Failed to create contact");
        result = ERR_MEMORY;
        goto cleanup;
    }

    /* Validate contact */
    ValidationResult validation = validator_validate_contact(contact);
    if (!validation.is_valid) {
        error_print("%s", validation.error_message);
        result = validation.error_code;
        goto cleanup;
    }

    /* Open repository */
    repo = repository_create(DATA_FILE);
    if (!repo) {
        error_print("Failed to open repository");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Save contact */
    result = repository_save(repo, contact);
    if (result != ERR_SUCCESS) {
        error_print("Failed to save contact: %s", error_get_message(result));
        goto cleanup;
    }

    /* Success message */
    printf("✓ Contact added successfully (ID: %d)\n", contact->id);
    printf("\n");
    contact_print(contact);

cleanup:
    contact_destroy(contact);
    repository_destroy(repo);
    return result;
}
