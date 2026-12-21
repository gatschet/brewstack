#include "ui/screen.h"

#include <M5Unified.h>

#include "app/app_state.h"
#include "config.h"
#include "pages/page_boil.h"
#include "pages/page_monitoring.h"
#include "pages/page_pump.h"
#include "pages/page_rest.h"
#include "pages/page_temperature.h"
#include "ui/menu.h"

namespace screen {

// Redraws only the content area with the active page.
void drawContent() {
    M5.Display.fillRect(
        0, 0, CONTENT_WIDTH, M5.Display.height(), COLOR_BACKGROUND);
    M5.Display.setTextDatum(TL_DATUM);
    M5.Display.setTextColor(COLOR_TEXT, COLOR_BACKGROUND);
    M5.Display.setTextSize(3);

    switch (app_state::activePage()) {
        case Page::PUMP:
            page_pump::draw();
            break;
        case Page::TEMPERATURE:
            page_temperature::draw();
            break;
        case Page::REST_TIMER:
            page_rest::draw();
            break;
        case Page::BOIL:
            page_boil::draw();
            break;
        case Page::MONITORING:
            page_monitoring::draw();
            break;
    }
}

// Clears the display and draws the menu and the active page.
void drawScreen() {
    M5.Display.fillScreen(COLOR_BACKGROUND);
    menu::draw();
    drawContent();
}

}  // namespace screen
