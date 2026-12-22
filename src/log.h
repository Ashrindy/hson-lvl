#pragma once

void info(const char* log, ...);
void info(const std::string& log);
void error(const char* log, ...);
void error(const std::string& log);
void warning(const char* log, ...);
void warning(const std::string& log);

#define LOGGING

#ifdef LOGGING
#define INFO_LOG(LOG, ...) info(LOG __VA_OPT__(,) __VA_ARGS__)
#define ERROR_LOG(LOG, ...) error(LOG __VA_OPT__(,) __VA_ARGS__)
#define WARNING_LOG(LOG, ...) warning(LOG __VA_OPT__(,) __VA_ARGS__)
#else
#define INFO_LOG(LOG, ...)
#define ERROR_LOG(LOG, ...)
#define WARNING_LOG(LOG, ...)
#endif

struct Log {
    enum class Type {
        INFO,
        ERROR,
        WARNING
    };

    Type type;
    std::string message;

    inline Log(Type type, const std::string& message) : type{ type }, message{ message } {}
};

class LogHandler {
public:
    std::vector<Log> logs{};
    FILE* logFile{ nullptr };

    inline void logInfo(const std::string& message) { 
        if (logFile) fprintf(logFile, "[INFO] %s\n", message.c_str());
        logs.emplace_back(Log::Type::INFO, message); 
    }
    inline void logError(const std::string& message) { 
        if (logFile) fprintf(logFile, "[ERROR] %s\n", message.c_str());
        logs.emplace_back(Log::Type::ERROR, message); 
    }
    inline void logWarning(const std::string& message) { 
        if (logFile) fprintf(logFile, "[WARNING] %s\n", message.c_str());
        logs.emplace_back(Log::Type::WARNING, message); 
    }

    LogHandler();
    ~LogHandler();

    static LogHandler* instance;
};
