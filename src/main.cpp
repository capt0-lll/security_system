#include "Arduino.h"
#include "interrupt_handlers.h"
#include "surveillance_handle.h"
#include "WiFi.h"


surveillance_handle surveillance;

void setup()
{
  Serial.begin(115200);
  WiFi.begin("TP-LINK_A6CE", "66751175");
  delay(1000);
  Serial.println(WiFi.localIP());
  surveillance.begin();
  attach_interrupts();
}

void loop()
{
  
  surveillance.handle_client();
  surveillance.send_frame();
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
