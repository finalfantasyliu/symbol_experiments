#define _GNU_SOURCE
#include <iostream>
#include <dlfcn.h>
#include <memory>
#include "logger.h"

/**
 * print_exported_symbols() - Test symbol visibility from different namespaces
 * 
 * Key differences:
 * 1. dlopen(RTLD_GLOBAL) - symbols become globally visible
 * 2. dlmopen(LM_ID_NEWLM) - creates isolated namespace
 * 3. -rdynamic allows executable symbols to be interposed
 * 
 * Expected behavior:
 * - dlopen should allow symbol interposition
 * - dlmopen should create isolated namespace preventing interposition
 */
void print_exported_symbols_from_handle(void* handle, const char* namespace_name) {
    std::cout << "\n=== EXPORTED SYMBOLS FROM " << namespace_name << " ===\n";
    
    if (!handle) {
        std::cout << "Invalid handle for " << namespace_name << std::endl;
        return;
    }
    
    const char* symbols[] = {
        "_ZN6Logger7loader_E",    // Logger::loader_
        "_ZN6Logger7engine_E",    // Logger::engine_
        "main",                   // main function
        "lib_print_info",         // Library function
        nullptr
    };
    
    for (int i = 0; symbols[i]; i++) {
        dlerror();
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
}

void test_library_with_namespace(const char* lib_path, const char* test_name, bool use_dlmopen) {
    std::cout << "\n=== " << test_name << " ===\n";
    
    void* handle;
    if (use_dlmopen) {
        handle = dlmopen(LM_ID_NEWLM, lib_path, RTLD_LAZY);
        std::cout << "Using dlmopen(LM_ID_NEWLM) - isolated namespace\n";
    } else {
        handle = dlopen(lib_path, RTLD_LAZY | RTLD_GLOBAL);
        std::cout << "Using dlopen(RTLD_GLOBAL) - global namespace\n";
    }
    
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return;
    }
    
    print_exported_symbols_from_handle(handle, test_name);
    
    typedef void (*lib_print_info_t)();
    lib_print_info_t lib_print_info = (lib_print_info_t) dlsym(handle, "lib_print_info");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cout << "Cannot load symbol 'lib_print_info': " << dlsym_error << std::endl;
    } else {
        std::cout << "\n--- CALLING LIBRARY FUNCTION ---\n";
        lib_print_info();
    }
    
    dlclose(handle);
}

int main() {
    std::cout << "=== EXPERIMENT 4: DLMOPEN NAMESPACE ISOLATION TEST ===\n";
    
#ifdef VISIBILITY_HIDDEN
    std::cout << "Compiled with -fvisibility=hidden\n";
#else
    std::cout << "Compiled without visibility restrictions\n";
#endif
    
    std::cout << "\n--- MAIN EXECUTABLE INITIALIZATION ---\n";
    auto loader = Logger::Loader();
    
    std::cout << "Loader shared_ptr address: " << &loader << std::endl;
    std::cout << "Loader shared_ptr value: " << loader.get() << std::endl;
    std::cout << "Loader shared_ptr use_count: " << loader.use_count() << std::endl;
    
    loader->Info("Loader initialized in executable");
    
    // Test symbol visibility from main executable
    void* main_handle = dlopen(NULL, RTLD_LAZY);
    print_exported_symbols_from_handle(main_handle, "MAIN EXECUTABLE");
    dlclose(main_handle);
    
    // Test 1: Regular dlopen with RTLD_GLOBAL
    test_library_with_namespace("./libuser_lib.so", "DLOPEN WITH RTLD_GLOBAL", false);
    
    // Test 2: dlmopen with isolated namespace
    test_library_with_namespace("./libuser_lib.so", "DLMOPEN WITH ISOLATED NAMESPACE", true);
    
    std::cout << "\n=== COMPARISON SUMMARY ===\n";
    std::cout << "1. dlopen(RTLD_GLOBAL): Symbols loaded into global namespace\n";
    std::cout << "   - Can see and interpose executable symbols via -rdynamic\n";
    std::cout << "   - Shared state between executable and library\n";
    std::cout << "\n";
    std::cout << "2. dlmopen(LM_ID_NEWLM): Symbols loaded into isolated namespace\n";
    std::cout << "   - Cannot see executable symbols (namespace isolation)\n";
    std::cout << "   - Independent state between executable and library\n";
    std::cout << "   - Prevents accidental symbol interposition\n";
    
    return 0;
}