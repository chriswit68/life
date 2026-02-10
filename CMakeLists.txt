cmake_minimum_required(VERSION 3.15)
project(GameOfLife VERSION 1.0 LANGUAGES CXX)

# C++17 Standard erforderlich
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler-Warnungen aktivieren
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Quellcode-Dateien
set(SOURCES
    src/main.cpp
    src/Grid.cpp
    src/Game.cpp
    src/Renderer.cpp
)

set(HEADERS
    src/Grid.h
    src/Game.h
    src/Renderer.h
)

# Executable erstellen
add_executable(game_of_life ${SOURCES} ${HEADERS})

# Include-Verzeichnis
target_include_directories(game_of_life PRIVATE src)

# Installation (optional)
install(TARGETS game_of_life DESTINATION bin)