#include "input/temperature.h"

#include <DallasTemperature.h>
#include <M5Unified.h>
#include <OneWire.h>
#include <math.h>

#include "config.h"

namespace temperature {

namespace {

// The DS18B20 reports 85 degC after power-up before the first conversion.
constexpr float POWER_ON_VALUE_C = 85.0f;

OneWire oneWire(PIN_TEMP_SENSOR);
DallasTemperature sensors(&oneWire);

float lastValueC = 0.0f;
bool hasValue = false;
uint32_t requestedAt = 0;
uint32_t lastValidAt = 0;

}  // namespace

// Starts the bus and requests the first conversion (non-blocking mode).
void init() {
    sensors.begin();
    sensors.setWaitForConversion(false);
    sensors.setResolution(12);
    sensors.requestTemperatures();
    requestedAt = millis();
}

// Reads the finished conversion and requests the next one.
// Invalid readings (disconnected, power-on value, NaN) are discarded.
void update() {
    const uint32_t now = millis();
    if (now - requestedAt < SENSOR_CONVERSION_MS) {
        return;
    }

    const float value = sensors.getTempCByIndex(0);
    if (isfinite(value) && value != DEVICE_DISCONNECTED_C &&
        value != POWER_ON_VALUE_C) {
        lastValueC = value;
        hasValue = true;
        lastValidAt = now;
    }

    sensors.requestTemperatures();
    requestedAt = now;
}

// Returns true if a valid measurement is not older than SENSOR_TIMEOUT_MS.
bool isValid() {
    return hasValue && millis() - lastValidAt <= SENSOR_TIMEOUT_MS;
}

// Returns the last valid temperature in degrees Celsius.
float celsius() {
    return lastValueC;
}

}  // namespace temperature
