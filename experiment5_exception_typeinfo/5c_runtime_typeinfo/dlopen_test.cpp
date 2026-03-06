#include <iostream>
#include <dlfcn.h>
#include <typeinfo>

// Forward declaration for local typeinfo comparison
class TestException;

int main() {
    std::cout << "Dynamic Loading TypeInfo Test" << std::endl;
    std::cout << "=============================" << std::endl;
    
    // Load the C interface library
    void* handle = dlopen("./libtypeinfo_c_lib.so", RTLD_LAZY);
    if (!handle) {
        std::cout << "Failed to load library: " << dlerror() << std::endl;
        return 1;
    }
    
    std::cout << "Successfully loaded library" << std::endl;
    
    // Get function pointers
    typedef void (*throw_func_t)(const char*);
    typedef void* (*get_typeinfo_func_t)();
    typedef const char* (*get_typename_func_t)();
    typedef unsigned long (*get_hash_func_t)();
    typedef int (*test_catching_func_t)();
    
    throw_func_t throw_exception = (throw_func_t) dlsym(handle, "throw_test_exception_c");
    get_typeinfo_func_t get_typeinfo = (get_typeinfo_func_t) dlsym(handle, "get_test_exception_typeinfo_c");
    get_typename_func_t get_typename = (get_typename_func_t) dlsym(handle, "get_test_exception_typename_c");
    get_hash_func_t get_hash = (get_hash_func_t) dlsym(handle, "get_test_exception_hash_c");
    test_catching_func_t test_catching = (test_catching_func_t) dlsym(handle, "test_exception_catching_c");
    
    if (!throw_exception || !get_typeinfo || !get_typename || !get_hash || !test_catching) {
        std::cout << "Failed to load functions: " << dlerror() << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "Successfully loaded all function symbols" << std::endl;
    
    // Get typeinfo from library
    void* lib_typeinfo = get_typeinfo();
    const char* lib_typename = get_typename();
    unsigned long lib_hash = get_hash();
    
    std::cout << "\n=== TypeInfo Analysis ===" << std::endl;
    std::cout << "Library TypeInfo address: " << lib_typeinfo << std::endl;
    std::cout << "Library TypeInfo name: " << lib_typename << std::endl;
    std::cout << "Library TypeInfo hash: " << lib_hash << std::endl;
    
    // Test library internal catching
    std::cout << "\n=== Library Internal Test ===" << std::endl;
    int internal_result = test_catching();
    std::cout << "Library internal catching: " << (internal_result ? "SUCCESS" : "FAILED") << std::endl;
    
    // Test dynamic exception throwing
    std::cout << "\n=== Dynamic Exception Test ===" << std::endl;
    std::cout << "Note: This test uses only std::exception catch since we don't" << std::endl;
    std::cout << "have access to TestException definition in this program." << std::endl;
    
    try {
        throw_exception("Dynamic loading test");
    } catch (const std::exception& e) {
        std::cout << "SUCCESS: Caught as std::exception: " << e.what() << std::endl;
        std::cout << "This is expected behavior when using dlopen without" << std::endl;
        std::cout << "shared typeinfo definitions." << std::endl;
    } catch (...) {
        std::cout << "FAILURE: Caught unknown exception" << std::endl;
    }
    
    // Test with different loading modes
    std::cout << "\n=== RTLD_GLOBAL Test ===" << std::endl;
    dlclose(handle);
    
    handle = dlopen("./libtypeinfo_c_lib.so", RTLD_LAZY | RTLD_GLOBAL);
    if (handle) {
        std::cout << "Loaded with RTLD_GLOBAL" << std::endl;
        
        get_typeinfo = (get_typeinfo_func_t) dlsym(handle, "get_test_exception_typeinfo_c");
        if (get_typeinfo) {
            void* global_typeinfo = get_typeinfo();
            std::cout << "TypeInfo with RTLD_GLOBAL: " << global_typeinfo << std::endl;
            std::cout << "Same as RTLD_LOCAL: " << (global_typeinfo == lib_typeinfo ? "YES" : "NO") << std::endl;
        }
    }
    
    dlclose(handle);
    
    std::cout << "\n=== Summary ===" << std::endl;
    std::cout << "Dynamic loading results show:" << std::endl;
    std::cout << "1. Library creates its own typeinfo objects" << std::endl;
    std::cout << "2. Cross-module exception type matching requires shared symbols" << std::endl;
    std::cout << "3. std::exception base class catching still works reliably" << std::endl;
    std::cout << "4. RTLD_GLOBAL vs RTLD_LOCAL may affect symbol resolution" << std::endl;
    
    return 0;
}