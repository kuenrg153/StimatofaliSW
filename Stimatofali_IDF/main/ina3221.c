#include "ina3221.h"
#include "config.h"
#include "driver/i2c.h"

#define I2C_MASTER_NUM I2C_NUM_0
#define INA3221_REG_BUS_V_1 0x02
#define INA3221_REG_SHUNT_V_1 0x01

// Helper to write
static esp_err_t write_reg(uint8_t addr, uint8_t reg, uint16_t val) {
  uint8_t data[3] = {reg, (val >> 8) & 0xFF, val & 0xFF};
  return i2c_master_write_to_device(I2C_MASTER_NUM, addr, data, 3,
                                    1000 / portTICK_PERIOD_MS);
}

// Helper to read 16-bit register
static esp_err_t read_reg(uint8_t addr, uint8_t reg, uint16_t *val) {
  uint8_t data[2];
  esp_err_t err = i2c_master_write_read_device(
      I2C_MASTER_NUM, addr, &reg, 1, data, 2, 1000 / portTICK_PERIOD_MS);
  if (err == ESP_OK) {
    *val = (data[0] << 8) | data[1];
  }
  return err;
}

void i2c_master_init(void) {
  i2c_config_t conf = {
      .mode = I2C_MODE_MASTER,
      .sda_io_num = PIN_I2C_SDA,
      .scl_io_num = PIN_I2C_SCL,
      .sda_pullup_en = GPIO_PULLUP_ENABLE,
      .scl_pullup_en = GPIO_PULLUP_ENABLE,
      .master.clk_speed = I2C_MASTER_FREQ_HZ,
  };
  i2c_param_config(I2C_MASTER_NUM, &conf);
  i2c_driver_install(I2C_MASTER_NUM, conf.mode, 0, 0, 0);
}

esp_err_t ina3221_init(uint8_t addr) {
  // Reset or specific config if needed
  // Default config 0x7127 (Avg 1, Vbus conversion time 1ms, Vshunt conversion
  // time 1ms, Continuous) We can stick to defaults
  return ESP_OK;
}

static float get_bus_voltage(uint8_t addr, uint8_t channel) {
  uint16_t reg_val;
  uint8_t reg = 0x02 + (channel - 1) * 2;
  read_reg(addr, reg, &reg_val);
  // 13 bits (shift right by 3), 8mV per LSB
  int16_t val = (int16_t)reg_val;
  return (val >> 3) * 0.008f;
}

static float get_shunt_current(uint8_t addr, uint8_t channel) {
  uint16_t reg_val;
  uint8_t reg = 0x01 + (channel - 1) * 2;
  read_reg(addr, reg, &reg_val);
  // 13 bits (shift right by 3), 40uV per LSB
  int16_t val = (int16_t)reg_val;
  // Assuming 0.1 Ohm shunt
  float v_shunt = (val >> 3) * 0.00004f;
  return v_shunt / 0.1f;
}

esp_err_t ina3221_read_all(uint8_t addr, ina_data_t *data) {
  data->ch1.voltage = get_bus_voltage(addr, 1);
  data->ch1.current = get_shunt_current(addr, 1);

  data->ch2.voltage = get_bus_voltage(addr, 2);
  data->ch2.current = get_shunt_current(addr, 2);

  data->ch3.voltage = get_bus_voltage(addr, 3);
  data->ch3.current = get_shunt_current(addr, 3);

  return ESP_OK;
}
