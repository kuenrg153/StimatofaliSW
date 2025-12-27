/*
 * 1.3" OLED Display with SH1106 controller Test
 * Prints 'Hello World to the display and then draws a box around it.
 * 
 * Connect display to 3.3 or 5V and ground.
 * Connect SDA to A4 (or SDA) and SCL to A5 (or SCL)
 */
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// This line defines the controller, resolution and interface type to use from the library
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
//===============================================================================
//  Initialization
//===============================================================================
void setup(void) {
  u8g2.begin();
}
//===============================================================================
//  Main
//===============================================================================
void loop(void) {
  u8g2.firstPage();
  do {
    u8g2.setFont(u8g2_font_ncenB14_tr);  // Set the font
    u8g2.drawStr(3,35,"Hello World!");   // Write 'Hello World!'
    u8g2.drawRFrame(0,0,127,63,7);       // Draw a rectangle around it
  } while ( u8g2.nextPage() );
}
