#include "typeinfo_c_lib.h"
#include "typeinfo_lib.h"
#include <iostream>

// C interface implementations
extern "C" {
    void throw_test_exception_c(const char* message) {
        std::cout << "C Interface: About to throw TestException" << std::endl;
        throwTestException(std::string(message));
    }
    
    void* get_test_exception_typeinfo_c() {
        return getTestExceptionTypeInfo();
    }
    
    const char* get_test_exception_typename_c() {
        return getTestExceptionTypeName();
    }
    
    unsigned long get_test_exception_hash_c() {
        return getTestExceptionTypeHash();
    }
    
    int test_exception_catching_c() {
        return testExceptionCatching() ? 1 : 0;
    }
}