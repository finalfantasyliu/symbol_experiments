#include "exception_lib.h"
#include <iostream>
#include <typeinfo>

int main() {
    std::cout << "Link-time Failure Demonstration" << std::endl;
    std::cout << "===============================" << std::endl;
    
#ifdef USE_VISIBLE_LIB
    std::cout << "Mode: Using VISIBLE symbols library (should work)" << std::endl;
#else
    std::cout << "Mode: Using HIDDEN symbols library (will cause link failure)" << std::endl;
#endif
    
    // This line will cause link failure if typeinfo symbols are hidden
    // because the main program needs access to CustomException's typeinfo
    std::cout << "Main program CustomException typeinfo: " << &typeid(CustomException) << std::endl;
    
    // Compare with library's typeinfo
    void* lib_typeinfo = getCustomExceptionTypeInfo();
    void* main_typeinfo = const_cast<std::type_info*>(&typeid(CustomException));
    
    std::cout << "Library typeinfo address: " << lib_typeinfo << std::endl;
    std::cout << "Main typeinfo address: " << main_typeinfo << std::endl;
    
    if (lib_typeinfo == main_typeinfo) {
        std::cout << "SUCCESS: TypeInfo addresses match - symbols are shared correctly" << std::endl;
    } else {
        std::cout << "WARNING: TypeInfo addresses differ - symbols are duplicated" << std::endl;
    }
    
    // Test exception handling
    try {
        throwCustomException("Test exception from library");
    } catch (const CustomException& e) {
        std::cout << "SUCCESS: Caught CustomException: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "FALLBACK: Caught as std::exception: " << e.what() << std::endl;
    }
    
    return 0;
}