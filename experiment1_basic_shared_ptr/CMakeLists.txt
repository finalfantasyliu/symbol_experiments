cmake_minimum_required(VERSION 3.16)
project(Experiment1_BasicSharedPtr)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create shared library that compiles logger.cpp
add_library(user_lib SHARED user_lib.cpp logger.cpp)
target_include_directories(user_lib PUBLIC .)

# Create executable that compiles logger.cpp and uses dlopen
add_executable(main main.cpp logger.cpp)
target_link_libraries(main PRIVATE ${CMAKE_DL_LIBS})
target_include_directories(main PRIVATE .)
target_link_options(main PRIVATE -rdynamic)