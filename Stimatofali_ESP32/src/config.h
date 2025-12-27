#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// =======================
// WIFI & INFLUXDB KEEPER
// =======================
// Ideally these should be secrets, but for this project we'll put placeholders
#define WIFI_SSID "YOUR_SSID"
#define WIFI_PASSWORD "YOUR_PASSWORD"

#define INFLUXDB_URL "http://YOUR_INFLUX_SERVER:8086"
#define INFLUXDB_TOKEN "YOUR_TOKEN"
#define INFLUXDB_ORG "YOUR_ORG"
#define INFLUXDB_BUCKET "YOUR_BUCKET"

// =======================
// PIN DEFINITIONS
// =======================
// I2C
#define PIN_I2C_SDA      8
#define PIN_I2C_SCL      9

// HP4067 Multiplexer
#define PIN_MUX_SIG      1
#define PIN_MUX_EN       0
#define PIN_MUX_S0       15
#define PIN_MUX_S1       48
#define PIN_MUX_S2       47
#define PIN_MUX_S3       21

// Additional MUX pin mentioned "S16: ESP32-S3 Pin 1" 
// (Wait, Pin 1 IS the MUX_SIG analog input. S16 is not a standard pin name for 4067, 
// likely means the Signal output connectes to ESP Pin 1.
// The description said "1: Output from HP4067 Analog multiplexer". Correct.)

// Latching Relays
#define PIN_SC1_SET      41
#define PIN_SC1_RESET    42
#define PIN_SC2_SET      39
#define PIN_SC2_RESET    40

// =======================
// ADDRESSES
// =======================
#define ADDR_INA_SOLAR_BATT 0x40 // Unit 1
#define ADDR_INA_SHARED     0x41 // Unit 2

// =======================
// RESISTOR DIVIDERS (R_top / R_bottom)
// =======================
// Logic: V_measured = V_pin * (R_top + R_bottom) / R_bottom
// We store the multiplier: (R_top + R_bottom) / R_bottom
#define RATIO_50_50      2.0f   // (50+50)/50 = 2
#define RATIO_100_10     11.0f  // (100+10)/10 = 11
#define RATIO_50_10      6.0f   // (50+10)/10 = 6

// =======================
// LOGIC THRESHOLDS
// =======================
#define THRESH_SC_HI_MIN 12.0f // Volts
#define THRESH_BATT_MIN  4.0f  // Volts
#define THRESH_BATT_OK   4.1f  // Volts

// =======================
// MULTIPLEXER CHANNELS
// =======================
#define MUX_CH_EXT_LOAD 0   // C0: External Load
#define MUX_CH_BATT     1   // C1: Battery
#define MUX_CH_SOLAR    2   // C2: Solar Panel
#define MUX_CH_SC2_HI   3   // C3: SC2 High
#define MUX_CH_SC2_LO   4   // C4: SC2 Low
#define MUX_CH_SC1_HI   5   // C5: SC1 High
#define MUX_CH_SC1_LO   6   // C6: SC1 Low
#define MUX_CH_3V3      14  // C14: 3.3V
#define MUX_CH_5V       15  // C15: 5V

#endif
