#include "exception_types.h"
#include <typeinfo>

// BasicException implementation
BasicException::BasicException(const std::string& msg) : message_(msg) {}

const char* BasicException::what() const noexcept {
    return message_.c_str();
}

// TemplateException implementation
template<typename T>
TemplateException<T>::TemplateException(const std::string& msg, const T& val) 
    : message_(msg), value_(val) {}

template<typename T>
const char* TemplateException<T>::what() const noexcept {
    return message_.c_str();
}

template<typename T>
const T& TemplateException<T>::getValue() const {
    return value_;
}

// Explicit template instantiation to force symbol generation
template class TemplateException<int>;
template class TemplateException<std::string>;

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

// Helper functions for typeinfo analysis
void* getBasicExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(BasicException));
}

void* getTemplateExceptionIntTypeInfo() {
    return const_cast<std::type_info*>(&typeid(TemplateException<int>));
}

void* getDiamondExceptionTypeInfo() {
    return const_cast<std::type_info*>(&typeid(DiamondException));
}

void instantiateTemplateException() {
    // Force instantiation of template types
    TemplateException<int> int_ex("test", 42);
    TemplateException<std::string> str_ex("test", "hello");
}