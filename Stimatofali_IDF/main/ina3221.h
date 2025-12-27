#ifndef INA3221_H
#define INA3221_H

#include <esp_err.h>
#include <stdint.h>


typedef struct {
  float voltage;
  float current;
} ina_channel_data_t;

typedef struct {
  ina_channel_data_t ch1;
  ina_channel_data_t ch2;
  ina_channel_data_t ch3;
} ina_data_t;

void i2c_master_init(void);

esp_err_t ina3221_init(uint8_t addr);
esp_err_t ina3221_read_all(uint8_t addr, ina_data_t *data);

#endif
