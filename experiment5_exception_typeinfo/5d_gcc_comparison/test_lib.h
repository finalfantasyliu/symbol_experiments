#pragma once

#include <exception>
#include <string>

#define API_EXPORT __attribute__((visibility("default")))

// Test class with hidden typeinfo (due to -fvisibility=hidden)
class TestClass : public std::exception {
private:
    std::string message_;
public:
    explicit TestClass(const std::string& msg);
    const char* what() const noexcept override;
};

// Exported function (but not the typeinfo!)
API_EXPORT void throwTestClass(const std::string& message);
API_EXPORT void* getTestClassTypeInfo();