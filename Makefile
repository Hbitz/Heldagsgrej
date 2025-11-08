TARGET := sensor_node
SRC_DIR := src
BUILD_DIR := build
BIN_DIR := bin

# Compiler & Flags
CC := gcc
CFLAGS := -Wall -Wextra -std=c99 -pedantic -I$(SRC_DIR)
LDFLAGS := 

# Find all .c files under src/
SRC := $(shell find $(SRC_DIR) -name "*.c")

# Convert src paths to build paths (build/xxx.o)
OBJ := $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)


all: dirs $(BIN_DIR)/$(TARGET)

# Link all object files into final binary
$(BIN_DIR)/$(TARGET): $(OBJ)
	@echo "Linking $@"
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

# Compile each .c file to .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@echo "Compiling $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Create directories if missing
# When would this be needed?
# E.g., first build or after clean
dirs:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BIN_DIR)

# Run the program
run: all
	@echo "Running $(TARGET)..."
	@./$(BIN_DIR)/$(TARGET)

# Clean up build artifacts
clean:
	@echo "Cleaning..."
	rm -rf $(BUILD_DIR) $(BIN_DIR)
