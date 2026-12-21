#pragma once

#include <stdint.h>

// Rest page: set the rest duration and start/stop the rest timer.
namespace page_rest {

void draw();
void update();
bool handleTouch(int32_t x, int32_t y);
bool handleHold(int32_t x, int32_t y);

}  // namespace page_rest
