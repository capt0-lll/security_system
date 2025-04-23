#include <Arduino.h>

static const uint8_t MOTION_SENSOR_PIN = 14;
static const uint8_t SMOKE_SENSOR_PIN = 12;

static volatile bool motionDetected = false;
static volatile bool smokeDetected = false;

void IRAM_ATTR motionDetectedInterrupt();
void IRAM_ATTR smokeDetectedInterrupt();

void setup()
{
  Serial.begin(115200);

  pinMode(MOTION_SENSOR_PIN, INPUT);
  pinMode(SMOKE_SENSOR_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(MOTION_SENSOR_PIN), motionDetectedInterrupt, RISING);
  attachInterrupt(digitalPinToInterrupt(SMOKE_SENSOR_PIN), smokeDetectedInterrupt, FALLING);
}

void loop()
{
  if (motionDetected)
  {
    Serial.println("Motion detected!");
    motionDetected = false; // Reset the flag
  }
  if (smokeDetected)
  {
    Serial.println("Smoke detected!");
    smokeDetected = false; // Reset the flag
  }
}

void IRAM_ATTR motionDetectedInterrupt()
{
  motionDetected = true;
}

void IRAM_ATTR smokeDetectedInterrupt()
{
  smokeDetected = true;
}