#include "shared_code.h"

void increment_regular_static_counter() {
    static int counter = 200;
    ++counter;
    std::cout << "Regular function static counter: " << counter 
              << " (address: " << &counter << ")" << std::endl;
}

void call_shared_functions() {
    std::cout << "\n=== Calling functions from shared_code.cpp ===" << std::endl;
    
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
}