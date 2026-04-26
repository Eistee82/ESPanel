#pragma once
#include <U8g2lib.h>
#include <Wire.h>
#ifdef DISPLAY_DRIVER_PCD8544_84X48
  #include <SPI.h>
#endif
#if defined(ARDUINO_ARCH_ESP32)
  #include <WiFi.h>
#elif defined(ARDUINO_ARCH_ESP8266)
  #include <ESP8266WiFi.h>
#endif
#include "element.h"
#include "config_manager.h"

// ============================================================================
// Pin defaults (override via build_flags in platformio.ini)
// ============================================================================
#ifndef PIN_SDA
  #define PIN_SDA 21
#endif
#ifndef PIN_SCL
  #define PIN_SCL 22
#endif
#ifndef DISPLAY_I2C_CLOCK
  #define DISPLAY_I2C_CLOCK 400000
#endif
#ifndef PIN_SPI_SCK
  #define PIN_SPI_SCK 18
#endif
#ifndef PIN_SPI_MOSI
  #define PIN_SPI_MOSI 23
#endif
#ifndef PIN_SPI_CS
  #define PIN_SPI_CS 5
#endif
#ifndef PIN_SPI_DC
  #define PIN_SPI_DC 16
#endif
#ifndef PIN_SPI_RST
  #define PIN_SPI_RST 17
#endif

// ============================================================================
// Display driver selector
// ============================================================================
#if defined(DISPLAY_DRIVER_SSD1306_128X64)
  #define DISPLAY_CLASS U8G2_SSD1306_128X64_NONAME_F_HW_I2C
  #define DISPLAY_WIDTH 128
  #define DISPLAY_HEIGHT 64
  #define DISPLAY_DRIVER_NAME "ssd1306"
#elif defined(DISPLAY_DRIVER_SSD1306_128X32)
  #define DISPLAY_CLASS U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C
  #define DISPLAY_WIDTH 128
  #define DISPLAY_HEIGHT 32
  #define DISPLAY_DRIVER_NAME "ssd1306"
#elif defined(DISPLAY_DRIVER_SSD1306_64X48)
  #define DISPLAY_CLASS U8G2_SSD1306_64X48_ER_F_HW_I2C
  #define DISPLAY_WIDTH 64
  #define DISPLAY_HEIGHT 48
  #define DISPLAY_DRIVER_NAME "ssd1306"
#elif defined(DISPLAY_DRIVER_SH1106_128X64)
  #define DISPLAY_CLASS U8G2_SH1106_128X64_NONAME_F_HW_I2C
  #define DISPLAY_WIDTH 128
  #define DISPLAY_HEIGHT 64
  #define DISPLAY_DRIVER_NAME "sh1106"
#elif defined(DISPLAY_DRIVER_SH1107_64X128)
  #define DISPLAY_CLASS U8G2_SH1107_64X128_F_HW_I2C
  #define DISPLAY_WIDTH 64
  #define DISPLAY_HEIGHT 128
  #define DISPLAY_DRIVER_NAME "sh1107"
#elif defined(DISPLAY_DRIVER_SSD1309_128X64)
  #define DISPLAY_CLASS U8G2_SSD1309_128X64_NONAME0_F_HW_I2C
  #define DISPLAY_WIDTH 128
  #define DISPLAY_HEIGHT 64
  #define DISPLAY_DRIVER_NAME "ssd1309"
#elif defined(DISPLAY_DRIVER_PCD8544_84X48)
  #define DISPLAY_CLASS U8G2_PCD8544_84X48_F_4W_HW_SPI
  #define DISPLAY_WIDTH 84
  #define DISPLAY_HEIGHT 48
  #define DISPLAY_DRIVER_NAME "pcd8544"
  #define DISPLAY_BUS_SPI
#else
  // Default for back-compat: TTGO LoRa32 v1 onboard display
  #define DISPLAY_CLASS U8G2_SSD1306_128X64_NONAME_F_HW_I2C
  #define DISPLAY_WIDTH 128
  #define DISPLAY_HEIGHT 64
  #define DISPLAY_DRIVER_NAME "ssd1306"
#endif

#define DISPLAY_BUFFER_SIZE ((DISPLAY_WIDTH) * (DISPLAY_HEIGHT) / 8)

// TTGO LoRa32 T3_1.6

class DisplayEngine {
public:
    DISPLAY_CLASS* u8g2 = nullptr;

    void begin() {
        // Board-specific power-on sequence
#if defined(BOARD_HELTEC_WIFI_KIT_32_V3) || defined(BOARD_HELTEC_WIFI_LORA_32_V3)
        pinMode(36, OUTPUT); digitalWrite(36, LOW);   // Vext on
        pinMode(21, OUTPUT);
        digitalWrite(21, LOW); delay(20);
        digitalWrite(21, HIGH); delay(20);            // OLED RST pulse
#elif defined(BOARD_HELTEC_WIFI_KIT_32_V2) || defined(BOARD_HELTEC_WIFI_LORA_32_V2)
        pinMode(16, OUTPUT);
        digitalWrite(16, LOW); delay(20);
        digitalWrite(16, HIGH); delay(20);            // OLED RST pulse
#endif

#ifdef DISPLAY_BUS_SPI
        Serial.printf("  SPI.begin(SCK=%d, MOSI=%d, CS=%d, DC=%d, RST=%d)...\n",
                      PIN_SPI_SCK, PIN_SPI_MOSI, PIN_SPI_CS, PIN_SPI_DC, PIN_SPI_RST);
        SPI.begin(PIN_SPI_SCK, -1, PIN_SPI_MOSI, PIN_SPI_CS);
        Serial.println("  Creating U8g2 HW_SPI...");
        u8g2 = new DISPLAY_CLASS(U8G2_R0, PIN_SPI_CS, PIN_SPI_DC, PIN_SPI_RST);
#else
        Serial.printf("  Wire.begin(SDA=%d, SCL=%d)...\n", PIN_SDA, PIN_SCL);
        Wire.begin(PIN_SDA, PIN_SCL);
        Wire.setClock(DISPLAY_I2C_CLOCK);
        Serial.println("  Creating U8g2 HW_I2C...");
        u8g2 = new DISPLAY_CLASS(U8G2_R0, U8X8_PIN_NONE);
#endif

        Serial.println("  U8g2 begin...");
        u8g2->begin();
        Serial.println("  U8g2 ready");

        u8g2->clearBuffer();
        u8g2->setFont(u8g2_font_6x10_tr);
        u8g2->drawStr(20, 35, "Starte...");
        u8g2->sendBuffer();
        memcpy(stableBuffer, u8g2->getBufferPtr(), DISPLAY_BUFFER_SIZE);
    }

    void showConnecting() {
        if (!u8g2) return;
        u8g2->clearBuffer();
        u8g2->setFont(u8g2_font_6x10_tr);
        u8g2->drawStr(10, 25, "WiFi Setup...");
        u8g2->drawStr(10, 40, "AP: ESP32-Display");
        u8g2->sendBuffer();
        memcpy(stableBuffer, u8g2->getBufferPtr(), DISPLAY_BUFFER_SIZE);
    }

    void render(ConfigManager& config) {
        if (!u8g2) return;
        unsigned long now = millis();
        if (now - lastRender < 33) return; // ~30fps
        lastRender = now;

        u8g2->clearBuffer();
        for (const auto& el : config.elements) {
            if (!el.visible) continue;
            renderElement(el);
        }

        // Only send to display if content actually changed
        uint8_t* buf = u8g2->getBufferPtr();
        if (memcmp(stableBuffer, buf, DISPLAY_BUFFER_SIZE) != 0) {
            u8g2->sendBuffer();
            memcpy(stableBuffer, buf, DISPLAY_BUFFER_SIZE);
        }
    }

    // Web endpoint reads from stable buffer - never a half-drawn frame
    uint8_t* getBuffer() {
        return stableBuffer;
    }

    int getBufferSize() {
        return DISPLAY_BUFFER_SIZE;
    }

    int getWidth() { return DISPLAY_WIDTH; }
    int getHeight() { return DISPLAY_HEIGHT; }
    const char* getDriverName() { return DISPLAY_DRIVER_NAME; }

private:
    unsigned long lastRender = 0;
    uint8_t stableBuffer[DISPLAY_BUFFER_SIZE] = {0};

    void setFont(FontSize fs) {
        switch (fs) {
            case FONT_TINY:   u8g2->setFont(u8g2_font_5x7_tr); break;
            case FONT_SMALL:  u8g2->setFont(u8g2_font_6x10_tr); break;
            case FONT_MEDIUM: u8g2->setFont(u8g2_font_7x14_tr); break;
            case FONT_LARGE:  u8g2->setFont(u8g2_font_10x20_tr); break;
            case FONT_XLARGE: u8g2->setFont(u8g2_font_logisoso32_tr); break;
        }
    }

    int fontAscent(FontSize fs) {
        switch (fs) {
            case FONT_TINY:   return 6;
            case FONT_SMALL:  return 8;
            case FONT_MEDIUM: return 11;
            case FONT_LARGE:  return 14;
            case FONT_XLARGE: return 32;
        }
        return 8;
    }

    void renderElement(const DisplayElement& el) {
        switch (el.type) {
            case ELEM_TEXT: {
                setFont(el.fontSize);
                int ty = el.y + fontAscent(el.fontSize);
                if (el.align == ALIGN_RIGHT) {
                    int tw = u8g2->getStrWidth(el.value.c_str());
                    u8g2->drawStr(el.x - tw, ty, el.value.c_str());
                } else if (el.align == ALIGN_CENTER) {
                    int tw = u8g2->getStrWidth(el.value.c_str());
                    u8g2->drawStr(el.x - tw / 2, ty, el.value.c_str());
                } else {
                    u8g2->drawStr(el.x, ty, el.value.c_str());
                }
                break;
            }

            case ELEM_BAR: {
                u8g2->drawFrame(el.x, el.y, el.width, el.height);
                float v = constrain(el.barValue, 0.0f, 1.0f);
                if (el.direction == DIR_HORIZONTAL) {
                    int fillW = (int)(v * (el.width - 2));
                    if (fillW > 0) u8g2->drawBox(el.x + 1, el.y + 1, fillW, el.height - 2);
                } else {
                    int fillH = (int)(v * (el.height - 2));
                    if (fillH > 0) u8g2->drawBox(el.x + 1, el.y + el.height - 1 - fillH, el.width - 2, fillH);
                }
                break;
            }

            case ELEM_RECT:
                if (el.radius > 0) {
                    if (el.filled)
                        u8g2->drawRBox(el.x, el.y, el.width, el.height, el.radius);
                    else
                        u8g2->drawRFrame(el.x, el.y, el.width, el.height, el.radius);
                } else {
                    if (el.filled)
                        u8g2->drawBox(el.x, el.y, el.width, el.height);
                    else
                        u8g2->drawFrame(el.x, el.y, el.width, el.height);
                }
                break;

            case ELEM_LINE:
                if (el.direction == DIR_HORIZONTAL)
                    u8g2->drawLine(el.x, el.y, el.x + el.length, el.y);
                else
                    u8g2->drawLine(el.x, el.y, el.x, el.y + el.length);
                break;

            case ELEM_WIFI_ICON:
                drawWifiIcon(el.x, el.y, el.width, el.height);
                break;
        }
    }

    void drawWifiIcon(int x, int y, int w, int h) {
        int rssi = WiFi.RSSI();
        uint16_t glyph = 0xE217;
        if (rssi > -50) glyph = 0xE21A;
        else if (rssi > -65) glyph = 0xE219;
        else if (rssi > -80) glyph = 0xE218;

        u8g2->setFont(u8g2_font_siji_t_6x10);
        u8g2->drawGlyph(x, y + 10, glyph);
    }
};
