#pragma once

#include <stdint.h>

// Circulation pump output: switches the GPIO and tracks the runtime.
namespace pump {

void init();
void toggle();
bool isRunning();
uint32_t runtimeMs();

}  // namespace pump
