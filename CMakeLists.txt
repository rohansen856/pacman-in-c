cmake_minimum_required(VERSION 3.16)
project(TechnicalPacman VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(PkgConfig REQUIRED)
pkg_check_modules(NCURSES REQUIRED ncurses)

# Include directories
include_directories(include)

# Source files
set(CORE_SOURCES
    src/core/GameState.cpp
    src/core/PluginSystem.cpp
    src/core/Renderer.cpp
    src/core/Game.cpp
)

set(ALGORITHM_SOURCES
    src/algorithms/AStar.cpp
    src/algorithms/MazeGenerator.cpp
)

set(PLUGIN_SOURCES
    src/plugins/PathfindingPlugin.cpp
    src/plugins/StatsPlugin.cpp
    src/plugins/GhostAIPlugin.cpp
)

set(ALL_SOURCES
    ${CORE_SOURCES}
    ${ALGORITHM_SOURCES}
    ${PLUGIN_SOURCES}
    src/main.cpp
)

# Create executable
add_executable(${PROJECT_NAME} ${ALL_SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} ${NCURSES_LIBRARIES})
target_include_directories(${PROJECT_NAME} PRIVATE ${NCURSES_INCLUDE_DIRS})
target_compile_options(${PROJECT_NAME} PRIVATE ${NCURSES_CFLAGS_OTHER})

# Set compiler flags
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -O2
)

# Install target
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# Debug configuration
set(CMAKE_BUILD_TYPE Debug)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PRIVATE DEBUG=1)
    target_compile_options(${PROJECT_NAME} PRIVATE -g -O0)
endif()

# Add custom target for clean build
add_custom_target(rebuild
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR}
    COMMENT "Rebuilding project..."
)