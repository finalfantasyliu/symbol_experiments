cmake_minimum_required(VERSION 3.16)
project(bsymbolic_ldpreload_experiment)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compile flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -g")

# Simple executable targets (basic test)
add_executable(target_normal target.cpp)
add_executable(target_bsymbolic target.cpp)
target_link_options(target_bsymbolic PRIVATE -Wl,-Bsymbolic)

# Injection library
add_library(inject SHARED inject.cpp)
set_target_properties(inject PROPERTIES POSITION_INDEPENDENT_CODE ON)

# Vulnerable shared libraries
add_library(vuln_normal SHARED libvuln.cpp)
set_target_properties(vuln_normal PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(vuln_bsymbolic SHARED libvuln.cpp)
set_target_properties(vuln_bsymbolic PROPERTIES 
    POSITION_INDEPENDENT_CODE ON
    LINK_FLAGS "-Wl,-Bsymbolic"
)

# Main executables that use shared libraries
add_executable(main_normal main_shared.cpp)
target_link_libraries(main_normal vuln_normal)

add_executable(main_bsymbolic main_shared.cpp)
target_link_libraries(main_bsymbolic vuln_bsymbolic)

# Custom test target
add_custom_target(run_test
    COMMAND ${CMAKE_COMMAND} -E echo "=== Testing executable injection basic test ==="
    COMMAND ${CMAKE_COMMAND} -E echo "Normal executable with LD_PRELOAD:"
    COMMAND ${CMAKE_COMMAND} -E env LD_PRELOAD=./libinject.so ./target_normal
    COMMAND ${CMAKE_COMMAND} -E echo "Bsymbolic executable with LD_PRELOAD:"
    COMMAND ${CMAKE_COMMAND} -E env LD_PRELOAD=./libinject.so ./target_bsymbolic
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "=== Testing shared library injection real test ==="
    COMMAND ${CMAKE_COMMAND} -E echo "Normal shared library with LD_PRELOAD:"
    COMMAND ${CMAKE_COMMAND} -E env LD_PRELOAD=./libinject.so ./main_normal
    COMMAND ${CMAKE_COMMAND} -E echo "Bsymbolic shared library with LD_PRELOAD:"
    COMMAND ${CMAKE_COMMAND} -E env LD_PRELOAD=./libinject.so ./main_bsymbolic
    COMMAND ${CMAKE_COMMAND} -E echo ""
    COMMAND ${CMAKE_COMMAND} -E echo "=== Baseline no injection ==="
    COMMAND ./main_normal
    COMMAND ./main_bsymbolic
    DEPENDS target_normal target_bsymbolic inject vuln_normal vuln_bsymbolic main_normal main_bsymbolic
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)