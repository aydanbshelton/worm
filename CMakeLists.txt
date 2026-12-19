cmake_minimum_required(VERSION 3.15)
project(snake) # sets up the project w/ name snake

set(CMAKE_CXX_STANDARD 17)

add_executable(${PROJECT_NAME} main.cpp)

### Get Raylib ###

# Load FetchContent
include(FetchContent)

# Prevent raylib from compiling its own example programs
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Set where to download it
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE # Only grabs this specific version rather than the full git tree
)

# Download and Configure
FetchContent_MakeAvailable(raylib)

# link raylib to project
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)