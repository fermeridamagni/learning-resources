# Modern C Makefile for Multi-File & Multi-Exercise Learning (macOS)
CC ?= clang

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Compilation Flags
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wconversion -std=c17 -I$(INC_DIR) -I.
DEBUG_FLAGS = -g3 -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
RELEASE_FLAGS = -O3 -DNDEBUG
LDFLAGS = -lm

# All C source files in src/
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Standalone executables: each .c file produces its own binary in bin/
TARGETS = $(patsubst $(SRC_DIR)/%.c, $(BIN_DIR)/%, $(SRCS))
HEADERS = $(wildcard $(INC_DIR)/*.h)

.PHONY: all run release clean fmt check lldb help

# Default target: Compile all source files into independent binaries
all: $(TARGETS)

# Rule to compile any src/%.c into bin/%
$(BIN_DIR)/%: $(SRC_DIR)/%.c $(HEADERS) | $(BIN_DIR) $(BUILD_DIR)
	@echo "==> Compilando $< -> $@"
	@$(CC) $(CFLAGS) $(DEBUG_FLAGS) $< -o $@ $(LDFLAGS)

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

# Determine target for 'make run'
# If FILE is provided (e.g. FILE=pitagoras, FILE=src/pitagoras.c, or $ZED_FILE)
# strip path and extension.
# Otherwise, default to the most recently modified .c file in src/
ifeq ($(FILE),)
  LATEST_SRC := $(shell ls -t $(SRC_DIR)/*.c 2>/dev/null | head -n 1)
  TARGET_NAME := $(basename $(notdir $(LATEST_SRC)))
else
  TARGET_NAME := $(basename $(notdir $(FILE)))
endif

# Run target
run: $(BIN_DIR)/$(TARGET_NAME)
	@echo "==> Ejecutando $(BIN_DIR)/$(TARGET_NAME)..."
	@./$(BIN_DIR)/$(TARGET_NAME)

# Debug with LLDB
lldb: $(BIN_DIR)/$(TARGET_NAME)
	@lldb ./$(BIN_DIR)/$(TARGET_NAME)

# Optimized release build for all targets
release: CFLAGS += $(RELEASE_FLAGS)
release: clean all
	@echo "==> Release build completa."

# Format all C sources and headers using clang-format
fmt:
	@which clang-format > /dev/null 2>&1 || (echo "clang-format not found. Instálalo con: brew install clang-format" && exit 1)
	@clang-format -i $(SRCS) $(HEADERS) 2>/dev/null || true
	@echo "==> Código formateado exitosamente."

# Check formatting without modifying files
check:
	@clang-format --dry-run --Werror $(SRCS) $(HEADERS)
	@echo "==> Formato limpio."

# Clean build artifacts
clean:
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "==> Binarios y objetos limpiados."

# Help
help:
	@echo "Comandos disponibles:"
	@echo "  make              - Compila todos los ejercicios en bin/ (independientes)"
	@echo "  make run          - Ejecuta el último ejercicio modificado o el indicado en FILE"
	@echo "  make run FILE=foo - Compila y ejecuta bin/foo (acepta nombre o ruta)"
	@echo "  make lldb FILE=foo- Inicia el depurador LLDB para el archivo indicado"
	@echo "  make fmt          - Formatea todos los archivos con clang-format"
	@echo "  make clean        - Elimina bin/ y build/"
