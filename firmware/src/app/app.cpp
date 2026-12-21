#include "app/app.h"

#include <M5Unified.h>

#include "app/app_state.h"
#include "control/boil_timer.h"
#include "control/regulator.h"
#include "control/rest_timer.h"
#include "input/temperature.h"
#include "output/sound.h"
#include "pages/page_boil.h"
#include "pages/page_monitoring.h"
#include "pages/page_pump.h"
#include "pages/page_rest.h"
#include "pages/page_temperature.h"
#include "ui/menu.h"
#include "ui/screen.h"

namespace app {

namespace {

constexpr uint32_t HOLD_REPEAT_DELAY_MS = 400;
constexpr uint32_t HOLD_REPEAT_INTERVAL_MS = 120;

bool pressTracked = false;
uint32_t pressStartedAt = 0;
uint32_t lastRepeatAt = 0;

void updateActivePage() {
    switch (app_state::activePage()) {
        case Page::PUMP:
            page_pump::update();
            break;
        case Page::TEMPERATURE:
            page_temperature::update();
            break;
        case Page::REST_TIMER:
            page_rest::update();
            break;
        case Page::BOIL:
            page_boil::update();
            break;
        case Page::MONITORING:
            page_monitoring::update();
            break;
    }
}

bool handlePageTouch(int32_t x, int32_t y) {
    switch (app_state::activePage()) {
        case Page::PUMP:
            return page_pump::handleTouch(x, y);
        case Page::TEMPERATURE:
            return page_temperature::handleTouch(x, y);
        case Page::REST_TIMER:
            return page_rest::handleTouch(x, y);
        case Page::BOIL:
            return page_boil::handleTouch(x, y);
        case Page::MONITORING:
            return page_monitoring::handleTouch(x, y);
    }
    return false;
}

// Repeats the step buttons of the active page while a touch is held.
void handlePageHold(int32_t x, int32_t y) {
    switch (app_state::activePage()) {
        case Page::TEMPERATURE:
            page_temperature::handleHold(x, y);
            break;
        case Page::REST_TIMER:
            page_rest::handleHold(x, y);
            break;
        case Page::BOIL:
            page_boil::handleHold(x, y);
            break;
        default:
            break;
    }
}

void handleMenuTouch(int32_t x, int32_t y) {
    const int index = menu::hitTest(x, y);
    if (index < 0 ||
        app_state::activePage() == static_cast<Page>(index)) {
        return;
    }

    app_state::setPage(static_cast<Page>(index));
    sound::playButton();
    menu::draw();
    screen::drawContent();
    Serial.printf("Seite: %d\n", index + 1);
}

}  // namespace

// Runs one loop iteration: updates the active page and processes touch input.
void update() {
    M5.update();
    temperature::update();
    if (!boil_timer::isActive()) {
        regulator::update();
    }
    boil_timer::update();
    rest_timer::update();
    updateActivePage();

    if (M5.Touch.getCount() == 0) {
        pressTracked = false;
        return;
    }

    const auto touch = M5.Touch.getDetail();
    if (touch.wasPressed()) {
        pressStartedAt = millis();
        lastRepeatAt = pressStartedAt;
        pressTracked = true;
    } else {
        const uint32_t now = millis();
        if (pressTracked && touch.isPressed() &&
            now - pressStartedAt >= HOLD_REPEAT_DELAY_MS &&
            now - lastRepeatAt >= HOLD_REPEAT_INTERVAL_MS) {
            lastRepeatAt = now;
            handlePageHold(touch.x, touch.y);
        }
        return;
    }

    if (handlePageTouch(touch.x, touch.y)) {
        return;
    }
    handleMenuTouch(touch.x, touch.y);
}

}  // namespace app
