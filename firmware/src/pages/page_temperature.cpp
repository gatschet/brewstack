#include "pages/page_temperature.h"

#include <M5Unified.h>
#include <math.h>
#include <stdio.h>

#include "config.h"
#include "control/regulator.h"
#include "input/temperature.h"
#include "output/sound.h"

namespace page_temperature {

namespace {

constexpr int32_t STEP_BUTTON_W = 56;
constexpr int32_t STEP_BUTTON_H = 44;
constexpr int32_t STEP_BUTTON_Y = 96;
constexpr int32_t MINUS_BUTTON_X = 12;
constexpr int32_t PLUS_BUTTON_X = 170;
constexpr int32_t REGULATION_BUTTON_X = 12;
constexpr int32_t REGULATION_BUTTON_Y = 150;
constexpr int32_t REGULATION_BUTTON_W = 214;
constexpr int32_t REGULATION_BUTTON_H = 44;

// Values shown on screen; used to redraw only when something changed.
struct Snapshot {
    bool valid;
    int tenthsActual;
    int tenthsTarget;
    bool enabled;
    regulator::Status status;
};

Snapshot lastDrawn{};
bool hasDrawn = false;

Snapshot currentSnapshot() {
    return {
        temperature::isValid(),
        static_cast<int>(lroundf(temperature::celsius() * 10.0f)),
        static_cast<int>(lroundf(regulator::target() * 10.0f)),
        regulator::isEnabled(),
        regulator::status()};
}

bool sameSnapshot(const Snapshot &a, const Snapshot &b) {
    return a.valid == b.valid && a.tenthsActual == b.tenthsActual &&
           a.tenthsTarget == b.tenthsTarget && a.enabled == b.enabled &&
           a.status == b.status;
}

bool inRect(int32_t x, int32_t y, int32_t rx, int32_t ry,
            int32_t rw, int32_t rh) {
    return x >= rx && x <= rx + rw && y >= ry && y <= ry + rh;
}

const char *statusText(regulator::Status status) {
    switch (status) {
        case regulator::Status::OFF:
            return "Heizung: AUS";
        case regulator::Status::IDLE:
            return "Heizung: bereit";
        case regulator::Status::HEATING:
            return "Heizung: EIN";
        case regulator::Status::WAITING_FOR_PUMP:
            return "Pumpe starten!";
        case regulator::Status::SENSOR_ERROR:
            return "FEHLER: Fuehler";
        case regulator::Status::OVERTEMPERATURE:
            return "FEHLER: Uebertemp.";
    }
    return "";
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
    char text[32];

    M5.Display.fillRect(12, 56, 214, 34, COLOR_BACKGROUND);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    if (now.valid) {
        snprintf(text, sizeof(text), "Ist: %.1f C", now.tenthsActual / 10.0f);
    } else {
        snprintf(text, sizeof(text), "Ist: --.- C");
    }
    M5.Display.drawString(text, 12, 66);

    M5.Display.fillRect(
        MINUS_BUTTON_X + STEP_BUTTON_W + 2, STEP_BUTTON_Y,
        PLUS_BUTTON_X - MINUS_BUTTON_X - STEP_BUTTON_W - 4,
        STEP_BUTTON_H, COLOR_BACKGROUND);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    snprintf(text, sizeof(text), "%.1f", now.tenthsTarget / 10.0f);
    M5.Display.drawString(text, 119, STEP_BUTTON_Y + STEP_BUTTON_H / 2);

    M5.Display.fillRoundRect(
        REGULATION_BUTTON_X, REGULATION_BUTTON_Y,
        REGULATION_BUTTON_W, REGULATION_BUTTON_H, 10,
        now.enabled ? COLOR_DANGER : COLOR_SUCCESS);
    M5.Display.drawRoundRect(
        REGULATION_BUTTON_X, REGULATION_BUTTON_Y,
        REGULATION_BUTTON_W, REGULATION_BUTTON_H, 10, COLOR_TEXT);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.drawString(
        now.enabled ? "REGELUNG AUS" : "REGELUNG EIN",
        REGULATION_BUTTON_X + REGULATION_BUTTON_W / 2,
        REGULATION_BUTTON_Y + REGULATION_BUTTON_H / 2);

    const bool error = now.status == regulator::Status::SENSOR_ERROR ||
                       now.status == regulator::Status::OVERTEMPERATURE;
    M5.Display.fillRect(12, 204, 214, 28, COLOR_BACKGROUND);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextColor(
        error ? COLOR_DANGER : COLOR_MUTED, COLOR_BACKGROUND);
    M5.Display.drawString(statusText(now.status), 12, 210);

    lastDrawn = now;
    hasDrawn = true;
}

}  // namespace

// Draws the whole page.
void draw() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Temperatur", 12, 18);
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

// Handles the target -/+ buttons and the regulation on/off button.
bool handleTouch(int32_t x, int32_t y) {
    if (inRect(x, y, MINUS_BUTTON_X, STEP_BUTTON_Y,
               STEP_BUTTON_W, STEP_BUTTON_H)) {
        sound::playButton();
        regulator::adjustTarget(-TARGET_STEP_C);
    } else if (inRect(x, y, PLUS_BUTTON_X, STEP_BUTTON_Y,
                      STEP_BUTTON_W, STEP_BUTTON_H)) {
        sound::playButton();
        regulator::adjustTarget(TARGET_STEP_C);
    } else if (inRect(x, y, REGULATION_BUTTON_X, REGULATION_BUTTON_Y,
                      REGULATION_BUTTON_W, REGULATION_BUTTON_H)) {
        sound::playButton();
        regulator::setEnabled(!regulator::isEnabled());
    } else {
        return false;
    }

    update();
    return true;
}

// Repeats the target -/+ buttons while they are held down.
bool handleHold(int32_t x, int32_t y) {
    if (inRect(x, y, MINUS_BUTTON_X, STEP_BUTTON_Y,
               STEP_BUTTON_W, STEP_BUTTON_H)) {
        regulator::adjustTarget(-TARGET_STEP_C);
    } else if (inRect(x, y, PLUS_BUTTON_X, STEP_BUTTON_Y,
                      STEP_BUTTON_W, STEP_BUTTON_H)) {
        regulator::adjustTarget(TARGET_STEP_C);
    } else {
        return false;
    }

    update();
    return true;
}

}  // namespace page_temperature
