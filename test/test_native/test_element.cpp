#include <unity.h>
#include "mock_arduino.h"
#include <ArduinoJson.h>
#include "element.h"

static void test_text_roundtrip() {
    DisplayElement el;
    el.name = "label1";
    el.type = ELEM_TEXT;
    el.x = 10;
    el.y = 20;
    el.fontSize = FONT_MEDIUM;
    el.value = "Hello";
    el.align = ALIGN_RIGHT;

    JsonDocument doc = el.toJson();
    DisplayElement el2 = DisplayElement::fromJson(doc);

    TEST_ASSERT_EQUAL_STRING("label1", el2.name.c_str());
    TEST_ASSERT_EQUAL(ELEM_TEXT, el2.type);
    TEST_ASSERT_EQUAL(10, el2.x);
    TEST_ASSERT_EQUAL(20, el2.y);
    TEST_ASSERT_EQUAL(FONT_MEDIUM, el2.fontSize);
    TEST_ASSERT_EQUAL_STRING("Hello", el2.value.c_str());
    TEST_ASSERT_EQUAL(ALIGN_RIGHT, el2.align);
}

static void test_bar_roundtrip() {
    DisplayElement el;
    el.name = "load";
    el.type = ELEM_BAR;
    el.x = 0;
    el.y = 50;
    el.width = 60;
    el.height = 8;
    el.direction = DIR_HORIZONTAL;
    el.barValue = 0.42f;

    JsonDocument doc = el.toJson();
    DisplayElement el2 = DisplayElement::fromJson(doc);

    TEST_ASSERT_EQUAL(ELEM_BAR, el2.type);
    TEST_ASSERT_EQUAL(60, el2.width);
    TEST_ASSERT_EQUAL(8, el2.height);
    TEST_ASSERT_EQUAL(DIR_HORIZONTAL, el2.direction);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.42f, el2.barValue);
}

static void test_rect_roundtrip() {
    DisplayElement el;
    el.name = "frame";
    el.type = ELEM_RECT;
    el.x = 1;
    el.y = 2;
    el.width = 30;
    el.height = 14;
    el.filled = true;
    el.radius = 3;

    JsonDocument doc = el.toJson();
    DisplayElement el2 = DisplayElement::fromJson(doc);

    TEST_ASSERT_EQUAL(ELEM_RECT, el2.type);
    TEST_ASSERT_TRUE(el2.filled);
    TEST_ASSERT_EQUAL(3, el2.radius);
}

static void test_line_roundtrip() {
    DisplayElement el;
    el.name = "sep";
    el.type = ELEM_LINE;
    el.length = 100;
    el.direction = DIR_VERTICAL;

    JsonDocument doc = el.toJson();
    DisplayElement el2 = DisplayElement::fromJson(doc);

    TEST_ASSERT_EQUAL(ELEM_LINE, el2.type);
    TEST_ASSERT_EQUAL(100, el2.length);
    TEST_ASSERT_EQUAL(DIR_VERTICAL, el2.direction);
}

static void test_default_values_when_fields_missing() {
    JsonDocument doc;
    doc["name"] = "x";
    doc["type"] = "bar";
    DisplayElement el = DisplayElement::fromJson(doc);
    TEST_ASSERT_EQUAL(20, el.width);
    TEST_ASSERT_EQUAL(8, el.height);
    TEST_ASSERT_EQUAL(DIR_HORIZONTAL, el.direction);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, el.barValue);
}

static void test_unknown_type_falls_back_to_text() {
    ElementType t = DisplayElement::stringToType(String("totally-unknown"));
    TEST_ASSERT_EQUAL(ELEM_TEXT, t);
}

static void test_bar_value_clamping_in_updateFromJson() {
    DisplayElement el;
    el.type = ELEM_BAR;

    JsonDocument doc;
    doc["value"] = 1.5f;
    el.updateFromJson(doc.as<JsonObject>());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, el.barValue);

    doc["value"] = -0.3f;
    el.updateFromJson(doc.as<JsonObject>());
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, el.barValue);
}

static void test_text_format_string_preserved() {
    DisplayElement el;
    el.type = ELEM_TEXT;
    el.value = "12:00";
    el.format = "%H:%M";
    JsonDocument doc = el.toJson();
    DisplayElement el2 = DisplayElement::fromJson(doc);
    TEST_ASSERT_EQUAL_STRING("%H:%M", el2.format.c_str());
}

static void test_value_null_string_becomes_empty() {
    JsonDocument doc;
    doc["name"] = "x";
    doc["type"] = "text";
    doc["value"] = "null";
    DisplayElement el = DisplayElement::fromJson(doc);
    TEST_ASSERT_EQUAL_STRING("", el.value.c_str());
}

static void test_updateFromJson_partial_update() {
    DisplayElement el;
    el.type = ELEM_TEXT;
    el.value = "old";
    el.x = 10;
    el.y = 20;

    JsonDocument doc;
    doc["x"] = 99;
    el.updateFromJson(doc.as<JsonObject>());
    TEST_ASSERT_EQUAL(99, el.x);
    TEST_ASSERT_EQUAL(20, el.y);
    TEST_ASSERT_EQUAL_STRING("old", el.value.c_str());
}

void run_element_tests() {
    RUN_TEST(test_text_roundtrip);
    RUN_TEST(test_bar_roundtrip);
    RUN_TEST(test_rect_roundtrip);
    RUN_TEST(test_line_roundtrip);
    RUN_TEST(test_default_values_when_fields_missing);
    RUN_TEST(test_unknown_type_falls_back_to_text);
    RUN_TEST(test_bar_value_clamping_in_updateFromJson);
    RUN_TEST(test_text_format_string_preserved);
    RUN_TEST(test_value_null_string_becomes_empty);
    RUN_TEST(test_updateFromJson_partial_update);
}
