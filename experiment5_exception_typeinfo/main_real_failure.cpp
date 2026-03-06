#include <iostream>
#include <dlfcn.h>
#include <exception>
#include <cstdlib>

// DO NOT include the exception_lib.h header!
// This forces us to rely on the library's typeinfo

// Function pointer types for dlsym
typedef void (*throw_custom_func_t)(const std::string&);
typedef void (*test_propagation_func_t)();

void set_terminate_handler() {
    std::set_terminate([]() {
        std::cout << "std::terminate() called!" << std::endl;
        std::cout << "This happened because an exception was thrown but no catch handler matched." << std::endl;
        std::cout << "This demonstrates the typeinfo visibility issue causing exception handling failure." << std::endl;
        std::abort();
    });
}

int main() {
    std::cout << "Real Exception Handling Failure Test" << std::endl;
    std::cout << "====================================" << std::endl;
    
    set_terminate_handler();
    
    // Load the hidden symbols library
    void* handle = dlopen("./libexception_thrower.so", RTLD_LAZY);
    if (!handle) {
        std::cout << "Failed to load library: " << dlerror() << std::endl;
        return 1;
    }
    
    std::cout << "Successfully loaded hidden symbols library" << std::endl;
    
    // Get function that throws the exception
    throw_custom_func_t throw_custom = reinterpret_cast<throw_custom_func_t>(
        dlsym(handle, "_Z20throwCustomExceptionRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE"));
    
    if (!throw_custom) {
        std::cout << "Failed to find throw_custom function: " << dlerror() << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n=== TEST 1: Exception without knowing the type ===" << std::endl;
    std::cout << "This should only catch as std::exception since we don't have the CustomException definition" << std::endl;
    
    try {
        throw_custom("Test message that should only be catchable as std::exception");
    } catch (const std::exception& e) {
        std::cout << "SUCCESS: Caught as std::exception: " << e.what() << std::endl;
        std::cout << "This is expected behavior when typeinfo is not shared." << std::endl;
    } catch (...) {
        std::cout << "CAUGHT: Unknown exception - this indicates a serious typeinfo problem" << std::endl;
    }
    
    std::cout << "\n=== TEST 2: Let's test library internal propagation ===" << std::endl;
    
    test_propagation_func_t test_propagation = reinterpret_cast<test_propagation_func_t>(
        dlsym(handle, "_Z24testExceptionPropagationv"));
    
    if (test_propagation) {
        std::cout << "Testing exception handling within the library itself:" << std::endl;
        test_propagation();
    }
    
    dlclose(handle);
    
    std::cout << "\n=== TEST 3: Now test with a modified library that expects external catch ===" << std::endl;
    std::cout << "For this test, let's create a scenario where the exception propagates" << std::endl;
    std::cout << "across the library boundary without proper typeinfo sharing..." << std::endl;
    
    // Note: For a real failure demonstration, we would need a library that:
    // 1. Throws an exception expecting external code to catch a specific type
    // 2. The external code tries to catch that specific type but fails due to hidden typeinfo
    // 3. This results in std::terminate being called
    
    std::cout << "\nKey insight: The real issue occurs when:" << std::endl;
    std::cout << "1. Library throws an exception with hidden typeinfo" << std::endl;
    std::cout << "2. Main program tries to catch that specific exception type" << std::endl;
    std::cout << "3. typeinfo addresses don't match due to hidden visibility" << std::endl;
    std::cout << "4. Catch handler fails, potentially leading to std::terminate" << std::endl;
    
    return 0;
}