#include "pages/page_monitoring.h"

#include <M5Unified.h>
#include <math.h>
#include <stdio.h>

#include "config.h"
#include "input/temperature.h"
#include "output/heater.h"
#include "output/pump.h"

namespace page_monitoring {

namespace {

// Values shown on screen; used to redraw only when something changed.
struct Snapshot {
    bool pumpOn;
    bool heaterOn;
    bool valid;
    int tenthsActual;
};

Snapshot lastDrawn{};
bool hasDrawn = false;

Snapshot currentSnapshot() {
    return {
        pump::isRunning(),
        heater::isOn(),
        temperature::isValid(),
        static_cast<int>(lroundf(temperature::celsius() * 10.0f))};
}

bool sameSnapshot(const Snapshot &a, const Snapshot &b) {
    return a.pumpOn == b.pumpOn && a.heaterOn == b.heaterOn &&
           a.valid == b.valid && a.tenthsActual == b.tenthsActual;
}

// Draws the kettle, heater, pump and pipe loop with the current values
// and remembers what was drawn.
void drawValues(const Snapshot &now) {
    constexpr int kettleX = 24, kettleY = 40, kettleW = 110, kettleH = 140;
    constexpr int pumpX = 190, pumpY = 165, pumpR = 16;
    constexpr int pipeTop = 24, pipeInX = 79, waterTop = 70;
    constexpr uint32_t waterColor = 0x1F4E79;
    constexpr uint32_t flowColor = 0x4F9DDE;
    char text[16];

    M5.Display.fillRect(0, 0, 238, 240, COLOR_BACKGROUND);

    // Kettle (open at the top) filled with water.
    M5.Display.fillRect(kettleX + 3, waterTop, kettleW - 6,
                        kettleY + kettleH - waterTop - 3, waterColor);
    M5.Display.fillRect(kettleX, kettleY, 3, kettleH, COLOR_MUTED);
    M5.Display.fillRect(kettleX + kettleW - 3, kettleY, 3, kettleH,
                        COLOR_MUTED);
    M5.Display.fillRect(kettleX, kettleY + kettleH - 3, kettleW, 3,
                        COLOR_MUTED);

    // Heater plate below the kettle.
    M5.Display.fillRoundRect(kettleX, 184, kettleW, 16, 4,
                             now.heaterOn ? COLOR_DANGER : COLOR_SURFACE);

    // Pipe loop: kettle outlet -> pump -> up -> over -> back into kettle.
    const uint32_t pipeColor = now.pumpOn ? flowColor : COLOR_MUTED;
    M5.Display.fillRect(kettleX + kettleW, pumpY - 2,
                        pumpX - pumpR - kettleX - kettleW, 4, pipeColor);
    M5.Display.fillRect(pumpX - 2, pipeTop, 4, pumpY - pumpR - pipeTop,
                        pipeColor);
    M5.Display.fillRect(pipeInX, pipeTop - 2, pumpX - pipeInX + 2, 4,
                        pipeColor);
    M5.Display.fillRect(pipeInX - 2, pipeTop, 4, waterTop + 10 - pipeTop,
                        pipeColor);

    // Pump.
    M5.Display.fillCircle(pumpX, pumpY, pumpR,
                          now.pumpOn ? COLOR_SUCCESS : COLOR_SURFACE);
    M5.Display.drawCircle(pumpX, pumpY, pumpR, COLOR_MUTED);

    // Water temperature inside the kettle.
    M5.Display.setTextDatum(MC_DATUM);
    M5.Display.setTextColor(COLOR_TEXT, waterColor);
    if (now.valid) {
        snprintf(text, sizeof(text), "%.1f", now.tenthsActual / 10.0f);
    } else {
        snprintf(text, sizeof(text), "--.-");
    }
    M5.Display.setTextSize(3);
    M5.Display.drawString(text, kettleX + kettleW / 2, 125);
    M5.Display.setTextSize(2);
    M5.Display.drawString("C", kettleX + kettleW / 2, 152);

    // Labels and status below the picture.
    M5.Display.setTextColor(COLOR_MUTED, COLOR_BACKGROUND);
    M5.Display.drawString("Heizung", kettleX + kettleW / 2, 212);
    M5.Display.drawString("Pumpe", pumpX, 212);
    M5.Display.setTextColor(now.heaterOn ? COLOR_DANGER : COLOR_TEXT,
                            COLOR_BACKGROUND);
    M5.Display.drawString(now.heaterOn ? "EIN" : "AUS",
                          kettleX + kettleW / 2, 230);
    M5.Display.setTextColor(now.pumpOn ? COLOR_SUCCESS : COLOR_TEXT,
                            COLOR_BACKGROUND);
    M5.Display.drawString(now.pumpOn ? "EIN" : "AUS", pumpX, 230);

    M5.Display.setTextDatum(TL_DATUM);
    lastDrawn = now;
    hasDrawn = true;
}

}  // namespace

// Draws the whole page: hydraulic picture with pump, heater and temperature.
void draw() {
    drawValues(currentSnapshot());
}

// Redraws the changing values if they differ from what is on screen.
void update() {
    const Snapshot now = currentSnapshot();
    if (!hasDrawn || !sameSnapshot(now, lastDrawn)) {
        drawValues(now);
    }
}

// Touch handler; returns true if handled (no touch elements yet).
bool handleTouch(int32_t, int32_t) {
    return false;
}

}  // namespace page_monitoring
