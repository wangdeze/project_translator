#pragma once

#include <ctime>
#include <fstream>
#include <iostream>
#include <mutex>
#include <string>

namespace Translator
{
    enum class LogLevel { DEBUG, INFO, WARNING, ERROR };

    class Logger {
    public:
        explicit Logger(const std::string& filename = "") : log_file_name_(filename) {
            if (!filename.empty()) {
                file_stream_.open(filename, std::ios::out | std::ios::app);
            }
        }

        ~Logger() {
            if (file_stream_.is_open()) {
                file_stream_.close();
            }
        }

        void SetLogLevel(LogLevel level) { log_level_ = level; }

        void Log(LogLevel level, const std::string& message) {
            if (level < log_level_) return;

            std::lock_guard<std::mutex> lock(mutex_);
            std::ostream& out = file_stream_.is_open() ? file_stream_ : std::cout;

            out << "[" << CurrentTime() << "] "
                << "[" << LogLevelToString(level) << "] " << message << std::endl;
        }

        void Debug(const std::string& msg) { Log(LogLevel::DEBUG, msg); }

        void Info(const std::string& msg) { Log(LogLevel::INFO, msg); }

        void Warning(const std::string& msg) { Log(LogLevel::WARNING, msg); }

        void Error(const std::string& msg) { Log(LogLevel::ERROR, msg); }

    private:
        std::string log_file_name_;
        std::ofstream file_stream_;
        LogLevel log_level_ = LogLevel::DEBUG;
        std::mutex mutex_;

        std::string CurrentTime() {
            time_t now = time(nullptr);
            char buf[32];
            strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
            return std::string(buf);
        }

        std::string LogLevelToString(LogLevel level) const {
            switch (level) {
                case LogLevel::DEBUG:
                    return "DEBUG";
                case LogLevel::INFO:
                    return "INFO";
                case LogLevel::WARNING:
                    return "WARNING";
                case LogLevel::ERROR:
                    return "ERROR";
                default:
                    return "UNKNOWN";
            }
        }
    };
}  // namespace Translator