#include "exception_lib.h"
#include <iostream>
#include <typeinfo>

// CustomException implementation
CustomException::CustomException(const std::string& msg) : message_(msg) {}

const char* CustomException::what() const noexcept {
    return message_.c_str();
}

void throwCustomException(const std::string& message) {
    std::cout << "Library: About to throw CustomException: " << message << std::endl;
    std::cout << "Library: CustomException typeinfo address: " << &typeid(CustomException) << std::endl;
    throw CustomException(message);
}

void* getCustomExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(CustomException));
}