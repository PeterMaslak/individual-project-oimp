#pragma once

#include <ctime>
#include <fstream>
#include <iostream>
#include <string>

namespace mobile {

    enum class LogLevel {
        Debug = 0,
        Info = 1,
        Warning = 2,
        Error = 3
    };

    class Logger {
    public:
        static void init(LogLevel level = LogLevel::Info, const std::string& logFilePath = "") {
            minLevel_ = level;
            if (fileStream_.is_open()) {
                fileStream_.close();
            }
            if (!logFilePath.empty()) {
                fileStream_.open(logFilePath, std::ios::app);
            }
        }

        static LogLevel parseLevel(const std::string& str) {
            if (str == "DEBUG" || str == "debug") return LogLevel::Debug;
            if (str == "WARNING" || str == "warning" || str == "WARN" || str == "warn") return LogLevel::Warning;
            if (str == "ERROR" || str == "error") return LogLevel::Error;
            return LogLevel::Info;
        }

        static void debug(const std::string& msg) { log(LogLevel::Debug, "DEBUG", msg); }
        static void info(const std::string& msg) { log(LogLevel::Info, "INFO", msg); }
        static void warn(const std::string& msg) { log(LogLevel::Warning, "WARNING", msg); }
        static void error(const std::string& msg) { log(LogLevel::Error, "ERROR", msg); }

    private:
        static inline LogLevel minLevel_ = LogLevel::Info;
        static inline std::ofstream fileStream_;

        static std::string currentTimestamp() {
            std::time_t now = std::time(nullptr);
            char buffer[32];
            std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
            return buffer;
        }

        static void log(LogLevel level, const char* levelName, const std::string& msg) {
            if (level < minLevel_) {
                return;
            }

            std::string formatted = "[" + currentTimestamp() + "] [" + levelName + "] " + msg + "\n";

            if (level >= LogLevel::Warning) {
                std::cerr << formatted;
            }
            else {
                std::cout << formatted;
            }

            if (fileStream_.is_open()) {
                fileStream_ << formatted;
                fileStream_.flush();
            }
        }
    };

}