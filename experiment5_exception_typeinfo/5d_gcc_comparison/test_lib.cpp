#include "test_lib.h"
#include <iostream>
#include <typeinfo>

TestClass::TestClass(const std::string& msg) : message_(msg) {}

const char* TestClass::what() const noexcept {
    return message_.c_str();
}

void throwTestClass(const std::string& message) {
    std::cout << "Library: Throwing TestClass with message: " << message << std::endl;
    throw TestClass(message);
}

void* getTestClassTypeInfo() {
    return const_cast<std::type_info*>(&typeid(TestClass));
}