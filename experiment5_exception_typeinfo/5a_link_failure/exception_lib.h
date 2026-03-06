#pragma once

#include <exception>
#include <string>

// Control symbol visibility
#ifdef FORCE_VISIBLE_SYMBOLS
    #define TYPEINFO_EXPORT __attribute__((visibility("default")))
#else
    // Hide typeinfo by default - this is the key to reproducing the issue
    #define TYPEINFO_EXPORT
#endif

#define API_EXPORT __attribute__((visibility("default")))

// Custom exception with controlled typeinfo visibility
class TYPEINFO_EXPORT CustomException : public std::exception {
private:
    std::string message_;

public:
    explicit CustomException(const std::string& msg);
    const char* what() const noexcept override;
};

// Function to throw the exception
API_EXPORT void throwCustomException(const std::string& message);

// Function to get typeinfo address
API_EXPORT void* getCustomExceptionTypeInfo();