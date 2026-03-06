cmake_minimum_required(VERSION 3.12)
project(RuntimeTypeInfoComparison)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create shared library with visible symbols for runtime testing
add_library(typeinfo_lib SHARED
    typeinfo_lib.cpp
    typeinfo_lib.h
)

set_target_properties(typeinfo_lib PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# C interface library for safer dlopen testing
add_library(typeinfo_c_lib SHARED
    typeinfo_c_lib.cpp
    typeinfo_c_lib.h
)

set_target_properties(typeinfo_c_lib PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Main comparison test
add_executable(typeinfo_comparison
    main.cpp
)

target_link_libraries(typeinfo_comparison 
    typeinfo_lib
    ${CMAKE_DL_LIBS}
)

# Dynamic loading test
add_executable(dlopen_typeinfo_test
    dlopen_test.cpp
)

target_link_libraries(dlopen_typeinfo_test ${CMAKE_DL_LIBS})

# Address comparison utility
add_executable(address_analyzer
    address_analyzer.cpp
)

target_link_libraries(address_analyzer 
    typeinfo_lib
    ${CMAKE_DL_LIBS}
)