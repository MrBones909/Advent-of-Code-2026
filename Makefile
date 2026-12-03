# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -g -std=c++20

# Output directories
BIN_DIR = bin

# Source directory
SRC_DIR = src

.PHONY: all day1 day2 day3 clean

# Run all targets
all: day1 day2 day3 

# Build AoC day1 solution
day1:
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/day1 $(SRC_DIR)/day1/main.cpp

# Build AoC day2 solution
day2:
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/day2 $(SRC_DIR)/day2/main.cpp

# Build AoC day3 solution
day3:
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/day3 $(SRC_DIR)/day3/main.cpp

# Clean build artifacts and configuration
clean:
	@rm -rf $(BIN_DIR) compile_commands.json