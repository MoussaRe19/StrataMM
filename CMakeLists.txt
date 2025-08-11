cmake_minimum_required(VERSION 3.13)
project(memory_manager C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Collect all source files
file(GLOB_RECURSE MEMORY_SOURCES "src/*.c")
file(GLOB_RECURSE MEMORY_HEADERS "include/strata/*.h")

# Create static library
add_library(memory_static STATIC ${MEMORY_SOURCES})
set_target_properties(memory_static PROPERTIES OUTPUT_NAME "memory")

# Create shared library
add_library(memory_shared SHARED ${MEMORY_SOURCES})
set_target_properties(memory_shared PROPERTIES OUTPUT_NAME "memory")

target_include_directories(memory_static 
    PUBLIC include
    PRIVATE include/strata/internal
)

target_include_directories(memory_shared 
    PUBLIC include
    PRIVATE include/strata/internal
)

# Link pthread
find_package(Threads REQUIRED)
target_link_libraries(memory_static Threads::Threads)
target_link_libraries(memory_shared Threads::Threads)

# Compiler flags
target_compile_options(memory_static PRIVATE
    -Wall -Wextra -std=c11 -DINTERNAL_COMPILE -D_DEFAULT_SOURCE -D_GNU_SOURCE
    $<$<CONFIG:Debug>:-g -O0 -DDEBUG>
    $<$<CONFIG:Release>:-O3 -DNDEBUG>
)
target_compile_options(memory_shared PRIVATE
    -Wall -Wextra -std=c11 -DINTERNAL_COMPILE -D_DEFAULT_SOURCE -D_GNU_SOURCE
    $<$<CONFIG:Debug>:-g -O0 -DDEBUG>
    $<$<CONFIG:Release>:-O3 -DNDEBUG>
)

# Output all built artifacts into the build directory
set_target_properties(memory_static PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
set_target_properties(memory_shared PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# Export to parent project
set(MEMORY_MANAGER_INCLUDE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}/include/strata PARENT_SCOPE)
set(MEMORY_MANAGER_STATIC_LIB memory_static PARENT_SCOPE)
set(MEMORY_MANAGER_SHARED_LIB memory_shared PARENT_SCOPE)
