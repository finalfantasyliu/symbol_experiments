#include <iostream>
#include <exception>
#include <typeinfo>

// Local exception class for self-contained testing
class LocalTestException : public std::exception {
private:
    std::string message_;
public:
    explicit LocalTestException(const std::string& msg) : message_(msg) {}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

void testBasicExceptionHandling() {
    std::cout << "\n=== Basic Exception Handling Test ===" << std::endl;
    
    try {
        throw LocalTestException("Basic test");
    } catch (const LocalTestException& e) {
        std::cout << "✅ SUCCESS: Caught LocalTestException: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "⚠️ PARTIAL: Caught as std::exception: " << e.what() << std::endl;
    } catch (...) {
        std::cout << "❌ FAILURE: Caught unknown exception" << std::endl;
    }
}

void testTypeInfoConsistency() {
    std::cout << "\n=== TypeInfo Consistency Test ===" << std::endl;
    
    LocalTestException e1("test1");
    LocalTestException e2("test2");
    
    const std::type_info& t1 = typeid(e1);
    const std::type_info& t2 = typeid(e2);
    const std::type_info& t3 = typeid(LocalTestException);
    
    std::cout << "TypeInfo addresses:" << std::endl;
    std::cout << "  Instance 1: " << &t1 << std::endl;
    std::cout << "  Instance 2: " << &t2 << std::endl;
    std::cout << "  Type: " << &t3 << std::endl;
    
    bool consistent = (&t1 == &t2) && (&t2 == &t3);
    std::cout << "Consistency: " << (consistent ? "✅ GOOD" : "❌ PROBLEM") << std::endl;
    
    std::cout << "TypeInfo details:" << std::endl;
    std::cout << "  Name: " << t1.name() << std::endl;
    std::cout << "  Hash: " << t1.hash_code() << std::endl;
}

void demonstrateGCCBehavior() {
    std::cout << "\n=== GCC Behavior Demonstration ===" << std::endl;
    
    // Show current compiler behavior
    #ifdef __GNUC__
        std::cout << "Compiled with GCC " << __GNUC__ << "." << __GNUC_MINOR__ << "." << __GNUC_PATCHLEVEL__ << std::endl;
        
        #if __GNUC__ >= 8
            std::cout << "Modern GCC behavior:" << std::endl;
            std::cout << "• Exception handling is very reliable" << std::endl;
            std::cout << "• TypeInfo sharing works well within single modules" << std::endl;
            std::cout << "• Link-time protection against cross-module visibility issues" << std::endl;
        #else
            std::cout << "Older GCC behavior:" << std::endl;
            std::cout << "• Exception handling may have edge cases" << std::endl;
            std::cout << "• TypeInfo sharing less reliable across modules" << std::endl;
            std::cout << "• May allow problematic runtime behavior" << std::endl;
        #endif
    #else
        std::cout << "Non-GCC compiler detected" << std::endl;
    #endif
    
    // Test exception polymorphism
    std::cout << "\nTesting polymorphic exception handling:" << std::endl;
    
    std::exception* base_ptr = new LocalTestException("Polymorphic test");
    
    try {
        throw *base_ptr;
    } catch (const LocalTestException& e) {
        std::cout << "✅ Caught as derived type: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cout << "⚠️ Caught as base type: " << e.what() << std::endl;
    }
    
    delete base_ptr;
}

int main() {
    std::cout << "Static Self-Contained GCC Behavior Test" << std::endl;
    std::cout << "=======================================" << std::endl;
    
    testBasicExceptionHandling();
    testTypeInfoConsistency();
    demonstrateGCCBehavior();
    
    std::cout << "\n=== Summary ===" << std::endl;
    std::cout << "This static test shows baseline GCC exception handling behavior." << std::endl;
    std::cout << "All tests should pass regardless of GCC version since there are" << std::endl;
    std::cout << "no cross-module dependencies or visibility issues." << std::endl;
    std::cout << "" << std::endl;
    std::cout << "The real differences between GCC versions appear in:" << std::endl;
    std::cout << "• Cross-module exception handling" << std::endl;
    std::cout << "• Symbol visibility enforcement" << std::endl;
    std::cout << "• Dynamic loading scenarios" << std::endl;
    
    return 0;
}