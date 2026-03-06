#include <iostream>

extern "C" void call_vulnerable();

int main() {
    std::cout << "Starting program with shared library..." << std::endl;
    call_vulnerable();
    return 0;
}