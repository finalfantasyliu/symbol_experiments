#include <iostream>

extern "C" int vulnerable_function() {
    std::cout << "Original vulnerable_function called" << std::endl;
    return 42;
}

int main() {
    std::cout << "Starting program..." << std::endl;
    int result = vulnerable_function();
    std::cout << "Result: " << result << std::endl;
    return 0;
}