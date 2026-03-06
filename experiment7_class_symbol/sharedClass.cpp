#include <iostream>
struct foo {
	static void inlineStaticFunc();
void inlineFunc();
};
void foo::inlineStaticFunc(){
	std::cout<<"I'm from shared library foo::inlineStaticFunc"<<std::endl;
}

void foo::inlineFunc(){
	std::cout<<"I'm from shared library foo::inlineFunc"<<std::endl;
}
