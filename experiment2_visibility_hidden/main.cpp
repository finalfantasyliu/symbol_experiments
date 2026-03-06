#include <iostream>
#include <dlfcn.h>
#include <memory>
#include "logger.h"

/**
 * print_exported_symbols() - 測試 visibility=hidden 對符號導出的影響
 * 
 * 重要說明:
 * 1. -fvisibility=hidden 將所有符號默認設為隱藏
 * 2. 只有明確標記 __attribute__((visibility("default"))) 的符號才會導出
 * 3. -rdynamic 可能無法導出被隱藏的符號
 * 
 * 預期行為:
 * - 大部分符號應該顯示 "NOT FOUND"
 * - 只有明確設為 default visibility 的符號才可見
 */
void print_exported_symbols() {
    std::cout << "\n=== EXPORTED SYMBOLS (with visibility=hidden) ===\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle to main executable: " << dlerror() << std::endl;
        return;
    }
    
    const char* symbols[] = {
        "_ZN6Logger7loader_E",    // Logger::loader_ - 應該被隱藏
        "_ZN6Logger7engine_E",    // Logger::engine_ - 應該被隱藏
        "_ZN6Logger4edr_E",       // Logger::edr_ - 應該被隱藏
        "main",                   // main function - 可能被隱藏
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror();
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Symbol: " << symbols[i] << " -> " << sym << " (VISIBLE)" << std::endl;
        } else {
            std::cout << "Symbol: " << symbols[i] << " -> HIDDEN";
            if (error) {
                std::cout << " (error: " << error << ")";
            }
            std::cout << std::endl;
        }
    }
    
    dlclose(handle);
}

int main() {
    std::cout << "=== EXPERIMENT 2: VISIBILITY=HIDDEN SYMBOL EXPORT TEST ===\n";
    
    std::cout << "\n--- MAIN EXECUTABLE (with -fvisibility=hidden) ---\n";
    auto loader = Logger::Loader();
    
    std::cout << "Loader shared_ptr address: " << &loader << std::endl;
    std::cout << "Loader shared_ptr value: " << loader.get() << std::endl;
    std::cout << "Loader shared_ptr use_count: " << loader.use_count() << std::endl;
    
    loader->Info("Loader initialized in executable");
    
    // 測試符號導出情況
    print_exported_symbols();
    
    std::cout << "\n--- LOADING SHARED LIBRARY (with -fvisibility=hidden) ---\n";
    void* handle = dlopen("./libuser_lib.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return 1;
    }
    
    // 注意: lib_print_info 需要明確標記為 visible 才能找到
    typedef void (*lib_print_info_t)();
    lib_print_info_t lib_print_info = (lib_print_info_t) dlsym(handle, "lib_print_info");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol 'lib_print_info': " << dlsym_error << std::endl;
        std::cerr << "This is expected with visibility=hidden unless explicitly marked visible" << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n--- CALLING SHARED LIBRARY FUNCTION ---\n";
    lib_print_info();
    
    std::cout << "\n--- CLOSING SHARED LIBRARY ---\n";
    dlclose(handle);
    
    return 0;
}