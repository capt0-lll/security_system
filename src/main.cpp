#include "Arduino.h"
#include "interrupt_handlers.h"
#include "surveillance_handle.h"
#include "WiFi.h"
#include "secrets.h"
#include <TinyGsmClient.h>

#define MODEM_RX 16  
#define MODEM_TX 2   

#define SerialAT Serial1
TinyGsm modem(SerialAT);

surveillance_handle surveillance;

void setup()
{
  Serial.begin(115200);

  SerialAT.begin(9600, SERIAL_8N1, MODEM_RX, MODEM_TX);
  delay(300);

  Serial.println("Initializing modem...");
  if (!modem.restart()) {
    Serial.println("Modem restart failed!");
  } else {
    Serial.println("Modem restarted");
  }

  if (!modem.testAT()) {
    Serial.println("Failed to communicate with modem");
  } else {
    Serial.println("Modem connected!");
    Serial.println("Modem Info: " + modem.getModemInfo());
  }

  WiFi.begin(ssid, password);
  delay(1000);
  Serial.println("WiFi IP: " + WiFi.localIP().toString());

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
    modem.sendSMS(phone_number, "Motion detected!");
    motionDetected = false;
  }

  if (smokeDetected)
  {
    Serial.println("Smoke detected!");
    modem.sendSMS(phone_number, "Smoke detected!");
    smokeDetected = false;
  }
}