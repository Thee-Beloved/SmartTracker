cmake_minimum_required(VERSION 3.16)
project(SmartTracker LANGUAGES CXX)

# Use modern C++
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define source files
add_executable(SmartTracker
    src/main.cpp
    src/tracker.cpp
)

# Enable warnings
if(MSVC)
    target_compile_options(SmartTracker PRIVATE /W4 /permissive-)
else()
    target_compile_options(SmartTracker PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# Install target (optional)
install(TARGETS SmartTracker RUNTIME DESTINATION bin)
