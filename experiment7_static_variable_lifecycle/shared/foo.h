#pragma once

extern "C"
{
    void CallBar(const char * msg);
    typedef void (*CALL_BAR)(const char *msg);
    void CallBar3(const char * msg);
    typedef void (*CALL_BAR3)(const char *msg);
}

#include <iostream>
#include <memory>

template<class T>
class Bar {
public:
    virtual ~Bar() {
        std::cout << "[DESTRUCTOR] Bar<" << typeid(T).name() << "> instance destruct: " << this 
                  << ", m_FooPtr: " << m_FooPtr.get() 
                  << ", static instance ptr: " << &GetInstance() << std::endl;
    }

    Bar(T * p) : m_FooPtr{p}
    {
        std::cout << "[CONSTRUCTOR] Bar<" << typeid(T).name() << "> instance construct: " << this 
                  << ", received ptr: " << p 
                  << ", static instance ptr: " << &GetInstance() << std::endl;
        GetInstance() = m_FooPtr.get();
        std::cout << "[STATIC] Bar<" << typeid(T).name() << "> static instance now points to: " 
                  << GetInstance() << std::endl;
    }

    std::unique_ptr<T> m_FooPtr;

    T * & GetInstance() {
        static T * instance = NULL;
        std::cout << "[STATIC ACCESS] Bar<" << typeid(T).name() << ">::GetInstance() static var address: " 
                  << &instance << ", value: " << instance << std::endl;
        return instance;
    }
};

template<class T>
class Foo {
public:
    Foo() {
        std::cout << "[CONSTRUCTOR] Foo<" << typeid(T).name() << "> instance construct: " << this << std::endl;
    }

    virtual ~Foo() {
        std::cout << "[DESTRUCTOR] Foo<" << typeid(T).name() << "> instance destruct: " << this << std::endl;
    }

public:
    void bar(const char * msg) {
        std::cout << "[METHOD] Foo<" << typeid(T).name() << ">::bar(" << msg << ") called on: " << this << std::endl;
    }

    static T * GetInstance() {
        std::cout << "[STATIC METHOD] Foo<" << typeid(T).name() << ">::GetInstance() called" << std::endl;
        static Bar<T> instance{new T};
        std::cout << "[STATIC INIT] Foo<" << typeid(T).name() << "> static Bar<T> instance at: " << &instance << std::endl;
        
        T* result = instance.GetInstance();
        std::cout << "[STATIC RETURN] Foo<" << typeid(T).name() << ">::GetInstance() returning: " << result << std::endl;
        return result;
    }

};
