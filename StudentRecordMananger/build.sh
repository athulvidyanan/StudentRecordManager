#!/bin/bash

echo "Building Student Record Manager..."

g++ -std=c++17 -Wall -Wextra -I./include \
    include/Student.cpp \
    include/RecordManager.cpp \
    src/main.cpp \
    -o StudentRecordManager

if [ $? -eq 0 ]; then
    echo "✓ Build successful! Executable: ./StudentRecordManager"
else
    echo "✗ Build failed!"
    exit 1
fi

echo ""
echo "To run the program: ./StudentRecordManager"