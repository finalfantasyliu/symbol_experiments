#include <iostream>
#include <memory>
#include <dlfcn.h>
#include "logger.h"

void check_symbols_from_lib() {
    std::cout << "\n=== SYMBOLS VISIBLE FROM SHARED LIBRARY (visibility=hidden) ===\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle from shared library: " << dlerror() << std::endl;
        return;
    }
    
    const char* symbols[] = {
        "_ZN6Logger7loader_E",  // 應該不可見（hidden）
        "_ZN6Logger7engine_E",  // 應該不可見（hidden）
        "main",                 // 應該不可見（hidden）
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror();
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Shared lib sees symbol: " << symbols[i] << " -> " << sym << " (LEAKED!)" << std::endl;
        } else {
            std::cout << "Shared lib can't see symbol: " << symbols[i] << " (PROPERLY HIDDEN)";
            if (error) {
                std::cout << " (" << error << ")";
            }
            std::cout << std::endl;
        }
    }
    
    dlclose(handle);
}

/**
 * 重要: visibility=hidden 的影響
 * 
 * 1. extern "C" 函數也會被隱藏，除非明確標記
 * 2. 需要 __attribute__((visibility("default"))) 來導出函數
 * 3. 這確保了真正的符號隔離
 */
extern "C" {
    /**
     * __attribute__((visibility("default"))) 的作用:
     * 
     * 1. 明確標記這個函數應該在共享庫中可見
     * 2. 覆蓋 -fvisibility=hidden 的默認行為
     * 3. 確保 dlsym 能找到這個符號
     */
    __attribute__((visibility("default"))) void lib_print_info() {
        std::cout << "=== SHARED LIBRARY EXECUTION (visibility=hidden) ===\n";
        // 檢查符號可見性 - 應該看不到主程序的符號
        check_symbols_from_lib();
        auto engine = Logger::Engine();
        
        std::cout << "Engine shared_ptr address: " << &engine << std::endl;
        std::cout << "Engine shared_ptr value: " << engine.get() << std::endl;
        std::cout << "Engine shared_ptr use_count: " << engine.use_count() << std::endl;
        
        engine->Debug("Engine initialized in shared library");
        

        
        std::cout << "Shared library execution completed" << std::endl;
    }
}