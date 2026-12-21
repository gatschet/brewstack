#pragma once

// Two-point temperature control with hysteresis. Switches the heater only
// while the pump runs and the sensor delivers valid values; errors are
// latched until the regulation is switched off.
namespace regulator {

enum class Status {
    OFF,
    IDLE,
    HEATING,
    WAITING_FOR_PUMP,
    SENSOR_ERROR,
    OVERTEMPERATURE
};

void update();
void setEnabled(bool enabled);
bool isEnabled();
void adjustTarget(float deltaC);
float target();
Status status();

}  // namespace regulator
