#pragma once

#include <stdint.h>

// Boil page: set the boil duration and start/stop the boil.
namespace page_boil {

void draw();
void update();
bool handleTouch(int32_t x, int32_t y);
bool handleHold(int32_t x, int32_t y);

}  // namespace page_boil
