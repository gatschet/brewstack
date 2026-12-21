#include "output/heater.h"

#include <M5Unified.h>

#include "config.h"

namespace heater {

namespace {
bool on = false;
}

// Configures the heater pin as output and makes sure the heater is off.
void init() {
    pinMode(PIN_HEATER, OUTPUT);
    digitalWrite(PIN_HEATER, LOW);
    on = false;
}

// Switches the heater on or off (logs only on state changes).
void set(bool enable) {
    if (enable == on) {
        return;
    }

    on = enable;
    digitalWrite(PIN_HEATER, on ? HIGH : LOW);
    Serial.printf("Heizung: %s\n", on ? "EIN" : "AUS");
}

// Returns true while the heater is switched on.
bool isOn() {
    return on;
}

}  // namespace heater
