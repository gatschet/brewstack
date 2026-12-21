#include "control/regulator.h"

#include <M5Unified.h>

#include "config.h"
#include "input/temperature.h"
#include "output/heater.h"
#include "output/pump.h"

namespace regulator {

namespace {

bool enabled = false;
float targetC = TARGET_DEFAULT_C;
Status currentStatus = Status::OFF;
bool errorLatched = false;
uint32_t lastSwitchAt = 0;
bool hasSwitched = false;

// Switches the heater. Safety shutdowns pass force = true and ignore the
// minimum switching interval.
void applyHeater(bool on, bool force) {
    if (on == heater::isOn()) {
        return;
    }

    const uint32_t now = millis();
    if (!force && hasSwitched && now - lastSwitchAt < MIN_SWITCH_INTERVAL_MS) {
        return;
    }

    heater::set(on);
    lastSwitchAt = now;
    hasSwitched = true;
}

void latchError(Status error) {
    errorLatched = true;
    currentStatus = error;
    applyHeater(false, true);
}

}  // namespace

// Runs one control cycle; call it on every loop iteration.
void update() {
    if (!enabled) {
        currentStatus = Status::OFF;
        applyHeater(false, true);
        return;
    }

    if (errorLatched) {
        applyHeater(false, true);
        return;
    }

    if (!temperature::isValid()) {
        latchError(Status::SENSOR_ERROR);
        return;
    }

    const float actual = temperature::celsius();
    if (actual > targetC + OVERTEMP_C) {
        latchError(Status::OVERTEMPERATURE);
        return;
    }

    if (!pump::isRunning()) {
        currentStatus = Status::WAITING_FOR_PUMP;
        applyHeater(false, true);
        return;
    }

    if (heater::isOn()) {
        if (actual >= targetC - HYSTERESIS_OFF_C) {
            applyHeater(false, false);
        }
    } else if (actual < targetC - HYSTERESIS_ON_C) {
        applyHeater(true, false);
    }
    currentStatus = heater::isOn() ? Status::HEATING : Status::IDLE;
}

// Enables or disables the regulation. Disabling switches the heater off
// and acknowledges a latched error.
void setEnabled(bool enable) {
    enabled = enable;
    if (!enable) {
        errorLatched = false;
        currentStatus = Status::OFF;
        applyHeater(false, true);
    }
}

// Returns true if the regulation is switched on.
bool isEnabled() {
    return enabled;
}

// Changes the target temperature, limited to the allowed range.
void adjustTarget(float deltaC) {
    targetC += deltaC;
    if (targetC < TARGET_MIN_C) {
        targetC = TARGET_MIN_C;
    } else if (targetC > TARGET_MAX_C) {
        targetC = TARGET_MAX_C;
    }
}

// Returns the target temperature in degrees Celsius.
float target() {
    return targetC;
}

// Returns the current regulation state, including latched errors.
Status status() {
    return currentStatus;
}

}  // namespace regulator
