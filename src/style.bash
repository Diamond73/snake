#!/bin/bash

# Начинаем поиск с текущей директории
find . -type f \( -name "*.hpp" -o -name "*.h" -o -name "*.cpp" -o -name "*.c" \) -exec clang-format -n {} \;
