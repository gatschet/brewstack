#pragma once

// Heater output (SSR): switches the GPIO only, control logic lives in
// the regulator.
namespace heater {

void init();
void set(bool on);
bool isOn();

}  // namespace heater
