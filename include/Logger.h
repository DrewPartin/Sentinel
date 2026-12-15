#pragma once
#include <fstream>
#include <mutex>
#include <string>

// Defines the severity levels for diagnostic events.
enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

// Provides persistent diagnostic logging for Sentinel components.
class Logger {
  public:
    // Initialize the logger with the specified file path and configuration.
    explicit Logger(
        const std::string &filePath,
        LogLevel minimumLevel = LogLevel::Info,
        bool consoleEnabled = true);

    // Record a diagnostic event at the specified severity level.
    void Log(
        LogLevel level,
        const std::string &component,
        const std::string &message);

  private:
    // Internal logger state and configuration.
    std::ofstream logFile;
    LogLevel minimumLevel;
    bool consoleEnabled;

    // Synchronize access to shared diagnostic output.
    std::mutex logMutex;

    // Generate a formatted timestamp with millisecond precision.
    static std::string GetTimestamp();

    // Convert a severity level to its display representation.
    static std::string GetLevelString(LogLevel level);

    // Retrieve the ANSI color sequence for a severity level.
    static std::string GetLevelColor(LogLevel level);
};
