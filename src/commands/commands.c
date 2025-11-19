/**
 * @file commands.c
 * @brief Command registry implementation
 *
 * This is the Command Pattern registry - maps command names
 * to handler functions.
 */

#include "../../include/commands/commands.h"
#include <string.h>
#include <stddef.h>

/**
 * @brief Command registry (static table)
 *
 * This is the dispatch table for the Command Pattern.
 * Adding a new command:
 * 1. Implement handler function (cmd_xxx.c)
 * 2. Declare it in commands.h
 * 3. Add entry here
 */
static Command command_registry[] = {
    {
        .name = "add",
        .handler = cmd_add,
        .description = "Add a new contact",
        .usage = "add --first-name <name> --last-name <name> [OPTIONS]\n"
                "  --first-name <name>    First name (required)\n"
                "  --last-name <name>     Last name (required)\n"
                "  --email <email>        Email address\n"
                "  --phone <number>       Phone number\n"
                "  --address <address>    Physical address\n"
                "  --notes <text>         Additional notes\n"
                "  --favorite             Mark as favorite"
    },
    {
        .name = "list",
        .handler = cmd_list,
        .description = "List all contacts",
        .usage = "list [OPTIONS]\n"
                "  --favorites           Show only favorites\n"
                "  --sort <field>        Sort by: name, email, created\n"
                "  --limit <n>           Limit results to n contacts"
    },
    {
        .name = "show",
        .handler = cmd_show,
        .description = "Show contact details",
        .usage = "show <id>\n"
                "Displays detailed information about a specific contact"
    },
    {
        .name = "search",
        .handler = cmd_search,
        .description = "Search for contacts",
        .usage = "search <query>\n"
                "Searches in all fields (case-insensitive)"
    },
    {
        .name = "update",
        .handler = cmd_update,
        .description = "Update an existing contact",
        .usage = "update <id> [OPTIONS]\n"
                "  --first-name <name>    Update first name\n"
                "  --last-name <name>     Update last name\n"
                "  --email <email>        Update email\n"
                "  --phone <number>       Update phone\n"
                "  --address <address>    Update address\n"
                "  --notes <text>         Update notes\n"
                "  --favorite <0|1>       Set favorite status"
    },
    {
        .name = "delete",
        .handler = cmd_delete,
        .description = "Delete a contact",
        .usage = "delete <id> [OPTIONS]\n"
                "  --force    Skip confirmation prompt"
    },
    {
        .name = "export",
        .handler = cmd_export,
        .description = "Export contacts to file",
        .usage = "export [OPTIONS]\n"
                "  -t, --format <fmt>        Format: csv or vcard (default: csv)\n"
                "  -o, --output <file>       Output filename (default: auto-generated)\n"
                "  -f, --favorites           Export only favorites\n"
                "  -F, --force               Overwrite existing file without confirmation"
    },
    {
        .name = "help",
        .handler = cmd_help,
        .description = "Show help information",
        .usage = "help [command]\n"
                "Show general help or detailed help for a specific command"
    },
};

const Command* commands_get_registry(int* count) {
    if (count) {
        *count = sizeof(command_registry) / sizeof(command_registry[0]);
    }
    return command_registry;
}

const Command* commands_find(const char* name) {
    if (!name) {
        return NULL;
    }

    int count;
    const Command* commands = commands_get_registry(&count);

    for (int i = 0; i < count; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            return &commands[i];
        }
    }

    return NULL;
}
