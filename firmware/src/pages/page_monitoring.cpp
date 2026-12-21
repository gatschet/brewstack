#include "pages/page_monitoring.h"

#include <M5Unified.h>

#include "config.h"
#include "output/pump.h"

namespace page_monitoring {

// Draws the whole page with the current pump status.
void draw() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Ueberwachung", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);
    M5.Display.setTextSize(2);
    M5.Display.drawRoundRect(12, 65, 214, 42, 8, COLOR_SURFACE);
    M5.Display.drawString(
        pump::isRunning() ? "Pumpe: EIN" : "Pumpe: AUS", 24, 78);
    M5.Display.drawRoundRect(12, 116, 214, 42, 8, COLOR_SURFACE);
    M5.Display.drawString("Heizung: AUS", 24, 129);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    M5.Display.drawString("Temperatur: --.- C", 12, 182);
}

// Periodic update hook (nothing to do yet).
void update() {}

// Touch handler; returns true if handled (no touch elements yet).
bool handleTouch(int32_t, int32_t) {
    return false;
}

}  // namespace page_monitoring
