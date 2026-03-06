cmake_minimum_required(VERSION 3.10)
project(StaticVariableLifecycleExperiment)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable debug symbols and verbose output
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_VERBOSE_MAKEFILE ON)

# Base compilation flags
set(BASE_CXX_FLAGS "-g;-O0;-fPIC;-fvisibility-inlines-hidden;-Wl,--build-id;-Wl,--gc-sections")

# Include directory for shared headers
include_directories(shared)

# ===== LIBRARY 1: Default build (with GNU unique symbols) =====
add_library(foo_global SHARED 
    shared/foo.cpp
)

add_library(foo_global_2 SHARED 
    shared/foo.cpp  
)

target_compile_options(foo_global PRIVATE ${BASE_CXX_FLAGS})
target_compile_options(foo_global_2 PRIVATE ${BASE_CXX_FLAGS})

# ===== LIBRARY 2: With version script (symbol visibility control) =====
add_library(foo_global_lib2 SHARED 
    shared/foo.cpp
)

add_library(foo_global_2_lib2 SHARED 
    shared/foo.cpp
)

target_compile_options(foo_global_lib2 PRIVATE ${BASE_CXX_FLAGS})
target_compile_options(foo_global_2_lib2 PRIVATE ${BASE_CXX_FLAGS})

# Apply version script to lib2 libraries
set_target_properties(foo_global_lib2 PROPERTIES 
    LINK_FLAGS "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/lib_2/foo.exp"
)
set_target_properties(foo_global_2_lib2 PROPERTIES 
    LINK_FLAGS "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/lib_2/foo.exp"  
)

# ===== LIBRARY 3: With -fno-gnu-unique flag =====
add_library(foo_global_lib3 SHARED 
    shared/foo.cpp
)

add_library(foo_global_2_lib3 SHARED 
    shared/foo.cpp
)

target_compile_options(foo_global_lib3 PRIVATE ${BASE_CXX_FLAGS} -fno-gnu-unique)
target_compile_options(foo_global_2_lib3 PRIVATE ${BASE_CXX_FLAGS} -fno-gnu-unique)

# ===== MAIN PROGRAM =====
add_executable(prog 
    prog/main.cpp
)

target_link_libraries(prog dl)
target_compile_options(prog PRIVATE -g -O0)

# Apply version script to main program
set_target_properties(prog PROPERTIES 
    LINK_FLAGS "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/prog/prog.exp"
)

# ===== CUSTOM TARGETS FOR TESTING =====

# Test 1: Default GNU unique behavior
add_custom_target(test_default
    COMMAND echo "=== Testing Default GNU Unique Behavior ==="
    COMMAND echo "Testing without early initialization (should crash on third round):"
    COMMAND ./prog ./libfoo_global.so ./libfoo_global_2.so false || echo "Expected crash occurred"
    COMMAND echo ""
    COMMAND echo "Testing with early initialization (should work):"  
    COMMAND ./prog ./libfoo_global.so ./libfoo_global_2.so true
    DEPENDS prog foo_global foo_global_2
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Test 2: Version script behavior  
add_custom_target(test_version_script
    COMMAND echo "=== Testing Version Script Behavior ==="
    COMMAND echo "Testing without early initialization:"
    COMMAND ./prog ./libfoo_global_lib2.so ./libfoo_global_2_lib2.so false || echo "Expected crash occurred"
    COMMAND echo ""
    COMMAND echo "Testing with early initialization:"
    COMMAND ./prog ./libfoo_global_lib2.so ./libfoo_global_2_lib2.so true
    DEPENDS prog foo_global_lib2 foo_global_2_lib2
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Test 3: No GNU unique behavior
add_custom_target(test_no_gnu_unique  
    COMMAND echo "=== Testing -fno-gnu-unique Behavior ==="
    COMMAND echo "Testing without early initialization:"
    COMMAND ./prog ./libfoo_global_lib3.so ./libfoo_global_2_lib3.so false || echo "Expected crash occurred" 
    COMMAND echo ""
    COMMAND echo "Testing with early initialization:"
    COMMAND ./prog ./libfoo_global_lib3.so ./libfoo_global_2_lib3.so true
    DEPENDS prog foo_global_lib3 foo_global_2_lib3
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Test all variants
add_custom_target(test_all
    DEPENDS test_default test_version_script test_no_gnu_unique
)

# Analyze symbols in libraries
add_custom_target(analyze_symbols
    COMMAND echo "=== Analyzing Symbols in Libraries ==="
    COMMAND echo "Default library symbols:"
    COMMAND nm -D libfoo_global.so | grep -E "UNIQUE|GLOBAL|WEAK" || true
    COMMAND echo ""
    COMMAND echo "Version script library symbols:"  
    COMMAND nm -D libfoo_global_lib2.so | grep -E "UNIQUE|GLOBAL|WEAK" || true
    COMMAND echo ""
    COMMAND echo "No GNU unique library symbols:"
    COMMAND nm -D libfoo_global_lib3.so | grep -E "UNIQUE|GLOBAL|WEAK" || true
    DEPENDS foo_global foo_global_lib2 foo_global_lib3
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)
