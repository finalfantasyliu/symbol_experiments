cmake_minimum_required(VERSION 3.12)
project(LinkFailureDemo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Hidden visibility flags - this causes the issue
set(HIDDEN_VISIBILITY_FLAGS "-fvisibility=hidden;-fvisibility-inlines-hidden")

# Create shared library with hidden typeinfo
add_library(exception_lib SHARED
    exception_lib.cpp
    exception_lib.h
)

# Apply hidden visibility to the library only
target_compile_options(exception_lib PRIVATE ${HIDDEN_VISIBILITY_FLAGS})

set_target_properties(exception_lib PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Main program that tries to link against hidden library
# This WILL FAIL to demonstrate the link-time issue
add_executable(link_failure_demo
    main.cpp
)

target_link_libraries(link_failure_demo 
    exception_lib
    ${CMAKE_DL_LIBS}
)

# For comparison - a working version with visible symbols
add_library(exception_lib_visible SHARED
    exception_lib.cpp
    exception_lib.h
)

target_compile_definitions(exception_lib_visible PRIVATE FORCE_VISIBLE_SYMBOLS)

set_target_properties(exception_lib_visible PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

add_executable(working_demo
    main.cpp
)

target_link_libraries(working_demo 
    exception_lib_visible
    ${CMAKE_DL_LIBS}
)

target_compile_definitions(working_demo PRIVATE USE_VISIBLE_LIB)