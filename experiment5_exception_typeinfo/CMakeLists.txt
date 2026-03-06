cmake_minimum_required(VERSION 3.12)
project(ExceptionTypeInfoExperiment)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Test with hidden visibility to reproduce the RTTI issue
# Note: We'll control this per target to show the difference
set(HIDDEN_VISIBILITY_FLAGS "-fvisibility=hidden;-fvisibility-inlines-hidden")

# Add debug information for better analysis
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

# Enable RTTI (this is usually on by default, but let's be explicit)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -frtti")

# Create shared library that throws custom exceptions
add_library(exception_thrower SHARED
    exception_lib.cpp
    exception_lib.h
)

# Apply hidden visibility to the shared library only
target_compile_options(exception_thrower PRIVATE ${HIDDEN_VISIBILITY_FLAGS})

# Main executable that tries to catch the exceptions
add_executable(main
    main.cpp
)

# Link the shared library
target_link_libraries(main 
    exception_thrower
    ${CMAKE_DL_LIBS}
)

# Enable position independent code for shared library
set_target_properties(exception_thrower PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# For comparison, also create a version with visible symbols
add_library(exception_thrower_visible SHARED
    exception_lib.cpp
    exception_lib.h
)

# Don't apply hidden visibility to this version
target_compile_definitions(exception_thrower_visible PRIVATE FORCE_VISIBLE_SYMBOLS)

add_executable(main_visible
    main.cpp
)

target_link_libraries(main_visible 
    exception_thrower_visible
    ${CMAKE_DL_LIBS}
)

target_compile_definitions(main_visible PRIVATE USE_VISIBLE_LIB)

set_target_properties(exception_thrower_visible PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Create a runtime test executable that demonstrates the issue
add_executable(runtime_test
    main_runtime_test.cpp
)

target_link_libraries(runtime_test ${CMAKE_DL_LIBS})

# Add the new test executables
add_executable(real_failure_test
    main_real_failure.cpp
)

target_link_libraries(real_failure_test ${CMAKE_DL_LIBS})

add_executable(terminate_test
    main_terminate_test.cpp
)

target_link_libraries(terminate_test 
    exception_thrower_visible
    ${CMAKE_DL_LIBS}
)

# Add aggressive terminate tests
add_executable(force_terminate_test
    force_terminate_test.cpp
)

target_link_libraries(force_terminate_test ${CMAKE_DL_LIBS})

add_executable(isolated_dlopen_test
    isolated_dlopen_test.cpp
)

target_link_libraries(isolated_dlopen_test ${CMAKE_DL_LIBS})