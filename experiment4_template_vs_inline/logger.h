#pragma once
#include <iostream>
#include <string>
#include <memory>

enum class LOGAPP {
    LOADER,
    ENGINE,
    DAEMON
};

class Logger {
public:
    void Setup();
    LOGAPP app_;
    
    // 基本的 logger 創建方法
    static std::shared_ptr<Logger> &Loader() {
        if (loader_ == nullptr) {
            loader_ = std::make_shared<Logger>();
            loader_->app_ = LOGAPP::LOADER;
            loader_->Setup();
        }
        return loader_;
    }
    
    static std::shared_ptr<Logger> &Engine() {
        if (engine_ == nullptr) {
            engine_ = std::make_shared<Logger>();
            engine_->app_ = LOGAPP::ENGINE;
            engine_->Setup();
        }
        return engine_;
    }
    
    template <typename T>
    void Info(const T &msg) {
        std::cout << "[" << GetAppName() << "] INFO: " << msg << std::endl;
    }
    
    template <typename T>
    void Debug(const T &msg) {
        std::cout << "[" << GetAppName() << "] DEBUG: " << msg << std::endl;
    }

    /**
     * ========== C++17 INLINE VARIABLE 測試 ==========
     * 
     * 這些變量和函數使用 C++17 的 inline 關鍵字
     * 預期產生 GNU_UNIQUE_SYMBOL ('u' 類型)
     */
    inline static int inline_counter = 0;
    
    inline static void increment_inline_counter() {
        inline_counter++;
        std::cout << "INLINE counter: " << inline_counter 
                  << " (address: " << &inline_counter << ")" << std::endl;
    }
    
    inline static void inline_shared_operation() {
        static int* inline_static_ptr = nullptr;
        if (inline_static_ptr == nullptr) {
            inline_static_ptr = new int(100);
            std::cout << "INLINE: Created static_ptr: " << inline_static_ptr 
                      << " value: " << *inline_static_ptr
                      << " (ptr addr: " << &inline_static_ptr << ")" << std::endl;
        } else {
            (*inline_static_ptr)++;
            std::cout << "INLINE: Modified static_ptr: " << inline_static_ptr 
                      << " value: " << *inline_static_ptr  
                      << " (ptr addr: " << &inline_static_ptr << ")" << std::endl;
        }
    }

private:
    static std::shared_ptr<Logger> loader_;
    static std::shared_ptr<Logger> engine_;
    static std::shared_ptr<Logger> edr_;
    
    std::string GetAppName() {
        switch (app_) {
            case LOGAPP::LOADER: return "LOADER";
            case LOGAPP::ENGINE: return "ENGINE";
            case LOGAPP::DAEMON: return "DAEMON";
            default: return "UNKNOWN";
        }
    }
};

/**
 * ========== TEMPLATE STATIC VARIABLE 測試 ==========
 * 
 * 這些是 template 中的 static variables
 * 預期產生普通的 local symbols ('l' 類型)
 */
template<typename T>
class TemplateWithStatic {
public:
    static std::shared_ptr<T>& getInstance() {
        static std::shared_ptr<T> instance = std::make_shared<T>();
        std::cout << "TEMPLATE getInstance: address: " << &instance 
                  << " value: " << instance.get() << std::endl;
        return instance;
    }
    
    static int& getCounter() {
        static int counter = 0;
        counter++;
        std::cout << "TEMPLATE counter: " << counter 
                  << " (address: " << &counter << ")" << std::endl;
        return counter;
    }
    
    // Template function with static variable inside
    static void templateStaticOperation() {
        static int* template_static_ptr = nullptr;
        if (template_static_ptr == nullptr) {
            template_static_ptr = new int(200);
            std::cout << "TEMPLATE: Created static_ptr: " << template_static_ptr 
                      << " value: " << *template_static_ptr
                      << " (ptr addr: " << &template_static_ptr << ")" << std::endl;
        } else {
            (*template_static_ptr)++;
            std::cout << "TEMPLATE: Modified static_ptr: " << template_static_ptr 
                      << " value: " << *template_static_ptr
                      << " (ptr addr: " << &template_static_ptr << ")" << std::endl;
        }
    }
};

/**
 * ========== TEMPLATE FUNCTION STATIC VARIABLE 測試 ==========
 * 
 * 測試在 template function 中的 static variable 行為
 */
template<typename T>
void templateFunction() {
    static int counter = 0;
    static void* first_address = nullptr;
    
    if (first_address == nullptr) {
        first_address = &counter;
    }
    
    counter++;
    std::cout << "TEMPLATE FUNCTION counter: " << counter 
              << " address: " << &counter
              << " first_address: " << first_address
              << " (same? " << (first_address == &counter ? "YES" : "NO") << ")" << std::endl;
}

/**
 * ========== 非模板對照組 ==========
 */
class NonTemplateWithStatic {
public:
    static std::shared_ptr<int>& getInstance() {
        static std::shared_ptr<int> instance = std::make_shared<int>(42);
        std::cout << "NON-TEMPLATE getInstance: address: " << &instance 
                  << " value: " << instance.get() << std::endl;
        return instance;
    }
    
    static int& getCounter() {
        static int counter = 0;
        counter++;
        std::cout << "NON-TEMPLATE counter: " << counter 
                  << " (address: " << &counter << ")" << std::endl;
        return counter;
    }
};

void nonTemplateFunction() {
    static int counter = 0;
    static void* first_address = nullptr;
    
    if (first_address == nullptr) {
        first_address = &counter;
    }
    
    counter++;
    std::cout << "NON-TEMPLATE FUNCTION counter: " << counter 
              << " address: " << &counter
              << " first_address: " << first_address
              << " (same? " << (first_address == &counter ? "YES" : "NO") << ")" << std::endl;
}

// 測試用類型
class TypeA { public: int value = 1; };
class TypeB { public: int value = 2; };
class TestClass { public: int value = 99; };