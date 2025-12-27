#include "hp4067.h"
#include "config.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

static adc_oneshot_unit_handle_t adc1_handle;

void hp4067_init(void) {
  // GPIO Config for Control Pins
  gpio_config_t io_conf = {
      .pin_bit_mask = (1ULL << PIN_MUX_S0) | (1ULL << PIN_MUX_S1) |
                      (1ULL << PIN_MUX_S2) | (1ULL << PIN_MUX_S3) |
                      (1ULL << PIN_MUX_EN),
      .mode = GPIO_MODE_OUTPUT,
      .pull_up_en = GPIO_PULLUP_DISABLE,
      .pull_down_en = GPIO_PULLDOWN_DISABLE,
      .intr_type = GPIO_INTR_DISABLE,
  };
  gpio_config(&io_conf);

  // Enable MUX (Active Low)
  gpio_set_level(PIN_MUX_EN, 0);

  // ADC Config
  adc_oneshot_unit_init_cfg_t init_config1 = {
      .unit_id = ADC_UNIT_1,
      .clk_src = ADC_DIGI_CLK_SRC_DEFAULT,
  };
  adc_oneshot_new_unit(&init_config1, &adc1_handle);

  adc_oneshot_chan_cfg_t config = {
      .bitwidth = ADC_BITWIDTH_DEFAULT,
      .atten = ADC_ATTEN_DB_12, // 11dB or 12dB for full range (approx 3.3V)
  };
  // GPIO 1 is ADC1 Channel 0 on ESP32-S3
  adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_0, &config);
}

static float read_mux_channel(uint8_t channel, float ratio) {
  // Set S0-S3
  gpio_set_level(PIN_MUX_S0, (channel & 1));
  gpio_set_level(PIN_MUX_S1, (channel & 2) >> 1);
  gpio_set_level(PIN_MUX_S2, (channel & 4) >> 2);
  gpio_set_level(PIN_MUX_S3, (channel & 8) >> 3);

  // Stabilize
  // ets_delay_us(10); // Not strictly needed with ESP32 speed vs MUX, but good
  // practice

  int val = 0;
  adc_oneshot_read(adc1_handle, ADC_CHANNEL_0, &val);

  // Convert to voltage (Approx 3.3V ref / 4095)
  // For production, use esp_adc_cal APIs
  float voltage = (val * 3.3f) / 4095.0f;
  return voltage * ratio;
}

void hp4067_read_all(hp4067_data_t *data) {
  data->ext_load = read_mux_channel(MUX_CH_EXT_LOAD, RATIO_50_10);
  data->batt = read_mux_channel(MUX_CH_BATT, RATIO_50_50);
  data->solar = read_mux_channel(MUX_CH_SOLAR, RATIO_50_10);
  data->sc2_hi = read_mux_channel(MUX_CH_SC2_HI, RATIO_100_10);
  data->sc2_lo = read_mux_channel(MUX_CH_SC2_LO, RATIO_50_50);
  data->sc1_hi = read_mux_channel(MUX_CH_SC1_HI, RATIO_100_10);
  data->sc1_lo = read_mux_channel(MUX_CH_SC1_LO, RATIO_50_50);
  data->v3v3 = read_mux_channel(MUX_CH_3V3, RATIO_50_50);
  data->v5v = read_mux_channel(MUX_CH_5V, RATIO_50_50);
}
