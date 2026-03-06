cmake_minimum_required(VERSION 3.12)
project(SymbolAnalysis)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Hidden visibility configuration
set(HIDDEN_VISIBILITY_FLAGS "-fvisibility=hidden;-fvisibility-inlines-hidden")

# Create libraries with different visibility settings
add_library(hidden_symbols SHARED
    exception_types.cpp
    exception_types.h
)

target_compile_options(hidden_symbols PRIVATE ${HIDDEN_VISIBILITY_FLAGS})

set_target_properties(hidden_symbols PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

add_library(visible_symbols SHARED
    exception_types.cpp
    exception_types.h
)

target_compile_definitions(visible_symbols PRIVATE FORCE_VISIBLE_SYMBOLS)

set_target_properties(visible_symbols PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# Analysis tool
add_executable(analyze_symbols
    analyze_symbols.cpp
)

target_link_libraries(analyze_symbols ${CMAKE_DL_LIBS})

# Add custom targets for symbol analysis
add_custom_target(analyze_hidden
    COMMAND echo "=== Hidden Symbols Analysis ==="
    COMMAND echo "Static symbols:"
    COMMAND nm libhidden_symbols.so | grep "_ZTI.*Exception" || echo "No typeinfo symbols found"
    COMMAND echo "Dynamic symbols:"
    COMMAND nm -D libhidden_symbols.so | grep "_ZTI.*Exception" || echo "No typeinfo symbols found"
    COMMAND echo ""
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS hidden_symbols
)

add_custom_target(analyze_visible  
    COMMAND echo "=== Visible Symbols Analysis ==="
    COMMAND echo "Static symbols:"
    COMMAND nm libvisible_symbols.so | grep "_ZTI.*Exception" || echo "No typeinfo symbols found"
    COMMAND echo "Dynamic symbols:"
    COMMAND nm -D libvisible_symbols.so | grep "_ZTI.*Exception" || echo "No typeinfo symbols found"
    COMMAND echo ""
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS visible_symbols
)

add_custom_target(full_analysis
    COMMAND echo "=== Complete Symbol Visibility Analysis ==="
    COMMAND echo ""
    DEPENDS analyze_hidden analyze_visible
)