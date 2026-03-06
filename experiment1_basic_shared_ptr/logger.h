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
    
    // Static methods to create singleton instances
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
    
    static std::shared_ptr<Logger> &EDR() {
        if (edr_ == nullptr) {
            edr_ = std::make_shared<Logger>();
            edr_->app_ = LOGAPP::DAEMON;
            edr_->Setup();
        }
        return edr_;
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