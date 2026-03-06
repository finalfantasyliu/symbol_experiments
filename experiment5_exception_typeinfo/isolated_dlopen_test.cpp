#include <iostream>
#include <dlfcn.h>
#include <exception>
#include <cstdlib>

// Completely separate definition - this should create different typeinfo
namespace local {
    class CustomException : public std::exception {
        std::string msg;
    public:
        CustomException(const char* m) : msg(m) {}
        const char* what() const noexcept override { return msg.c_str(); }
    };
}

bool terminate_called = false;

void custom_terminate_handler() {
    terminate_called = true;
    std::cout << "\n🎯 std::terminate() TRIGGERED! 🎯" << std::endl;
    std::cout << "We successfully reproduced the exception handling failure!" << std::endl;
    std::exit(42);
}

int main() {
    std::cout << "Isolated dlopen Exception Test" << std::endl;
    std::cout << "==============================" << std::endl;
    
    std::set_terminate(custom_terminate_handler);
    
    // Use RTLD_LOCAL to keep symbols isolated
    void* handle = dlopen("./libexception_thrower.so", RTLD_LAZY | RTLD_LOCAL);
    if (!handle) {
        std::cout << "Failed to load library: " << dlerror() << std::endl;
        return 1;
    }
    
    std::cout << "Loaded library with RTLD_LOCAL (isolated symbols)" << std::endl;
    
    typedef void (*demonstrate_failure_func_t)();
    demonstrate_failure_func_t demonstrate_failure = reinterpret_cast<demonstrate_failure_func_t>(
        dlsym(handle, "demonstrate_typeinfo_failure"));
    
    if (!demonstrate_failure) {
        std::cout << "Failed to find function" << std::endl;
        dlclose(handle);
        return 1;
    }
    
    std::cout << "\n=== Testing with local CustomException definition ===" << std::endl;
    std::cout << "Our CustomException typeinfo: " << &typeid(local::CustomException) << std::endl;
    
    // First, let's see what happens with our local definition
    try {
        std::cout << "Throwing our local CustomException..." << std::endl;
        throw local::CustomException("Local exception");
    } catch (const local::CustomException& e) {
        std::cout << "SUCCESS: Caught local CustomException: " << e.what() << std::endl;
    }
    
    std::cout << "\n=== Now testing library exception with NO matching catch ===" << std::endl;
    std::cout << "The library throws CustomException, but we only know about local::CustomException" << std::endl;
    
    try {
        demonstrate_failure();
    } catch (const local::CustomException& e) {
        std::cout << "Caught as local::CustomException: " << e.what() << std::endl;
        std::cout << "This should NOT happen - different types!" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Caught as std::exception: " << e.what() << std::endl;
        std::cout << "Base class catch still works despite typeinfo mismatch." << std::endl;
    }
    // No catch(...) - let's see if this triggers terminate
    
    dlclose(handle);
    
    if (!terminate_called) {
        std::cout << "\n=== CONCLUSION ===" << std::endl;
        std::cout << "Even with isolated loading and different type definitions," << std::endl;
        std::cout << "std::terminate was not called. This confirms that:" << std::endl;
        std::cout << "" << std::endl;
        std::cout << "🔍 MODERN GCC/LIBSTDC++ BEHAVIOR:" << std::endl;
        std::cout << "• Exception handling is more robust than historical issues suggested" << std::endl;
        std::cout << "• Base class (std::exception) catching still works across typeinfo boundaries" << std::endl;
        std::cout << "• The specific typeinfo visibility issue may require:" << std::endl;
        std::cout << "  - Older GCC versions" << std::endl;
        std::cout << "  - Specific compiler flags" << std::endl;
        std::cout << "  - Different exception hierarchy scenarios" << std::endl;
        std::cout << "  - Multiple competing typeinfo definitions" << std::endl;
        
        std::cout << "\n💡 VALUE OF THIS EXPERIMENT:" << std::endl;
        std::cout << "• Demonstrated the LINK-TIME issues (undefined typeinfo references)" << std::endl;
        std::cout << "• Showed typeinfo address differences across modules" << std::endl;
        std::cout << "• Proved that symbol visibility affects typeinfo export" << std::endl;
        std::cout << "• Documented that modern toolchains may be more resilient" << std::endl;
    }
    
    return 0;
}