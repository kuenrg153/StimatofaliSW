#include "network.h"

Network::Network()
    : client(INFLUXDB_URL, INFLUXDB_ORG, INFLUXDB_BUCKET, INFLUXDB_TOKEN,
             InfluxDbCloud2CACert) { // Use CA Cert if secure, or
                                     // InfluxDbCloud2CACert for cloud. For
                                     // local http, insecure is fine.
  // However, constructor depends on library version and secure/insecure.
  // If URL is http, it might ignore cert.
  // Let's assume standard auth.
  dbSuccess = false;
}
// Note: InfluxDbCloud2CACert is for cloud. If user has local, it might not be
// needed. Re-instantiating in begin() or using setConnectionParams allows
// flexibility. Simpler: use the parameterized constructor in list.

void Network::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // We don't block here, loop will handle connection check

  // Sensor Tags
  sensor_t sensor;
  sensor.addTag("host", "stimatofali_v1");
}

bool Network::isWifiConnected() { return WiFi.status() == WL_CONNECTED; }

bool Network::isDbConnected() { return dbSuccess; }

void Network::update(const SystemData &data) {
  if (!isWifiConnected())
    return;

  // Check DB connection if not validated?
  // client.validateConnection() is blocking and heavy.
  // Better to just try write.

  Point point("measurement");
  point.addTag("host", "stimatofali_v1");

  // INA Unit 1 (0x40)
  point.addField("solar_v", data.solar_voltage);
  point.addField("solar_i", data.solar_current);
  point.addField("batt_v_ina", data.battery_voltage_ina);
  point.addField("batt_i", data.battery_current);
  point.addField("ext_load_v_ina", data.ext_load_voltage_ina);
  point.addField("ext_load_i", data.ext_load_current);

  // INA Unit 2 (0x41)
  point.addField("sc1_v", data.sc1_voltage);
  point.addField("sc1_i", data.sc1_current);
  point.addField("sc2_v", data.sc2_voltage);
  point.addField("sc2_i", data.sc2_current);
  point.addField("int_load_v", data.int_load_voltage);
  point.addField("int_load_i", data.int_load_current);

  // MUX Voltages
  point.addField("mux_ext_load", data.mux_ext_load);
  point.addField("mux_batt", data.mux_batt);
  point.addField("mux_solar", data.mux_solar);
  point.addField("mux_sc2_hi", data.mux_sc2_hi);
  point.addField("mux_sc2_lo", data.mux_sc2_lo);
  point.addField("mux_sc1_hi", data.mux_sc1_hi);
  point.addField("mux_sc1_lo", data.mux_sc1_lo);
  point.addField("mux_3v3", data.mux_3v3);
  point.addField("mux_5v", data.mux_5v);

  // System
  point.addField("rssi", WiFi.RSSI());
  point.addField("runtime", millis() / 1000);

  if (client.writePoint(point)) {
    dbSuccess = true;
  } else {
    dbSuccess = false;
    // Serial.println(client.getLastErrorMessage());
  }
}
