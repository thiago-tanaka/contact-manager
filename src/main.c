/**
 * @file main.c
 * @brief Entry point and command dispatcher
 *
 * Implements the Command Pattern:
 * 1. Parse CLI arguments
 * 2. Find appropriate command handler
 * 3. Dispatch to handler
 * 4. Return exit code
 */

#include <stdio.h>
#include <string.h>
#include "../include/commands/commands.h"
#include "../include/utils/error.h"

/* Application info */
#define APP_NAME "contact-manager"
#define APP_VERSION "1.0.0"

/* Data file path */
#define DEFAULT_DATA_FILE "data/contacts.dat"

/**
 * @brief Prints usage information
 */
static void print_usage(void) {
    printf("Contact Manager v%s\n", APP_VERSION);
    printf("Usage: %s <command> [options]\n\n", APP_NAME);
    printf("Commands:\n");

    int count;
    const Command* commands = commands_get_registry(&count);

    for (int i = 0; i < count; i++) {
        printf("  %-12s %s\n", commands[i].name, commands[i].description);
    }

    printf("\nRun '%s help <command>' for detailed usage.\n", APP_NAME);
}

/**
 * @brief Main entry point
 */
int main(const int argc, char* argv[]) {
    /* Check if any arguments provided */
    if (argc < 2) {
        print_usage();
        return ERR_INVALID_ARGS;
    }

    /* Get command name */
    const char* command_name = argv[1];

    /* Handle help and version specially */
    if (strcmp(command_name, "--help") == 0 || strcmp(command_name, "-h") == 0) {
        print_usage();
        return ERR_SUCCESS;
    }

    if (strcmp(command_name, "--version") == 0 || strcmp(command_name, "-v") == 0) {
        printf("%s v%s\n", APP_NAME, APP_VERSION);
        return ERR_SUCCESS;
    }

    /* Find command in registry */
    const Command* cmd = commands_find(command_name);

    if (!cmd) {
        error_print("Unknown command: %s", command_name);
        print_usage();
        return ERR_INVALID_ARGS;
    }

    /* Dispatch to command handler */
    /* Pass remaining arguments (skip only program name, keep command name) */
    const int cmd_argc = argc - 1;  /* argc for command (includes command name) */
    char** cmd_argv = &argv[1];     /* argv for command (starts with command name) */

    int result = cmd->handler(cmd_argc, cmd_argv);

    return result;
}
