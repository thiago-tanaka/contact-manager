/**
 * @file cmd_help.c
 * @brief Help command implementation
 */

#include "../../include/commands/commands.h"
#include <stdio.h>

int cmd_help(int argc, char* argv[]) {
    /* Get all commands */
    int count;
    const Command* commands = commands_get_registry(&count);

    /* If specific command requested, show detailed help */
    if (argc >= 2) {
        const char* cmd_name = argv[1];
        const Command* cmd = commands_find(cmd_name);

        if (!cmd) {
            printf("Unknown command: %s\n\n", cmd_name);
            printf("Available commands:\n");
            for (int i = 0; i < count; i++) {
                printf("  %s\n", commands[i].name);
            }
            return 1;
        }

        /* Show detailed help for command */
        printf("Command: %s\n", cmd->name);
        printf("Description: %s\n\n", cmd->description);

        if (cmd->usage && cmd->usage[0]) {
            printf("Usage:\n%s\n", cmd->usage);
        }

        return 0;
    }

    /* Show general help */
    printf("Contact Manager - Professional CLI Contact Management\n\n");
    printf("Usage: contact-manager <command> [options]\n\n");
    printf("Available Commands:\n\n");

    for (int i = 0; i < count; i++) {
        printf("  %-12s %s\n", commands[i].name, commands[i].description);
    }

    printf("\nRun 'help <command>' for detailed information about a specific command.\n");
    printf("Run '<command> --help' to see command-specific options.\n");

    return 0;
}
