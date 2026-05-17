#pragma once
#include "element.h"
#include <LittleFS.h>

#define MAX_ELEMENTS 20
#define CONFIG_PATH "/config.json"

class ConfigManager {
public:
    std::vector<DisplayElement> elements;

    bool begin() {
#if defined(ARDUINO_ARCH_ESP8266)
        if (!LittleFS.begin()) {
#else
        if (!LittleFS.begin(true)) {
#endif
            Serial.println("LittleFS mount failed");
            return false;
        }
        if (!LittleFS.exists(CONFIG_PATH)) {
            createDefaults();
            save();
        } else {
            load();
            ensureSystemElements();
        }
        return true;
    }

    bool load() {
        File f = LittleFS.open(CONFIG_PATH, "r");
        if (!f) return false;

        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, f);
        f.close();
        if (err) {
            Serial.printf("JSON parse error: %s\n", err.c_str());
            return false;
        }

        elements.clear();
        JsonArray arr = doc.as<JsonArray>();
        for (JsonVariant v : arr) {
            JsonDocument elDoc;
            elDoc.set(v);
            elements.push_back(DisplayElement::fromJson(elDoc));
        }
        Serial.printf("Loaded %d elements\n", elements.size());
        return true;
    }

    bool save() {
        JsonDocument doc;
        JsonArray arr = doc.to<JsonArray>();
        for (const auto& el : elements) {
            JsonDocument elDoc = el.toJson();
            arr.add(elDoc);
        }

        File f = LittleFS.open(CONFIG_PATH, "w");
        if (!f) return false;
        serializeJson(doc, f);
        f.close();
        Serial.println("Config saved");
        return true;
    }

    DisplayElement* findElement(const String& name) {
        for (auto& el : elements) {
            if (el.name == name) return &el;
        }
        return nullptr;
    }

    bool addElement(const DisplayElement& el) {
        if (elements.size() >= MAX_ELEMENTS) return false;
        if (findElement(el.name) != nullptr) return false;
        elements.push_back(el);
        return true;
    }

    bool removeElement(const String& name) {
        for (auto it = elements.begin(); it != elements.end(); ++it) {
            if (it->name == name) {
                elements.erase(it);
                return true;
            }
        }
        return false;
    }

    void ensureSystemElements() {
        bool changed = false;
        if (!findElement("sys_datetime")) {
            DisplayElement dt;
            dt.name = "sys_datetime";
            dt.type = ELEM_TEXT;
            dt.x = 0;
            dt.y = 36;
            dt.fontSize = FONT_SMALL;
            dt.value = "NTP...";
            dt.format = "%H:%M %d.%m.";
            dt.isSystem = true;
            elements.push_back(dt);
            changed = true;
        }
        if (!findElement("sys_wifi")) {
            DisplayElement wifi;
            wifi.name = "sys_wifi";
            wifi.type = ELEM_WIFI_ICON;
            wifi.x = 114;
            wifi.y = 0;
            wifi.width = 14;
            wifi.height = 12;
            wifi.isSystem = true;
            elements.push_back(wifi);
            changed = true;
        }
        if (!findElement("sys_ip")) {
            DisplayElement ip;
            ip.name = "sys_ip";
            ip.type = ELEM_TEXT;
            ip.x = 0;
            ip.y = 0;
            ip.fontSize = FONT_SMALL;
            ip.value = "0.0.0.0";
            ip.isSystem = true;
            elements.push_back(ip);
            changed = true;
        }
        if (!findElement("sys_rssi")) {
            DisplayElement rssi;
            rssi.name = "sys_rssi";
            rssi.type = ELEM_TEXT;
            rssi.x = 0;
            rssi.y = 12;
            rssi.fontSize = FONT_SMALL;
            rssi.value = "0 dBm";
            rssi.isSystem = true;
            elements.push_back(rssi);
            changed = true;
        }
        if (!findElement("sys_uptime")) {
            DisplayElement uptime;
            uptime.name = "sys_uptime";
            uptime.type = ELEM_TEXT;
            uptime.x = 0;
            uptime.y = 24;
            uptime.fontSize = FONT_SMALL;
            uptime.value = "0m";
            uptime.isSystem = true;
            elements.push_back(uptime);
            changed = true;
        }
        if (changed) save();
    }

private:
    void createDefaults() {
        elements.clear();

        DisplayElement ip;
        ip.name = "sys_ip";
        ip.type = ELEM_TEXT;
        ip.x = 0;
        ip.y = 0;
        ip.fontSize = FONT_SMALL;
        ip.value = "0.0.0.0";
        ip.isSystem = true;
        elements.push_back(ip);

        DisplayElement rssi;
        rssi.name = "sys_rssi";
        rssi.type = ELEM_TEXT;
        rssi.x = 0;
        rssi.y = 12;
        rssi.fontSize = FONT_SMALL;
        rssi.value = "0 dBm";
        rssi.isSystem = true;
        elements.push_back(rssi);

        DisplayElement uptime;
        uptime.name = "sys_uptime";
        uptime.type = ELEM_TEXT;
        uptime.x = 0;
        uptime.y = 24;
        uptime.fontSize = FONT_SMALL;
        uptime.value = "0m";
        uptime.isSystem = true;
        elements.push_back(uptime);

        DisplayElement datetime;
        datetime.name = "sys_datetime";
        datetime.type = ELEM_TEXT;
        datetime.x = 0;
        datetime.y = 36;
        datetime.fontSize = FONT_SMALL;
        datetime.value = "NTP...";
        datetime.format = "%H:%M %d.%m.";
        datetime.isSystem = true;
        elements.push_back(datetime);
    }
};
