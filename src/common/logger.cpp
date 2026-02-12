#include "common/logger.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace holysecure {

class Logger::Impl {
public:
    LogLevel level_ = LogLevel::INFO;
    std::ofstream log_file_;
    
    std::string getCurrentTime() {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
        return ss.str();
    }
    
    std::string levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO: return "INFO";
            case LogLevel::WARNING: return "WARNING";
            case LogLevel::ERROR: return "ERROR";
            case LogLevel::CRITICAL: return "CRITICAL";
            default: return "UNKNOWN";
        }
    }
};

Logger::Logger() : impl_(std::make_unique<Impl>()) {}
Logger::~Logger() = default;

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::setLogLevel(LogLevel level) {
    impl_->level_ = level;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < impl_->level_) return;
    
    std::string log_line = "[" + impl_->getCurrentTime() + "] " +
                          impl_->levelToString(level) + ": " + message;
    
    std::cout << log_line << std::endl;
    
    if (impl_->log_file_.is_open()) {
        impl_->log_file_ << log_line << std::endl;
    }
}

} // namespace holysecure
