#include <iostream>
#include <dlfcn.h>
#include <memory>
#include "logger.h"

/**
 * analyze_symbol_differences() - 分析不同類型靜態變量的符號差異
 * 
 * 這個函數提供分析指導，展示如何使用 objdump 檢查符號類型差異
 */
void analyze_symbol_differences() {
    std::cout << "\n========== SYMBOL ANALYSIS GUIDE ==========\n";
    std::cout << "Use these commands to analyze symbol differences:\n\n";
    
    std::cout << "1. Check inline variable symbols (should be 'u' type):\n";
    std::cout << "   objdump -t ./main | grep inline_counter\n";
    std::cout << "   objdump -t ./libuser_lib.so | grep inline_counter\n\n";
    
    std::cout << "2. Check template static symbols (should be 'l' type):\n";
    std::cout << "   objdump -t ./main | grep Template\n";
    std::cout << "   objdump -t ./libuser_lib.so | grep Template\n\n";
    
    std::cout << "3. Check all static symbols:\n";
    std::cout << "   nm -D ./main | grep -E '(inline|Template|nonTemplate)'\n";
    std::cout << "   nm -D ./libuser_lib.so | grep -E '(inline|Template|nonTemplate)'\n\n";
    
    std::cout << "EXPECTED SYMBOL TYPES:\n";
    std::cout << "- 'u': unique (GNU_UNIQUE_SYMBOL) - C++17 inline variables\n";
    std::cout << "- 'l': local - template statics, function-local statics\n";
    std::cout << "- 'w': weak - inline functions, template functions\n";
    std::cout << "- 'g': global - regular global variables\n";
    std::cout << "==========================================\n\n";
}

/**
 * test_inline_variables() - 測試 C++17 inline static variables
 * 
 * 預期行為: 
 * - 應該產生 GNU_UNIQUE_SYMBOL
 * - 跨模組共享同一實例
 * - 地址在所有模組中相同
 */
void test_inline_variables() {
    std::cout << "========== TESTING C++17 INLINE VARIABLES ==========\n";
    
    Logger::increment_inline_counter();  // Should be 1
    Logger::increment_inline_counter();  // Should be 2
    
    Logger::inline_shared_operation();   // Create static pointer
    Logger::inline_shared_operation();   // Modify static pointer
}

/**
 * test_template_statics() - 測試 template 中的 static variables
 * 
 * 預期行為:
 * - 應該產生 local symbols
 * - 每個模組有獨立的實例
 * - 地址在不同模組中不同
 */
void test_template_statics() {
    std::cout << "\n========== TESTING TEMPLATE STATIC VARIABLES ==========\n";
    
    // Template class static variables
    auto& instance1 = TemplateWithStatic<TestClass>::getInstance();
    TemplateWithStatic<TestClass>::getCounter();
    TemplateWithStatic<TestClass>::getCounter();
    TemplateWithStatic<TestClass>::templateStaticOperation();
    TemplateWithStatic<TestClass>::templateStaticOperation();
    
    // Template function static variables
    templateFunction<TypeA>();
    templateFunction<TypeA>();
    templateFunction<TypeB>();  // Different type, should have separate static
    templateFunction<TypeB>();
}

/**
 * test_non_template_comparison() - 測試非模板對照組
 */
void test_non_template_comparison() {
    std::cout << "\n========== TESTING NON-TEMPLATE COMPARISON ==========\n";
    
    auto& instance = NonTemplateWithStatic::getInstance();
    NonTemplateWithStatic::getCounter();
    NonTemplateWithStatic::getCounter();
    
    nonTemplateFunction();
    nonTemplateFunction();
}

int main() {
    std::cout << "=== EXPERIMENT 4: TEMPLATE STATIC vs INLINE VARIABLE COMPARISON ===\n";
    
    // 創建基本 logger
    auto loader = Logger::Loader();
    loader->Info("Starting template vs inline variable experiment");
    
    // 分析符號差異的指導
    analyze_symbol_differences();
    
    // 測試各種類型的靜態變量
    test_inline_variables();
    test_template_statics();
    test_non_template_comparison();
    
    std::cout << "\n--- LOADING SHARED LIBRARY FOR COMPARISON ---\n";
    void* handle = dlopen("./libuser_lib.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return 1;
    }
    
    typedef void (*lib_test_all_t)();
    lib_test_all_t lib_test_all = (lib_test_all_t) dlsym(handle, "lib_test_all");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol 'lib_test_all': " << dlsym_error << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n--- CALLING SHARED LIBRARY TESTS ---\n";
    lib_test_all();
    
    dlclose(handle);
    
    std::cout << "\n--- TESTING AFTER DLCLOSE ---\n";
    std::cout << "Testing if inline variables maintained state:\n";
    test_inline_variables();
    
    std::cout << "\nTesting if template statics maintained state:\n";
    test_template_statics();
    
    std::cout << "\nTesting if non-template statics maintained state:\n";
    test_non_template_comparison();
    
    std::cout << "\n========== EXPERIMENT COMPLETED ==========\n";
    std::cout << "Key observations:\n";
    std::cout << "1. Inline variables should show SHARED behavior (continuous counting)\n";
    std::cout << "2. Template statics should show SEPARATE behavior (independent counting)\n";
    std::cout << "3. Address differences reveal the underlying mechanism\n";
    std::cout << "4. Use objdump commands above to verify symbol types\n";
    
    return 0;
}