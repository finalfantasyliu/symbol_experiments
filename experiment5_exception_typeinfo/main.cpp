#include "exception_lib.h"
#include <iostream>
#include <typeinfo>
#include <dlfcn.h>
#include <cstdlib>
#include <cstring>

void testDirectLinking() {
    std::cout << "\n=== DIRECT LINKING TEST ===" << std::endl;
    std::cout << "Main: CustomException typeinfo address: " << &typeid(CustomException) << std::endl;
    std::cout << "Main: DiamondException typeinfo address: " << &typeid(DiamondException) << std::endl;
    
    // Test 1: CustomException
    std::cout << "\n--- Test 1: CustomException ---" << std::endl;
    try {
        throwCustomException("Test from main");
    } catch (const CustomException& e) {
        std::cout << "Main: SUCCESS - Caught CustomException: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Main: PARTIAL - Caught as std::exception only: " << e.what() << std::endl;
        std::cout << "Main: ISSUE - Type info mismatch prevented specific catch!" << std::endl;
    } catch (...) {
        std::cout << "Main: FAILURE - Caught unknown exception (complete type info failure)" << std::endl;
    }
    
    // Test 2: DiamondException - this should demonstrate ambiguous base class issues
    std::cout << "\n--- Test 2: DiamondException (multiple inheritance) ---" << std::endl;
    try {
        throwDiamondException("Diamond test from main");
    } catch (const DiamondException& e) {
        std::cout << "Main: SUCCESS - Caught DiamondException: " << e.what() << std::endl;
    } catch (const BaseA& e) {
        std::cout << "Main: PARTIAL - Caught as BaseA: " << e.what() << std::endl;
    } catch (const BaseB& e) {
        std::cout << "Main: PARTIAL - Caught as BaseB: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Main: FALLBACK - Caught as std::exception: " << e.what() << std::endl;
        std::cout << "Main: ISSUE - Multiple inheritance caused catch ambiguity!" << std::endl;
    } catch (...) {
        std::cout << "Main: FAILURE - Caught unknown exception" << std::endl;
    }
    
    // Test 3: Template exception
    std::cout << "\n--- Test 3: TemplateException<int> ---" << std::endl;
    try {
        throwTemplateException(42);
    } catch (const TemplateException<int>& e) {
        std::cout << "Main: SUCCESS - Caught TemplateException<int>: " << e.what() 
                  << ", value: " << e.getValue() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Main: PARTIAL - Caught as std::exception only: " << e.what() << std::endl;
        std::cout << "Main: ISSUE - Template type info mismatch!" << std::endl;
    } catch (...) {
        std::cout << "Main: FAILURE - Caught unknown exception" << std::endl;
    }
}

void testDynamicLoading() {
    std::cout << "\n=== DYNAMIC LOADING TEST ===" << std::endl;
    
#ifdef USE_VISIBLE_LIB
    const char* lib_name = "./libexception_thrower_visible.so";
#else
    const char* lib_name = "./libexception_thrower.so";
#endif
    
    void* handle = dlopen(lib_name, RTLD_LAZY);
    if (!handle) {
        std::cout << "Main: Failed to load library: " << dlerror() << std::endl;
        return;
    }
    
    std::cout << "Main: Successfully loaded library: " << lib_name << std::endl;
    
    // Get function pointers
    typedef void (*throw_custom_func_t)(const std::string&);
    typedef void (*throw_diamond_func_t)(const std::string&);
    typedef void* (*get_typeinfo_func_t)();
    
    throw_custom_func_t throw_custom = (throw_custom_func_t) dlsym(handle, "_Z18throwCustomExceptionRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE");
    throw_diamond_func_t throw_diamond = (throw_diamond_func_t) dlsym(handle, "_Z19throwDiamondExceptionRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE");
    get_typeinfo_func_t get_custom_typeinfo = (get_typeinfo_func_t) dlsym(handle, "_Z23getCustomExceptionTypeInfov");
    
    if (!throw_custom || !throw_diamond || !get_custom_typeinfo) {
        std::cout << "Main: Failed to find symbols in library" << std::endl;
        dlclose(handle);
        return;
    }
    
    // Compare typeinfo addresses
    void* lib_typeinfo = get_custom_typeinfo();
    void* main_typeinfo = const_cast<std::type_info*>(&typeid(CustomException));
    
    std::cout << "Main: Main program CustomException typeinfo: " << main_typeinfo << std::endl;
    std::cout << "Main: Library CustomException typeinfo: " << lib_typeinfo << std::endl;
    std::cout << "Main: Typeinfo addresses " << (lib_typeinfo == main_typeinfo ? "MATCH" : "DIFFER") << std::endl;
    
    // Test exception catching from dynamically loaded library
    std::cout << "\n--- Dynamic Loading Exception Test ---" << std::endl;
    try {
        throw_custom("Dynamic loading test");
    } catch (const CustomException& e) {
        std::cout << "Main: SUCCESS - Caught CustomException from dynamic lib: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Main: PARTIAL - Caught as std::exception from dynamic lib: " << e.what() << std::endl;
        std::cout << "Main: ISSUE - Dynamic loading broke type identity!" << std::endl;
    } catch (...) {
        std::cout << "Main: FAILURE - Caught unknown exception from dynamic lib" << std::endl;
    }
    
    dlclose(handle);
}

void testTypeInfoComparison() {
    std::cout << "\n=== TYPE INFO COMPARISON TEST ===" << std::endl;
    
    void* main_custom_typeinfo = const_cast<std::type_info*>(&typeid(CustomException));
    void* lib_custom_typeinfo = getCustomExceptionTypeInfo();
    
    std::cout << "Main program typeinfo address: " << main_custom_typeinfo << std::endl;
    std::cout << "Library typeinfo address: " << lib_custom_typeinfo << std::endl;
    
    if (main_custom_typeinfo == lib_custom_typeinfo) {
        std::cout << "GOOD: Type info addresses are the same - exceptions should be catchable" << std::endl;
    } else {
        std::cout << "BAD: Type info addresses differ - exceptions may not be catchable!" << std::endl;
        std::cout << "This is the root cause of the exception handling issue!" << std::endl;
    }
    
    // Also test the type_info name comparison
    const std::type_info& main_ti = typeid(CustomException);
    const std::type_info* lib_ti = static_cast<const std::type_info*>(lib_custom_typeinfo);
    
    std::cout << "Main type name: " << main_ti.name() << std::endl;
    std::cout << "Library type name: " << lib_ti->name() << std::endl;
    std::cout << "Type names " << (strcmp(main_ti.name(), lib_ti->name()) == 0 ? "MATCH" : "DIFFER") << std::endl;
}

int main() {
    std::cout << "Exception Type Info Visibility Experiment" << std::endl;
    std::cout << "=========================================" << std::endl;
    
#ifdef USE_VISIBLE_LIB
    std::cout << "Mode: Using VISIBLE symbols library" << std::endl;
#else
    std::cout << "Mode: Using HIDDEN symbols library (default)" << std::endl;
#endif
    
    // First test exception propagation within the library
    std::cout << "\n=== LIBRARY INTERNAL TEST ===" << std::endl;
    testExceptionPropagation();
    
    // Test type info comparison
    testTypeInfoComparison();
    
    // Test direct linking
    testDirectLinking();
    
    // Test dynamic loading
    testDynamicLoading();
    
    std::cout << "\n=== EXPERIMENT COMPLETE ===" << std::endl;
    std::cout << "Key findings:" << std::endl;
    std::cout << "1. If typeinfo addresses differ, catch handlers may fail" << std::endl;
    std::cout << "2. Hidden visibility can cause typeinfo duplication" << std::endl;
    std::cout << "3. Multiple inheritance creates additional catch ambiguity" << std::endl;
    std::cout << "4. Dynamic loading can exacerbate the problem" << std::endl;
    
    return 0;
}