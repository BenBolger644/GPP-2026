# Compiler and flags
CC = gcc
CFLAGS = -I./include -Wall -Wextra -Werror -g

# Directories
SRC_DIR = src
BIN_DIR = bin

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/fsm.c $(SRC_DIR)/gameobject.c $(SRC_DIR)/player.c $(SRC_DIR)/npc.c $(SRC_DIR)/command.c $(SRC_DIR)/inputmanager.c $(SRC_DIR)/mediator.c $(SRC_DIR)/aimanager.c

# Target binary
TARGET = $(BIN_DIR)/fsm_example.bin

# Default target to build the binary and run it
all: $(TARGET)
	./$(TARGET)

# Rule to compile and link the object files into the target binary
$(TARGET): $(SRCS)
	@mkdir -p $(BIN_DIR)  # Create the bin directory if it doesn't exist
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# Clean rule to remove the binary
clean:
	rm -f $(TARGET)
	rm -rf $(BIN_DIR)
