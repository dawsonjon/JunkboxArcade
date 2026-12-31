#!/usr/bin/env bash

# Format all C/C++ files in the repo using clang-format
clang-format -i "Pico-Games/*.c" "Pico-Games/*.cpp" "Pico-Games/*.h" "Pico-Games/*.hpp"
echo "✨ All files formatted."

