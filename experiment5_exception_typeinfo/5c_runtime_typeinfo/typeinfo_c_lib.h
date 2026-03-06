#pragma once

// C interface for safer dlopen testing
extern "C" {
    __attribute__((visibility("default"))) void throw_test_exception_c(const char* message);
    __attribute__((visibility("default"))) void* get_test_exception_typeinfo_c();
    __attribute__((visibility("default"))) const char* get_test_exception_typename_c();
    __attribute__((visibility("default"))) unsigned long get_test_exception_hash_c();
    __attribute__((visibility("default"))) int test_exception_catching_c();
}