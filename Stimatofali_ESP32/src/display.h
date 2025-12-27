#ifndef DISPLAY_H
#define DISPLAY_H

#include "sensors.h"
#include <U8g2lib.h>


class Display {
public:
  Display();
  void begin();
  void update(const SystemData &data, bool wifiConnected, bool dbConnected);

private:
  U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2; // Using HW I2C
};

#endif
