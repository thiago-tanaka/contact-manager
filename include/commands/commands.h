/**
 * @file commands.h
 * @brief Command Pattern - CLI command handlers
 *
 * Each command is a separate handler function with the same signature.
 * This is the "Command Pattern" - encapsulating requests as objects.
 */

#ifndef COMMANDS_H
#define COMMANDS_H

/**
 * @brief Command handler function signature
 *
 * All command handlers have this signature:
 * - argc: number of arguments (including command name)
 * - argv: array of argument strings
 * - Return: error code (0 = success, non-zero = error)
 *
 * Example: ./contact-manager add --first-name "John"
 * argc = 4
 * argv = ["add", "--first-name", "John", NULL]
 */
typedef int (*CommandHandler)(int argc, char* argv[]);

/**
 * @brief Command registration structure
 *
 * Maps command name to handler function and provides description.
 */
typedef struct {
    const char* name;               /**< Command name (e.g., "add") */
    CommandHandler handler;         /**< Handler function */
    const char* description;        /**< Short description for help */
    const char* usage;              /**< Usage example */
} Command;

/* Command handlers */

/**
 * @brief Adds a new contact
 *
 * Usage: add --first-name "John" --last-name "Doe" [OPTIONS]
 *
 * Options:
 *   -f, --first-name <name>    First name (required)
 *   -l, --last-name <name>     Last name (required)
 *   -e, --email <email>        Email address
 *   -p, --phone <number>       Phone number
 *   -a, --address <address>    Physical address
 *   -n, --notes <text>         Additional notes
 *   -F, --favorite             Mark as favorite
 */
int cmd_add(int argc, char* argv[]);

/**
 * @brief Lists all contacts
 *
 * Usage: list [OPTIONS]
 *
 * Options:
 *   -f, --favorites           Show only favorites
 *   -s, --sort <field>        Sort by: name, email, created
 *   -l, --limit <n>           Limit results to n contacts
 */
int cmd_list(int argc, char* argv[]);

/**
 * @brief Shows detailed information about a contact
 *
 * Usage: show <id>
 *
 * Displays complete contact information including all fields.
 */
int cmd_show(int argc, char* argv[]);

/**
 * @brief Searches for contacts
 *
 * Usage: search <query>
 *
 * Searches in all fields (name, email, phone, etc.)
 */
int cmd_search(int argc, char* argv[]);

/**
 * @brief Updates an existing contact
 *
 * Usage: update <id> [OPTIONS]
 *
 * Options:
 *   -f, --first-name <name>    Update first name
 *   -l, --last-name <name>     Update last name
 *   -e, --email <email>        Update email
 *   -p, --phone <number>       Update phone
 *   -a, --address <address>    Update address
 *   -n, --notes <text>         Update notes
 *   -F, --favorite <val>       Set favorite status (0, 1, true, or false)
 */
int cmd_update(int argc, char* argv[]);

/**
 * @brief Deletes a contact
 *
 * Usage: delete <id> [OPTIONS]
 *
 * Options:
 *   -f, --force            Skip confirmation prompt
 */
int cmd_delete(int argc, char* argv[]);

/**
 * @brief Exports contacts to a file
 *
 * Usage: export [OPTIONS]
 *
 * Options:
 *   -t, --format <fmt>        Format: csv or vcard (default: csv)
 *   -o, --output <file>       Output filename (default: auto-generated)
 *   -f, --favorites           Export only favorites
 *   -F, --force               Overwrite existing file without confirmation
 *
 * Files are saved to exports/ directory by default.
 */
int cmd_export(int argc, char* argv[]);

/**
 * @brief Shows help information
 *
 * Usage: help [command]
 */
int cmd_help(int argc, char* argv[]);

/**
 * @brief Gets the command registry
 *
 * Returns the array of registered commands.
 *
 * @param count Output parameter - will be set to number of commands
 * @return Pointer to command array
 */
const Command* commands_get_registry(int* count);

/**
 * @brief Finds a command by name
 *
 * @param name Command name to search for
 * @return Pointer to command, or NULL if not found
 */
const Command* commands_find(const char* name);

#endif /* COMMANDS_H */
