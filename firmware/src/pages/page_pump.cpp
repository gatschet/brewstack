#include "pages/page_pump.h"

#include <M5Unified.h>

#include "config.h"
#include "output/pump.h"
#include "output/sound.h"
#include "ui/screen.h"

namespace page_pump {

namespace {
uint32_t lastTimerRenderAt = 0;
}

// Redraws only the runtime field (mm:ss).
void drawRuntime() {
    const uint32_t totalSeconds = pump::runtimeMs() / 1000;
    const uint32_t minutes = totalSeconds / 60;
    const uint32_t seconds = totalSeconds % 60;
    char value[24];
    snprintf(value, sizeof(value), "Laufzeit: %02lu:%02lu",
             static_cast<unsigned long>(minutes),
             static_cast<unsigned long>(seconds));

    M5.Display.fillRoundRect(12, 199, 214, 31, 8, COLOR_SURFACE);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_SURFACE);
    M5.Display.setTextSize(2);
    M5.Display.drawString(value, 22, 208);
}

// Draws the whole page (button, status, runtime).
void draw() {
    const bool running = pump::isRunning();

    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Umwälz-Pumpe", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);

    M5.Display.fillRoundRect(
        PUMP_BUTTON_X + 3, PUMP_BUTTON_Y + 4,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 16, TFT_BLACK);
    M5.Display.fillRoundRect(
        PUMP_BUTTON_X, PUMP_BUTTON_Y,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 12,
        running ? COLOR_DANGER : COLOR_SUCCESS);
    M5.Display.drawRoundRect(
        PUMP_BUTTON_X, PUMP_BUTTON_Y,
        PUMP_BUTTON_W, PUMP_BUTTON_H, 12, COLOR_TEXT);
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(4);
    M5.Display.drawString(
        running ? "AUS" : "EIN",
        PUMP_BUTTON_X + PUMP_BUTTON_W / 2,
        PUMP_BUTTON_Y + PUMP_BUTTON_H / 2);

    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(
        running ? COLOR_SUCCESS : COLOR_MUTED, COLOR_BACKGROUND);
    M5.Display.drawString(
        running ? "Status: LAEUFT" : "Status: AUS", 18, 174);
    M5.Display.fillCircle(205, 180, 5,
                           running ? COLOR_SUCCESS : COLOR_MUTED);

    drawRuntime();
}

// Refreshes the runtime once per second while the pump is running.
void update() {
    if (pump::isRunning() && millis() - lastTimerRenderAt >= 1000) {
        lastTimerRenderAt = millis();
        drawRuntime();
    }
}

// Toggles the pump if the button was hit; returns true if handled.
bool handleTouch(int32_t x, int32_t y) {
    if (x < PUMP_BUTTON_X || x > PUMP_BUTTON_X + PUMP_BUTTON_W ||
        y < PUMP_BUTTON_Y || y > PUMP_BUTTON_Y + PUMP_BUTTON_H) {
        return false;
    }

    sound::playButton();
    pump::toggle();
    screen::drawContent();
    return true;
}

}  // namespace page_pump
