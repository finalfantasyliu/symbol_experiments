#include <iostream>
#include <dlfcn.h>
#include "shared_code.h"

int main() {
    std::cout << "=== STD_GNU_UNIQUE Symbol Experiment ===" << std::endl;
    
    // Call functions directly from main (statically linked)
    std::cout << "\n=== Main calling shared functions (statically linked) ===" << std::endl;
    increment_inline_counter_ref();
    increment_inline_counter();
    increment_static_inline_counter_ref();
    increment_static_inline_counter();
    increment_regular_static_counter();
    
    TemplateClass<int>::increment_template_counter_ref();
    TemplateClass<int>::increment_template_counter();
    TemplateClass<double>::increment_template_counter_ref();
    TemplateClass<double>::increment_template_counter();
    
    template_function_with_static<int>();
    template_function_with_static<double>();
    
    // Call the shared function
    call_shared_functions();
    
    // Now load the first library dynamically
    std::cout << "\n=== Loading first library dynamically ===" << std::endl;
    void* handle1 = dlopen("./libtest.so", RTLD_LAZY|RTLD_GLOBAL);
    if (!handle1) {
        std::cerr << "Cannot open first library: " << dlerror() << std::endl;
        return 1;
    }

    // Get the function from the first library
    typedef void (*library_test_func_t)();
    library_test_func_t library_test_functions = (library_test_func_t) dlsym(handle1, "library_test_functions");
    
    const char* dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol from first library: " << dlsym_error << std::endl;
        dlclose(handle1);
        return 1;
    }
    
    // Call the function from the first dynamically loaded library
    library_test_functions();
    
    // Now load the second library dynamically
    std::cout << "\n=== Loading second library dynamically ===" << std::endl;
    void* handle2 = dlopen("./libtest2.so", RTLD_LAZY);
    if (!handle2) {
        std::cerr << "Cannot open second library: " << dlerror() << std::endl;
        dlclose(handle1);
        return 1;
    }
    
    // Get functions from the second library
    library_test_func_t library2_test_functions = (library_test_func_t) dlsym(handle2, "library2_test_functions");

    dlsym_error = dlerror();
    if (dlsym_error) {
        std::cerr << "Cannot load symbol from second library: " << dlsym_error << std::endl;
        dlclose(handle1);
        dlclose(handle2);
        return 1;
    }
    
    // Call the function from the second dynamically loaded library
    library2_test_functions();
    
    // Call the first library again to see if it was affected
    std::cout << "\n=== Calling first library again (after loading second) ===" << std::endl;
    library_test_functions();
    
    // Call functions again from main to see if counters continue
    std::cout << "\n=== Main calling shared functions again (after loading both libraries) ===" << std::endl;
    increment_inline_counter_ref();
    increment_inline_counter();
    increment_static_inline_counter_ref();
    increment_static_inline_counter();
    increment_regular_static_counter();
    
    TemplateClass<int>::increment_template_counter_ref();
    TemplateClass<int>::increment_template_counter();
    TemplateClass<double>::increment_template_counter_ref();
    TemplateClass<double>::increment_template_counter();
    
    template_function_with_static<int>();
    template_function_with_static<double>();
    
    dlclose(handle1);
    dlclose(handle2);
    return 0;
}