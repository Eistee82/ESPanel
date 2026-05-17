#include <unity.h>
#include "mock_arduino.h"
#include <ArduinoJson.h>
#include "element.h"
#include "api_helpers.h"

using namespace ApiHelpers;

static void test_extractName_strips_offset() {
    String n = extractName(String("/api/elements/foo"), 14);
    TEST_ASSERT_EQUAL_STRING("foo", n.c_str());
}

static void test_extractName_decodes_space() {
    String n = extractName(String("/api/value/foo%20bar"), 11);
    TEST_ASSERT_EQUAL_STRING("foo bar", n.c_str());
}

static void test_extractName_multiple_spaces() {
    String n = extractName(String("/api/value/a%20b%20c"), 11);
    TEST_ASSERT_EQUAL_STRING("a b c", n.c_str());
}

static void test_setElementValue_text_string() {
    DisplayElement el;
    el.type = ELEM_TEXT;
    JsonDocument d;
    d["value"] = "hello";
    setElementValue(&el, d);
    TEST_ASSERT_EQUAL_STRING("hello", el.value.c_str());
}

static void test_setElementValue_text_numeric_two_decimals() {
    DisplayElement el;
    el.type = ELEM_TEXT;
    JsonDocument d;
    d["value"] = 22.4f;
    setElementValue(&el, d);
    TEST_ASSERT_EQUAL_STRING("22.40", el.value.c_str());
}

static void test_setElementValue_bar_in_range() {
    DisplayElement el;
    el.type = ELEM_BAR;
    JsonDocument d;
    d["value"] = 0.5f;
    setElementValue(&el, d);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.5f, el.barValue);
}

static void test_setElementValue_bar_clamps_high() {
    DisplayElement el;
    el.type = ELEM_BAR;
    JsonDocument d;
    d["value"] = 5.0f;
    setElementValue(&el, d);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, el.barValue);
}

static void test_setElementValue_bar_clamps_low() {
    DisplayElement el;
    el.type = ELEM_BAR;
    JsonDocument d;
    d["value"] = -0.5f;
    setElementValue(&el, d);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, el.barValue);
}

void run_helper_tests() {
    RUN_TEST(test_extractName_strips_offset);
    RUN_TEST(test_extractName_decodes_space);
    RUN_TEST(test_extractName_multiple_spaces);
    RUN_TEST(test_setElementValue_text_string);
    RUN_TEST(test_setElementValue_text_numeric_two_decimals);
    RUN_TEST(test_setElementValue_bar_in_range);
    RUN_TEST(test_setElementValue_bar_clamps_high);
    RUN_TEST(test_setElementValue_bar_clamps_low);
}
