/**
 * @file cmd_list.c
 * @brief List command implementation
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

/* Helper functions */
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
 * @brief Prints help information for list command
 */
static void print_list_help(void) {
    printf("  -f, --favorites           Show only favorites\n");
    printf("  -s, --sort <field>        Sort by: name, email, created\n");
    printf("  -l, --limit <n>           Limit results to n contacts\n");
}

/**
 * @brief Validates that all arguments are recognized
 */
static int validate_arguments(int argc, char* argv[]) {
    const char* valid_args[] = {
        "list",
        "--favorites", "-f",
        "--sort", "-s",
        "--limit", "-l",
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
            print_list_help();
            printf("\nRun 'list --help' for more information.\n");
            return ERR_INVALID_ARGS;
        }
    }

    return ERR_SUCCESS;
}

int cmd_list(int argc, char* argv[]) {
    Repository* repo = NULL;
    Contact** contacts = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help", "-h")) {
        printf("Usage: list [OPTIONS]\n\n");
        printf("Options:\n");
        print_list_help();
        printf("  -h, --help                Show this help message\n");
        return ERR_SUCCESS;
    }

    /* Validate all arguments */
    result = validate_arguments(argc, argv);
    if (result != ERR_SUCCESS) {
        return result;
    }

    /* Open repository */
    repo = repository_create(DATA_FILE);
    if (!repo) {
        error_print("Failed to open repository");
        result = ERR_FILE_IO;
        goto cleanup;
    }

    /* Get contacts */
    int count;
    bool favorites_only = has_flag(argc, argv, "--favorites", "-f");

    if (favorites_only) {
        contacts = repository_find_favorites(repo, &count);
    } else {
        contacts = repository_find_all(repo, &count);
    }

    if (!contacts || count == 0) {
        if (favorites_only) {
            printf("No favorite contacts found.\n");
        } else {
            printf("No contacts found.\n");
        }
        result = ERR_SUCCESS;
        goto cleanup;
    }

    /* Sort if requested */
    const char* sort_field = get_arg_value(argc, argv, "--sort", "-s");
    if (sort_field) {
        if (strcmp(sort_field, "name") == 0) {
            qsort(contacts, count, sizeof(Contact*), contact_compare_by_name);
        } else if (strcmp(sort_field, "email") == 0) {
            qsort(contacts, count, sizeof(Contact*), contact_compare_by_email);
        } else if (strcmp(sort_field, "created") == 0) {
            qsort(contacts, count, sizeof(Contact*), contact_compare_by_created);
        } else {
            error_print_warning("Unknown sort field: %s (using default order)", sort_field);
        }
    }

    /* Apply limit if requested */
    const char* limit_str = get_arg_value(argc, argv, "--limit", "-l");
    if (limit_str) {
        int limit = atoi(limit_str);
        if (limit > 0 && limit < count) {
            count = limit;
        }
    }

    /* Print header */
    printf("\n");
    printf("ID   | Name                           | Email                          | Phone          \n");
    printf("─────┼────────────────────────────────┼────────────────────────────────┼────────────────\n");

    /* Print contacts */
    for (int i = 0; i < count; i++) {
        contact_print_compact(contacts[i]);
    }

    printf("\n");
    printf("Total: %d contact(s)\n", count);

cleanup:
    free(contacts);  /* Only free array, not contacts themselves */
    repository_destroy(repo);
    return result;
}
