#!/bin/bash
# Compile SocialNet Simulator
# Usage: ./compile.sh
# Output: ./socialnet

g++ -std=c++17 -O2 -Wall \
    -Iinclude \
    src/avl_tree.cpp \
    src/graph.cpp \
    src/main.cpp \
    -o socialnet

if [ $? -eq 0 ]; then
    echo "Compilation successful. Run with: ./socialnet"
else
    echo "Compilation failed."
    exit 1
fi
