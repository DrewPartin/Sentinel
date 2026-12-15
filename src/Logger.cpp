#include "Logger.h"

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

// Initialize the logger configuration and persistent file stream.
Logger::Logger(
    const std::string &filePath,
    LogLevel minimumLevel,
    bool consoleEnabled)
    : minimumLevel(minimumLevel),
      consoleEnabled(consoleEnabled) {
    // Create the parent directory if it does not already exist.
    const std::filesystem::path logPath(filePath);

    if (logPath.has_parent_path()) {
        std::filesystem::create_directories(logPath.parent_path());
    }

    // Open the diagnostic log file without overwriting existing events.
    logFile.open(logPath, std::ios::app);

    // Prevent initialization with an invalid file stream.
    if (!logFile.is_open()) {
        throw std::runtime_error("Failed to open diagnostic log file: " + filePath);
    }
}

// Convert a severity level to its display representation.
std::string Logger::GetLevelString(LogLevel level) {
    switch (level) {
    case LogLevel::Debug: return "DEBUG";
    case LogLevel::Info: return "INFO";
    case LogLevel::Warning: return "WARNING";
    case LogLevel::Error: return "ERROR";
    case LogLevel::Critical: return "CRITICAL";
    default: return "UNKNOWN";
    }
}

// Retrieve the ANSI color sequence for a severity level.
std::string Logger::GetLevelColor(LogLevel level) {
    switch (level) {
    case LogLevel::Debug: return "\033[90m";        // Gray
    case LogLevel::Info: return "\033[0m";          // Default
    case LogLevel::Warning: return "\033[33m";      // Yellow
    case LogLevel::Error: return "\033[31m";        // Red
    case LogLevel::Critical: return "\033[97;41m";  // Red background
    default: return "\033[0m";                      // Reset
    }
}

// Generate a UTC timestamp in ISO 8601 format with millisecond precision.
std::string Logger::GetTimestamp() {
    const auto now = std::chrono::system_clock::now();

    const auto milliseconds = std::chrono::duration_cast<
                                  std::chrono::milliseconds>(now.time_since_epoch()) %
                              1000;

    const std::time_t currentTime = std::chrono::system_clock::to_time_t(
        std::chrono::floor<std::chrono::seconds>(now));

    // Convert the system time to UTC using thread-safe local storage.
    std::tm timeInfo{};
    if (gmtime_r(&currentTime, &timeInfo) == nullptr) {
        throw std::runtime_error("Failed to convert system time to UTC.");
    }

    // Format the timestamp according to ISO 8601.
    std::ostringstream oss;

    oss << std::put_time(&timeInfo, "%Y-%m-%dT%H:%M:%S")
        << '.'
        << std::setfill('0')
        << std::setw(3)
        << milliseconds.count()
        << 'Z';

    return oss.str();
}

// Record a diagnostic event at the specified severity level.
void Logger::Log(
    LogLevel level,
    const std::string &component,
    const std::string &message) {
    // Ignore events below the configured minimum severity.
    if (level < minimumLevel) {
        return;
    }

    // Synchronize diagnostic logging across threads.
    std::lock_guard<std::mutex> lock(logMutex);

    // Construct the diagnostic entry without console formatting.
    std::ostringstream entry;

    entry << GetTimestamp()
          << " [" << GetLevelString(level) << "]"
          << " [" << component << "] "
          << message;

    const std::string logEntry = entry.str();

    // Write and flush the diagnostic entry to the persistent log file.
    logFile << logEntry << std::endl;

    if (!logFile) {
        throw std::runtime_error("Failed to write diagnostic log entry.");
    }

    // Optionally display the diagnostic entry with color formatting.
    if (consoleEnabled) {
        std::cout << GetLevelColor(level)
                  << logEntry
                  << "\033[0m"
                  << std::endl;
    }
}
