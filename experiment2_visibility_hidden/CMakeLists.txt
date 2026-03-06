cmake_minimum_required(VERSION 3.16)
project(Experiment2_VisibilityHidden)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create shared library with visibility=hidden
add_library(user_lib SHARED user_lib.cpp logger.cpp)
target_include_directories(user_lib PUBLIC .)
target_compile_options(user_lib PRIVATE -fvisibility=hidden)

# Create executable with visibility=hidden
add_executable(main main.cpp logger.cpp)
target_link_libraries(main PRIVATE ${CMAKE_DL_LIBS})
target_include_directories(main PRIVATE .)
target_link_options(main PRIVATE)
target_compile_options(main PRIVATE -fvisibility=hidden)
