#!/usr/bin/env bash

# Format all C/C++ files in the repo using clang-format
clang-format -i $(git ls-files "invaderoids/*.c" "invaderoids/*.cpp" "invaderoids/*.h" "invaderoids/*.hpp")
echo "✨ All files formatted."

