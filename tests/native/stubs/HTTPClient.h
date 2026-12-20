#pragma once
#include <Arduino.h>
#include <esp_arduino_version.h>
#define HTTP_CODE_OK 200
#define HTTPC_STRICT_FOLLOW_REDIRECTS 1
class HTTPClient {
    Stream stream;
public:
    bool begin(const char*) { return Fake::state.beginOk; }
    bool begin(const char* url, const char* ca) {
        ++Fake::state.caCalls;
        Fake::state.ca = ca;
        return begin(url);
    }
    void setAuthorizationType(const char* type) { Fake::state.authType = type; }
    void setAuthorization(const char* token) { Fake::state.auth = token; }
    void setFollowRedirects(int mode) { Fake::state.redirectMode = mode; }
    void useHTTP10(bool enabled) {
        stream.metadata = enabled;
    }
#if ESP_ARDUINO_VERSION_MAJOR >= 4
    void useBuiltinCACertBundle() { ++Fake::state.bundleCalls; }
#endif
    void setTimeout(uint16_t) {}
    void addHeader(const char*, const char*) {}
    void collectHeaders(const char*[], size_t) {}
    String header(const char* name) {
        return strcmp(name, "Transfer-Encoding") == 0 ? Fake::state.transferEncoding : Fake::state.contentEncoding;
    }
    static String errorToString(int) { return "connection refused"; }
    int GET() {
        ++Fake::state.getCalls;
        Fake::state.http10 = stream.metadata;
        if (stream.metadata) Fake::state.jsonPosition = 0;
        return Fake::state.httpCode;
    }
    int getSize() {
        const auto& state = Fake::state;
        if (!stream.metadata) return state.contentLength;
        return state.jsonLength == -2 ? static_cast<int>(state.json.size()) : state.jsonLength;
    }
    Stream& getStream() { return stream; }
    bool connected() {
        const auto& state = Fake::state;
        if (stream.available() > 0) return true;
        return !state.disconnected && (!stream.metadata || state.jsonPosition < state.json.size());
    }
    void end() { ++Fake::state.httpEndCalls; }
};
