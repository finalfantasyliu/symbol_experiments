#include "typeinfo_lib.h"
#include <iostream>
#include <typeinfo>

void compareTypeInfoAddresses() {
    std::cout << "\n=== TypeInfo Address Comparison ===" << std::endl;
    
    // Get typeinfo from main program
    void* main_typeinfo = const_cast<std::type_info*>(&typeid(TestException));
    const char* main_typename = typeid(TestException).name();
    size_t main_hash = typeid(TestException).hash_code();
    
    // Get typeinfo from library
    void* lib_typeinfo = getTestExceptionTypeInfo();
    const char* lib_typename = getTestExceptionTypeName();
    size_t lib_hash = getTestExceptionTypeHash();
    
    std::cout << "Main program TypeInfo address: " << main_typeinfo << std::endl;
    std::cout << "Library TypeInfo address: " << lib_typeinfo << std::endl;
    std::cout << "Addresses match: " << (main_typeinfo == lib_typeinfo ? "YES" : "NO") << std::endl;
    
    std::cout << "\nMain program TypeInfo name: " << main_typename << std::endl;
    std::cout << "Library TypeInfo name: " << lib_typename << std::endl;
    std::cout << "Names match: " << (strcmp(main_typename, lib_typename) == 0 ? "YES" : "NO") << std::endl;
    
    std::cout << "\nMain program TypeInfo hash: " << main_hash << std::endl;
    std::cout << "Library TypeInfo hash: " << lib_hash << std::endl;
    std::cout << "Hashes match: " << (main_hash == lib_hash ? "YES" : "NO") << std::endl;
    
    if (main_typeinfo == lib_typeinfo) {
        std::cout << "\n✅ SUCCESS: TypeInfo sharing is working correctly!" << std::endl;
        std::cout << "This means exception handling should work properly across modules." << std::endl;
    } else {
        std::cout << "\n❌ WARNING: TypeInfo addresses differ!" << std::endl;
        std::cout << "This could indicate a symbol visibility issue." << std::endl;
        std::cout << "Exception handling might not work as expected." << std::endl;
    }
}

void testExceptionHandling() {
    std::cout << "\n=== Cross-Module Exception Handling Test ===" << std::endl;
    
    // Test 1: Library internal test
    std::cout << "\n--- Test 1: Library Internal Catching ---" << std::endl;
    bool internal_result = testExceptionCatching();
    std::cout << "Internal catching result: " << (internal_result ? "SUCCESS" : "FAILED") << std::endl;
    
    // Test 2: Main program catching library exception
    std::cout << "\n--- Test 2: Main Program Catching Library Exception ---" << std::endl;
    try {
        throwTestException("Cross-module test");
    } catch (const TestException& e) {
        std::cout << "Main: ✅ SUCCESS - Caught TestException: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Main: ⚠️ PARTIAL - Caught as std::exception: " << e.what() << std::endl;
        std::cout << "This suggests typeinfo mismatch!" << std::endl;
    } catch (...) {
        std::cout << "Main: ❌ FAILURE - Caught unknown exception" << std::endl;
    }
}

void analyzeTypeInfoBehavior() {
    std::cout << "\n=== TypeInfo Behavior Analysis ===" << std::endl;
    
    // Create multiple instances to test consistency
    TestException e1("Test 1");
    TestException e2("Test 2");
    
    const std::type_info& t1 = typeid(e1);
    const std::type_info& t2 = typeid(e2);
    const std::type_info& t3 = typeid(TestException);
    
    std::cout << "TypeInfo from instance 1: " << &t1 << std::endl;
    std::cout << "TypeInfo from instance 2: " << &t2 << std::endl;
    std::cout << "TypeInfo from type: " << &t3 << std::endl;
    
    std::cout << "All instances have same typeinfo: " << 
        ((&t1 == &t2) && (&t2 == &t3) ? "YES" : "NO") << std::endl;
    
    // Test operator== behavior
    std::cout << "\nTypeInfo equality tests:" << std::endl;
    std::cout << "t1 == t2: " << (t1 == t2) << std::endl;
    std::cout << "t1 == t3: " << (t1 == t3) << std::endl;
    std::cout << "t2 == t3: " << (t2 == t3) << std::endl;
}

int main() {
    std::cout << "Runtime TypeInfo Address Comparison" << std::endl;
    std::cout << "===================================" << std::endl;
    
    compareTypeInfoAddresses();
    testExceptionHandling();
    analyzeTypeInfoBehavior();
    
    std::cout << "\n=== Summary ===" << std::endl;
    std::cout << "This experiment demonstrates:" << std::endl;
    std::cout << "1. How to compare typeinfo addresses across modules" << std::endl;
    std::cout << "2. The impact on exception handling when addresses differ" << std::endl;
    std::cout << "3. Methods to analyze and debug typeinfo issues" << std::endl;
    
    return 0;
}