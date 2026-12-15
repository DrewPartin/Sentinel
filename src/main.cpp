#include "Logger.h"

#include <exception>
#include <iostream>

int main() {
    try {
        Logger logger("logs/sentinel.log");

        logger.Log(LogLevel::Info, "System", "Sentinel initializing...");
        logger.Log(LogLevel::Info, "System", "Sentinel initialization complete.");
    }
    catch (const std::exception& ex) {
        std::cerr << "Sentinel failure: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
