#include "control/boil_timer.h"

#include <M5Unified.h>

#include "config.h"
#include "control/regulator.h"
#include "input/temperature.h"
#include "output/heater.h"
#include "output/sound.h"

namespace boil_timer {

namespace {

State currentState = State::IDLE;
int durationMin = BOIL_DURATION_DEFAULT_MIN;
uint32_t startedAt = 0;

uint32_t durationMs() {
    return static_cast<uint32_t>(durationMin) * 60000UL;
}

}  // namespace

// Advances the state machine and drives the heater; call it on every loop.
void update() {
    switch (currentState) {
        case State::HEATING_UP:
            if (!temperature::isValid()) {
                currentState = State::SENSOR_ERROR;
                heater::set(false);
                Serial.println("Kochen: Fuehlerfehler");
                return;
            }
            heater::set(true);
            if (temperature::celsius() >= BOIL_START_TEMP_C) {
                currentState = State::BOILING;
                startedAt = millis();
                sound::playButton();
                Serial.println("Kochen: Kochbeginn");
            }
            break;
        case State::BOILING:
            heater::set(true);
            if (millis() - startedAt >= durationMs()) {
                currentState = State::DONE;
                heater::set(false);
                sound::playButton();
                Serial.println("Kochen: fertig");
            }
            break;
        default:
            break;
    }
}

// Starts heating at full power; the regulator is switched off.
void start() {
    regulator::setEnabled(false);
    currentState = State::HEATING_UP;
}

// Stops the boil, switches the heater off (also acknowledges DONE/error).
void stop() {
    currentState = State::IDLE;
    heater::set(false);
}

// Changes the boil duration; only allowed while idle.
void adjustDuration(int deltaMinutes) {
    if (currentState != State::IDLE) {
        return;
    }

    durationMin += deltaMinutes;
    if (durationMin < BOIL_DURATION_MIN_MIN) {
        durationMin = BOIL_DURATION_MIN_MIN;
    } else if (durationMin > BOIL_DURATION_MAX_MIN) {
        durationMin = BOIL_DURATION_MAX_MIN;
    }
}

// Returns the configured boil duration in minutes.
int durationMinutes() {
    return durationMin;
}

// Returns the remaining boil time in seconds (rounded up).
uint32_t remainingSeconds() {
    switch (currentState) {
        case State::BOILING: {
            const uint32_t elapsed = millis() - startedAt;
            const uint32_t total = durationMs();
            return elapsed >= total ? 0 : (total - elapsed + 999) / 1000;
        }
        case State::DONE:
            return 0;
        default:
            return durationMs() / 1000;
    }
}

// Returns the current boil state.
State state() {
    return currentState;
}

// Returns true while the boil owns the heater.
bool isActive() {
    return currentState == State::HEATING_UP ||
           currentState == State::BOILING;
}

}  // namespace boil_timer
