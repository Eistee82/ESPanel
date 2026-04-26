#include <Arduino.h>
#include <WiFiManager.h>
#include <time.h>
#include "config_manager.h"
#include "display_engine.h"
#include "web_server.h"

ConfigManager configMgr;
DisplayEngine display;
WebUI* webUI = nullptr;

unsigned long lastSystemUpdate = 0;

void updateSystemElements() {
    if (millis() - lastSystemUpdate < 200) return;
    lastSystemUpdate = millis();

    DisplayElement* ip = configMgr.findElement("sys_ip");
    if (ip) ip->value = WiFi.localIP().toString();

    DisplayElement* rssi = configMgr.findElement("sys_rssi");
    if (rssi) rssi->value = String(WiFi.RSSI()) + " dBm";

    DisplayElement* uptime = configMgr.findElement("sys_uptime");
    if (uptime) {
        unsigned long s = millis() / 1000;
        unsigned long h = s / 3600;
        unsigned long m = (s % 3600) / 60;
        if (h > 0)
            uptime->value = String(h) + "h " + String(m) + "m";
        else
            uptime->value = String(m) + "m " + String(s % 60) + "s";
    }

    // DateTime element
    DisplayElement* dt = configMgr.findElement("sys_datetime");
    if (dt) {
        struct tm timeinfo;
        if (getLocalTime(&timeinfo, 0)) {
            char buf[64];
            const char* fmt = dt->format.length() > 0 ? dt->format.c_str() : "%H:%M";
            strftime(buf, sizeof(buf), fmt, &timeinfo);
            dt->value = String(buf);
        } else {
            dt->value = "NTP...";
        }
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("\n=== ESP32 Display Controller ===");

    Serial.println("Display init...");
    display.begin();
    Serial.println("Display OK");

    Serial.println("Config init...");
    if (!configMgr.begin()) {
        Serial.println("Config init failed!");
    }
    Serial.println("Config OK");

    display.showConnecting();
    Serial.println("Starting WiFiManager...");

    WiFiManager wm;
    wm.setConfigPortalTimeout(600);
    if (!wm.autoConnect("ESP32-Display")) {
        Serial.println("WiFi connect failed, restarting...");
        delay(3000);
        ESP.restart();
    }

    Serial.print("Connected! IP: ");
    Serial.println(WiFi.localIP());

    // NTP time sync (CET/CEST for Germany)
    configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pool.ntp.org", "time.nist.gov");
    Serial.println("NTP configured");

    updateSystemElements();

    webUI = new WebUI(configMgr);
    webUI->display = &display;
    webUI->begin();

    Serial.println("Ready.");
}

void loop() {
    updateSystemElements();
    display.render(configMgr);
    if (webUI) webUI->loop();
}
