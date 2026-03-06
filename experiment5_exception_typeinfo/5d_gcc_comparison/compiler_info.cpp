#include <iostream>
#include <string>

#ifndef COMPILER_VERSION
#define COMPILER_VERSION "Unknown"
#endif

void showCompilerInfo() {
    std::cout << "=== Compiler Information ===" << std::endl;
    std::cout << "Version: " << COMPILER_VERSION << std::endl;
    
    // GCC version detection
    #ifdef __GNUC__
        std::cout << "GCC Version: " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__ << std::endl;
        
        #if __GNUC__ >= 11
            std::cout << "Category: Modern GCC (11+)" << std::endl;
        #elif __GNUC__ >= 8
            std::cout << "Category: Recent GCC (8-10)" << std::endl;
        #elif __GNUC__ >= 5
            std::cout << "Category: Older GCC (5-7)" << std::endl;
        #else
            std::cout << "Category: Very Old GCC (<5)" << std::endl;
        #endif
    #endif
    
    // Check visibility support
    #ifdef __has_attribute
        #if __has_attribute(visibility)
            std::cout << "Visibility attribute: Supported" << std::endl;
        #else
            std::cout << "Visibility attribute: Not supported" << std::endl;
        #endif
    #else
        std::cout << "Visibility attribute: Unknown (__has_attribute not available)" << std::endl;
    #endif
    
    // Check C++ standard
    std::cout << "C++ Standard: ";
    #if __cplusplus >= 202002L
        std::cout << "C++20 or later" << std::endl;
    #elif __cplusplus >= 201703L
        std::cout << "C++17" << std::endl;
    #elif __cplusplus >= 201402L
        std::cout << "C++14" << std::endl;
    #elif __cplusplus >= 201103L
        std::cout << "C++11" << std::endl;
    #else
        std::cout << "Pre-C++11" << std::endl;
    #endif
    
    std::cout << "__cplusplus value: " << __cplusplus << std::endl;
}

void showExpectedBehavior() {
    std::cout << "\n=== Expected Behavior by GCC Version ===" << std::endl;
    
    #ifdef __GNUC__
        #if __GNUC__ >= 11
            std::cout << "GCC 11+:" << std::endl;
            std::cout << "• Excellent exception handling across modules" << std::endl;
            std::cout << "• Strong typeinfo sharing mechanisms" << std::endl;
            std::cout << "• Link-time protection against visibility issues" << std::endl;
            std::cout << "• Expected outcome: Link failure with hidden visibility" << std::endl;
        #elif __GNUC__ >= 8
            std::cout << "GCC 8-10:" << std::endl;
            std::cout << "• Good exception handling across modules" << std::endl;
            std::cout << "• Reliable typeinfo sharing" << std::endl;
            std::cout << "• Link-time detection of visibility issues" << std::endl;
            std::cout << "• Expected outcome: Link failure with hidden visibility" << std::endl;
        #elif __GNUC__ >= 5
            std::cout << "GCC 5-7:" << std::endl;
            std::cout << "• Basic exception handling across modules" << std::endl;
            std::cout << "• Some typeinfo sharing issues possible" << std::endl;
            std::cout << "• May allow problematic links" << std::endl;
            std::cout << "• Expected outcome: Possible runtime issues" << std::endl;
        #else
            std::cout << "GCC <5:" << std::endl;
            std::cout << "• Limited cross-module exception support" << std::endl;
            std::cout << "• Frequent typeinfo sharing problems" << std::endl;
            std::cout << "• Higher risk of runtime failures" << std::endl;
            std::cout << "• Expected outcome: Various runtime issues" << std::endl;
        #endif
    #else
        std::cout << "Non-GCC compiler detected" << std::endl;
    #endif
}

void showVisibilityImpact() {
    std::cout << "\n=== Symbol Visibility Impact ===" << std::endl;
    std::cout << "With -fvisibility=hidden:" << std::endl;
    std::cout << "• Class typeinfo symbols become local (not exported)" << std::endl;
    std::cout << "• Main program cannot resolve typeinfo references" << std::endl;
    std::cout << "• Link-time failure: 'undefined reference to typeinfo'" << std::endl;
    std::cout << "• This is actually GOOD - prevents runtime issues" << std::endl;
    
    std::cout << "\nWithout visibility restrictions:" << std::endl;
    std::cout << "• Typeinfo symbols are exported by default" << std::endl;
    std::cout << "• Cross-module type identity works correctly" << std::endl;
    std::cout << "• Exception handling works as expected" << std::endl;
    
    std::cout << "\nWorkaround:" << std::endl;
    std::cout << "• Use __attribute__((visibility(\"default\"))) on exception classes" << std::endl;
    std::cout << "• Or compile without -fvisibility=hidden for public APIs" << std::endl;
}

int main() {
    std::cout << "GCC Version and Behavior Analysis" << std::endl;
    std::cout << "================================" << std::endl;
    
    showCompilerInfo();
    showExpectedBehavior();
    showVisibilityImpact();
    
    std::cout << "\n=== Testing Instructions ===" << std::endl;
    std::cout << "1. Try building the link_test target" << std::endl;
    std::cout << "2. Check for 'undefined reference to typeinfo' errors" << std::endl;
    std::cout << "3. Examine symbol tables with nm command" << std::endl;
    std::cout << "4. Compare results with different GCC versions" << std::endl;
    
    return 0;
}