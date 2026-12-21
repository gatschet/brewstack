#pragma once

#include <stddef.h>
#include <stdint.h>

enum class Page {
    PUMP = 0,
    TEMPERATURE = 1,
    MONITORING = 2
};

constexpr Page DEFAULT_PAGE = Page::PUMP;
constexpr int PAGE_COUNT = 3;

constexpr int32_t CONTENT_WIDTH = 238;
constexpr int32_t MENU_X = 240;
constexpr int32_t MENU_WIDTH = 80;
constexpr int32_t MENU_ITEM_HEIGHT = 80;
constexpr uint8_t PIN_PUMP = 9;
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
