#pragma once

#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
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
            std::lock_guard<std::mutex> lock(getMutex());
            getMinLevel() = level;
            auto& fileStream = getFileStream();
            if (fileStream.is_open()) {
                fileStream.close();
            }
            if (!logFilePath.empty()) {
                fileStream.open(logFilePath, std::ios::app);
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
        static void log(LogLevel level, const char* levelName, const std::string& msg) {
            std::lock_guard<std::mutex> lock(getMutex());
            if (level < getMinLevel()) {
                return;
            }

            std::ostringstream line;
            line << "[" << currentTimestamp() << "] [" << levelName << "] " << msg << "\n";
            const std::string formatted = line.str();

            if (level >= LogLevel::Warning) {
                std::cerr << formatted;
            }
            else {
                std::cout << formatted;
            }

            auto& fileStream = getFileStream();
            if (fileStream.is_open()) {
                fileStream << formatted;
                fileStream.flush();
            }
        }

        static std::string currentTimestamp() {
            auto now = std::chrono::system_clock::now();
            std::time_t timeNow = std::chrono::system_clock::to_time_t(now);
            std::tm localTm{};
#ifdef _WIN32
            localtime_s(&localTm, &timeNow);
#else
            localtime_r(&timeNow, &localTm);
#endif
            std::ostringstream oss;
            oss << std::put_time(&localTm, "%Y-%m-%d %H:%M:%S");
            return oss.str();
        }

        static LogLevel& getMinLevel() {
            static LogLevel minLevel = LogLevel::Info;
            return minLevel;
        }

        static std::ofstream& getFileStream() {
            static std::ofstream fileStream;
            return fileStream;
        }

        static std::mutex& getMutex() {
            static std::mutex mtx;
            return mtx;
        }
    };

}