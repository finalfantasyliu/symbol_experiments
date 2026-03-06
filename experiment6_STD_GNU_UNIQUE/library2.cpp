#include "shared_code.h"

extern "C" {
    __attribute__((visibility("default")))
    void library2_test_functions() {
        std::cout << "\n=== Library2 calling shared functions ===" << std::endl;
        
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

}