#ifndef WIFI_INFLUX_H
#define WIFI_INFLUX_H

#include "hp4067.h"
#include "ina3221.h"
#include <stdbool.h>


void wifi_init(void);
void influx_send(hp4067_data_t *mux, ina_data_t *ina1, ina_data_t *ina2);
bool wifi_is_connected(void);

#endif
