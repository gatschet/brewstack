#pragma once

#include <stddef.h>
#include <stdint.h>

enum class Page {
    PUMP = 0,
    TEMPERATURE = 1,
    REST_TIMER = 2,
    BOIL = 3,
    MONITORING = 4
};

constexpr Page DEFAULT_PAGE = Page::PUMP;
constexpr int PAGE_COUNT = 5;

constexpr int32_t CONTENT_WIDTH = 238;
constexpr int32_t MENU_X = 240;
constexpr int32_t MENU_WIDTH = 80;
constexpr int32_t MENU_ITEM_HEIGHT = 48;
constexpr uint8_t PIN_PUMP = 9;
constexpr uint8_t PIN_HEATER = 8;
constexpr uint8_t PIN_TEMP_SENSOR = 18;

// Two-point control with hysteresis (see docs, chapter 8.2).
constexpr float TARGET_DEFAULT_C = 65.0f;
constexpr float TARGET_MIN_C = 30.0f;
constexpr float TARGET_MAX_C = 99.0f;
constexpr float TARGET_STEP_C = 0.5f;
constexpr float HYSTERESIS_ON_C = 1.0f;    // heater on below target - value
constexpr float HYSTERESIS_OFF_C = 0.3f;   // heater off at target - value
constexpr float OVERTEMP_C = 5.0f;         // error above target + value
constexpr uint32_t MIN_SWITCH_INTERVAL_MS = 5000;
constexpr uint32_t SENSOR_TIMEOUT_MS = 5000;
constexpr uint32_t SENSOR_CONVERSION_MS = 750;

// Rest timer: starts when actual >= target - tolerance.
constexpr int REST_DURATION_DEFAULT_MIN = 15;
constexpr int REST_DURATION_MIN_MIN = 1;
constexpr int REST_DURATION_MAX_MIN = 120;
constexpr float REST_START_TOLERANCE_C = 0.5f;

// Boil: heater at full power, timer starts at boil temperature.
constexpr int BOIL_DURATION_DEFAULT_MIN = 60;
constexpr int BOIL_DURATION_MIN_MIN = 10;
constexpr int BOIL_DURATION_MAX_MIN = 120;
constexpr int BOIL_DURATION_STEP_MIN = 5;
constexpr float BOIL_START_TEMP_C = 98.0f;

constexpr int32_t PUMP_BUTTON_X = 18;
constexpr int32_t PUMP_BUTTON_Y = 70;
constexpr int32_t PUMP_BUTTON_W = 202;
constexpr int32_t PUMP_BUTTON_H = 82;

constexpr uint32_t COLOR_BACKGROUND = 0x111820;
constexpr uint32_t COLOR_SURFACE = 0x202A33;
constexpr uint32_t COLOR_MENU = 0x182129;
constexpr uint32_t COLOR_GOLD = 0xE0A526;
constexpr uint32_t COLOR_GOLD_DARK = 0x8C6317;
constexpr uint32_t COLOR_TEXT = 0xF4EEDF;
constexpr uint32_t COLOR_MUTED = 0x9AA6AA;
constexpr uint32_t COLOR_SUCCESS = 0x3AA76D;
constexpr uint32_t COLOR_DANGER = 0xC54B4B;
constexpr uint32_t SOUND_SAMPLE_RATE = 22050;
constexpr size_t SOUND_SAMPLES = 1213;
