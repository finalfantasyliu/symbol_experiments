#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <functional>

enum class LOGAPP {
    LOADER,
    ENGINE,
    DAEMON
};

class Logger {
public:
    void Setup();
    void SetLogFunc(std::function<void(const std::string &string)> log_func);
    
    LOGAPP app_;
    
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
        std::string app_name = GetAppName();
        std::cout << "[" << app_name << "] INFO: " << msg << std::endl;
    }
    
    template <typename T>
    void Debug(const T &msg) {
        std::string app_name = GetAppName();
        std::cout << "[" << app_name << "] DEBUG: " << msg << std::endl;
    }
    
    /**
     * C++17 inline static variable - 測試 GNU_UNIQUE_SYMBOL 行為
     * 
     * 重要特性:
     * 1. inline static 變量保證整個程序只有一份實例
     * 2. 編譯器生成 GNU_UNIQUE_SYMBOL (u 類型符號)
     * 3. 即使在不同編譯單元中定義，也會被鏈接器合併
     */
#ifdef VISIBILITY_INLINE_HIDDEN
    __attribute__((visibility("hidden")))
#else
    __attribute__((visibility("default")))
#endif
    inline static int global_counter = 0;
    
    /**
     * inline function 測試符號共享
     * 
     * 預期行為:
     * 1. 沒有 visibility=hidden: 應該跨模組共享
     * 2. 有 visibility=hidden: 需要明確標記才能共享
     */
#ifdef VISIBILITY_INLINE_HIDDEN
    __attribute__((visibility("hidden")))
#else
    __attribute__((visibility("default")))
#endif
    inline static void increment_counter() {
        global_counter++;
        std::cout << "Counter incremented to: " << global_counter 
                  << " (address: " << &global_counter << ")" << std::endl;
    }
    
    /**
     * 危險的 inline function - 演示潛在的 undefined behavior
     * 
     * 這個函數使用 function-local static variable，可能在 dlclose 後造成問題
     */
#ifdef VISIBILITY_INLINE_HIDDEN
    __attribute__((visibility("hidden")))
#else
    __attribute__((visibility("default")))
#endif
    inline static void dangerous_shared_operation() {
        static int* shared_ptr = nullptr;
        if (shared_ptr == nullptr) {
            shared_ptr = new int(42);
            std::cout << "Created shared_ptr: " << shared_ptr 
                      << " with value: " << *shared_ptr 
                      << " (address of ptr: " << &shared_ptr << ")" << std::endl;
        } else {
            (*shared_ptr)++;
            std::cout << "Modified shared_ptr: " << shared_ptr 
                      << " new value: " << *shared_ptr 
                      << " (address of ptr: " << &shared_ptr << ")" << std::endl;
        }
    }
    
    /**
     * 用於測試回調函數在 dlclose 後的行為
     */
    static std::function<void()> cleanup_callback_;
    
    static void SetCleanupCallback(std::function<void()> callback) {
        cleanup_callback_ = callback;
    }
    
    static void CallCleanup() {
        if (cleanup_callback_) {
            std::cout << "Calling cleanup callback..." << std::endl;
            cleanup_callback_();
        }
    }

private:
    static std::shared_ptr<Logger> loader_;
    static std::shared_ptr<Logger> engine_;
    static std::shared_ptr<Logger> edr_;
    
    std::function<void(const std::string &str)> ServerLog = nullptr;
    
    std::string GetAppName() {
        switch (app_) {
            case LOGAPP::LOADER: return "LOADER";
            case LOGAPP::ENGINE: return "ENGINE";
            case LOGAPP::DAEMON: return "DAEMON";
            default: return "UNKNOWN";
        }
    }
};