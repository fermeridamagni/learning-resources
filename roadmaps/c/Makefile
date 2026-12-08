# Modern C & C++ Makefile for Multi-File & Multi-Exercise Learning (macOS)
CC ?= clang
CXX ?= clang++

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Compilation Flags
CFLAGS = -Wall -Wextra -Wpedantic -Wshadow -Wconversion -std=c17 -I$(INC_DIR) -I.
CXXFLAGS = -Wall -Wextra -Wpedantic -Wshadow -std=c++20 -I$(INC_DIR) -I.
DEBUG_FLAGS = -g3 -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
RELEASE_FLAGS = -O3 -DNDEBUG
LDFLAGS = -lm

# All C and C++ source files in src/ (including subdirectories)
C_SRCS = $(shell find $(SRC_DIR) -name '*.c')
CPP_SRCS = $(shell find $(SRC_DIR) -name '*.cpp')
SRCS = $(C_SRCS) $(CPP_SRCS)

# Standalone executables: each source file produces its own binary in bin/
C_TARGETS = $(patsubst $(SRC_DIR)/%.c, $(BIN_DIR)/%, $(C_SRCS))
CPP_TARGETS = $(patsubst $(SRC_DIR)/%.cpp, $(BIN_DIR)/%, $(CPP_SRCS))
TARGETS = $(C_TARGETS) $(CPP_TARGETS)

HEADERS = $(wildcard $(INC_DIR)/*.h) $(wildcard $(INC_DIR)/*.hpp)

.PHONY: all run release clean fmt check lldb help

# Default target: Compile all source files into independent binaries
all: $(TARGETS)

# Rule to compile any src/%.c into bin/%
$(BIN_DIR)/%: $(SRC_DIR)/%.c $(HEADERS) | $(BIN_DIR) $(BUILD_DIR)
	@mkdir -p $(dir $@)
	@echo "==> Compilando C $< -> $@"
	@$(CC) $(CFLAGS) $(DEBUG_FLAGS) $< -o $@ $(LDFLAGS)

# Rule to compile any src/%.cpp into bin/%
$(BIN_DIR)/%: $(SRC_DIR)/%.cpp $(HEADERS) | $(BIN_DIR) $(BUILD_DIR)
	@mkdir -p $(dir $@)
	@echo "==> Compilando C++ $< -> $@"
	@$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $< -o $@ $(LDFLAGS)

$(BIN_DIR) $(BUILD_DIR):
	@mkdir -p $@

# Determine target for 'make run'
# If FILE is provided (e.g. FILE=pitagoras, FILE=src/lista-1/problema-00.c, or $ZED_FILE)
# preserve any subdirectory under src/ and strip the extension.
# Otherwise, default to the most recently modified source file in src/
ifeq ($(FILE),)
  LATEST_SRC := $(shell ls -t $(SRCS) 2>/dev/null | head -n 1)
  TARGET_NAME := $(basename $(patsubst $(SRC_DIR)/%,%,$(LATEST_SRC)))
else
  CLEAN_FILE := $(shell printf '%s\n' '$(FILE)' | sed -E 's|^.*/$(SRC_DIR)/||; s|^\./||; s|^$(SRC_DIR)/||')
  TARGET_NAME := $(basename $(CLEAN_FILE))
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
release: CXXFLAGS += $(RELEASE_FLAGS)
release: clean all
	@echo "==> Release build completa."

# Format all C and C++ sources and headers using clang-format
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
