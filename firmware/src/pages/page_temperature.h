#pragma once

#include <stdint.h>

// Temperature page: actual/target temperature and regulation on/off.
namespace page_temperature {

void draw();
void update();
bool handleTouch(int32_t x, int32_t y);
bool handleHold(int32_t x, int32_t y);

}  // namespace page_temperature
