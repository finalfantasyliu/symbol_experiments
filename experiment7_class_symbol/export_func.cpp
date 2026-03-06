#include "testClass.hpp"
extern "C"{
    __attribute__((visibility("default")))
   void test() {
        foo f;
f.inlineFunc();
        f.inlineStaticFunc();    //static成员函数也是默认inline
    }
}