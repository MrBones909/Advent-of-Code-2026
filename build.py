#!/usr/bin/env python

import sys
import os


# Source - https://stackoverflow.com/a/14981125
# Posted by MarcH, modified by community. See post 'Timeline' for change history
# Retrieved 2026-12-01, License - CC BY-SA 4.0
def eprint(*args, **kwargs):
    print(*args, file=sys.stderr, **kwargs)


# Handle CLI arg errors
if (len(sys.argv) > 2 or (len(sys.argv) == 2 and sys.argv[1] != "clean")):
    eprint("Usage: premake.py [clean]")
    exit(64)

# Set output
output = "Makefile"

# Open Makefile for writing
f = open(output, 'w')

# Print beginning of Makefile
f.write(
    "# Compiler and flags\n"    +
    "CXX = g++\n"               +
    "CXXFLAGS = -Wall -g\n\n"   +
    "# Output directories\n"    +
    "BIN_DIR = bin\n\n"         +
    "# Source directory\n"      +
    "SRC_DIR = src\n\n"
)


# Detect subdirectories in src
# Source - https://stackoverflow.com/a/59938961
# Posted by user136036, modified by community. See post 'Timeline' for change history
# Retrieved 2026-012-01, License - CC BY-SA 4.0
subdirectories = [file.path for file in os.scandir("src/") if file.is_dir()]


def printDayName(subdirectories : list):
    for directory in subdirectories:
        name = directory.removeprefix("src/")
        f.write(name)

def printTargets(subdirectories : list):
    for directory in subdirectories:
        name = directory.removeprefix("src/")
        f.write("# Build AoC " + name + " solution\n")
        f.write(name + ":\n\t@mkdir -p $(BIN_DIR)\n")
        f.write(
            "\t$(CXX) $(CXXFLAGS) -o $(BIN_DIR)/"   +
            name                               +
            " $(SRC_DIR)/"                          +
            name                               +
            "/main.cpp\n\n"
        )

# Print .PHONY
f.write(".PHONY: all ")
printDayName(subdirectories)
f.write(" clean\n\n")

# Print targets

# all
f.write(
    "# Run all targets\n"   +
    "all: clean "
)
printDayName(subdirectories)
f.write("\n\n")

# day<#>
printTargets(subdirectories)

# clean
f.write(
    "# Clean build artifacts and configuration\n"   +
    "clean:\n"                                      +
    "\t@rm -rf $(BIN_DIR)"
)

# Close filestream
f.close()

# Run make
os.system("make")
