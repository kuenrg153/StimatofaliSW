#include "sensors.h"
#include <Wire.h>

Sensors::Sensors() : ina1(ADDR_INA_SOLAR_BATT), ina2(ADDR_INA_SHARED) {}

void Sensors::begin() {
  // Initialize I2C
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);

  // Initialize INA3221
  ina1.begin();
  ina1.reset();
  ina1.setShuntResistor(0, 0.1); // Assuming 0.1 Ohm shunt, typical
  ina1.setShuntResistor(1, 0.1);
  ina1.setShuntResistor(2, 0.1);

  ina2.begin();
  ina2.reset();
  ina2.setShuntResistor(0, 0.1);
  ina2.setShuntResistor(1, 0.1);
  ina2.setShuntResistor(2, 0.1);

  // Initialize MUX Pins
  pinMode(PIN_MUX_SIG, INPUT);
  pinMode(PIN_MUX_EN, OUTPUT);
  pinMode(PIN_MUX_S0, OUTPUT);
  pinMode(PIN_MUX_S1, OUTPUT);
  pinMode(PIN_MUX_S2, OUTPUT);
  pinMode(PIN_MUX_S3, OUTPUT);

  digitalWrite(PIN_MUX_EN, LOW); // Enable active LOW usually, check datasheet.
  // Datasheet for CD74HC4067: E (Enable) is Active LEFT (Low). So LOW is
  // enabled.
}

void Sensors::setMuxChannel(uint8_t channel) {
  digitalWrite(PIN_MUX_S0, (channel & 0x01) ? HIGH : LOW);
  digitalWrite(PIN_MUX_S1, (channel & 0x02) ? HIGH : LOW);
  digitalWrite(PIN_MUX_S2, (channel & 0x04) ? HIGH : LOW);
  digitalWrite(PIN_MUX_S3, (channel & 0x08) ? HIGH : LOW);
  delayMicroseconds(10); // Settling time
}

float Sensors::readMuxVoltage(uint8_t channel, float dividerRatio) {
  setMuxChannel(channel);
  // ADC on ESP32 is 12-bit (0-4095)
  // Default reference is approx 3.3V, but can vary.
  // Using simple calculation for now.
  int raw = analogRead(PIN_MUX_SIG);
  float pinVoltage = (raw / 4095.0f) * 3.3f;
  return pinVoltage * dividerRatio;
}

void Sensors::update() {
  // Read INA3221 Unit 1 (0x40)
  currentData.solar_voltage = ina1.getBusVoltage_V(1);
  currentData.solar_current =
      ina1.getCurrent_mA(1) / 1000.0f; // Check channel mapping from desc
  // Desc: VN1=PWR(Solar), VN2=BATT, VN3=LOAD
  // Lib channels are 1-based usually
  currentData.battery_voltage_ina = ina1.getBusVoltage_V(2);
  currentData.battery_current = ina1.getCurrent_mA(2) / 1000.0f;
  currentData.ext_load_voltage_ina = ina1.getBusVoltage_V(3);
  currentData.ext_load_current = ina1.getCurrent_mA(3) / 1000.0f;

  // Read INA3221 Unit 2 (0x41)
  // Desc: VN1=SC1, VN2=SC2, VN3=Internal Load
  currentData.sc1_voltage = ina2.getBusVoltage_V(1);
  currentData.sc1_current = ina2.getCurrent_mA(1) / 1000.0f;
  currentData.sc2_voltage = ina2.getBusVoltage_V(2);
  currentData.sc2_current = ina2.getCurrent_mA(2) / 1000.0f;
  currentData.int_load_voltage = ina2.getBusVoltage_V(3);
  currentData.int_load_current = ina2.getCurrent_mA(3) / 1000.0f;

  // Read MUX
  currentData.mux_ext_load = readMuxVoltage(MUX_CH_EXT_LOAD, RATIO_50_10);
  currentData.mux_batt = readMuxVoltage(MUX_CH_BATT, RATIO_50_50);
  currentData.mux_solar = readMuxVoltage(MUX_CH_SOLAR, RATIO_50_10);

  currentData.mux_sc2_lo = readMuxVoltage(MUX_CH_SC2_LO, RATIO_50_50);
  currentData.mux_sc2_hi = readMuxVoltage(MUX_CH_SC2_HI, RATIO_100_10);

  currentData.mux_sc1_lo = readMuxVoltage(MUX_CH_SC1_LO, RATIO_50_50);
  currentData.mux_sc1_hi = readMuxVoltage(MUX_CH_SC1_HI, RATIO_100_10);

  currentData.mux_3v3 = readMuxVoltage(MUX_CH_3V3, RATIO_50_50);
  currentData.mux_5v = readMuxVoltage(MUX_CH_5V, RATIO_50_50);
}

SystemData Sensors::getData() { return currentData; }
