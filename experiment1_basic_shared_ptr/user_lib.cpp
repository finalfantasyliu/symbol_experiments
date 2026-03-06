#include <iostream>
#include <memory>
#include <dlfcn.h>
#include "logger.h"

/**
 * check_symbols_from_lib() - 從共享庫中檢查主程序的符號可見性
 * 
 * 功能說明:
 * 這個函數演示了共享庫如何通過 dlopen(NULL) 訪問主程序的符號。
 * 
 * 重要概念:
 * - dlopen(NULL): 在共享庫中調用時，獲取整個程序的符號表
 * - 包括主程序和所有已載入的共享庫的符號
 * - 符號可見性受到 -rdynamic 和 visibility 設定的影響
 */
void check_symbols_from_lib() {
    std::cout << "\n=== SYMBOLS VISIBLE FROM SHARED LIBRARY ===\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle from shared library: " << dlerror() << std::endl;
        return;
    }
    
    const char* symbols[] = {
        "_ZN6Logger7loader_E",  // Logger::loader_
        "_ZN6Logger7engine_E",  // Logger::engine_
        "main",                 // main function
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror(); // Clear any existing error
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Shared lib sees symbol: " << symbols[i] << " -> " << sym << std::endl;
        } else {
            std::cout << "Shared lib can't see symbol: " << symbols[i];
            if (error) {
                std::cout << " (" << error << ")";
            }
            std::cout << std::endl;
        }
    }
    
    dlclose(handle);
}

/**
 * extern "C" 塊的用途:
 * 
 * 1. 防止 C++ name mangling
 *    - C++ 編譯器會對函數名進行修飾（mangling）
 *    - extern "C" 確保函數名保持原樣
 *    - 這樣 dlsym 可以直接使用函數名查找
 * 
 * 2. 符號導出
 *    - 確保函數在共享庫中可見
 *    - 可以被 dlsym 找到並調用
 */
extern "C" {
    /**
     * lib_print_info() - 共享庫的主要測試函數
     * 
     * 功能說明:
     * 1. 在共享庫中創建 Engine logger
     * 2. 顯示 shared_ptr 的詳細信息
     * 3. 檢查能否看到主程序的符號
     * 
     * 預期行為:
     * - 如果符號共享: Engine 能看到主程序創建的 Loader
     * - 如果符號隔離: Engine 看不到 Loader（顯示 nullptr）
     */
    void lib_print_info() {


        check_symbols_from_lib();
        std::cout << "=== SHARED LIBRARY EXECUTION ===\n";
        
        // 在共享庫中創建 Engine logger
        auto engine = Logger::Engine();
        
        std::cout << "Engine shared_ptr address: " << &engine << std::endl;
        std::cout << "Engine shared_ptr value: " << engine.get() << std::endl;
        std::cout << "Engine shared_ptr use_count: " << engine.use_count() << std::endl;
        
        engine->Debug("Engine initialized in shared library");
        
        // 檢查共享庫能看到哪些主程序的符號

        
        std::cout << "Shared library execution completed" << std::endl;
    }
}