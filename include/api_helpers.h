#pragma once
#ifdef UNIT_TEST
#include "mock_arduino.h"
#else
#include <Arduino.h>
#endif
#include <ArduinoJson.h>
#include "element.h"

namespace ApiHelpers {

inline String extractName(const String& url, int offset) {
    String name = url.substring(offset);
    name.replace("%20", " ");
    return name;
}

inline void setElementValue(DisplayElement* el, const JsonDocument& doc) {
    if (el->type == ELEM_TEXT) {
        if (doc["value"].is<const char*>()) {
            el->value = doc["value"].as<String>();
        } else if (doc["value"].is<float>() || doc["value"].is<int>()) {
            el->value = String(doc["value"].as<float>(), 2);
        }
    } else if (el->type == ELEM_BAR) {
        float v = doc["value"] | 0.0f;
        el->barValue = constrain(v, 0.0f, 1.0f);
    }
}

} // namespace ApiHelpers
