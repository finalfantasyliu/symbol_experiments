#include <iostream>
#include <dlfcn.h>
#include <exception>
#include <cstdlib>

// Forward declare but DO NOT define - force different typeinfo
class CustomException;

bool terminate_called = false;

void custom_terminate_handler() {
    terminate_called = true;
    std::cout << "\n🔥 std::terminate() WAS CALLED! 🔥" << std::endl;
    std::cout << "SUCCESS: We reproduced the typeinfo visibility issue!" << std::endl;
    std::cout << "The exception could not be caught due to typeinfo mismatch." << std::endl;
    std::exit(42); // Special exit code to indicate we reproduced the issue
}

int main() {
    std::cout << "Aggressive Exception Handling Failure Test" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    std::set_terminate(custom_terminate_handler);
    
    // Load the hidden symbols library
    void* handle = dlopen("./libexception_thrower.so", RTLD_LAZY);
    if (!handle) {
        std::cout << "Failed to load library: " << dlerror() << std::endl;
        return 1;
    }
    
    // Get the C interface function that throws
    typedef void (*demonstrate_failure_func_t)();
    demonstrate_failure_func_t demonstrate_failure = reinterpret_cast<demonstrate_failure_func_t>(
        dlsym(handle, "demonstrate_typeinfo_failure"));
    
    if (!demonstrate_failure) {
        std::cout << "Failed to find demonstrate_typeinfo_failure function" << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n=== Attempting to trigger std::terminate ===" << std::endl;
    std::cout << "We have NO knowledge of CustomException class definition." << std::endl;
    std::cout << "The library will throw CustomException, but we can only catch as std::exception." << std::endl;
    std::cout << "If we remove the std::exception catch, std::terminate should be called..." << std::endl;
    
    try {
        std::cout << "\nCalling library function that throws CustomException..." << std::endl;
        demonstrate_failure();
        std::cout << "If we reach this line, the exception was thrown but not caught!" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "CAUGHT as std::exception: " << e.what() << std::endl;
        std::cout << "This means even with different typeinfo, std::exception catch still works." << std::endl;
        std::cout << "Modern GCC appears to handle this case gracefully." << std::endl;
    }
    // Deliberately NO catch(...) here to see if we can trigger terminate
    
    dlclose(handle);
    
    if (!terminate_called) {
        std::cout << "\n=== ANALYSIS ===" << std::endl;
        std::cout << "std::terminate was NOT called. This suggests:" << std::endl;
        std::cout << "1. Modern GCC/libstdc++ has improved exception handling" << std::endl;
        std::cout << "2. The runtime can still match exceptions to std::exception base class" << std::endl;
        std::cout << "3. The typeinfo visibility issue may be less severe in current toolchains" << std::endl;
        std::cout << "4. Or the specific scenario needs different conditions to trigger" << std::endl;
        
        std::cout << "\nLet's check GCC version and try a different approach..." << std::endl;
        system("gcc --version | head -1");
        
        return 0;
    }
    
    return 0;
}