#include<iostream>
struct foo {
    int Value;
    static int staticValue;

    void inlineFunc(){};
    void globalFunc();
    void anotherInlineFunc();            //为了说明类外定义也可以加上inline
    static void inlineStaticFunc() {std::cout<<"I'm original function\n";}    //为了说明默认static也是inline的
    static void globalStaticFunc();
};

int foo::staticValue = 1;

void foo::globalFunc() {}
inline void foo::anotherInlineFunc() {}
void foo::globalStaticFunc() {}


/*
void test(){

    foo f;
   // f.inlineFunc();            //inline类型函数，C++中调用才会产生符号
    //   f.anotherInlineFunc();    //同上
    f.inlineStaticFunc();
};
*/