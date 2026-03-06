#pragma once

#include <exception>
#include <string>

// Control symbol visibility
#ifdef FORCE_VISIBLE_SYMBOLS
    #define API_EXPORT __attribute__((visibility("default")))
    #define TYPEINFO_EXPORT __attribute__((visibility("default")))
#else
    #define API_EXPORT __attribute__((visibility("default")))
    // Hide typeinfo by default - this is the key to reproducing the issue
    // Note: Even without explicit visibility("hidden"), the -fvisibility=hidden flag
    // will hide typeinfo unless we explicitly export it
    #define TYPEINFO_EXPORT
#endif

// Custom exception with hidden typeinfo
class TYPEINFO_EXPORT CustomException : public std::exception {
private:
    std::string message_;

public:
    explicit CustomException(const std::string& msg);
    const char* what() const noexcept override;
};

// Another exception type for diamond inheritance testing
class TYPEINFO_EXPORT BaseA : public std::exception {
public:
    const char* what() const noexcept override;
};

class TYPEINFO_EXPORT BaseB : public std::exception {
public:
    const char* what() const noexcept override;
};

// Diamond inheritance issue - inherits from multiple std::exception bases
class TYPEINFO_EXPORT DiamondException : public BaseA, public BaseB {
private:
    std::string message_;

public:
    explicit DiamondException(const std::string& msg);
    const char* what() const noexcept override;
};

// Template exception to test template typeinfo visibility
template<typename T>
class TYPEINFO_EXPORT TemplateException : public std::exception {
private:
    std::string message_;
    T value_;

public:
    explicit TemplateException(const std::string& msg, const T& val) 
        : message_(msg), value_(val) {}
    
    const char* what() const noexcept override {
        return message_.c_str();
    }
    
    const T& getValue() const { return value_; }
};

// Function declarations
API_EXPORT void throwCustomException(const std::string& message);
API_EXPORT void throwDiamondException(const std::string& message);
API_EXPORT void throwTemplateException(int value);

// Test function to check typeinfo addresses
API_EXPORT void* getCustomExceptionTypeInfo();
API_EXPORT void* getDiamondExceptionTypeInfo();

// Function to test exception propagation across library boundaries
API_EXPORT void testExceptionPropagation();