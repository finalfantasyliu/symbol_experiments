#include "typeinfo_lib.h"
#include <iostream>
#include <typeinfo>
#include <iomanip>
#include <vector>

struct TypeInfoData {
    void* address;
    const char* name;
    size_t hash;
    std::string location;
};

void printTypeInfoTable(const std::vector<TypeInfoData>& data) {
    std::cout << std::left;
    std::cout << std::setw(20) << "Location" 
              << std::setw(18) << "Address" 
              << std::setw(25) << "Name" 
              << std::setw(20) << "Hash" << std::endl;
    std::cout << std::string(80, '-') << std::endl;
    
    for (const auto& item : data) {
        std::cout << std::setw(20) << item.location
                  << std::setw(18) << item.address
                  << std::setw(25) << item.name
                  << std::setw(20) << item.hash << std::endl;
    }
}

void analyzeTypeInfoConsistency() {
    std::cout << "\n=== TypeInfo Consistency Analysis ===" << std::endl;
    
    std::vector<TypeInfoData> data;
    
    // Collect typeinfo from different sources
    data.push_back({
        const_cast<std::type_info*>(&typeid(TestException)),
        typeid(TestException).name(),
        typeid(TestException).hash_code(),
        "Main (type)"
    });
    
    TestException instance("test");
    data.push_back({
        const_cast<std::type_info*>(&typeid(instance)),
        typeid(instance).name(),
        typeid(instance).hash_code(),
        "Main (instance)"
    });
    
    data.push_back({
        getTestExceptionTypeInfo(),
        getTestExceptionTypeName(),
        getTestExceptionTypeHash(),
        "Library"
    });
    
    // Test through exception throwing
    try {
        throwTestException("Address analysis test");
    } catch (const TestException& e) {
        data.push_back({
            const_cast<std::type_info*>(&typeid(e)),
            typeid(e).name(),
            typeid(e).hash_code(),
            "Caught exception"
        });
    }
    
    printTypeInfoTable(data);
    
    // Analysis
    bool all_addresses_same = true;
    bool all_names_same = true;
    bool all_hashes_same = true;
    
    for (size_t i = 1; i < data.size(); ++i) {
        if (data[i].address != data[0].address) all_addresses_same = false;
        if (strcmp(data[i].name, data[0].name) != 0) all_names_same = false;
        if (data[i].hash != data[0].hash) all_hashes_same = false;
    }
    
    std::cout << "\n--- Consistency Results ---" << std::endl;
    std::cout << "All addresses identical: " << (all_addresses_same ? "✅ YES" : "❌ NO") << std::endl;
    std::cout << "All names identical: " << (all_names_same ? "✅ YES" : "❌ NO") << std::endl;
    std::cout << "All hashes identical: " << (all_hashes_same ? "✅ YES" : "❌ NO") << std::endl;
    
    if (all_addresses_same && all_names_same && all_hashes_same) {
        std::cout << "\n🎉 PERFECT: Complete typeinfo consistency!" << std::endl;
    } else if (all_names_same && all_hashes_same) {
        std::cout << "\n⚠️ GOOD: Name/hash consistency, but address differences" << std::endl;
        std::cout << "This might still work for exception handling." << std::endl;
    } else {
        std::cout << "\n🚨 PROBLEM: Significant typeinfo inconsistency detected!" << std::endl;
    }
}

void testExceptionIdentity() {
    std::cout << "\n=== Exception Identity Testing ===" << std::endl;
    
    // Create exceptions from different sources
    TestException local_ex("local");
    
    std::cout << "Testing exception type identity..." << std::endl;
    
    // Test 1: Local vs Library exception catching
    std::cout << "\n--- Test 1: Local Exception ---" << std::endl;
    try {
        throw local_ex;
    } catch (const TestException& e) {
        std::cout << "✅ Caught local TestException" << std::endl;
        std::cout << "TypeInfo: " << &typeid(e) << std::endl;
    }
    
    // Test 2: Library exception catching
    std::cout << "\n--- Test 2: Library Exception ---" << std::endl;
    try {
        throwTestException("Library exception");
    } catch (const TestException& e) {
        std::cout << "✅ Caught library TestException" << std::endl;
        std::cout << "TypeInfo: " << &typeid(e) << std::endl;
    }
    
    // Test 3: Cross-catching test
    std::cout << "\n--- Test 3: Cross-Module Catching ---" << std::endl;
    bool main_catches_lib = false;
    bool lib_catches_main = false;
    
    // Can main catch library exception?
    try {
        throwTestException("Cross-module test");
        main_catches_lib = false;
    } catch (const TestException&) {
        main_catches_lib = true;
    } catch (...) {
        main_catches_lib = false;
    }
    
    // Can library catch its own exception?
    lib_catches_main = testExceptionCatching();
    
    std::cout << "Main catches library exception: " << (main_catches_lib ? "✅ YES" : "❌ NO") << std::endl;
    std::cout << "Library catches own exception: " << (lib_catches_main ? "✅ YES" : "❌ NO") << std::endl;
    
    if (main_catches_lib && lib_catches_main) {
        std::cout << "\n🎉 Excellent cross-module exception handling!" << std::endl;
    } else if (lib_catches_main && !main_catches_lib) {
        std::cout << "\n⚠️ Possible typeinfo visibility issue affecting cross-module catching" << std::endl;
    } else {
        std::cout << "\n🚨 Serious exception handling problems detected!" << std::endl;
    }
}

int main() {
    std::cout << "TypeInfo Address Analyzer" << std::endl;
    std::cout << "========================" << std::endl;
    
    analyzeTypeInfoConsistency();
    testExceptionIdentity();
    
    std::cout << "\n=== Technical Notes ===" << std::endl;
    std::cout << "• TypeInfo addresses should be identical for proper exception handling" << std::endl;
    std::cout << "• Name mangling should be consistent across compilation units" << std::endl;
    std::cout << "• Hash codes provide alternative identity checking method" << std::endl;
    std::cout << "• Address differences indicate potential symbol visibility issues" << std::endl;
    
    return 0;
}