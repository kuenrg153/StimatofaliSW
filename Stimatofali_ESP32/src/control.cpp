#include "control.h"

Control::Control() {
  stateSC1 = RELAY_RESET_RECV;
  stateSC2 = RELAY_RESET_RECV;
}

void Control::begin() {
  pinMode(PIN_SC1_SET, OUTPUT);
  pinMode(PIN_SC1_RESET, OUTPUT);
  pinMode(PIN_SC2_SET, OUTPUT);
  pinMode(PIN_SC2_RESET, OUTPUT);

  digitalWrite(PIN_SC1_SET, LOW);
  digitalWrite(PIN_SC1_RESET, LOW);
  digitalWrite(PIN_SC2_SET, LOW);
  digitalWrite(PIN_SC2_RESET, LOW);

  // Ensure default state (Receive) on boot?
  // Maybe safest to reset them once on boot.
  setRelay(PIN_SC1_SET, PIN_SC1_RESET, false);
  setRelay(PIN_SC2_SET, PIN_SC2_RESET, false);
}

void Control::pulsePin(int pin) {
  digitalWrite(pin, HIGH);
  delay(50); // 50ms pulse
  digitalWrite(pin, LOW);
}

void Control::setRelay(int pinSet, int pinReset, bool enableSend) {
  if (enableSend) {
    pulsePin(pinSet);
  } else {
    pulsePin(pinReset);
  }
}

void Control::update(const SystemData &data) {
  // Battery Voltage
  // Use INA reading if available and reasonable, else fallback or just use one.
  // INA at 0x40 measures battery on channel 2.
  // However, channel 2 measures BUS voltage. If it's connected to battery, it's
  // V_batt.
  float vBatt = data.battery_voltage_ina;

  // --- SC1 Logic ---
  // Condition to Enable Sending: High Voltage < 12V AND Battery > 4.1V
  if (data.mux_sc1_hi < THRESH_SC_HI_MIN && vBatt > THRESH_BATT_OK) {
    if (stateSC1 != RELAY_SET_SEND) {
      setRelay(PIN_SC1_SET, PIN_SC1_RESET, true); // SEND
      stateSC1 = RELAY_SET_SEND;
      // Add slight delay or hysteresis if needed, but state tracking handles it
    }
  }
  // Condition to Disable Sending (Receive): Battery < 4.0V
  else if (vBatt < THRESH_BATT_MIN) {
    if (stateSC1 != RELAY_RESET_RECV) {
      setRelay(PIN_SC1_SET, PIN_SC1_RESET, false); // RECV
      stateSC1 = RELAY_RESET_RECV;
    }
  }

  // --- SC2 Logic ---
  if (data.mux_sc2_hi < THRESH_SC_HI_MIN && vBatt > THRESH_BATT_OK) {
    if (stateSC2 != RELAY_SET_SEND) {
      setRelay(PIN_SC2_SET, PIN_SC2_RESET, true);
      stateSC2 = RELAY_SET_SEND;
    }
  } else if (vBatt < THRESH_BATT_MIN) {
    if (stateSC2 != RELAY_RESET_RECV) {
      setRelay(PIN_SC2_SET, PIN_SC2_RESET, false);
      stateSC2 = RELAY_RESET_RECV;
    }
  }
}
