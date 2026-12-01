# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -g

# Output directories
BIN_DIR = bin
OBJ_DIR = build

# Source directory
SRC_DIR = src

.PHONY: all day1 clean

# Run all targets
all: clean day1

# Build AoC day1 solution
day1:
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/day1 $(SRC_DIR)/day1/main.cpp

# Clean build artifacts and configuration
clean:
	@if [ -f $(BIN_DIR) ]; then								\
		rm -rf $(OBJ_DIR) $(BIN_DIR) compile_commands.json;	\
	fi

