#pragma once

#include <stdint.h>

// Monitoring page: read-only overview of pump, heater and temperature.
namespace page_monitoring {

void draw();
void update();
bool handleTouch(int32_t x, int32_t y);

}  // namespace page_monitoring
