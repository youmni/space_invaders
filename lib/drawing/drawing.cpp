#include "drawing.h"

#include <M5Unified.h>

/*
The draw function will draw based on a bytevector. The bytevector is an array of 8 bit integers. The there are 8 integeres inside.
It checks for the 1's and will fill those.

Pxl size is to dynamiclly make the drawing bigger.
*/
void draw(float x, float y, uint8_t bytevector[], uint8_t pxl_size, uint16_t color){
  float x_draw_position = x;
  float y_draw_position = y;

  for(int i = 0; i < 8; i++){
    uint16_t b = 0b10000000;
    for(int j = 8; j > 0; j--){
      uint8_t r = b & bytevector[i];
      b = b >> 1;
      if(r != 0){
        M5.Lcd.fillRect(x_draw_position, y_draw_position, pxl_size, pxl_size, color);
      }

      x_draw_position += pxl_size;
    }
    x_draw_position = x;
    y_draw_position += pxl_size;
  }
}

// Will remove a drawing.
void remove_draw(float x, float y, uint8_t dimension, uint16_t space_color){
  M5.Lcd.fillRect(x, y, dimension, dimension, space_color);
}