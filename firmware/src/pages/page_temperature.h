#pragma once

#include <stdint.h>

// Temperature page: actual and target temperature (placeholder values).
namespace page_temperature {

void draw();
void update();
bool handleTouch(int32_t x, int32_t y);

}  // namespace page_temperature
