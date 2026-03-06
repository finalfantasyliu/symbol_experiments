#pragma once

// C interface to avoid C++ name mangling issues
extern "C" {
    // Function that throws CustomException but we'll try to catch it externally
    __attribute__((visibility("default"))) void throw_custom_exception_c(const char* message);
    
    // Function that demonstrates the failure scenario
    __attribute__((visibility("default"))) void demonstrate_typeinfo_failure();
    
    // Get typeinfo address for comparison
    __attribute__((visibility("default"))) void* get_custom_exception_typeinfo_c();
}