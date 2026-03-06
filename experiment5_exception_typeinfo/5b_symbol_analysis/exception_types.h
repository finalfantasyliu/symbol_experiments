#pragma once

#include <exception>
#include <string>

// Control symbol visibility
#ifdef FORCE_VISIBLE_SYMBOLS
    #define TYPEINFO_EXPORT __attribute__((visibility("default")))
    #define API_EXPORT __attribute__((visibility("default")))
#else
    // Hide typeinfo by default
    #define TYPEINFO_EXPORT
    #define API_EXPORT __attribute__((visibility("default")))
#endif

// Basic exception type
class TYPEINFO_EXPORT BasicException : public std::exception {
private:
    std::string message_;
public:
    explicit BasicException(const std::string& msg);
    const char* what() const noexcept override;
};

// Template exception type
template<typename T>
class TYPEINFO_EXPORT TemplateException : public std::exception {
private:
    std::string message_;
    T value_;
public:
    explicit TemplateException(const std::string& msg, const T& val);
    const char* what() const noexcept override;
    const T& getValue() const;
};

// Multiple inheritance exception
class TYPEINFO_EXPORT BaseA : public std::exception {
public:
    const char* what() const noexcept override;
};

class TYPEINFO_EXPORT BaseB : public std::exception {
public:
    const char* what() const noexcept override;
};

class TYPEINFO_EXPORT DiamondException : public BaseA, public BaseB {
private:
    std::string message_;
public:
    explicit DiamondException(const std::string& msg);
    const char* what() const noexcept override;
};

// Helper functions for analysis
API_EXPORT void* getBasicExceptionTypeInfo();
API_EXPORT void* getTemplateExceptionIntTypeInfo();
API_EXPORT void* getDiamondExceptionTypeInfo();

// Function to create explicit template instantiation
API_EXPORT void instantiateTemplateException();