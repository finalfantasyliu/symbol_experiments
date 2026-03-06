#include <iostream>
#include <dlfcn.h>
#include <memory>
#include "logger.h"

/**
 * print_exported_symbols() - 檢查並顯示主程序導出的符號
 * 
 * 功能說明:
 * 1. 使用 dlopen(NULL, RTLD_LAZY) 獲取當前主程序的符號句柄
 * 2. 使用 dlsym() 查找特定符號
 * 3. 使用 dlerror() 獲取詳細的錯誤信息
 * 
 * 重要參數說明:
 * - dlopen(NULL, RTLD_LAZY):
 *   * NULL: 表示獲取主程序的符號表
 *   * RTLD_LAZY: 延遲綁定，只有在需要時才解析符號
 * 
 * - dlsym(handle, symbol_name):
 *   * handle: dlopen 返回的句柄
 *   * symbol_name: 要查找的符號名稱（C++ mangled name）
 *   * 返回值: 符號地址，失敗時返回 NULL
 * 
 * - dlerror(): 返回最後一次 dl* 函數調用的錯誤信息
 */
void print_exported_symbols() {
    std::cout << "\n=== EXPORTED SYMBOLS FROM MAIN ===\n";
    
    // 獲取主程序的符號句柄
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle to main executable: " << dlerror() << std::endl;
        return;
    }
    
    // 測試的符號列表（C++ mangled names）
    const char* symbols[] = {
        "_ZN6Logger7loader_E",    // Logger::loader_ (static member)
        "_ZN6Logger7engine_E",    // Logger::engine_ (static member)  
        "_ZN6Logger4edr_E",       // Logger::edr_ (static member)
        "main",                   // main function
        nullptr
    };
    
    // 遍歷所有符號並檢查是否可以找到
    for (int i = 0; symbols[i]; i++) {
        // 清除之前的錯誤
        dlerror();
        
        // 查找符號
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Symbol: " << symbols[i] << " -> " << sym << std::endl;
        } else {
            std::cout << "Symbol: " << symbols[i] << " -> NOT FOUND";
            if (error) {
                std::cout << " (error: " << error << ")";
            }
            std::cout << std::endl;
        }
    }
    
    dlclose(handle);
}

int main() {
    std::cout << "=== EXPERIMENT 1: BASIC SHARED_PTR ADDRESS TEST ===\n";
    
    // 在主程序中創建 Loader
    std::cout << "\n--- MAIN EXECUTABLE ---\n";
    auto loader = Logger::Loader();
    
    std::cout << "Loader shared_ptr address: " << &loader << std::endl;
    std::cout << "Loader shared_ptr value: " << loader.get() << std::endl;
    std::cout << "Loader shared_ptr use_count: " << loader.use_count() << std::endl;
    
    loader->Info("Loader initialized in executable");
    
    // 檢查主程序導出的符號
    print_exported_symbols();
    
    /**
     * dlopen() 動態加載共享庫
     * 
     * 參數說明:
     * - "./libuser_lib.so": 要加載的共享庫路徑
     * - RTLD_LAZY: 延遲綁定標誌
     *   * RTLD_LAZY: 延遲解析符號，只有在調用時才解析
     *   * RTLD_NOW: 立即解析所有符號
     *   * RTLD_GLOBAL: 使符號在全局符號表中可用
     *   * RTLD_LOCAL: 符號只在該共享庫內可用（默認）
     */
    std::cout << "\n--- LOADING SHARED LIBRARY ---\n";
    void* handle = dlopen("./libuser_lib.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return 1;
    }
    
    /**
     * dlsym() 獲取符號地址
     * 
     * 參數說明:
     * - handle: dlopen 返回的共享庫句柄
     * - "lib_print_info": 要查找的函數名稱
     *   * 使用 extern "C" 避免 C++ name mangling
     *   * 如果沒有 extern "C"，需要使用 mangled name
     * 
     * 返回值: 函數指針，需要轉換為正確的類型
     */
    typedef void (*lib_print_info_t)();
    lib_print_info_t lib_print_info = (lib_print_info_t) dlsym(handle, "lib_print_info");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol 'lib_print_info': " << dlsym_error << std::endl;
        dlclose(handle);
        return 1;
    }
    
    // 調用共享庫中的函數
    std::cout << "\n--- CALLING SHARED LIBRARY FUNCTION ---\n";
    lib_print_info();
    
    /**
     * dlclose() 關閉共享庫
     * 
     * 參數說明:
     * - handle: dlopen 返回的句柄
     * 
     * 注意事項:
     * - 關閉後，共享庫可能被卸載（如果引用計數為0）
     * - 之前獲取的函數指針可能失效
     * - 靜態變量可能被銷毀
     */
    std::cout << "\n--- CLOSING SHARED LIBRARY ---\n";
    dlclose(handle);
    
    return 0;
}