#ifndef SENSORS_H
#define SENSORS_H

#include "config.h"
#include <Arduino.h>
#include <BeastDevices_INA3221.h>


struct SystemData {
  // INA3221 Unit 1 (0x40)
  // VN1: Solar
  float solar_voltage;
  float solar_current;
  // VN2: Battery
  float battery_voltage_ina;
  float battery_current;
  // VN3: External Load
  float ext_load_voltage_ina;
  float ext_load_current;

  // INA3221 Unit 2 (0x41)
  // VN1: Shared 1
  float sc1_voltage;
  float sc1_current;
  // VN2: Shared 2
  float sc2_voltage;
  float sc2_current;
  // VN3: Internal Load (Not displayed usually, but monitored)
  float int_load_voltage;
  float int_load_current;

  // HP4067 Multiplexer Voltages
  float mux_ext_load;
  float mux_batt;
  float mux_solar;
  float mux_sc2_hi;
  float mux_sc2_lo;
  float mux_sc1_hi;
  float mux_sc1_lo;
  float mux_3v3;
  float mux_5v;
};

class Sensors {
public:
  Sensors();
  void begin();
  void update();
  SystemData getData();

private:
  BeastDevices_INA3221 ina1; // 0x40
  BeastDevices_INA3221 ina2; // 0x41
  SystemData currentData;

  void setMuxChannel(uint8_t channel);
  float readMuxVoltage(uint8_t channel, float dividerRatio);
};

#endif
