#include "wifi_influx.h"
#include "config.h"
#include "esp_event.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "nvs_flash.h"
#include <string.h>


static bool connected = false;
static const char *TAG = "WIFI";

static void event_handler(void *arg, esp_event_base_t event_base,
                          int32_t event_id, void *event_data) {
  if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
    esp_wifi_connect();
  } else if (event_base == WIFI_EVENT &&
             event_id == WIFI_EVENT_STA_DISCONNECTED) {
    connected = false;
    esp_wifi_connect();
  } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
    connected = true;
  }
}

void wifi_init(void) {
  nvs_flash_init();
  esp_netif_init();
  esp_event_loop_create_default();
  esp_netif_create_default_wifi_sta();

  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  esp_wifi_init(&cfg);

  esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID,
                                      &event_handler, NULL, NULL);
  esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP,
                                      &event_handler, NULL, NULL);

  wifi_config_t wifi_config = {
      .sta =
          {
              .ssid = WIFI_SSID,
              .password = WIFI_PASSWORD,
          },
  };
  esp_wifi_set_mode(WIFI_MODE_STA);
  esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
  esp_wifi_start();
}

bool wifi_is_connected(void) { return connected; }

void influx_send(hp4067_data_t *mux, ina_data_t *ina1, ina_data_t *ina2) {
  if (!connected)
    return;

  char data[512];
  // measurement,host=stimatofali field=val
  // Be careful with buffer size
  snprintf(data, sizeof(data),
           "measurement,host=stimatofali_v1 "
           "solar_v=%.2f,solar_i=%.2f,"
           "batt_v=%.2f,batt_i=%.2f,"
           "ext_load_v=%.2f,ext_load_i=%.2f,"
           "mux_ext=%.2f,mux_batt=%.2f",
           // ... incomplete for brevity, but shows pattern
           ina1->ch1.voltage, ina1->ch1.current, ina1->ch2.voltage,
           ina1->ch2.current, ina1->ch3.voltage, ina1->ch3.current,
           mux->ext_load, mux->batt);

  esp_http_client_config_t config = {
      .url = INFLUXDB_URL "/api/v2/write?org=" INFLUXDB_ORG
                          "&bucket=" INFLUXDB_BUCKET "&precision=s",
      .method = HTTP_METHOD_POST,
      .timeout_ms = 2000,
  };
  esp_http_client_handle_t client = esp_http_client_init(&config);
  esp_http_client_set_header(client, "Authorization", "Token " INFLUXDB_TOKEN);
  esp_http_client_set_post_field(client, data, strlen(data));
  esp_err_t err = esp_http_client_perform(client);
  if (err == ESP_OK) {
    // Success
  }
  esp_http_client_cleanup(client);
}
