#ifndef NETWORK_H
#define NETWORK_H

#include "config.h"
#include "sensors.h"
#include <Arduino.h>
#include <InfluxDbClient.h>
#include <WiFi.h>


class Network {
public:
  Network();
  void begin();
  void update(const SystemData &data);
  bool isWifiConnected();
  bool isDbConnected();

private:
  InfluxDBClient client;
  bool dbSuccess;
};

#endif
