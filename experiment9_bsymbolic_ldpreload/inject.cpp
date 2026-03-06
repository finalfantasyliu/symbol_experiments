#include <iostream>

extern "C" int vulnerable_function() {
    std::cout << "INJECTED vulnerable_function called - LD_PRELOAD succeeded!" << std::endl;
    return 999;
}