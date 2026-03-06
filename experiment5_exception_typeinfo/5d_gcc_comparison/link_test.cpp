#include "test_lib.h"
#include <iostream>
#include <typeinfo>

int main() {
    std::cout << "Link Test - This will fail with hidden visibility" << std::endl;
    std::cout << "=================================================" << std::endl;
    
    // This line will cause link failure because TestClass typeinfo is hidden
    std::cout << "Attempting to access TestClass typeinfo..." << std::endl;
    std::cout << "TestClass typeinfo address: " << &typeid(TestClass) << std::endl;
    
    // If we reach here, the link succeeded
    try {
        throwTestClass("Link test successful");
    } catch (const TestClass& e) {
        std::cout << "Caught TestClass: " << e.what() << std::endl;
    }
    
    return 0;
}