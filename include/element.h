#pragma once
#ifdef UNIT_TEST
  #include "mock_arduino.h"
#else
  #include <Arduino.h>
#endif
#include <ArduinoJson.h>
#include <vector>

enum ElementType { ELEM_TEXT, ELEM_BAR, ELEM_RECT, ELEM_LINE, ELEM_WIFI_ICON };
enum FontSize { FONT_TINY, FONT_SMALL, FONT_MEDIUM, FONT_LARGE, FONT_XLARGE };
enum Direction { DIR_HORIZONTAL, DIR_VERTICAL };
enum TextAlign { ALIGN_LEFT, ALIGN_RIGHT, ALIGN_CENTER };

struct DisplayElement {
    String name;
    ElementType type;
    int x = 0;
    int y = 0;
    bool visible = true;

    // Text
    FontSize fontSize = FONT_SMALL;
    String value;
    String format; // For sys_datetime: strftime format e.g. "%H:%M" or "%d.%m.%Y"
    TextAlign align = ALIGN_LEFT;

    // Bar
    float barValue = 0.0f;

    // Bar, Rect
    int width = 20;
    int height = 8;

    // Bar, Line
    Direction direction = DIR_HORIZONTAL;

    // Rect
    bool filled = false;
    int radius = 0; // Corner radius for rounded rectangles

    // Line
    int length = 20;

    // System element flag
    bool isSystem = false;

    JsonDocument toJson() const {
        JsonDocument doc;
        doc["name"] = name;
        doc["type"] = typeToString(type);
        doc["x"] = x;
        doc["y"] = y;
        doc["visible"] = visible;
        doc["isSystem"] = isSystem;

        switch (type) {
            case ELEM_TEXT:
                doc["fontSize"] = fontSizeToString(fontSize);
                doc["value"] = value;
                doc["align"] = alignToString(align);
                if (format.length() > 0) doc["format"] = format;
                break;
            case ELEM_BAR:
                doc["width"] = width;
                doc["height"] = height;
                doc["direction"] = directionToString(direction);
                doc["value"] = barValue;
                break;
            case ELEM_RECT:
                doc["width"] = width;
                doc["height"] = height;
                doc["filled"] = filled;
                doc["radius"] = radius;
                break;
            case ELEM_LINE:
                doc["length"] = length;
                doc["direction"] = directionToString(direction);
                break;
            case ELEM_WIFI_ICON:
                doc["width"] = width;
                doc["height"] = height;
                break;
        }
        return doc;
    }

    static DisplayElement fromJson(const JsonDocument& doc) {
        DisplayElement el;
        el.name = doc["name"].as<String>();
        el.type = stringToType(doc["type"].as<String>());
        el.x = doc["x"] | 0;
        el.y = doc["y"] | 0;
        el.visible = doc["visible"] | true;
        el.isSystem = doc["isSystem"] | false;

        switch (el.type) {
            case ELEM_TEXT:
                el.fontSize = stringToFontSize(doc["fontSize"] | "small");
                el.value = doc["value"].as<String>();
                if (el.value == "null") el.value = "";
                if (doc["format"].is<const char*>()) el.format = doc["format"].as<String>();
                el.align = stringToAlign(doc["align"] | "left");
                break;
            case ELEM_BAR:
                el.width = doc["width"] | 20;
                el.height = doc["height"] | 8;
                el.direction = stringToDirection(doc["direction"] | "horizontal");
                el.barValue = doc["value"] | 0.0f;
                break;
            case ELEM_RECT:
                el.width = doc["width"] | 20;
                el.height = doc["height"] | 10;
                el.filled = doc["filled"] | false;
                el.radius = doc["radius"] | 0;
                break;
            case ELEM_LINE:
                el.length = doc["length"] | 20;
                el.direction = stringToDirection(doc["direction"] | "horizontal");
                break;
            case ELEM_WIFI_ICON:
                el.width = doc["width"] | 14;
                el.height = doc["height"] | 12;
                break;
        }
        return el;
    }

    void updateFromJson(const JsonObject& obj) {
        if (obj["x"].is<int>()) x = obj["x"];
        if (obj["y"].is<int>()) y = obj["y"];
        if (obj["visible"].is<bool>()) visible = obj["visible"];

        switch (type) {
            case ELEM_TEXT:
                if (obj["fontSize"].is<const char*>()) fontSize = stringToFontSize(obj["fontSize"]);
                if (obj["value"].is<const char*>()) value = obj["value"].as<String>();
                if (obj["format"].is<const char*>()) format = obj["format"].as<String>();
                if (obj["align"].is<const char*>()) align = stringToAlign(obj["align"]);
                break;
            case ELEM_BAR:
                if (obj["width"].is<int>()) width = obj["width"];
                if (obj["height"].is<int>()) height = obj["height"];
                if (obj["direction"].is<const char*>()) direction = stringToDirection(obj["direction"]);
                if (obj["value"].is<float>() || obj["value"].is<int>()) {
                    barValue = obj["value"].as<float>();
                    if (barValue < 0.0f) barValue = 0.0f;
                    if (barValue > 1.0f) barValue = 1.0f;
                }
                break;
            case ELEM_RECT:
                if (obj["width"].is<int>()) width = obj["width"];
                if (obj["height"].is<int>()) height = obj["height"];
                if (obj["filled"].is<bool>()) filled = obj["filled"];
                if (obj["radius"].is<int>()) radius = obj["radius"];
                break;
            case ELEM_LINE:
                if (obj["length"].is<int>()) length = obj["length"];
                if (obj["direction"].is<const char*>()) direction = stringToDirection(obj["direction"]);
                break;
            case ELEM_WIFI_ICON:
                if (obj["width"].is<int>()) width = obj["width"];
                if (obj["height"].is<int>()) height = obj["height"];
                break;
        }
    }

    static const char* typeToString(ElementType t) {
        switch (t) {
            case ELEM_TEXT: return "text";
            case ELEM_BAR: return "bar";
            case ELEM_RECT: return "rect";
            case ELEM_LINE: return "line";
            case ELEM_WIFI_ICON: return "wifi_icon";
        }
        return "text";
    }

    static ElementType stringToType(const String& s) {
        if (s == "bar") return ELEM_BAR;
        if (s == "rect") return ELEM_RECT;
        if (s == "line") return ELEM_LINE;
        if (s == "wifi_icon") return ELEM_WIFI_ICON;
        return ELEM_TEXT;
    }

    static const char* fontSizeToString(FontSize f) {
        switch (f) {
            case FONT_TINY: return "tiny";
            case FONT_SMALL: return "small";
            case FONT_MEDIUM: return "medium";
            case FONT_LARGE: return "large";
            case FONT_XLARGE: return "xlarge";
        }
        return "small";
    }

    static FontSize stringToFontSize(const String& s) {
        if (s == "tiny") return FONT_TINY;
        if (s == "medium") return FONT_MEDIUM;
        if (s == "large") return FONT_LARGE;
        if (s == "xlarge") return FONT_XLARGE;
        return FONT_SMALL;
    }

    static const char* alignToString(TextAlign a) {
        switch (a) {
            case ALIGN_LEFT: return "left";
            case ALIGN_RIGHT: return "right";
            case ALIGN_CENTER: return "center";
        }
        return "left";
    }

    static TextAlign stringToAlign(const String& s) {
        if (s == "right") return ALIGN_RIGHT;
        if (s == "center") return ALIGN_CENTER;
        return ALIGN_LEFT;
    }

    static const char* directionToString(Direction d) {
        return d == DIR_HORIZONTAL ? "horizontal" : "vertical";
    }

    static Direction stringToDirection(const String& s) {
        return s == "vertical" ? DIR_VERTICAL : DIR_HORIZONTAL;
    }
};
