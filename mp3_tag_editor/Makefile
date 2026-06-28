# --- Compiler Configurations ---
CC       := gcc
CFLAGS   := -Wall -Wextra -O2 -Iinclude
OBJ_DIR  := obj
BIN_DIR  := bin
TARGET   := $(BIN_DIR)/inverter_search

# --- Source and Object File Mapping ---
SRCS     := $(wildcard src/*.c)
OBJS     := $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# --- Core Build Rules ---
.PHONY: all clean

all: $(TARGET)

# Links functional object modules into the final executable binary
$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful! Executable created at: $(TARGET)"

# Compiles implementation code blocks into temporary object files
$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Wipes away execution intermediate objects and outputs for a clean compile
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Clean complete: Build folders removed."

