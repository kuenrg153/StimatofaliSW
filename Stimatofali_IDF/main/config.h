#ifndef CONFIG_H
#define CONFIG_H

// =======================
// WIFI & INFLUXDB KEEPER
// =======================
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
#define PIN_I2C_SDA 8
#define PIN_I2C_SCL 9
#define I2C_MASTER_FREQ_HZ 100000

// HP4067 Multiplexer
#define PIN_MUX_SIG                                                            \
  1 // ADC1 Channel 0 (GPIO 1?) -> Check ADC channel for GPIO 1 on S3.
// ESP32-S3: GPIO 1 is ADC1_CH0. Correct.
#define PIN_MUX_EN 0
#define PIN_MUX_S0 15
#define PIN_MUX_S1 48
#define PIN_MUX_S2 47
#define PIN_MUX_S3 21

// Latching Relays
#define PIN_SC1_SET 41
#define PIN_SC1_RESET 42
#define PIN_SC2_SET 39
#define PIN_SC2_RESET 40

// =======================
// ADDRESSES
// =======================
#define ADDR_INA_SOLAR_BATT 0x40 // Unit 1
#define ADDR_INA_SHARED 0x41     // Unit 2

// =======================
// RESISTOR DIVIDERS
// =======================
#define RATIO_50_50 2.0f
#define RATIO_100_10 11.0f
#define RATIO_50_10 6.0f

// =======================
// LOGIC THRESHOLDS
// =======================
#define THRESH_SC_HI_MIN 12.0f
#define THRESH_BATT_MIN 4.0f
#define THRESH_BATT_OK 4.1f

// =======================
// MULTIPLEXER CHANNELS
// =======================
#define MUX_CH_EXT_LOAD 0
#define MUX_CH_BATT 1
#define MUX_CH_SOLAR 2
#define MUX_CH_SC2_HI 3
#define MUX_CH_SC2_LO 4
#define MUX_CH_SC1_HI 5
#define MUX_CH_SC1_LO 6
#define MUX_CH_3V3 14
#define MUX_CH_5V 15

#endif
