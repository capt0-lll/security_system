#include "interrupt_handlers.h"
#include <Arduino.h>

static const uint8_t MOTION_SENSOR_PIN = 14;
static const uint8_t SMOKE_SENSOR_PIN = 12;

volatile bool motionDetected = false;
volatile bool smokeDetected = false;

static void IRAM_ATTR motionDetectedInterrupt();
static void IRAM_ATTR smokeDetectedInterrupt();

void attach_interrupts()
{
    pinMode(MOTION_SENSOR_PIN, INPUT);
    pinMode(SMOKE_SENSOR_PIN, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(MOTION_SENSOR_PIN), motionDetectedInterrupt, RISING);
    attachInterrupt(digitalPinToInterrupt(SMOKE_SENSOR_PIN), smokeDetectedInterrupt, FALLING);
}

static void IRAM_ATTR motionDetectedInterrupt()
{
    motionDetected = true;
}

static void IRAM_ATTR smokeDetectedInterrupt()
{
    smokeDetected = true;
}
