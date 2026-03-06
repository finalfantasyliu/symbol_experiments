#include "exception_lib.h"
#include "exception_lib_c_interface.h"
#include <iostream>
#include <dlfcn.h>
#include <exception>
#include <cstdlib>

bool terminate_called = false;

void custom_terminate_handler() {
    terminate_called = true;
    std::cout << "\n=== std::terminate() CALLED! ===" << std::endl;
    std::cout << "This demonstrates the exception handling failure due to typeinfo visibility issues!" << std::endl;
    std::cout << "The exception was thrown but no catch handler could match it." << std::endl;
    
    // In a real scenario, we'd call std::abort() here
    // But for demonstration, we'll just set a flag and exit gracefully
    std::cout << "Terminating program..." << std::endl;
    std::exit(1);
}

int main() {
    std::cout << "Exception Handling Failure Demonstration" << std::endl;
    std::cout << "========================================" << std::endl;
    
    // Set up our custom terminate handler
    std::set_terminate(custom_terminate_handler);
    
    std::cout << "\n=== Testing Static Linking (should work) ===" << std::endl;
    try {
        throwCustomException("Static linking test");
    } catch (const CustomException& e) {
        std::cout << "SUCCESS: Caught CustomException in static linking: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "FALLBACK: Caught as std::exception: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "FAILURE: Unknown exception" << std::endl;
    }
    
    std::cout << "\n=== Testing Dynamic Loading (potential failure) ===" << std::endl;
    
    // Load the hidden symbols library
    void* handle = dlopen("./libexception_thrower.so", RTLD_LAZY);
    if (!handle) {
        std::cout << "Failed to load library: " << dlerror() << std::endl;
        return 1;
    }
    
    std::cout << "Successfully loaded hidden symbols library" << std::endl;
    
    // Get the C interface function
    typedef void (*demonstrate_failure_func_t)();
    typedef void* (*get_typeinfo_c_func_t)();
    
    demonstrate_failure_func_t demonstrate_failure = reinterpret_cast<demonstrate_failure_func_t>(
        dlsym(handle, "demonstrate_typeinfo_failure"));
    get_typeinfo_c_func_t get_typeinfo_c = reinterpret_cast<get_typeinfo_c_func_t>(
        dlsym(handle, "get_custom_exception_typeinfo_c"));
    
    if (!demonstrate_failure || !get_typeinfo_c) {
        std::cout << "Failed to find C interface functions" << std::endl;
        dlclose(handle);
        return 1;
    }
    
    // Compare typeinfo addresses
    void* main_typeinfo = const_cast<std::type_info*>(&typeid(CustomException));
    void* lib_typeinfo = get_typeinfo_c();
    
    std::cout << "Main program CustomException typeinfo: " << main_typeinfo << std::endl;
    std::cout << "Library CustomException typeinfo: " << lib_typeinfo << std::endl;
    
    if (main_typeinfo == lib_typeinfo) {
        std::cout << "GOOD: typeinfo addresses match - exception handling should work" << std::endl;
    } else {
        std::cout << "BAD: typeinfo addresses differ - this may cause exception handling to fail!" << std::endl;
        std::cout << "When the library throws CustomException, the main program's catch handler" << std::endl;
        std::cout << "might not recognize it due to the typeinfo address mismatch." << std::endl;
    }
    
    std::cout << "\n--- Attempting to catch exception from dynamically loaded library ---" << std::endl;
    
    try {
        demonstrate_failure();
    } catch (const CustomException& e) {
        std::cout << "SUCCESS: Caught CustomException from dynamic library: " << e.what() << std::endl;
        std::cout << "This means typeinfo sharing is working correctly." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "PARTIAL SUCCESS: Caught as std::exception from dynamic library: " << e.what() << std::endl;
        std::cout << "This indicates that the specific CustomException catch failed," << std::endl;
        std::cout << "but std::exception catch worked. This is the typeinfo visibility issue!" << std::endl;
    } catch (...) {
        std::cout << "SEVERE FAILURE: Caught as unknown exception" << std::endl;
        std::cout << "This indicates a complete breakdown of exception handling." << std::endl;
    }
    
    if (!terminate_called) {
        std::cout << "\nNote: std::terminate was not called in this case because we had" << std::endl;
        std::cout << "a fallback std::exception catch handler. In a real scenario where" << std::endl;
        std::cout << "no suitable catch handler exists, std::terminate would be called." << std::endl;
    }
    
    dlclose(handle);
    
    // Now let's demonstrate a scenario that could lead to terminate
    std::cout << "\n=== Simulating a scenario that could lead to std::terminate ===" << std::endl;
    std::cout << "If we only had a specific catch handler and no fallback..." << std::endl;
    
    handle = dlopen("./libexception_thrower.so", RTLD_LAZY);
    demonstrate_failure = reinterpret_cast<demonstrate_failure_func_t>(
        dlsym(handle, "demonstrate_typeinfo_failure"));
    
    if (handle && demonstrate_failure) {
        std::cout << "Attempting to catch with only specific handler (no std::exception fallback)..." << std::endl;
        
        try {
            demonstrate_failure();
        } catch (const CustomException& e) {
            std::cout << "SUCCESS: Specific catch worked: " << e.what() << std::endl;
        }
        // NOTE: No std::exception fallback here!
        // If the CustomException catch fails due to typeinfo mismatch,
        // and there's no other handler, std::terminate would be called
        
        std::cout << "In this test, either the specific catch worked, or std::terminate was called." << std::endl;
    }
    
    if (handle) dlclose(handle);
    
    std::cout << "\n=== Test Complete ===" << std::endl;
    if (!terminate_called) {
        std::cout << "Exception handling worked in this environment." << std::endl;
        std::cout << "The typeinfo visibility issue may not manifest on this system/compiler," << std::endl;
        std::cout << "or the linker is successfully merging typeinfo symbols despite hidden visibility." << std::endl;
    }
    
    return 0;
}