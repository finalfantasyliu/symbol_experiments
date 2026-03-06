#include "foo.h"
#include "mm.h"
#include "string.h"

class Output {
public:
    Output() {
        std::cout << "[CONSTRUCTOR] Output instance construct: " << this << " +++++++++++++++++==" << std::endl;
        data = strdup("xxxxxxxxxxxx");
        std::cout << "[DATA ALLOC] Output(" << this << ") allocated data at: " << (void*)data 
                  << ", content: " << data << std::endl;
    }

    ~Output() {
        std::cout << "[DESTRUCTOR] Output instance destruct: " << this << ", data: " << (void*)data << std::endl;
        if (data) {
            std::cout << "[DATA FREE] Output(" << this << ") freeing data at: " << (void*)data 
                      << ", content: " << data << std::endl;
            free(data);
        }
        data = nullptr;
        std::cout << "[DESTRUCTOR COMPLETE] Output(" << this << ") destruction complete" << std::endl;
    }

    void bar(const char * msg) {
        std::cout << "[METHOD] Output::bar(" << msg << ") called on: " << this 
                  << ", data: " << (void*)data << ", content: " << (data ? data : "NULL") << std::endl;
    }

    char * data = nullptr;
};

class FooImpl : public CSingleton<FooImpl> {
public:
    FooImpl() {
        std::cout << "[CONSTRUCTOR] FooImpl singleton instance construct: " << this << std::endl;
        output = new Output;
        std::cout << "[MEMBER INIT] FooImpl(" << this << ") created Output at: " << output << std::endl;
    }

    virtual ~FooImpl() {
        std::cout << "[DESTRUCTOR] FooImpl singleton instance destruct: " << this 
                  << ", output: " << output << std::endl;
        if (output) {
            std::cout << "[MEMBER DELETE] FooImpl(" << this << ") deleting Output at: " << output << std::endl;
            delete output;
        }
        output = nullptr;
        std::cout << "[DESTRUCTOR COMPLETE] FooImpl(" << this << ") destruction complete, output: " 
                  << output << std::endl;
    }

    void bar(const char * msg) {
        std::cout << "[METHOD] FooImpl::bar(" << msg << ") called on: " << this 
                  << ", output: " << output << std::endl;
        if (output) {
            output->bar(msg);
        } else {
            std::cout << "[ERROR] FooImpl::bar() output is NULL!" << std::endl;
        }
    }

private:
    Output * output = nullptr;
};

void CallBar(const char * msg) {
    std::cout << "[FUNCTION] CallBar(\"" << msg << "\") called" << std::endl;
    std::cout << "[SINGLETON] Getting FooImpl singleton instance..." << std::endl;
    auto & p = FooImpl::GetInstance();
    std::cout << "[SINGLETON] FooImpl singleton instance at: " << &p << std::endl;
    std::cout << "[CALL] Calling FooImpl::bar() on singleton..." << std::endl;
    FooImpl::GetInstance().bar(msg);
    std::cout << "[FUNCTION] CallBar(\"" << msg << "\") complete" << std::endl;
}

void CallBar3(const char * msg) {
    std::cout << "[FUNCTION] CallBar3(\"" << msg << "\") called - NO singleton access" << std::endl;
    std::cout << "[FUNCTION] CallBar3(\"" << msg << "\") complete" << std::endl;
}
