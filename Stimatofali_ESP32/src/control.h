#ifndef CONTROL_H
#define CONTROL_H

#include "config.h"
#include "sensors.h"
#include <Arduino.h>


enum RelayState {
  RELAY_RESET_RECV, // Default
  RELAY_SET_SEND
};

class Control {
public:
  Control();
  void begin();
  void update(const SystemData &data);

private:
  RelayState stateSC1;
  RelayState stateSC2;

  void setRelay(int pinSet, int pinReset, bool enableSend);
  void pulsePin(int pin);
};

#endif
