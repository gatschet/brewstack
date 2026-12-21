#include <M5Unified.h>

#include "app/app.h"
#include "boot/boot.h"

// Entry point: the Arduino framework provides main(), creates a FreeRTOS
// task and calls setup() once, then loop() repeatedly.

// Runs once at startup.
void setup() {
    boot::run();
}

// Runs repeatedly after setup() has finished.
void loop() {
    app::update();
}
