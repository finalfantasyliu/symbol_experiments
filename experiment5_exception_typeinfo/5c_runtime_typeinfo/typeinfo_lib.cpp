#include "typeinfo_lib.h"
#include <typeinfo>
#include <iostream>

// TestException implementation
TestException::TestException(const std::string& msg) : message_(msg) {}

const char* TestException::what() const noexcept {
    return message_.c_str();
}

// TypeInfo analysis functions
void* getTestExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(TestException));
}

const char* getTestExceptionTypeName() {
    return typeid(TestException).name();
}

size_t getTestExceptionTypeHash() {
    return typeid(TestException).hash_code();
}

// Exception functions
void throwTestException(const std::string& message) {
    std::cout << "Library: Throwing TestException: " << message << std::endl;
    std::cout << "Library: TypeInfo address: " << &typeid(TestException) << std::endl;
    std::cout << "Library: TypeInfo name: " << typeid(TestException).name() << std::endl;
    std::cout << "Library: TypeInfo hash: " << typeid(TestException).hash_code() << std::endl;
    throw TestException(message);
}

bool testExceptionCatching() {
    std::cout << "Library: Testing internal exception catching..." << std::endl;
    
    try {
        throwTestException("Internal library test");
        return false; // Should not reach here
    } catch (const TestException& e) {
        std::cout << "Library: SUCCESS - Caught TestException internally: " << e.what() << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cout << "Library: PARTIAL - Caught as std::exception: " << e.what() << std::endl;
        return false;
    } catch (...) {
        std::cout << "Library: FAILURE - Caught unknown exception" << std::endl;
        return false;
    }
}