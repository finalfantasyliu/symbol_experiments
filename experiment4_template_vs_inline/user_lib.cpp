#include <iostream>
#include <memory>
#include <dlfcn.h>
#include "logger.h"

/**
 * test_inline_in_lib() - 在共享庫中測試 inline variables
 * 
 * 關鍵測試點:
 * 1. inline_counter 是否延續主程序的計數
 * 2. inline_shared_operation 是否操作同一個指針
 * 3. 地址是否與主程序相同
 */
void test_inline_in_lib() {
    std::cout << "\n--- SHARED LIB: Testing C++17 inline variables ---\n";
    
    Logger::increment_inline_counter();  // 如果共享，應該是 3
    Logger::increment_inline_counter();  // 如果共享，應該是 4
    
    Logger::inline_shared_operation();   // 如果共享，應該繼續修改同一指針
    Logger::inline_shared_operation();   
}

/**
 * test_template_in_lib() - 在共享庫中測試 template statics
 * 
 * 關鍵測試點:
 * 1. template static variables 是否重新開始計數
 * 2. 地址是否與主程序不同
 * 3. 是否有獨立的實例
 */
void test_template_in_lib() {
    std::cout << "\n--- SHARED LIB: Testing template static variables ---\n";
    
    // 測試同樣的模板實例化
    auto& instance1 = TemplateWithStatic<TestClass>::getInstance();
    TemplateWithStatic<TestClass>::getCounter();
    TemplateWithStatic<TestClass>::getCounter();
    TemplateWithStatic<TestClass>::templateStaticOperation();
    TemplateWithStatic<TestClass>::templateStaticOperation();
    
    // 測試 template functions
    templateFunction<TypeA>();
    templateFunction<TypeA>();
    templateFunction<TypeB>();
    templateFunction<TypeB>();
}

/**
 * test_non_template_in_lib() - 在共享庫中測試非模板對照組
 */
void test_non_template_in_lib() {
    std::cout << "\n--- SHARED LIB: Testing non-template statics ---\n";
    
    auto& instance = NonTemplateWithStatic::getInstance();
    NonTemplateWithStatic::getCounter();
    NonTemplateWithStatic::getCounter();
    
    nonTemplateFunction();
    nonTemplateFunction();
}

/**
 * analyze_symbol_visibility_in_lib() - 從共享庫分析符號可見性
 */
void analyze_symbol_visibility_in_lib() {
    std::cout << "\n--- SHARED LIB: Analyzing symbol visibility ---\n";
    
    void* handle = dlopen(NULL, RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot get handle from shared library: " << dlerror() << std::endl;
        return;
    }
    
    // 測試重要符號的可見性
    const char* symbols[] = {
        "_ZN6Logger14inline_counterE",           // inline variable (should be visible)
        "_ZN6Logger25increment_inline_counterEv", // inline function
        "main",                                  // main function
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror();
        void* sym = dlsym(handle, symbols[i]);
        const char* error = dlerror();
        
        if (sym) {
            std::cout << "Shared lib sees: " << symbols[i] << " -> " << sym << std::endl;
        } else {
            std::cout << "Shared lib can't see: " << symbols[i];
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
     * lib_test_all() - 共享庫的主測試函數
     * 
     * 執行所有測試並比較結果
     */
    void lib_test_all() {
        std::cout << "========== SHARED LIBRARY: COMPREHENSIVE TESTS ==========\n";
        
        // 創建 Engine logger
        auto engine = Logger::Engine();
        engine->Debug("Starting comprehensive tests in shared library");
        
        // 執行所有測試
        test_inline_in_lib();
        test_template_in_lib();  
        test_non_template_in_lib();
        analyze_symbol_visibility_in_lib();
        
        std::cout << "\n--- SHARED LIB: Key Observations ---\n";
        std::cout << "Look for these patterns:\n";
        std::cout << "1. INLINE variables: Should continue counting from main (3,4...)\n";
        std::cout << "2. TEMPLATE statics: Should start fresh (1,1... - independent)\n";
        std::cout << "3. Address comparison: Inline=same, Template=different\n";
        
        std::cout << "Shared library tests completed\n";
    }
}