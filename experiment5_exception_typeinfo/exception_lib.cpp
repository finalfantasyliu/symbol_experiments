#include "exception_lib.h"
#include "exception_lib_c_interface.h"
#include <iostream>
#include <typeinfo>
#include <cstring>

// CustomException implementation
CustomException::CustomException(const std::string& msg) : message_(msg) {}

const char* CustomException::what() const noexcept {
    return message_.c_str();
}

// BaseA implementation
const char* BaseA::what() const noexcept {
    return "BaseA exception";
}

// BaseB implementation  
const char* BaseB::what() const noexcept {
    return "BaseB exception";
}

// DiamondException implementation
DiamondException::DiamondException(const std::string& msg) : message_(msg) {}

const char* DiamondException::what() const noexcept {
    return message_.c_str();
}

// Function implementations
void throwCustomException(const std::string& message) {
    std::cout << "Library: About to throw CustomException with message: " << message << std::endl;
    std::cout << "Library: CustomException typeinfo address: " << &typeid(CustomException) << std::endl;
    throw CustomException(message);
}

void throwDiamondException(const std::string& message) {
    std::cout << "Library: About to throw DiamondException with message: " << message << std::endl;
    std::cout << "Library: DiamondException typeinfo address: " << &typeid(DiamondException) << std::endl;
    throw DiamondException(message);
}

void throwTemplateException(int value) {
    std::cout << "Library: About to throw TemplateException<int> with value: " << value << std::endl;
    std::cout << "Library: TemplateException<int> typeinfo address: " << &typeid(TemplateException<int>) << std::endl;
    throw TemplateException<int>("Template exception occurred", value);
}

void* getCustomExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(CustomException));
}

void* getDiamondExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(DiamondException));
}

void testExceptionPropagation() {
    std::cout << "Library: Testing exception propagation..." << std::endl;
    
    try {
        throwCustomException("Test from library");
    } catch (const CustomException& e) {
        std::cout << "Library: Successfully caught CustomException: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Library: Caught as std::exception: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "Library: Caught unknown exception" << std::endl;
    }
    
    try {
        throwDiamondException("Diamond test from library");
    } catch (const DiamondException& e) {
        std::cout << "Library: Successfully caught DiamondException: " << e.what() << std::endl;
    } catch (const BaseA& e) {
        std::cout << "Library: Caught as BaseA: " << e.what() << std::endl;
    } catch (const BaseB& e) {
        std::cout << "Library: Caught as BaseB: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Library: Caught as std::exception: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "Library: Caught unknown exception" << std::endl;
    }
}

// C interface implementations
extern "C" {
    void throw_custom_exception_c(const char* message) {
        std::cout << "Library (C interface): About to throw CustomException: " << message << std::endl;
        std::cout << "Library (C interface): CustomException typeinfo address: " << &typeid(CustomException) << std::endl;
        throw CustomException(std::string(message));
    }
    
    void demonstrate_typeinfo_failure() {
        std::cout << "Library: Demonstrating typeinfo failure scenario..." << std::endl;
        std::cout << "Library: This function will throw and NOT catch, letting it propagate" << std::endl;
        
        // Throw without catching - let the caller handle it
        throw CustomException("Exception thrown from library - external code must catch this!");
    }
    
    void* get_custom_exception_typeinfo_c() {
        return const_cast<std::type_info*>(&typeid(CustomException));
    }
}