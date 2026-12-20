#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <strings.h>
#include <vector>

using std::min;
class String : public std::string {
public:
    using std::string::string;
    String() = default;
    String(const std::string& value) : std::string(value) {}
    explicit String(int value) : std::string(std::to_string(value)) {}
    bool equalsIgnoreCase(const char* other) const { return strcasecmp(c_str(), other) == 0; }
};

namespace Fake {
struct State {
    uint32_t now = 0;
    bool beginOk = true;
    int httpCode = 200;
    String json;
    int jsonLength = -2; // Derive Content-Length from json unless overridden.
    size_t jsonPosition = 0;
    uint32_t jsonReadyAt = 0;
    uint32_t jsonChunkDelay = 0;
    String transferEncoding;
    String contentEncoding;
    std::vector<std::string> errors;
    std::string body = std::string(2500, 'x');
    int contentLength = 2500;
    size_t position = 0;
    size_t stopAfter = SIZE_MAX;
    bool disconnected = false;
    bool zeroRead = false;
    bool updateBeginOk = true;
    bool updateWriteOk = true;
    bool updateEndOk = true;
    bool updateRunning = false;
    int beginCalls = 0;
    int abortCalls = 0;
    int endCalls = 0;
    int httpEndCalls = 0;
    int flashType = -1;
    size_t expectedSize = 0;
    size_t written = 0;
    std::string authType;
    std::string auth;
    int caCalls = 0;
    std::string ca;
    int bundleCalls = 0;
    int getCalls = 0;
    bool http10 = false;
    int redirectMode = 0;
};
extern State state;
}
inline uint32_t millis() { return Fake::state.now; }
inline void delay(unsigned ms) { Fake::state.now += ms; }

class Stream {
public:
    bool metadata = false;

    int available() {
        auto& s = Fake::state;
        const auto& input = metadata ? s.json : s.body;
        const size_t position = metadata ? s.jsonPosition : s.position;
        if (metadata && s.now < s.jsonReadyAt) return 0;
        const size_t end = std::min(input.size(), s.stopAfter);
        const size_t remaining = position < end ? end - position : 0;
        return static_cast<int>(metadata && s.jsonChunkDelay != 0 ? std::min(remaining, size_t{31}) : remaining);
    }
    size_t readBytes(uint8_t* buffer, size_t size) {
        auto& s = Fake::state;
        if (s.zeroRead) return 0;
        size = std::min(size, static_cast<size_t>(available()));
        const auto& input = metadata ? s.json : s.body;
        size_t& position = metadata ? s.jsonPosition : s.position;
        memcpy(buffer, input.data() + position, size);
        position += size;
        if (metadata && size > 0) s.jsonReadyAt = s.now + s.jsonChunkDelay;
        return size;
    }
};
