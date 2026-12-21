#include "pages/page_temperature.h"

#include <M5Unified.h>

#include "config.h"

namespace page_temperature {

// Draws the whole page.
void draw() {
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Temperatur", 12, 18);
    M5.Display.drawFastHLine(12, 48, 214, COLOR_GOLD_DARK);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(COLOR_GOLD, COLOR_BACKGROUND);
    M5.Display.drawString("REGELUNG", 12, 63);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.drawString("Ist: --.- C", 12, 100);
    M5.Display.drawString("Soll: --.- C", 12, 130);
}

// Periodic update hook (nothing to do yet).
void update() {}

// Touch handler; returns true if handled (no touch elements yet).
bool handleTouch(int32_t, int32_t) {
    return false;
}

}  // namespace page_temperature
