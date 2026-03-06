cmake_minimum_required(VERSION 3.16)
project(inline_odr_playground CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 讓共享庫能在執行檔旁直接被找到
set(CMAKE_BUILD_RPATH "$ORIGIN")
set(CMAKE_INSTALL_RPATH "$ORIGIN")

# 建置共享庫：把 header 內的 test() 編進來 + 覆蓋版函式
add_library(sharedclass SHARED
        testClass.hpp
        sharedClass.cpp
        export_func.cpp
)


target_compile_options(sharedclass PRIVATE -O0)

# 可執行檔（不 export 符號）
# add_executable(main_noexp app/main.cpp)
# target_link_libraries(main_noexp PRIVATE dl)

# 可執行檔（export 動態符號：對比觀察）
add_executable(main_rdynamic main.cpp testClass.hpp)
target_link_libraries(main_rdynamic PRIVATE dl)
#target_link_options(main_rdynamic PRIVATE -Wl,--export-dynamic)