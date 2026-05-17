#pragma once
// Redirect Arduino.h to our mock for native unit tests.
#include "mock_arduino.h"

// pgmspace stubs needed by ArduinoJson when ARDUINO is defined
#ifndef pgm_read_byte
#define pgm_read_byte(addr) (*(const uint8_t*)(addr))
#endif
#ifndef pgm_read_ptr
#define pgm_read_ptr(addr) (*(const void* const*)(addr))
#endif
#ifndef PROGMEM
#define PROGMEM
#endif
#ifndef F
#define F(s) (s)
#endif

// Minimal __FlashStringHelper so ArduinoJson compiles
struct __FlashStringHelper;

// Minimal Print / Stream / Printable stubs
class Print {
public:
    virtual size_t write(uint8_t) { return 0; }
    virtual size_t write(const uint8_t* buf, size_t size) {
        (void)buf;
        (void)size;
        return 0;
    }
};
class Stream : public Print {
public:
    virtual int read() { return -1; }
    virtual size_t readBytes(char*, size_t) { return 0; }
};
class Printable {
public:
    virtual size_t printTo(Print&) const = 0;
};
