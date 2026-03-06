#include "foo.h"
#include <iostream>
#include <dlfcn.h>
#include <cstring>

void call_lib(const char * lib_path, const char * msg, bool unload = true, const char * func_name = "CallBar") {
    std::cout << "\n[DLOPEN] ==================== Loading library ====================" << std::endl;
    std::cout << "[DLOPEN] Library path: " << lib_path << std::endl;
    std::cout << "[DLOPEN] Function name: " << func_name << std::endl;
    std::cout << "[DLOPEN] Message: \"" << msg << "\"" << std::endl;
    std::cout << "[DLOPEN] Will unload: " << (unload ? "YES" : "NO") << std::endl;
    
    void * handle = dlopen(lib_path, RTLD_NOW | RTLD_LOCAL);

    if (!handle) {
        std::cerr << "[DLOPEN ERROR] Unable to load: " << lib_path
                  << ", error: " << dlerror()
                  << std::endl;
        exit(2);
    }

    std::cout << "[DLOPEN SUCCESS] Library loaded, handle: " << handle << std::endl;

    CALL_BAR func = (CALL_BAR)dlsym(handle, func_name);

    if (!func) {
        std::cerr << "[DLSYM ERROR] Unable to find function " << func_name
                  << ", error: " << dlerror()
                  << std::endl;
        dlclose(handle);
        exit(3);
    }

    std::cout << "[DLSYM SUCCESS] Function found: " << func_name << " at address: " << (void *)func << std::endl;
    std::cout << "[CALL] Calling function..." << std::endl;

    func(msg);

    std::cout << "[CALL COMPLETE] Function call finished" << std::endl;

    if (unload) {
        std::cout << "[DLCLOSE] Unloading library..." << std::endl;
        int result = dlclose(handle);
        std::cout << "[DLCLOSE] Library unloaded, result: " << result << std::endl;
    }
    std::cout << "[DLOPEN] =================== Library operation complete ===================" << std::endl;
}

int main(int argc, char ** argv) {
    std::cout << "\n======================================================================" << std::endl;
    std::cout << "          STATIC VARIABLE LIFECYCLE EXPERIMENT STARTING" << std::endl;
    std::cout << "======================================================================" << std::endl;
    
    if (argc < 3) {
        std::cerr << "[ERROR] Usage: prog <foo.so> <foo_different_path.so> [true|false]" << std::endl;
        exit(1);
    }

    bool init_static_variable_in_first_round = false;
    if (argc >= 4) {
        init_static_variable_in_first_round = !strcasecmp("true", argv[3]);
    }

    std::cout << "[CONFIG] Library 1: " << argv[1] << std::endl;
    std::cout << "[CONFIG] Library 2: " << argv[2] << std::endl;
    std::cout << "[CONFIG] Early initialization: " << (init_static_variable_in_first_round ? "TRUE" : "FALSE") << std::endl;

    std::cout << "\n======================================================================" << std::endl;
    std::cout << "                            ROUND 1" << std::endl;
    std::cout << "======================================================================" << std::endl;
    
    if (init_static_variable_in_first_round) {
        std::cout << "[ROUND 1] Calling CallBar - WILL trigger singleton construction" << std::endl;
    }
    else {
        std::cout << "[ROUND 1] Calling CallBar3 - will NOT trigger singleton construction" << std::endl;
    }

    call_lib(argv[1], "first round", true, init_static_variable_in_first_round ? "CallBar" : "CallBar3");

    std::cout << "\n======================================================================" << std::endl;
    std::cout << "                            ROUND 2" << std::endl;
    std::cout << "======================================================================" << std::endl;
    std::cout << "[ROUND 2] Calling CallBar - WILL trigger singleton construction" << std::endl;
    std::cout << "[ROUND 2] After call, dlclose WILL destruct the singleton" << std::endl;

    call_lib(argv[2], "second round", true, "CallBar");

    std::cout << "\n======================================================================" << std::endl;
    std::cout << "                            ROUND 3" << std::endl;
    std::cout << "======================================================================" << std::endl;
    std::cout << "[ROUND 3] Calling CallBar - if static variables not initialized in Round 1..." << std::endl;
    std::cout << "[ROUND 3] This may crash due to accessing destroyed singleton!" << std::endl;

    call_lib(argv[1], "third round", true, "CallBar");
    
    std::cout << "\n======================================================================" << std::endl;
    std::cout << "            EXPERIMENT COMPLETED SUCCESSFULLY (NO CRASH!)" << std::endl;  
    std::cout << "======================================================================" << std::endl;
    return 0;
}
