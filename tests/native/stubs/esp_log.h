#pragma once
#include <Arduino.h>
#include <cstdarg>

inline void fakeLogError(const char* format, ...) __attribute__((format(printf, 1, 2)));

inline void fakeLogError(const char* format, ...) {
    char message[256];
    va_list args;
    va_start(args, format);
    std::vsnprintf(message, sizeof(message), format, args);
    va_end(args);
    Fake::state.errors.emplace_back(message);
}

#define ESP_LOGE(tag, ...) fakeLogError(__VA_ARGS__)
#define ESP_LOGI(...) ((void)0)
#define ESP_LOGD(...) ((void)0)
