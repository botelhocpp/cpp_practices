#pragma once

#include <fstream>
#include <string>

class SystemLogger {
public:
    /* Prevent copy. */
    SystemLogger(SystemLogger const& system_logger) = delete;

    /* Prevent assignment. */
    SystemLogger& operator=(SystemLogger const& system_logger) = delete;

    /* Log "<token>: <message>" in the file. */
    void Log(std::string const& token, std::string const& message);

    /* Implement Meyers Singleton project pattern. */
    static SystemLogger& GetInstance();
    
private:
    const std::string log_file_name_ = "system.log";

    SystemLogger();

    std::fstream log_file_;
};