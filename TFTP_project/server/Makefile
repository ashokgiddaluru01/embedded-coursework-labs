CC       := gcc
CFLAGS   := -Wall -Wextra -O2 -Iinclude
OBJ_DIR  := obj
BIN_DIR  := bin
TARGET   := $(BIN_DIR)/tftp_server

SRCS     := $(wildcard src/*.c)
OBJS     := $(patsubst src/%.c, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(OBJ_DIR)/%.o: src/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

