#include "config.h"
#include "control.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hp4067.h"
#include "ina3221.h"
#include "sh1106.h"
#include "wifi_influx.h"
#include <stdio.h>


// Globals
static hp4067_data_t mux_data;
static ina_data_t ina1_data; // 0x40
static ina_data_t ina2_data; // 0x41

void app_main(void) {
  printf("Stimatofali V1 Starting...\n");

  // 1. Initialize Modules
  wifi_init();
  i2c_master_init();
  hp4067_init();
  control_init();
  sh1106_init();

  // 2. Main Loop
  while (1) {
    // Read Sensors
    hp4067_read_all(&mux_data);
    ina3221_read_all(ADDR_INA_SOLAR_BATT, &ina1_data);
    ina3221_read_all(ADDR_INA_SHARED, &ina2_data);

    // Control Logic
    control_update(&mux_data,
                   &ina1_data); // Actually Control usually cares about Mux
                                // voltage and INA current, check impl.
    // control_update uses mux data for voltages.

    // Display Update
    // sh1106_clear(); // Optimize to not clear every frame if flickering
    // sh1106_draw_string... (Requires font implementation)

    // Log to Cloud
    influx_send(&mux_data, &ina1_data, &ina2_data);

    // Debug Log
    printf("Batt: %.2f V, Solar: %.2f V\n", mux_data.batt, mux_data.solar);

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
