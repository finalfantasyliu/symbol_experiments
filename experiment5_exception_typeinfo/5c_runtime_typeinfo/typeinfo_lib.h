#pragma once

#include <exception>
#include <string>

#define API_EXPORT __attribute__((visibility("default")))

// Test exception with explicit visibility
class API_EXPORT TestException : public std::exception {
private:
    std::string message_;
public:
    explicit TestException(const std::string& msg);
    const char* what() const noexcept override;
};

// Functions for typeinfo analysis
API_EXPORT void* getTestExceptionTypeInfo();
API_EXPORT const char* getTestExceptionTypeName();
API_EXPORT size_t getTestExceptionTypeHash();

// Exception throwing functions
API_EXPORT void throwTestException(const std::string& message);

// Cross-module exception testing
API_EXPORT bool testExceptionCatching();