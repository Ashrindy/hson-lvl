#include "log.h"
#include <cstdarg>

void vInfo(const char* log, va_list args) {
	printf("[INFO] ");

	vprintf(log, args);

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
}

void vError(const char* log, va_list args) {
	printf("[ERROR] ");

	vprintf(log, args);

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
}
