#include <iostream>
#include <dlfcn.h>
#include "testClass.hpp"
int main(){

std::cout << "--- TEST FUNCTION FROM MAIN PROGRAM ---\n";
    foo f;
    f.inlineFunc();
    f.inlineStaticFunc();

    std::cout << "\n--- LOADING SHARED LIBRARY ---\n";
    void* handle = dlopen("./libsharedclass.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "Cannot open library: " << dlerror() << std::endl;
        return 1;
    }

    typedef void (*test_t)();
    test_t test_from_shared = (test_t) dlsym(handle, "test");

    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol 'test': " << dlsym_error << std::endl;
        dlclose(handle);
        return 1;
    }

    std::cout << "\n--- TEST FUNCTION FROM SHARED LIBRARY ---\n";
test_from_shared();

}