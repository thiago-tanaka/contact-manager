# ============================================================================
# Contact Manager - Makefile
# ============================================================================

# Compiler and flags
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Werror -Wpedantic -Wformat=2 -I./include
LDFLAGS =

# Build modes
DEBUG_FLAGS = -g -O0 -DDEBUG
RELEASE_FLAGS = -O2 -DNDEBUG

# Directories
SRC_DIR = src
OBJ_DIR = build
BIN_DIR = .
DATA_DIR = data

# Target executable
TARGET = $(BIN_DIR)/contact-manager

# Source files
SRCS = $(SRC_DIR)/main.c \
       $(SRC_DIR)/core/contact.c \
       $(SRC_DIR)/core/repository.c \
       $(SRC_DIR)/core/validator.c \
       $(SRC_DIR)/utils/error.c \
       $(SRC_DIR)/utils/string_utils.c \
       $(SRC_DIR)/commands/commands.c \
       $(SRC_DIR)/commands/cmd_add.c \
       $(SRC_DIR)/commands/cmd_list.c \
       $(SRC_DIR)/commands/cmd_show.c \
       $(SRC_DIR)/commands/cmd_search.c \
       $(SRC_DIR)/commands/cmd_update.c \
       $(SRC_DIR)/commands/cmd_delete.c \
       $(SRC_DIR)/commands/cmd_export.c \
       $(SRC_DIR)/commands/cmd_help.c

# Object files (in build directory)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Default target
.PHONY: all
all: release

# Release build (optimized)
.PHONY: release
release: CFLAGS += $(RELEASE_FLAGS)
release: $(TARGET)

# Debug build (with symbols)
.PHONY: debug
debug: CFLAGS += $(DEBUG_FLAGS)
debug: clean $(TARGET)

# Link executable
$(TARGET): $(OBJS) | $(BIN_DIR) $(DATA_DIR)
	@echo "Linking $@..."
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "✓ Build complete: $@"

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@mkdir -p $(dir $@)
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Create directories
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)/core
	@mkdir -p $(OBJ_DIR)/utils
	@mkdir -p $(OBJ_DIR)/commands

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

$(DATA_DIR):
	@mkdir -p $(DATA_DIR)

# Clean build artifacts
.PHONY: clean
clean:
	@echo "Cleaning build artifacts..."
	@rm -rf $(OBJ_DIR)
	@rm -f $(TARGET)
	@echo "✓ Clean complete"

# Clean everything including data
.PHONY: cleanall
cleanall: clean
	@echo "Cleaning data files..."
	@rm -f $(DATA_DIR)/*.dat
	@echo "✓ Clean all complete"

# Show help
.PHONY: help
help:
	@echo "Contact Manager - Makefile"
	@echo ""
	@echo "Basic targets:"
	@echo "  make          - Build release version (default)"
	@echo "  make release  - Build optimized release version"
	@echo "  make debug    - Build debug version with symbols"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make cleanall - Remove build artifacts and data files"
	@echo "  make info     - Show build configuration"
	@echo "  make help     - Show this help message"

# Show build information
.PHONY: info
info:
	@echo "Build Configuration:"
	@echo "  Compiler:     $(CC)"
	@echo "  C Standard:   C99"
	@echo "  Source files: $(words $(SRCS))"
	@echo "  Target:       $(TARGET)"
	@echo ""
	@echo "Flags:"
	@echo "  CFLAGS:       $(CFLAGS)"
	@echo "  DEBUG_FLAGS:  $(DEBUG_FLAGS)"
	@echo "  RELEASE_FLAGS: $(RELEASE_FLAGS)"
