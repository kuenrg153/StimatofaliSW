#ifndef HP4067_H
#define HP4067_H

typedef struct {
  float ext_load;
  float batt;
  float solar;
  float sc2_hi;
  float sc2_lo;
  float sc1_hi;
  float sc1_lo;
  float v3v3;
  float v5v;
} hp4067_data_t;

void hp4067_init(void);
void hp4067_read_all(hp4067_data_t *data);

#endif
