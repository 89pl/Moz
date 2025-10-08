#include "logger.h"
#include <iostream>
#include <fstream>
#include <ctime>
#include <windows.h>

void Logger::log(const std::string& message) {
    std::ofstream logFile("miner.log", std::ios::app);
    if (logFile.is_open()) {
        logFile << "[" << std::time(nullptr) << "] " << message << std::endl;
        logFile.close();
    }
    
    // Also log to Windows Event Log
    HANDLE hEventLog = RegisterEventSourceA(NULL, "CryptoMinerWorm");
    if (hEventLog) {
        const char* strings[1];
        strings[0] = message.c_str();
        ReportEventA(hEventLog, EVENTLOG_INFORMATION_TYPE, 0, 0, NULL, 1, 0, strings, NULL);
        DeregisterEventSource(hEventLog);
    }
}

void Logger::error(const std::string& message) {
    std::ofstream errorFile("error.log", std::ios::app);
    if (errorFile.is_open()) {
        errorFile << "[" << std::time(nullptr) << "] ERROR: " << message << std::endl;
        errorFile.close();
    }
    
    // Also log to Windows Event Log
    HANDLE hEventLog = RegisterEventSourceA(NULL, "CryptoMinerWorm");
    if (hEventLog) {
        const char* strings[1];
        strings[0] = message.c_str();
        ReportEventA(hEventLog, EVENTLOG_ERROR_TYPE, 0, 0, NULL, 1, 0, strings, NULL);
        DeregisterEventSource(hEventLog);
    }
}