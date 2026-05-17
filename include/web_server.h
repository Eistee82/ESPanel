#pragma once
// On ESP8266, ESP8266WebServer.h must be included before ESPAsyncWebServer.h,
// and WEBSERVER_H must be defined to suppress the duplicate HTTP_* enum in
// ESPAsyncWebServer-esphome (which guards its own WebRequestMethod with
// #ifndef WEBSERVER_H, but ESP8266WebServer.h only defines ESP8266WEBSERVER_H).
#ifdef ARDUINO_ARCH_ESP8266
#include <ESP8266WebServer.h>
#ifndef WEBSERVER_H
#define WEBSERVER_H
#endif
#endif
#include <ESPAsyncWebServer.h>
// ESPAsyncWebServer's WebRequestMethod enum (HTTP_OPTIONS = 0b01000000) may be
// suppressed by WEBSERVER_H (set by WiFiManager -> WebServer.h -> http_parser.h).
// In that case http_parser.h's HTTP_OPTIONS=6 shadows the correct bit value.
// Define the correct bitmask constant so method comparisons are always right.
#ifndef ASYNC_HTTP_OPTIONS
#define ASYNC_HTTP_OPTIONS ((WebRequestMethodComposite)0b01000000)
#endif
#include <ArduinoJson.h>
#include "config_manager.h"
#include "display_engine.h"
#include "html_content.h"
#include "version.h"
#include "api_helpers.h"

class ApiBodyHandler : public AsyncWebHandler {
public:
    ConfigManager& config;
    ApiBodyHandler(ConfigManager& cfg) : config(cfg) {}

    bool canHandle(AsyncWebServerRequest* req) override {
        if (req->method() == ASYNC_HTTP_OPTIONS) return false;
        if (req->method() == HTTP_GET) return false;
        String url = req->url();
        if (url.startsWith("/api/value/")) return true;
        if (url.startsWith("/api/elements")) return true;
        if (url == "/api/import") return true;
        return false;
    }

    bool isRequestHandlerTrivial() override { return false; }

    void handleBody(AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t index,
                    size_t total) override {
        if (index == 0) {
            req->_tempObject = malloc(total + 1);
            if (!req->_tempObject) return;
        }
        if (req->_tempObject) {
            memcpy((uint8_t*)req->_tempObject + index, data, len);
            if (index + len == total) {
                ((uint8_t*)req->_tempObject)[total] = 0;
            }
        }
    }

    void handleRequest(AsyncWebServerRequest* req) override {
        String url = req->url();

        // POST /api/import - bulk import (replace all elements)
        if (url == "/api/import") {
            if (!req->_tempObject) {
                req->send(400, "application/json", "{\"error\":\"No body\"}");
                return;
            }
            JsonDocument doc;
            if (deserializeJson(doc, (const char*)req->_tempObject)) {
                freeBody(req);
                req->send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
                return;
            }
            if (!doc.is<JsonArray>()) {
                freeBody(req);
                req->send(400, "application/json", "{\"error\":\"Expected array\"}");
                return;
            }
            JsonArray arr = doc.as<JsonArray>();
            config.elements.clear();
            for (JsonVariant v : arr) {
                JsonDocument elDoc;
                elDoc.set(v);
                DisplayElement el = DisplayElement::fromJson(elDoc);
                config.elements.push_back(el);
            }
            config.ensureSystemElements();
            config.save();
            freeBody(req);
            req->send(200, "application/json",
                      "{\"ok\":true,\"count\":" + String(config.elements.size()) + "}");
            return;
        }

        if (url.startsWith("/api/elements/") && !req->_tempObject) {
            String name = ApiHelpers::extractName(url, 14);
            if (config.removeElement(name)) {
                config.save();
                req->send(200, "application/json", "{\"ok\":true}");
            } else {
                req->send(404, "application/json", "{\"error\":\"Not found\"}");
            }
            return;
        }

        if (!req->_tempObject) {
            req->send(400, "application/json", "{\"error\":\"No body\"}");
            return;
        }

        JsonDocument doc;
        if (deserializeJson(doc, (const char*)req->_tempObject)) {
            freeBody(req);
            req->send(400, "application/json", "{\"error\":\"Invalid JSON\"}");
            return;
        }

        if (url.startsWith("/api/value/")) {
            String name = ApiHelpers::extractName(url, 11);
            DisplayElement* el = config.findElement(name);
            if (!el) {
                freeBody(req);
                req->send(404, "application/json", "{\"error\":\"Element not found\"}");
                return;
            }
            ApiHelpers::setElementValue(el, doc);
            freeBody(req);
            req->send(200, "application/json", "{\"ok\":true}");
            return;
        }

        if (url == "/api/elements") {
            if (!doc["name"].is<const char*>() || !doc["type"].is<const char*>()) {
                freeBody(req);
                req->send(400, "application/json", "{\"error\":\"Missing name/type\"}");
                return;
            }
            String name = doc["name"].as<String>();
            if (config.findElement(name)) {
                freeBody(req);
                req->send(409, "application/json", "{\"error\":\"Already exists\"}");
                return;
            }
            if (config.elements.size() >= MAX_ELEMENTS) {
                freeBody(req);
                req->send(507, "application/json", "{\"error\":\"Max elements\"}");
                return;
            }
            DisplayElement el = DisplayElement::fromJson(doc);
            config.addElement(el);
            config.save();
            JsonDocument resp = el.toJson();
            String json;
            serializeJson(resp, json);
            freeBody(req);
            req->send(201, "application/json", json);
            return;
        }

        if (url.startsWith("/api/elements/")) {
            String name = ApiHelpers::extractName(url, 14);
            DisplayElement* el = config.findElement(name);
            if (!el) {
                freeBody(req);
                req->send(404, "application/json", "{\"error\":\"Not found\"}");
                return;
            }
            el->updateFromJson(doc.as<JsonObject>());
            config.save();
            JsonDocument resp = el->toJson();
            String json;
            serializeJson(resp, json);
            freeBody(req);
            req->send(200, "application/json", json);
            return;
        }

        freeBody(req);
        req->send(404, "application/json", "{\"error\":\"Not found\"}");
    }

private:
    static void freeBody(AsyncWebServerRequest* req) {
        if (req->_tempObject) {
            free(req->_tempObject);
            req->_tempObject = nullptr;
        }
    }
};

class WebUI {
public:
    DisplayEngine* display = nullptr;
    WebUI(ConfigManager& cfg) : server(80), config(cfg), ws("/ws") {}

    void begin() {
        DefaultHeaders::Instance().addHeader("Access-Control-Allow-Origin", "*");
        DefaultHeaders::Instance().addHeader("Access-Control-Allow-Methods",
                                             "GET,POST,PUT,DELETE,OPTIONS");
        DefaultHeaders::Instance().addHeader("Access-Control-Allow-Headers", "Content-Type");

        // WebSocket handler
        ws.onEvent([this](AsyncWebSocket* server, AsyncWebSocketClient* client, AwsEventType type,
                          void* arg, uint8_t* data, size_t len) {
            if (type == WS_EVT_CONNECT) {
                Serial.printf("WS client #%u connected\n", client->id());
            } else if (type == WS_EVT_DISCONNECT) {
                Serial.printf("WS client #%u disconnected\n", client->id());
            } else if (type == WS_EVT_DATA) {
                handleWsMessage(client, data, len);
            }
        });
        server.addHandler(&ws);

        // Dynamic API routes
        server.addHandler(new ApiBodyHandler(config));

        // GET /api/info — firmware + display metadata
        server.on("/api/info", HTTP_GET, [this](AsyncWebServerRequest* req) {
            JsonDocument doc;
            doc["version"] = FIRMWARE_VERSION;
            doc["buildDate"] = FIRMWARE_BUILD_DATE;
            doc["board"] = FIRMWARE_BOARD;
            if (display) {
                doc["width"] = display->getWidth();
                doc["height"] = display->getHeight();
                doc["displayDriver"] = display->getDriverName();
                doc["bufferSize"] = display->getBufferSize();
            }
            String json;
            serializeJson(doc, json);
            req->send(200, "application/json", json);
        });

        // GET /api/elements
        server.on("/api/elements", HTTP_GET, [this](AsyncWebServerRequest* req) {
            JsonDocument doc;
            JsonArray arr = doc.to<JsonArray>();
            for (const auto& el : config.elements) {
                JsonDocument elDoc = el.toJson();
                arr.add(elDoc);
            }
            String json;
            serializeJson(doc, json);
            req->send(200, "application/json", json);
        });

        // GET /api/display
        server.on("/api/display", HTTP_GET, [this](AsyncWebServerRequest* req) {
            if (!display || !display->getBuffer()) {
                req->send(503);
                return;
            }
            AsyncWebServerResponse* resp = req->beginResponse_P(
                200, "application/octet-stream", display->getBuffer(), display->getBufferSize());
            req->send(resp);
        });

        // POST /api/save
        server.on("/api/save", HTTP_POST, [this](AsyncWebServerRequest* req) {
            config.save();
            req->send(200, "application/json", "{\"ok\":true}");
        });

        // Serve index.html from PROGMEM (gzipped)
        server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
            AsyncWebServerResponse* resp =
                req->beginResponse_P(200, "text/html", HTML_CONTENT_GZ, HTML_CONTENT_GZ_LEN);
            resp->addHeader("Content-Encoding", "gzip");
            req->send(resp);
        });

        // CORS preflight for API endpoints
        server.on("/api/elements", ASYNC_HTTP_OPTIONS,
                  [](AsyncWebServerRequest* req) { req->send(204); });
        server.on("/api/info", ASYNC_HTTP_OPTIONS,
                  [](AsyncWebServerRequest* req) { req->send(204); });
        server.on("/api/display", ASYNC_HTTP_OPTIONS,
                  [](AsyncWebServerRequest* req) { req->send(204); });
        server.on("/api/save", ASYNC_HTTP_OPTIONS,
                  [](AsyncWebServerRequest* req) { req->send(204); });
        server.on("/api/import", ASYNC_HTTP_OPTIONS,
                  [](AsyncWebServerRequest* req) { req->send(204); });

        // CORS
        server.onNotFound([](AsyncWebServerRequest* req) {
            if (req->method() == ASYNC_HTTP_OPTIONS) {
                req->send(204);
                return;
            }
            req->send(404, "application/json", "{\"error\":\"Not found\"}");
        });

        server.begin();
        Serial.println("Webserver started on port 80 (HTTP + WebSocket)");
    }

    void loop() { ws.cleanupClients(); }

private:
    AsyncWebServer server;
    AsyncWebSocket ws;
    ConfigManager& config;

    void handleWsMessage(AsyncWebSocketClient* client, uint8_t* data, size_t len) {
        JsonDocument doc;
        if (deserializeJson(doc, data, len)) {
            client->text("{\"error\":\"Invalid JSON\"}");
            return;
        }

        // Must have "name" field
        if (!doc["name"].is<const char*>()) {
            client->text("{\"error\":\"Missing name\"}");
            return;
        }

        String name = doc["name"].as<String>();
        DisplayElement* el = config.findElement(name);
        if (!el) {
            client->text("{\"error\":\"Element not found\"}");
            return;
        }

        // If "value" is present, set the value (fast path)
        if (doc.containsKey("value")) {
            ApiHelpers::setElementValue(el, doc);
        }

        // If other properties are present, update them too
        JsonObject obj = doc.as<JsonObject>();
        bool hasProps = false;
        for (JsonPair p : obj) {
            String key = p.key().c_str();
            if (key != "name" && key != "value") {
                hasProps = true;
                break;
            }
        }
        if (hasProps) {
            el->updateFromJson(obj);
        }

        client->text("{\"ok\":true}");
    }
};
