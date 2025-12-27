#include "control.h"
#include "config.h"
#include "driver/gpio.h"
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

typedef enum { RELAY_RESET_RECV, RELAY_SET_SEND } relay_state_t;

static relay_state_t state_sc1;
static relay_state_t state_sc2;

void control_init(void) {
  gpio_config_t conf = {.pin_bit_mask =
                            (1ULL << PIN_SC1_SET) | (1ULL << PIN_SC1_RESET) |
                            (1ULL << PIN_SC2_SET) | (1ULL << PIN_SC2_RESET),
                        .mode = GPIO_MODE_OUTPUT,
                        .pull_up_en = 0,
                        .pull_down_en = 0,
                        .intr_type = 0};
  gpio_config(&conf);

  // Default Reset
  gpio_set_level(PIN_SC1_RESET, 1);
  gpio_set_level(PIN_SC2_RESET, 1);
  vTaskDelay(pdMS_TO_TICKS(50));
  gpio_set_level(PIN_SC1_RESET, 0);
  gpio_set_level(PIN_SC2_RESET, 0);

  state_sc1 = RELAY_RESET_RECV;
  state_sc2 = RELAY_RESET_RECV;
}

static void pulse(int pin) {
  gpio_set_level(pin, 1);
  vTaskDelay(pdMS_TO_TICKS(50));
  gpio_set_level(pin, 0);
}

void control_update(hp4067_data_t *mux, ina_data_t *ina) {
  // Logic:
  // Send if SC_HI < 12 and Bat > 4.1
  // Recv if Bat < 4.0

  // SC1
  if (mux->sc1_hi < THRESH_SC_HI_MIN && mux->batt > THRESH_BATT_OK) {
    if (state_sc1 != RELAY_SET_SEND) {
      pulse(PIN_SC1_SET);
      state_sc1 = RELAY_SET_SEND;
    }
  } else if (mux->batt < THRESH_BATT_MIN) {
    if (state_sc1 != RELAY_RESET_RECV) {
      pulse(PIN_SC1_RESET);
      state_sc1 = RELAY_RESET_RECV;
    }
  }

  // SC2
  if (mux->sc2_hi < THRESH_SC_HI_MIN && mux->batt > THRESH_BATT_OK) {
    if (state_sc2 != RELAY_SET_SEND) {
      pulse(PIN_SC2_SET);
      state_sc2 = RELAY_SET_SEND;
    }
  } else if (mux->batt < THRESH_BATT_MIN) {
    if (state_sc2 != RELAY_RESET_RECV) {
      pulse(PIN_SC2_RESET);
      state_sc2 = RELAY_RESET_RECV;
    }
  }
}
