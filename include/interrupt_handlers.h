#pragma once

#include <Arduino.h>

extern volatile bool motionDetected;
extern volatile bool smokeDetected;

void attach_interrupts();
