#include "config.h"
#include "control.h"
#include "display.h"
#include "network.h"
#include "sensors.h"
#include <Arduino.h>


Sensors sensors;
Control control;
Display display;
Network network;

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 1000; // 1 second

void setup() {
  Serial.begin(115200);
  Serial.println("Starting Stimatofali V1...");

  sensors.begin();
  control.begin();
  display.begin();
  network.begin(); // Starts WiFi
}

void loop() {
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();

    // 1. Read Sensors
    sensors.update();
    SystemData data = sensors.getData();

    // 2. Update Control Logic
    control.update(data);

    // 3. Update Network (Log to DB)
    // Check if we should log every second or less frequently?
    // 1s is fine for Line Protocol if bandwidth allows.
    network.update(data);

    // 4. Update Display
    display.update(data, network.isWifiConnected(), network.isDbConnected());

    // Debug prints
    Serial.printf("Batt: %.2f V, SC1: %.2f V, SC2: %.2f V\n",
                  data.battery_voltage_ina, data.sc1_voltage, data.sc2_voltage);
  }
}
