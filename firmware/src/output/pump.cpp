#include "output/pump.h"

#include <M5Unified.h>

#include "config.h"

namespace pump {

namespace {
bool running = false;
uint32_t startedAt = 0;
uint32_t runTimeMs = 0;
}  // namespace

// Configures the pump pin as output and makes sure the pump is off.
void init() {
    pinMode(PIN_PUMP, OUTPUT);
    digitalWrite(PIN_PUMP, LOW);
}

// Switches the pump on or off and updates the accumulated runtime.
void toggle() {
    const uint32_t now = millis();
    if (running) {
        runTimeMs += now - startedAt;
    } else {
        startedAt = now;
    }

    running = !running;
    digitalWrite(PIN_PUMP, running ? HIGH : LOW);

    Serial.printf("Pumpe: %s\n", running ? "EIN" : "AUS");
}

// Returns true while the pump is running.
bool isRunning() {
    return running;
}

// Returns the total runtime in milliseconds, including the current run.
uint32_t runtimeMs() {
    return runTimeMs + (running ? millis() - startedAt : 0);
}

}  // namespace pump
