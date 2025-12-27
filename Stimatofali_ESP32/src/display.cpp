#include "display.h"

Display::Display() : u8g2(U8G2_R0, U8X8_PIN_NONE) {}

void Display::begin() {
  u8g2.begin();
  u8g2.setFlipMode(0); // Adjust if needed
}

void Display::update(const SystemData &data, bool wifiConnected,
                     bool dbConnected) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x10_tr);

  // --- Header : Status ---
  u8g2.setCursor(0, 10);
  u8g2.print("W:");
  u8g2.print(wifiConnected ? "OK" : "--");
  u8g2.print(" D:");
  u8g2.print(dbConnected ? "OK" : "--");

  // --- Row 1: SC1 ---
  // VN1 on INA41
  u8g2.setCursor(0, 22);
  u8g2.print("SC1:");
  u8g2.print(data.sc1_voltage, 1);
  u8g2.print("V ");
  u8g2.print(data.sc1_current, 2);
  u8g2.print("A");

  // --- Row 2: SC2 ---
  // VN2 on INA41
  u8g2.setCursor(0, 34);
  u8g2.print("SC2:");
  u8g2.print(data.sc2_voltage, 1);
  u8g2.print("V ");
  u8g2.print(data.sc2_current, 2);
  u8g2.print("A");

  // --- Row 3: Solar ---
  // VN1 on INA40
  u8g2.setCursor(0, 46);
  u8g2.print("Sol:");
  u8g2.print(data.solar_voltage, 1);
  u8g2.print("V ");
  u8g2.print(data.solar_current, 2);
  u8g2.print("A");

  // --- Row 4: Load ---
  // VN3 on INA40 (External)
  u8g2.setCursor(0, 58);
  u8g2.print("Lod:");
  u8g2.print(data.ext_load_voltage_ina, 1);
  u8g2.print("V ");
  u8g2.print(data.ext_load_current, 2);
  u8g2.print("A");

  u8g2.sendBuffer();
}
