/**
 * @file cmd_export.c
 * @brief Export command implementation
 *
 * Demonstrates Strategy Pattern - different export formats
 */

#include "../../include/commands/commands.h"
#include "../../include/core/contact.h"
#include "../../include/core/repository.h"
#include "../../include/utils/error.h"
#include "../../include/utils/string_utils.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define DATA_FILE "data/contacts.dat"

/* Export strategies (Strategy Pattern) */
typedef int (*ExportStrategy)(Contact** contacts, int count, const char* filename);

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
 * @brief Exports contacts to CSV format
 */
static int export_csv(Contact** contacts, int count, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        error_print("Failed to open file for writing: %s", filename);
        return ERR_FILE_IO;
    }

    /* Write CSV header */
    fprintf(file, "id,first_name,last_name,email,phone,address,notes,is_favorite,created_at,updated_at\n");

    /* Write contacts */
    for (int i = 0; i < count; i++) {
        Contact* c = contacts[i];

        /* Escape quotes in fields */
        fprintf(file, "%d,\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",\"%s\",%d,%ld,%ld\n",
                c->id,
                c->first_name,
                c->last_name,
                c->email,
                c->phone,
                c->address,
                c->notes,
                c->is_favorite ? 1 : 0,
                (long)c->created_at,
                (long)c->updated_at);
    }

    fclose(file);
    return ERR_SUCCESS;
}

/**
 * @brief Exports contacts to vCard format
 *
 * vCard is the standard contact format used by email clients
 * and smartphones. Each contact becomes a vCard entry.
 */
static int export_vcard(Contact** contacts, int count, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        error_print("Failed to open file for writing: %s", filename);
        return ERR_FILE_IO;
    }

    /* Write vCard for each contact */
    for (int i = 0; i < count; i++) {
        Contact* c = contacts[i];

        fprintf(file, "BEGIN:VCARD\n");
        fprintf(file, "VERSION:3.0\n");

        /* Full name */
        fprintf(file, "FN:%s %s\n", c->first_name, c->last_name);

        /* Name (structured) */
        fprintf(file, "N:%s;%s;;;\n", c->last_name, c->first_name);

        /* Email */
        if (c->email[0]) {
            fprintf(file, "EMAIL;TYPE=INTERNET:%s\n", c->email);
        }

        /* Phone */
        if (c->phone[0]) {
            fprintf(file, "TEL;TYPE=VOICE:%s\n", c->phone);
        }

        /* Address */
        if (c->address[0]) {
            fprintf(file, "ADR;TYPE=HOME:;;%s;;;;\n", c->address);
        }

        /* Notes */
        if (c->notes[0]) {
            fprintf(file, "NOTE:%s\n", c->notes);
        }

        /* Favorite (custom field) */
        if (c->is_favorite) {
            fprintf(file, "X-FAVORITE:1\n");
        }

        fprintf(file, "END:VCARD\n");

        /* Add blank line between cards (except after last) */
        if (i < count - 1) {
            fprintf(file, "\n");
        }
    }

    fclose(file);
    return ERR_SUCCESS;
}

/**
 * @brief Gets export strategy by format name
 */
static ExportStrategy get_export_strategy(const char* format) {
    if (strcmp(format, "csv") == 0) {
        return export_csv;
    } else if (strcmp(format, "vcard") == 0) {
        return export_vcard;
    }
    return NULL;
}

/**
 * @brief Prints help information for export command
 */
static void print_export_help(void) {
    printf("  -t, --format <fmt>        Format: csv or vcard (default: csv)\n");
    printf("  -o, --output <file>       Output filename (default: exports/contacts_YYYYMMDD_HHMMSS.csv)\n");
    printf("  -f, --favorites           Export only favorites\n");
    printf("  -F, --force               Overwrite existing file without confirmation\n");
}

/**
 * @brief Validates that all arguments are recognized
 */
static int validate_arguments(int argc, char* argv[]) {
    const char* valid_args[] = {
        "export",
        "--format", "-t",
        "--output", "-o",
        "--favorites", "-f",
        "--force", "-F",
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
            print_export_help();
            printf("\nRun 'export --help' for more information.\n");
            return ERR_INVALID_ARGS;
        }
    }

    return ERR_SUCCESS;
}

int cmd_export(int argc, char* argv[]) {
    Repository* repo = NULL;
    Contact** contacts = NULL;
    int result = ERR_SUCCESS;

    /* Check for help */
    if (has_flag(argc, argv, "--help", "-h")) {
        printf("Usage: export [OPTIONS]\n\n");
        printf("Options:\n");
        print_export_help();
        printf("  -h, --help                Show this help message\n");
        printf("\nExamples:\n");
        printf("  export                    # Export all to exports/contacts_YYYYMMDD_HHMMSS.csv\n");
        printf("  export -f                 # Export favorites to exports/contacts_YYYYMMDD_HHMMSS.csv\n");
        printf("  export -t vcard           # Export all to exports/contacts_YYYYMMDD_HHMMSS.vcf\n");
        printf("  export -o backup.csv      # Export all to exports/backup.csv\n");
        printf("  export -o data.csv -F     # Overwrite exports/data.csv without asking\n");
        printf("  export -o /tmp/data.csv   # Export to absolute path /tmp/data.csv\n");
        return ERR_SUCCESS;
    }

    /* Validate all arguments */
    result = validate_arguments(argc, argv);
    if (result != ERR_SUCCESS) {
        return result;
    }

    /* Parse arguments */
    const char* format = get_arg_value(argc, argv, "--format", "-t");
    const char* output = get_arg_value(argc, argv, "--output", "-o");
    bool favorites_only = has_flag(argc, argv, "--favorites", "-f");

    /* Use defaults if not provided */
    char default_filename[256];
    char output_with_extension[256];

    if (!format) {
        format = "csv";  /* Default format */
    }

    /* Determine correct extension based on format */
    const char* extension = (strcmp(format, "vcard") == 0) ? "vcf" : "csv";

    if (!output) {
        /* Generate default filename with timestamp: exports/contacts_YYYYMMDD_HHMMSS.csv */
        const time_t now = time(NULL);
        const struct tm* tm_info = localtime(&now);

        snprintf(default_filename, sizeof(default_filename),
                "exports/contacts_%04d%02d%02d_%02d%02d%02d.%s",
                tm_info->tm_year + 1900,
                tm_info->tm_mon + 1,
                tm_info->tm_mday,
                tm_info->tm_hour,
                tm_info->tm_min,
                tm_info->tm_sec,
                extension);

        output = default_filename;
        error_print_info("Using default filename: %s", output);
    } else {
        /* If output is a relative path (no leading /), prepend exports/ */
        if (output[0] != '/') {
            static char output_with_dir[512];
            snprintf(output_with_dir, sizeof(output_with_dir), "exports/%s", output);
            output = output_with_dir;
        }
        /* Check if output already has the correct extension */
        size_t output_len = strlen(output);
        size_t ext_len = strlen(extension);

        bool has_extension = false;
        if (output_len > ext_len + 1) {  /* +1 for the dot */
            /* Check if ends with .ext */
            const char* output_ext = output + output_len - ext_len - 1;
            if (*output_ext == '.' && strcmp(output_ext + 1, extension) == 0) {
                has_extension = true;
            }
        }

        if (!has_extension) {
            /* Add extension */
            snprintf(output_with_extension, sizeof(output_with_extension), "%s.%s", output, extension);
            output = output_with_extension;
            error_print_info("Adding extension: %s", output);
        }
    }

    /* Check if file already exists */
    FILE* test = fopen(output, "r");
    if (test) {
        fclose(test);

        /* File exists - check if user wants to overwrite */
        bool force = has_flag(argc, argv, "--force", "-F");
        if (!force) {
            printf("File '%s' already exists. Overwrite? (y/N): ", output);
            fflush(stdout);

            char response[10];
            if (fgets(response, sizeof(response), stdin)) {
                /* Trim newline */
                size_t len = strlen(response);
                if (len > 0 && response[len - 1] == '\n') {
                    response[len - 1] = '\0';
                }

                /* Empty input (just Enter) defaults to No */
                if (response[0] == '\0' ||
                    (response[0] != 'y' && response[0] != 'Y')) {
                    error_print_info("Export cancelled");
                    result = ERR_SUCCESS;
                    goto cleanup;
                }
            } else {
                error_print("Failed to read user input");
                result = ERR_INVALID_ARGS;
                goto cleanup;
            }
        } else {
            error_print_info("Overwriting existing file: %s", output);
        }
    }

    /* Get export strategy */
    ExportStrategy strategy = get_export_strategy(format);
    if (!strategy) {
        error_print("Unknown format: %s (supported: csv, vcard)", format);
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

    /* Get contacts */
    int count;
    if (favorites_only) {
        contacts = repository_find_favorites(repo, &count);
    } else {
        contacts = repository_find_all(repo, &count);
    }

    if (!contacts || count == 0) {
        error_print("No contacts to export");
        result = ERR_SUCCESS;
        goto cleanup;
    }

    /* Export using strategy */
    result = strategy(contacts, count, output);
    if (result != ERR_SUCCESS) {
        error_print("Export failed");
        goto cleanup;
    }

    printf("✓ Exported %d contact(s) to %s (%s format)\n", count, output, format);

cleanup:
    free(contacts);
    repository_destroy(repo);
    return result;
}
