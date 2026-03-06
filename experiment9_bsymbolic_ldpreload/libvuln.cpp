#include <iostream>

extern "C" int vulnerable_function() {
    std::cout << "Original vulnerable_function in shared library" << std::endl;
    return 42;
}

extern "C" void call_vulnerable() {
    int result = vulnerable_function();
    std::cout << "Library result: " << result << std::endl;
}