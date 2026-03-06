#include<iostream>
struct foo {
    int Value;
    static int staticValue;

    void inlineFunc() {}
    void globalFunc();
    void anotherInlineFunc();            //为了说明类外定义也可以加上inline
    static void inlineStaticFunc() {std::cout<<"I'm original function\n";}    //为了说明默认static也是inline的
    static void globalStaticFunc();
};

int foo::staticValue = 1;

void foo::globalFunc() {}
inline void foo::anotherInlineFunc() {}
void foo::globalStaticFunc() {}

void test(){
foo f;
f.inlineStaticFunc();
f.anotherInlineFunc();
}
