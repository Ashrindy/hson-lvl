#include "log.h"
#include <cstdarg>

LogHandler handler{};
LogHandler* LogHandler::instance = &handler;

struct va_list_copy {
	va_list args;

	inline va_list_copy(va_list args) {
		va_copy(this->args, args);
	}

	inline ~va_list_copy() {
		va_end(args);
	}

	inline operator va_list&() {
		return args;
	}
};

#define INFO_STRING "[INFO] "
#define INFO_STRING_LENGTH 7
void vInfo(const char* log, va_list args) {
	printf(INFO_STRING);

	vprintf(log, va_list_copy{ args });
	int size = vsnprintf(nullptr, 0, log, va_list_copy{ args });
	if (size > INFO_STRING_LENGTH) {
		std::string result{ INFO_STRING };
		result.resize(result.size() + (size_t)size);
		vsnprintf(result.data() + INFO_STRING_LENGTH, result.size() + 1, log, va_list_copy{ args });
		handler.logInfo(result);
	}

	printf("\n");
}

void info(const char* log, ...) {
    va_list args;
	va_start(args, log);
	vInfo(log, args);
	va_end(args);
}

void info(const std::string& log) {
	printf("[INFO] %s\n", log.c_str());
	handler.logInfo(INFO_STRING + log);
}

#define ERROR_STRING "[ERROR] "
#define ERROR_STRING_LENGTH 8
void vError(const char* log, va_list args) {
	printf(ERROR_STRING);

	vprintf(log, va_list_copy{ args });
	int size = vsnprintf(nullptr, 0, log, va_list_copy{ args });
	if (size > ERROR_STRING_LENGTH) {
		std::string result{ ERROR_STRING };
		result.resize(result.size() + (size_t)size);
		vsnprintf(result.data() + ERROR_STRING_LENGTH, result.size() + 1, log, va_list_copy{ args });
		handler.logError(result);
	}

	printf("\n");
}

void error(const char* log, ...) {
    va_list args;
	va_start(args, log);
	vError(log, args);
	va_end(args);
}

void error(const std::string& log) {
	printf("[ERROR] %s\n", log.c_str());
	handler.logError(ERROR_STRING + log);
}

#define WARNING_STRING "[WARNING] "
#define WARNING_STRING_LENGTH 10
void vWarning(const char* log, va_list args) {
	printf(WARNING_STRING);

	vprintf(log, va_list_copy{ args });
	int size = vsnprintf(nullptr, 0, log, va_list_copy{ args });
	if (size > WARNING_STRING_LENGTH) {
		std::string result{ WARNING_STRING };
		result.resize(result.size() + (size_t)size);
		vsnprintf(result.data() + WARNING_STRING_LENGTH, result.size() + 1, log, va_list_copy{ args });
		handler.logWarning(result);
	}

	printf("\n");
}

void warning(const char* log, ...) {
    va_list args;
	va_start(args, log);
	vWarning(log, args);
	va_end(args);
}

void warning(const std::string& log) {
	printf("[WARNING] %s\n", log.c_str());
	handler.logWarning(WARNING_STRING + log);
}

LogHandler::LogHandler() {
	logFile = fopen("log.txt", "w");
}

LogHandler::~LogHandler() {
	if (logFile)
		fclose(logFile);
}
