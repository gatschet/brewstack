#pragma once

#include <stdint.h>

// Boil: heats at full power (no regulation) until the boil temperature is
// reached, then counts down the boil time. While active, the regulator is
// bypassed and the heater is owned by this module.
namespace boil_timer {

enum class State {
    IDLE,
    HEATING_UP,
    BOILING,
    DONE,
    SENSOR_ERROR
};

void update();
void start();
void stop();
void adjustDuration(int deltaMinutes);
int durationMinutes();
uint32_t remainingSeconds();
State state();
bool isActive();

}  // namespace boil_timer
