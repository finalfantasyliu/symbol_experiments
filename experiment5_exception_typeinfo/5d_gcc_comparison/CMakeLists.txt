cmake_minimum_required(VERSION 3.12)
project(GCCVersionComparison)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Get compiler information
execute_process(
    COMMAND ${CMAKE_CXX_COMPILER} --version
    OUTPUT_VARIABLE COMPILER_VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

# Extract just the version line
string(REGEX MATCH "^[^\n]+" COMPILER_VERSION_LINE "${COMPILER_VERSION}")

message(STATUS "Compiler: ${COMPILER_VERSION_LINE}")

# Create a simple library for testing
add_library(version_test_lib SHARED
    test_lib.cpp
    test_lib.h
)

# Apply hidden visibility
target_compile_options(version_test_lib PRIVATE 
    -fvisibility=hidden 
    -fvisibility-inlines-hidden
)

set_target_properties(version_test_lib PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Test executable that will show link issues
add_executable(link_test
    link_test.cpp
)

target_link_libraries(link_test version_test_lib)

# Version info generator
add_executable(compiler_info
    compiler_info.cpp
)

# Add version detection to compiler_info
target_compile_definitions(compiler_info PRIVATE
    COMPILER_VERSION="${COMPILER_VERSION_LINE}"
)

# Test with static linking to avoid runtime issues
add_executable(static_test
    static_test.cpp
)

target_link_libraries(static_test -static-libgcc -static-libstdc++)

# Custom target to show compiler behavior differences
add_custom_target(show_compiler_behavior
    COMMAND echo "=== Compiler Information ==="
    COMMAND ${CMAKE_CXX_COMPILER} --version | head -1
    COMMAND echo ""
    COMMAND echo "=== Symbol Analysis ==="
    COMMAND echo "Checking typeinfo symbols in hidden visibility library:"
    COMMAND nm libversion_test_lib.so | grep "_ZTI.*TestClass" || echo "No typeinfo symbols found (this is the issue!)"
    COMMAND echo ""
    COMMAND echo "=== Link Test ==="
    COMMAND echo "Attempting to build link_test (this may fail):"
    COMMAND make link_test 2>&1 || echo "Link failed as expected with hidden visibility"
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS version_test_lib
)