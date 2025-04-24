#include <Arduino.h>
#include <interrupt_handlers.h>

void setup()
{
  Serial.begin(115200);
  attach_interrupts();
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
