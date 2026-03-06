#include "logger.h"

// Definition of static members
std::shared_ptr<Logger> Logger::loader_ = nullptr;
std::shared_ptr<Logger> Logger::engine_ = nullptr;
std::shared_ptr<Logger> Logger::edr_ = nullptr;

void Logger::Setup() {
    std::cout << "Logger setup for " << GetAppName() << " - Address: " << this << std::endl;
    
    // Special behavior for ENGINE to check if other loggers exist
    if (app_ == LOGAPP::ENGINE) {
        if (loader_ != nullptr) {
            std::cout << "ENGINE sees Loader exists at: " << loader_.get() << std::endl;
        } else {
            std::cout << "ENGINE sees Loader is nullptr" << std::endl;
        }
    }
}

void Logger::SetLogFunc(std::function<void(const std::string &string)> log_func) {
    ServerLog = log_func;
}