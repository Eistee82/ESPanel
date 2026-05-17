#pragma once

// Minimal Arduino-API stand-ins for host-side unit tests.

#include <string>
#include <cstdint>
#include <cstdio>
#include <algorithm>

class String : public std::string {
public:
    String() = default;
    String(const char* s) : std::string(s ? s : "") {}
    String(const std::string& s) : std::string(s) {}
    String(int n) {
        char b[32];
        snprintf(b, sizeof(b), "%d", n);
        assign(b);
    }
    String(unsigned n) {
        char b[32];
        snprintf(b, sizeof(b), "%u", n);
        assign(b);
    }
    String(long n) {
        char b[32];
        snprintf(b, sizeof(b), "%ld", n);
        assign(b);
    }
    String(float n, int decimals = 2) {
        char b[32];
        snprintf(b, sizeof(b), "%.*f", decimals, n);
        assign(b);
    }

    int length() const { return (int)size(); }
    const char* c_str() const { return std::string::c_str(); }
    void replace(const String& from, const String& to) {
        size_t pos = 0;
        while ((pos = find(from, pos)) != std::string::npos) {
            std::string::replace(pos, from.size(), to);
            pos += to.size();
        }
    }
    String substring(int from) const { return String(std::string::substr(from)); }
    String substring(int from, int to) const {
        return String(std::string::substr(from, to - from));
    }
    bool startsWith(const String& s) const {
        return size() >= s.size() && compare(0, s.size(), s) == 0;
    }
    bool concat(const String& s) {
        append(s);
        return true;
    }
    bool concat(const char* s) {
        if (s) append(s);
        return true;
    }
};

template <typename T> inline T constrain(T x, T lo, T hi) {
    return std::max(lo, std::min(x, hi));
}
