#include "pages/page_boil.h"

#include <M5Unified.h>
#include <stdio.h>

#include "config.h"
#include "control/boil_timer.h"
#include "output/sound.h"

namespace page_boil {

namespace {

constexpr int32_t STEP_BUTTON_W = 56;
constexpr int32_t STEP_BUTTON_H = 40;
constexpr int32_t STEP_BUTTON_Y = 58;
constexpr int32_t MINUS_BUTTON_X = 12;
constexpr int32_t PLUS_BUTTON_X = 170;
constexpr int32_t ACTION_BUTTON_X = 12;
constexpr int32_t ACTION_BUTTON_Y = 186;
constexpr int32_t ACTION_BUTTON_W = 214;
constexpr int32_t ACTION_BUTTON_H = 44;

// Values shown on screen; used to redraw only when something changed.
struct Snapshot {
    boil_timer::State state;
    int durationMin;
    uint32_t remainingSec;
};

Snapshot lastDrawn{};
bool hasDrawn = false;

Snapshot currentSnapshot() {
    return {
        boil_timer::state(),
        boil_timer::durationMinutes(),
        boil_timer::remainingSeconds()};
}

bool sameSnapshot(const Snapshot &a, const Snapshot &b) {
    return a.state == b.state && a.durationMin == b.durationMin &&
           a.remainingSec == b.remainingSec;
}

bool inRect(int32_t x, int32_t y, int32_t rx, int32_t ry,
            int32_t rw, int32_t rh) {
    return x >= rx && x <= rx + rw && y >= ry && y <= ry + rh;
}

const char *statusText(boil_timer::State state) {
    switch (state) {
        case boil_timer::State::IDLE:
            return "Bereit";
        case boil_timer::State::HEATING_UP:
            return "Heizt auf...";
        case boil_timer::State::BOILING:
            return "Kocht";
        case boil_timer::State::DONE:
            return "Kochen fertig!";
        case boil_timer::State::SENSOR_ERROR:
            return "Fuehlerfehler!";
    }
    return "";
}

const char *actionText(boil_timer::State state) {
    switch (state) {
        case boil_timer::State::IDLE:
            return "START";
        case boil_timer::State::DONE:
        case boil_timer::State::SENSOR_ERROR:
            return "OK";
        default:
            return "STOP";
    }
}

void drawStepButton(int32_t x, const char *label) {
    M5.Display.fillRoundRect(
        x, STEP_BUTTON_Y, STEP_BUTTON_W, STEP_BUTTON_H, 10, COLOR_SURFACE);
    M5.Display.drawRoundRect(
        x, STEP_BUTTON_Y, STEP_BUTTON_W, STEP_BUTTON_H, 10, COLOR_GOLD_DARK);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(COLOR_TEXT);
    M5.Display.setTextSize(3);
    M5.Display.drawString(
        label, x + STEP_BUTTON_W / 2, STEP_BUTTON_Y + STEP_BUTTON_H / 2);
}

// Draws all changing elements and remembers what was drawn.
void drawValues(const Snapshot &now) {
    char text[24];

    M5.Display.fillRect(
        MINUS_BUTTON_X + STEP_BUTTON_W + 2, STEP_BUTTON_Y,
        PLUS_BUTTON_X - MINUS_BUTTON_X - STEP_BUTTON_W - 4,
        STEP_BUTTON_H, COLOR_BACKGROUND);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    snprintf(text, sizeof(text), "%d min", now.durationMin);
    M5.Display.drawString(text, 119, STEP_BUTTON_Y + STEP_BUTTON_H / 2);

    M5.Display.fillRect(12, 106, 214, 46, COLOR_BACKGROUND);
    M5.Display.setTextSize(4);
    M5.Display.setTextColor(
        now.state == boil_timer::State::DONE ? COLOR_SUCCESS : COLOR_TEXT,
        COLOR_BACKGROUND);
    snprintf(text, sizeof(text), "%02lu:%02lu",
             static_cast<unsigned long>(now.remainingSec / 60),
             static_cast<unsigned long>(now.remainingSec % 60));
    M5.Display.drawString(text, 119, 129);

    M5.Display.fillRect(12, 156, 214, 24, COLOR_BACKGROUND);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(
        now.state == boil_timer::State::SENSOR_ERROR ? COLOR_DANGER
                                                     : COLOR_MUTED,
        COLOR_BACKGROUND);
    M5.Display.drawString(statusText(now.state), 12, 160);

    const bool idle = now.state == boil_timer::State::IDLE;
    M5.Display.fillRoundRect(
        ACTION_BUTTON_X, ACTION_BUTTON_Y,
        ACTION_BUTTON_W, ACTION_BUTTON_H, 10,
        idle ? COLOR_SUCCESS : COLOR_DANGER);
    M5.Display.drawRoundRect(
        ACTION_BUTTON_X, ACTION_BUTTON_Y,
        ACTION_BUTTON_W, ACTION_BUTTON_H, 10, COLOR_TEXT);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.drawString(
        actionText(now.state),
        ACTION_BUTTON_X + ACTION_BUTTON_W / 2,
        ACTION_BUTTON_Y + ACTION_BUTTON_H / 2);

    lastDrawn = now;
    hasDrawn = true;
}

}  // namespace

// Draws the whole page.
void draw() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Kochen", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);

    drawStepButton(MINUS_BUTTON_X, "-");
    drawStepButton(PLUS_BUTTON_X, "+");
    drawValues(currentSnapshot());
}

// Redraws the changing values if they differ from what is on screen.
void update() {
    const Snapshot now = currentSnapshot();
    if (!hasDrawn || !sameSnapshot(now, lastDrawn)) {
        drawValues(now);
    }
}

// Handles the duration -/+ buttons and the start/stop button.
bool handleTouch(int32_t x, int32_t y) {
    if (inRect(x, y, MINUS_BUTTON_X, STEP_BUTTON_Y,
               STEP_BUTTON_W, STEP_BUTTON_H)) {
        sound::playButton();
        boil_timer::adjustDuration(-BOIL_DURATION_STEP_MIN);
    } else if (inRect(x, y, PLUS_BUTTON_X, STEP_BUTTON_Y,
                      STEP_BUTTON_W, STEP_BUTTON_H)) {
        sound::playButton();
        boil_timer::adjustDuration(BOIL_DURATION_STEP_MIN);
    } else if (inRect(x, y, ACTION_BUTTON_X, ACTION_BUTTON_Y,
                      ACTION_BUTTON_W, ACTION_BUTTON_H)) {
        sound::playButton();
        if (boil_timer::state() == boil_timer::State::IDLE) {
            boil_timer::start();
        } else {
            boil_timer::stop();
        }
    } else {
        return false;
    }

    update();
    return true;
}

// Repeats the duration -/+ buttons while they are held down.
bool handleHold(int32_t x, int32_t y) {
    if (inRect(x, y, MINUS_BUTTON_X, STEP_BUTTON_Y,
               STEP_BUTTON_W, STEP_BUTTON_H)) {
        boil_timer::adjustDuration(-BOIL_DURATION_STEP_MIN);
    } else if (inRect(x, y, PLUS_BUTTON_X, STEP_BUTTON_Y,
                      STEP_BUTTON_W, STEP_BUTTON_H)) {
        boil_timer::adjustDuration(BOIL_DURATION_STEP_MIN);
    } else {
        return false;
    }

    update();
    return true;
}

}  // namespace page_boil
