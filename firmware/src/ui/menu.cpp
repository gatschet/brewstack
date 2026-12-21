#include "ui/menu.h"

#include <M5Unified.h>

#include "app/app_state.h"
#include "config.h"

namespace menu {

// Draws the menu and highlights the active page.
void draw() {
    const char *labels[] = {"Pumpe", "Temp.", "Rast", "Koch", "Watch"};
    const int activeIndex = static_cast<int>(app_state::activePage());

    M5.Display.fillRect(
        MENU_X, 0, MENU_WIDTH, M5.Display.height(), COLOR_MENU);

    for (int index = 0; index < PAGE_COUNT; ++index) {
        const int32_t y = index * MENU_ITEM_HEIGHT + 7;
        const bool active = index == activeIndex;

        M5.Display.fillRoundRect(
            MENU_X + 5, y, MENU_WIDTH - 10, MENU_ITEM_HEIGHT - 14, 12,
            active ? COLOR_GOLD_DARK : COLOR_SURFACE);
        if (active) {
            M5.Display.drawRoundRect(
                MENU_X + 5, y, MENU_WIDTH - 10,
                MENU_ITEM_HEIGHT - 14, 12, COLOR_GOLD);
        }
        M5.Display.setTextDatum(MC_DATUM);
        M5.Display.setTextColor(active ? COLOR_TEXT : COLOR_MUTED);
        M5.Display.setTextSize(2);
        M5.Display.drawString(
            labels[index], MENU_X + MENU_WIDTH / 2,
            y + (MENU_ITEM_HEIGHT - 14) / 2);
    }
}

// Returns the menu index at the touch position, or -1 if no item was hit.
int hitTest(int32_t x, int32_t y) {
    if (x < MENU_X) {
        return -1;
    }

    const int index = y / MENU_ITEM_HEIGHT;
    if (index < 0 || index >= PAGE_COUNT) {
        return -1;
    }
    return index;
}

}  // namespace menu
