#include "SystemLogger.hpp"

SystemLogger::SystemLogger() : log_file_(log_file_name_, std::ios::out) {}

void SystemLogger::Log(std::string const& token, std::string const& message) {
    log_file_ << token + ": " + message + "\n";
}

SystemLogger& SystemLogger::GetInstance() {
    static SystemLogger static_logger;

    return static_logger;
}
