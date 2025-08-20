cmake_minimum_required(VERSION 3.10)
project(RobotArmIk)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Додаємо всі cpp файли з src
file(GLOB SOURCES "src/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

# Лінкуємо SFML
target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-window sfml-system)
