# --- Compiler Settings ---
CC       := gcc
CFLAGS   := -Wall -Wextra -O2 -Iinclude
OBJ_DIR  := obj
BIN_DIR  := bin
TARGET   := $(BIN_DIR)/lexical_analyser

# --- Source File Tracking Paths ---
SRCS     := $(wildcard src/*.c)
OBJS     := $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# --- Core Build System Rules ---
.PHONY: all clean

all: $(TARGET)

# Links structural objects into optimized machine execution binary
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful! Executable generated at: $(TARGET)"

# Compiles text sources into separate system object intermediates
$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Cleans all binary compilation fragments to reset the workspace
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Workspace cleaned."

