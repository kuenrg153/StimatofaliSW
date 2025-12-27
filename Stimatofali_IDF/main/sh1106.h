#ifndef SH1106_H
#define SH1106_H

#include <stdint.h>

void sh1106_init(void);
void sh1106_clear(void);
void sh1106_draw_string(uint8_t x, uint8_t y, const char *str);
void sh1106_display(void); // If using buffer, or direct write

#endif
