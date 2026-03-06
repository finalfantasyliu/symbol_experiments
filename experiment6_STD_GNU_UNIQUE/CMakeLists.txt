cmake_minimum_required(VERSION 3.10)
project(STD_GNU_UNIQUE_Experiment)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable debug symbols and verbose output
set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_VERBOSE_MAKEFILE ON)
option(BUILD_SHARED_LIBS_HIDDEN_1 "Build shared libraries 1 with hidden visibility" OFF)
option(BUILD_SHARED_LIBS_HIDDEN_2 "Build shared libraries 2 with hidden visibility" OFF)
# Base compilation flags
set(BASE_CXX_FLAGS "-g;-O0;-fPIC")

# Create shared library
add_library(test SHARED 
    shared_code.cpp
    library.cpp
)

# Create second shared library
add_library(test2 SHARED 
    shared_code.cpp
    library2.cpp
)

# Create executable that links with shared_code.cpp
add_executable(main
    main.cpp
    shared_code.cpp
)

# Link with dl library for dlopen
target_link_libraries(main dl)


if(BUILD_SHARED_LIBS_HIDDEN_1)
    target_compile_options(test PRIVATE ${BASE_CXX_FLAGS} -fvisibility=hidden)
else()
    target_compile_options(test PRIVATE ${BASE_CXX_FLAGS})
endif ()




# Set base flags for all targets
if(BUILD_SHARED_LIBS_HIDDEN_2)
    target_compile_options(test2 PRIVATE ${BASE_CXX_FLAGS} -fvisibility=hidden)
else()
target_compile_options(test2 PRIVATE ${BASE_CXX_FLAGS})
endif ()





