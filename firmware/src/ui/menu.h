#pragma once

#include <stdint.h>

// Navigation menu on the right side of the screen.
namespace menu {

void draw();
int hitTest(int32_t x, int32_t y);

}  // namespace menu
