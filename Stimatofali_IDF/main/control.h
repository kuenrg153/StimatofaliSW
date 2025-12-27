#ifndef CONTROL_H
#define CONTROL_H

#include "hp4067.h"
#include "ina3221.h"

void control_init(void);
void control_update(hp4067_data_t *mux_data, ina_data_t *ina_data);

#endif
