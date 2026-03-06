#include <iostream>
#include <dlfcn.h>
#include <memory>
#include <link.h>
#include <elf.h>
#include <string.h>
#include "logger.h"

/**
 * print_exported_symbols() - 檢查 inline symbols 的導出情況
 * 
 * 重要測試點:
 * 1. C++17 inline static variable 的符號類型
 * 2. inline function 的符號可見性
 * 3. GNU_UNIQUE_SYMBOL 的生成
 */
void print_exported_symbols() {
    std::cout << "\n=== EXPORTED SYMBOLS ANALYSIS ===\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle to main executable: " << dlerror() << std::endl;
        return;
    }
    
    // 測試各種 inline symbols
    const char* symbols[] = {
        "_ZN6Logger7loader_E",                    // static member (regular)
        "_ZN6Logger7engine_E",                    // static member (regular)
        "_ZN6Logger14global_counterE",            // inline static variable (should be 'u' type)
        "_ZN6Logger17increment_counterEv",        // inline static function
        "_ZN6Logger26dangerous_shared_operationEv", // inline static function with local static
        "main",
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror(); // Clear previous errors
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Symbol: " << symbols[i] << " -> " << sym << " (FOUND)" << std::endl;
        } else {
            std::cout << "Symbol: " << symbols[i] << " -> NOT FOUND";
            if (error) {
                std::cout << " (" << error << ")";
            }
            std::cout << std::endl;
        }
    }
    
    dlclose(handle);
}

/**
 * analyze_symbol_types() - 使用 objdump 風格分析符號類型
 * 
 * 符號類型說明:
 * - 'u': unique global (GNU_UNIQUE_SYMBOL) - C++17 inline variables
 * - 'w': weak symbol - template instantiations, inline functions
 * - 'l': local symbol - function-local statics
 * - 'g': global symbol - regular global variables
 */
void analyze_symbol_types() {
    std::cout << "\n=== SYMBOL TYPE ANALYSIS ===\n";
    std::cout << "Use 'objdump -t ./main | grep -E \"(global_counter|increment_counter|dangerous)\"' to see:\n";
    std::cout << "- 'u' type: GNU_UNIQUE_SYMBOL (inline variables)\n";
    std::cout << "- 'w' type: weak symbol (inline functions)\n";
    std::cout << "- 'l' type: local symbol (function-local statics)\n";
}

int main() {
    std::cout << "=== EXPERIMENT 3: INLINE FUNCTION/VARIABLE SYMBOL SHARING TEST ===\n";
    
#ifdef VISIBILITY_HIDDEN
    std::cout << "Compiled with -fvisibility=hidden\n";
#else
    std::cout << "Compiled without visibility restrictions\n";
#endif

#ifdef VISIBILITY_INLINE_HIDDEN
std::cout<<"Compiled with -fvisibility=inline-hidden\n";
#else
std::cout<<"Compiled without inline visibility restrictions\n";
#endif
    
    std::cout << "\n--- TESTING INLINE SYMBOLS IN MAIN EXECUTABLE ---\n";
    
    // 創建基本 logger
    auto loader = Logger::Loader();
    loader->Info("Loader initialized in executable");
    
    // 測試 inline variables 和 functions
    std::cout << "\n--- Testing C++17 inline static variable ---\n";
    Logger::increment_counter();  // Should increment to 1
    Logger::increment_counter();  // Should increment to 2
    
    std::cout << "\n--- Testing inline function with local static ---\n";
    Logger::dangerous_shared_operation();  // Create static pointer
    Logger::dangerous_shared_operation();  // Modify static pointer
    
    // 分析符號導出情況
    print_exported_symbols();

    // 加載並測試共享庫
    std::cout << "\n--- LOADING SHARED LIBRARY ---\n";
    void* handle = dlopen("./libuser_lib.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return 1;
    }
    
    typedef void (*lib_print_info_t)();
    lib_print_info_t lib_print_info = (lib_print_info_t) dlsym(handle, "lib_print_info");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol 'lib_print_info': " << dlsym_error << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n--- CALLING SHARED LIBRARY FUNCTION ---\n";
    lib_print_info();
    
    std::cout << "\n--- CLOSING SHARED LIBRARY ---\n";
    dlclose(handle);
    
    std::cout << "\n--- TESTING INLINE SYMBOLS AFTER DLCLOSE ---\n";
    Logger::increment_counter();  // Should continue from previous count if truly shared
    Logger::dangerous_shared_operation();  // Should continue from previous state
    
    // 測試潛在的 segfault 場景（已註釋以避免崩潰）
   // std::cout << "\n--- POTENTIAL SEGFAULT TEST (DISABLED) ---\n";
   // std::cout << "Note: Cleanup callback test is disabled to prevent segfault\n";
    //std::cout << "In a real scenario, calling cleanup after dlclose would cause segfault\n";
    // Logger::CallCleanup(); // This would cause segfault if callback points to unloaded library
    
    return 0;
}