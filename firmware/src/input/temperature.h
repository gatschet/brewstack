#pragma once

// Wort temperature sensor (DS18B20 on 1-Wire), read without blocking.
namespace temperature {

void init();
void update();
bool isValid();
float celsius();

}  // namespace temperature
