#include <iostream>
#include <memory>
#include <dlfcn.h>
#include "logger.h"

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

/**
 * Test function to demonstrate namespace isolation effects
 * 
 * Key points:
 * 1. dlopen: Library can see executable symbols via -rdynamic
 * 2. dlmopen: Library runs in isolated namespace, cannot see executable symbols
 * 3. __attribute__((visibility("default"))) ensures function is exportable
 */
extern "C" {
    __attribute__((visibility("default"))) void lib_print_info() {
        std::cout << "=== SHARED LIBRARY EXECUTION ===\n";
        
        // Check what symbols this library can see from the executable
        check_symbols_from_lib();
        
        // Test logger behavior - this will show if static instances are shared
        auto engine = Logger::Engine();
        auto loader_from_lib = Logger::Loader();
        
        std::cout << "\n--- LOGGER STATE FROM LIBRARY ---\n";
        std::cout << "Engine shared_ptr address: " << &engine << std::endl;
        std::cout << "Engine shared_ptr value: " << engine.get() << std::endl;
        std::cout << "Engine shared_ptr use_count: " << engine.use_count() << std::endl;
        
        std::cout << "Loader from lib address(copy constructor call): " << &loader_from_lib << std::endl;
        std::cout << "Loader from lib value: " << loader_from_lib.get() << std::endl;
        std::cout << "Loader from lib use_count: " << loader_from_lib.use_count() << std::endl;
        
        if (loader_from_lib.get() != nullptr) {
            std::cout << "Library can access Loader instance (namespace sharing)\n";
        } else {
            std::cout << "Library has separate Loader instance (namespace isolation)\n";
        }
        
        engine->Debug("Engine initialized in shared library");
        
        std::cout << "Shared library execution completed\n";
    }
}