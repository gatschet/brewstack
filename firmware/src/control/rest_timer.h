#pragma once

#include <stdint.h>

// Rest timer: counts down the rest time once the target temperature is
// reached. It does not influence the heater.
namespace rest_timer {

enum class State {
    IDLE,
    WAITING_FOR_TEMPERATURE,
    RUNNING,
    DONE
};

void update();
void start();
void stop();
void adjustDuration(int deltaMinutes);
int durationMinutes();
uint32_t remainingSeconds();
State state();

}  // namespace rest_timer
