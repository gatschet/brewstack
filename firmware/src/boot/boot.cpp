#include "boot/boot.h"

#include <M5Unified.h>

#include "boot/splash.h"
#include "input/temperature.h"
#include "output/heater.h"
#include "output/pump.h"
#include "output/sound.h"
#include "ui/screen.h"

namespace boot {

// Initializes hardware (pump pin, display, serial, speaker), plays the
// splash animation and draws the first screen.
void run() {
    // Outputs first so that pump and heater are safely off from the start.
    pump::init();
    heater::init();

    auto config = M5.config();
    M5.begin(config);

    Serial.begin(115200);
    temperature::init();
    M5.Speaker.setVolume(96);
    sound::prepare();
    splash::show();
    screen::drawScreen();
}

}  // namespace boot
