#include <iostream>
#include <memory>
#include <dlfcn.h>
#include "logger.h"

/**
 * dangerous_callback() - 演示 dlclose 後調用的危險性
 * 
 * 重要警告:
 * 1. 這個函數位於共享庫的地址空間
 * 2. dlclose 後，此函數的代碼可能被卸載
 * 3. 如果主程序保存此函數指針並在 dlclose 後調用，會導致 segfault
 */
void dangerous_callback() {
    std::cout << "This callback is in shared library memory!" << std::endl;
    std::cout << "Calling this after dlclose() would cause SEGMENTATION FAULT" << std::endl;
}

void check_symbols_from_lib() {
    std::cout << "\n=== SYMBOLS VISIBLE FROM SHARED LIBRARY ===\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle from shared library: " << dlerror() << std::endl;
        return;
    }
    
    const char* symbols[] = {
        "_ZN6Logger7loader_E",                    // regular static member
        "_ZN6Logger7engine_E",                    // regular static member
        "_ZN6Logger14global_counterE",            // C++17 inline static variable
        "_ZN6Logger17increment_counterEv",        // inline static function
        "main",
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror();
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

extern "C" {
    /**
     * lib_print_info() - 共享庫的主測試函數
     * 
     * 測試重點:
     * 1. inline static variable 是否跨模組共享
     * 2. inline function 是否使用相同的實現
     * 3. function-local static 的共享行為
     */
 __attribute__((visibility("default")))
    void lib_print_info() {
        std::cout << "=== SHARED LIBRARY: INLINE SYMBOL TESTS ===\n";
        
        // 創建 Engine logger
        auto engine = Logger::Engine();
        engine->Debug("Engine initialized in shared library");
        
        std::cout << "\n--- Testing inline symbols in shared library ---\n";
        
        // 測試 C++17 inline static variable
        // 關鍵問題: 這會繼續主程序的計數，還是重新開始？
        std::cout << "Testing C++17 inline static variable from shared lib:\n";
        Logger::increment_counter();  // 如果共享，應該是 3
        Logger::increment_counter();  // 如果共享，應該是 4
        
        // 測試 inline function 中的 local static
        std::cout << "\nTesting inline function local static from shared lib:\n";
        Logger::dangerous_shared_operation();  // 如果共享，應該繼續修改同一個指針
        Logger::dangerous_shared_operation();  
        
        // 檢查符號可見性
        check_symbols_from_lib();
        
        // 設置危險的回調（演示 segfault 風險）
        std::cout << "\n--- Setting up dangerous callback (for segfault demo) ---\n";
      //  Logger::SetCleanupCallback(dangerous_callback);
        std::cout << "Dangerous callback set (points to shared library code)" << std::endl;
        std::cout << "WARNING: Calling this after dlclose() will cause segfault!" << std::endl;
        
        std::cout << "Shared library function completed" << std::endl;
    }
}