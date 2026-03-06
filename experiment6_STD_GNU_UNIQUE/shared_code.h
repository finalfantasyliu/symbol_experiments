#pragma once
#include <iostream>
#include <memory>

// Regular inline function with static variable - returns reference
inline int& get_inline_static_counter() {
    static int counter = 0;
    return counter;
}

inline void increment_inline_counter_ref() {
    ++get_inline_static_counter();
    std::cout << "Inline static counter (ref): " << get_inline_static_counter() 
              << " (address: " << &get_inline_static_counter() << ")" << std::endl;
}

// Regular inline function with static variable - modifies internally
inline void increment_inline_counter() {
    static int counter = 0;
    ++counter;
    std::cout << "Inline static counter (direct): " << counter 
              << " (address: " << &counter << ")" << std::endl;
}

// Static inline function with static variable - returns reference
static inline int& get_static_inline_counter() {
    static int counter = 100;
    return counter;
}

static inline void increment_static_inline_counter_ref() {
    ++get_static_inline_counter();
    std::cout << "Static inline counter (ref): " << get_static_inline_counter() 
              << " (address: " << &get_static_inline_counter() << ")" << std::endl;
}

// Static inline function with static variable - modifies internally
static inline void increment_static_inline_counter() {
    static int counter = 100;
    ++counter;
    std::cout << "Static inline counter (direct): " << counter 
              << " (address: " << &counter << ")" << std::endl;
}

// Regular function with static variable - modifies internally
void increment_regular_static_counter();

template<typename T>
class TemplateClass {
public:
    static int& get_template_static_counter() {
        static int counter = 0;
        return counter;
    }
    
    static void increment_template_counter_ref() {
        ++get_template_static_counter();
        std::cout << "Template<" << typeid(T).name() << "> static counter (ref): " 
                  << get_template_static_counter() 
                  << " (address: " << &get_template_static_counter() << ")" << std::endl;
    }
    
    static void increment_template_counter() {
        static int counter = 0;
        ++counter;
        std::cout << "Template<" << typeid(T).name() << "> static counter (direct): " 
                  << counter << " (address: " << &counter << ")" << std::endl;
    }
};

template<typename T>
void template_function_with_static() {
    static std::unique_ptr<int> static_ptr = std::make_unique<int>(0);
    (*static_ptr)++;
    std::cout << "Template function<" << typeid(T).name() << "> static value: " 
              << *static_ptr << " (address: " << static_ptr.get() << ")" << std::endl;
}

void call_shared_functions();