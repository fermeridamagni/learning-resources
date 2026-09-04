# Modern C Makefile for macOS (Apple Silicon / Intel)
CC ?= clang

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/app

# Compilation Flags
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wconversion -std=c17 -I$(INC_DIR)
DEBUG_FLAGS = -g3 -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
RELEASE_FLAGS = -O3 -DNDEBUG

# Sources and Objects
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))
HEADERS = $(wildcard $(INC_DIR)/*.h)

.PHONY: all run release clean fmt check lldb help

# Default target: Debug build with AddressSanitizer and full debug symbols
all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(OBJS) -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) -c $< -o $@

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

# Compile and run immediately
run: all
	@echo "==> Running $(TARGET)..."
	@./$(TARGET)

# Optimized release build
release: CFLAGS += $(RELEASE_FLAGS)
release: clean $(TARGET)
	@echo "==> Release build complete: $(TARGET)"

# Format all C sources and headers using clang-format
fmt:
	@which clang-format > /dev/null 2>&1 || (echo "clang-format not found. Install with: brew install clang-format" && exit 1)
	@clang-format -i $(SRCS) $(HEADERS)
	@echo "==> Code formatted successfully."

# Check formatting without modifying files
check:
	@clang-format --dry-run --Werror $(SRCS) $(HEADERS)
	@echo "==> Formatting is clean."

# Start LLDB debugger
lldb: all
	@lldb ./$(TARGET)

# Clean compiled artifacts
clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "==> Cleaned build and bin directories."

# Help
help:
	@echo "Available commands:"
	@echo "  make        - Compile debug build with AddressSanitizer"
	@echo "  make run    - Compile and run program"
	@echo "  make release- Compile optimized release build"
	@echo "  make lldb   - Debug executable with LLDB"
	@echo "  make fmt    - Format all .c and .h files with clang-format"
	@echo "  make check  - Check code style conformance"
	@echo "  make clean  - Remove build artifacts"
