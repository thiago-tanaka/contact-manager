# 📇 Contact Manager CLI

A command-line contact management application built in C for learning purposes.

## Features

- ✅ **Full CRUD Operations** - Create, Read, Update, Delete contacts
- 🔍 **Smart Search** - Search contacts across all fields
- 📊 **Multiple Export Formats** - CSV, vCard
- ⭐ **Favorites System** - Mark important contacts
- 🗂️ **Sorting & Filtering** - Organize contacts efficiently
- 🛡️ **Robust Error Handling** - Comprehensive validation and error recovery
- 💾 **File Persistence** - Binary storage for fast I/O
- 🧪 **Memory Safe** - Clean memory management

## Quick Start

### Build
```bash
make
```

### Usage Examples

#### Add a contact
```bash
# Using long options
./contact-manager add --first-name "John" --last-name "Doe" \
                      --email "john@example.com" \
                      --phone "555-1234" \
                      --address "123 Main St"

# Using short options
./contact-manager add -f "John" -l "Doe" -e "john@example.com" -p "555-1234"
```

#### List all contacts
```bash
./contact-manager list
```

#### Search contacts
```bash
./contact-manager search "John"
./contact-manager search "@gmail.com"
```

#### Update a contact
```bash
./contact-manager update 1 --email "newemail@example.com"
```

#### Delete a contact
```bash
./contact-manager delete 1
```

#### Export contacts
```bash
# Files are saved to exports/ directory by default
./contact-manager export                                # auto-generated: exports/contacts_YYYYMMDD_HHMMSS.csv
./contact-manager export -t csv -o contacts.csv         # exports/contacts.csv
./contact-manager export -t vcard -o contacts.vcf       # exports/contacts.vcf
./contact-manager export -f                             # favorites only
./contact-manager export -o data.csv -F                 # force overwrite without confirmation

# Absolute path bypasses exports/ prefix
./contact-manager export -o /tmp/contacts.csv           # /tmp/contacts.csv
```

#### Show contact details
```bash
./contact-manager show 1
```

## Architecture

Built with **Clean Architecture** principles:

```
CLI Layer (main.c)
    ↓
Command Layer (cmd_*.c) - Command Pattern
    ↓
Core Layer (contact.c, repository.c, validator.c) - Business Logic
    ↓
Utils Layer (string_utils.c, error.c) - Utilities
```

### Design Patterns Used
- **Command Pattern** - Encapsulates each CLI command
- **Repository Pattern** - Abstracts data storage
- **Strategy Pattern** - Multiple export formats
- **Opaque Pointers** - Encapsulation in C

## Project Structure

```
contact-manager/
├── src/
│   ├── main.c                    # Entry point
│   ├── commands/                 # Command implementations
│   │   ├── commands.c            # Command dispatcher
│   │   ├── cmd_add.c
│   │   ├── cmd_list.c
│   │   ├── cmd_show.c
│   │   ├── cmd_search.c
│   │   ├── cmd_update.c
│   │   ├── cmd_delete.c
│   │   ├── cmd_export.c
│   │   └── cmd_help.c
│   ├── core/                     # Business logic
│   │   ├── contact.c             # Contact operations
│   │   ├── repository.c          # Storage abstraction
│   │   └── validator.c           # Input validation
│   └── utils/                    # Utilities
│       ├── string_utils.c
│       └── error.c
├── include/                      # Header files
├── data/                         # Data storage
└── exports/                      # Exported files
```

## Build System

```bash
make              # Build release version
make debug        # Build with debug symbols
make clean        # Remove build artifacts
make cleanall     # Remove build artifacts and data files
make info         # Show build configuration
make help         # Show all targets
```

**Note:** Advanced features (valgrind, gdb, formatting, static analysis) are documented in `.agents/MAKEFILE_ADVANCED_FEATURES.md`

## Requirements

- **Compiler:** GCC 4.9+ or Clang 3.5+
- **Standard:** C99
- **OS:** Linux, macOS, *BSD

## Development

### Code Style
- **Functions:** `module_action()` - e.g., `contact_create()`
- **Types:** `PascalCase` - e.g., `Contact`, `Repository`
- **Variables:** `snake_case` - e.g., `first_name`
- **Constants:** `UPPER_SNAKE_CASE` - e.g., `MAX_LENGTH`

## Learning Goals

This project demonstrates concepts from a complete C programming course:

### Core C Concepts
- ✅ Compilation and build systems
- ✅ Variables, types, and structs
- ✅ Functions and code organization
- ✅ Pointers and memory management
- ✅ Arrays and string handling
- ✅ File I/O
- ✅ Dynamic memory allocation
- ✅ Error handling and validation
- ✅ CLI argument parsing

### Professional Practices
- 📚 Design patterns (Command, Repository, Strategy)
- 📚 Clean architecture (layered design)
- 📚 Code organization (multi-file projects)
- 📚 Documentation (Doxygen style)
- 📚 Memory safety and best practices

## Commands Reference

### add
Add a new contact to the database.

```bash
./contact-manager add [OPTIONS]

Options:
  -f, --first-name <name>    First name (required)
  -l, --last-name <name>     Last name (required)
  -e, --email <email>        Email address
  -p, --phone <number>       Phone number
  -a, --address <address>    Physical address
  -n, --notes <text>         Additional notes
  -F, --favorite             Mark as favorite
  -h, --help                 Show help
```

### list
List all contacts.

```bash
./contact-manager list [OPTIONS]

Options:
  -f, --favorites        Show only favorites
  -s, --sort <field>     Sort by: name, email, created
  -l, --limit <n>        Limit results to n contacts
  -h, --help             Show help
```

### show
Show detailed information about a specific contact.

```bash
./contact-manager show <id>

Arguments:
  <id>                   Contact ID to display
```

### search
Search for contacts across all fields (case-insensitive).

```bash
./contact-manager search <query>

Arguments:
  <query>                Search term to find in any field
```

### update
Update an existing contact.

```bash
./contact-manager update <id> [OPTIONS]

Options:
  -f, --first-name <name>    Update first name
  -l, --last-name <name>     Update last name
  -e, --email <email>        Update email
  -p, --phone <number>       Update phone
  -a, --address <address>    Update address
  -n, --notes <text>         Update notes
  -F, --favorite <0|1>       Set favorite status
  -h, --help                 Show help
```

### delete
Delete a contact.

```bash
./contact-manager delete <id> [OPTIONS]

Options:
  -f, --force            Skip confirmation prompt
  -h, --help             Show help
```

### export
Export contacts to a file.

```bash
./contact-manager export [OPTIONS]

Options:
  -t, --format <fmt>     Format: csv or vcard (default: csv)
  -o, --output <file>    Output filename (auto-generated if not provided)
  -f, --favorites        Export only favorites
  -F, --force            Overwrite existing file without confirmation
  -h, --help             Show help
```

## Data Storage

### Binary Format (.dat)
Contacts are stored in a binary format for fast I/O:
- Magic header: `"CTMG"` (4 bytes)
- Version: `1` (4 bytes)
- Contact count: `int` (4 bytes)
- Next ID: `int` (4 bytes)
- Contacts: `Contact[count]` (sizeof(Contact) * count bytes)

### Export Formats

#### CSV
Standard comma-separated values format, compatible with Excel, Google Sheets.

#### vCard (.vcf)
Standard contact format, compatible with email clients and smartphones.

## Error Handling

All commands return appropriate exit codes:

```
0  - Success
1  - Invalid arguments
2  - File not found
3  - File I/O error
4  - Memory allocation error
5  - Validation error
6  - Contact not found
7  - Duplicate contact
8  - Permission denied
9  - Data file corrupted
99 - Unknown error
```

Error messages are written to stderr:
```bash
./contact-manager add --first-name "John"
# Error: --last-name is required
# Exit code: 1
```

## Security

- ✅ **Input validation** - All user input is validated
- ✅ **Buffer overflow protection** - Safe string functions (strncpy, snprintf)
- ✅ **Memory safety** - No leaks, all allocations freed
- ✅ **File safety** - Path validation, atomic writes

## Performance

- **Small memory footprint:** ~1KB per contact
- **Fast I/O:** Binary format optimized for read/write
- **Efficient search:** Linear search for small datasets (<10K contacts)
- **Scalability:** Can handle 10,000+ contacts

## Future Enhancements

Features planned for future versions:

- [ ] JSON export/import (using cJSON library)
- [ ] Import from CSV/vCard
- [ ] SQLite database backend (Repository pattern makes this easy)
- [ ] Hash table for O(1) ID lookups
- [ ] Configuration file (.contactrc)
- [ ] Terminal colors (ANSI codes)
- [ ] Interactive mode (readline)
- [ ] Contact groups/categories
- [ ] Advanced search with field-specific filters
- [ ] Duplicate detection
- [ ] Backup/restore commands
- [ ] Unit testing framework

## Contributing

This is a learning project, but suggestions are welcome!

1. Follow the existing code style
2. Update documentation
3. Ensure code compiles without warnings (`make clean && make`)

## License

MIT License - Free to use for learning and commercial projects.

## Acknowledgments

Built as a capstone project for a C programming course, applying concepts from:
- Clean Code (Robert C. Martin)
- Design Patterns (Gang of Four)
- The C Programming Language (K&R)
