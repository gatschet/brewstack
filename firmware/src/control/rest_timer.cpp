#include "control/rest_timer.h"

#include <M5Unified.h>

#include "config.h"
#include "control/regulator.h"
#include "input/temperature.h"
#include "output/sound.h"

namespace rest_timer {

namespace {

State currentState = State::IDLE;
int durationMin = REST_DURATION_DEFAULT_MIN;
uint32_t startedAt = 0;

uint32_t durationMs() {
    return static_cast<uint32_t>(durationMin) * 60000UL;
}

}  // namespace

// Advances the state machine; call it on every loop iteration.
void update() {
    if (currentState == State::WAITING_FOR_TEMPERATURE &&
        temperature::isValid() &&
        temperature::celsius() >=
            regulator::target() - REST_START_TOLERANCE_C) {
        currentState = State::RUNNING;
        startedAt = millis();
        Serial.println("Rast: gestartet");
    }

    if (currentState == State::RUNNING &&
        millis() - startedAt >= durationMs()) {
        currentState = State::DONE;
        sound::playButton();
        Serial.println("Rast: fertig");
    }
}

// Arms the timer; it starts counting once the temperature is reached.
void start() {
    currentState = State::WAITING_FOR_TEMPERATURE;
}

// Stops the timer and returns to idle (also acknowledges DONE).
void stop() {
    currentState = State::IDLE;
}

// Changes the rest duration; only allowed while idle.
void adjustDuration(int deltaMinutes) {
    if (currentState != State::IDLE) {
        return;
    }

    durationMin += deltaMinutes;
    if (durationMin < REST_DURATION_MIN_MIN) {
        durationMin = REST_DURATION_MIN_MIN;
    } else if (durationMin > REST_DURATION_MAX_MIN) {
        durationMin = REST_DURATION_MAX_MIN;
    }
}

// Returns the configured rest duration in minutes.
int durationMinutes() {
    return durationMin;
}

// Returns the remaining rest time in seconds (rounded up).
uint32_t remainingSeconds() {
    switch (currentState) {
        case State::RUNNING: {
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

// Returns the current timer state.
State state() {
    return currentState;
}

}  // namespace rest_timer
