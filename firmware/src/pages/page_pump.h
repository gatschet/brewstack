#pragma once

#include <stdint.h>

// Pump page: start/stop button, status and runtime display.
namespace page_pump {

void draw();
void drawRuntime();
void update();
bool handleTouch(int32_t x, int32_t y);

}  // namespace page_pump
