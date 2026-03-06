cmake_minimum_required(VERSION 3.16)
project(Experiment3_InlineSymbols)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Test both scenarios: with and without visibility=hidden
option(USE_VISIBILITY_HIDDEN "Use -fvisibility=hidden" OFF)
option(USE_INLINE_HIDDEN "Use inline hidden symbols" OFF)

# Create shared library
add_library(user_lib SHARED user_lib.cpp logger.cpp)
target_include_directories(user_lib PUBLIC .)

# Create executable
add_executable(main main.cpp logger.cpp)
target_link_libraries(main PRIVATE ${CMAKE_DL_LIBS})
target_include_directories(main PRIVATE .)
target_link_options(main PRIVATE -rdynamic)

# Apply visibility settings if requested
if(USE_VISIBILITY_HIDDEN)
    target_compile_options(user_lib PRIVATE -fvisibility=hidden)
    target_compile_options(main PRIVATE -fvisibility=hidden)
    target_compile_definitions(main PRIVATE VISIBILITY_HIDDEN)
endif()

if(USE_INLINE_HIDDEN)
    target_compile_definitions(user_lib PRIVATE  VISIBILITY_INLINE_HIDDEN)
    target_compile_definitions(main PRIVATE  VISIBILITY_INLINE_HIDDEN)
endif ()