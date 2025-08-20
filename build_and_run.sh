#!/bin/bash
# Скрипт для швидкої збірки та запуску SFML-проекту

# Перехід у директорію проекту
PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build"

# Створюємо build-директорію, якщо її нема
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Конфігурація CMake
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Збірка проекту
make

# Запуск виконуваного файлу (назва як у CMakeLists.txt)
./RobotArmIk
