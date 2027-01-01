#ifndef DRAWING_H
#define DRAWING_H

#include <stdint.h>

void draw(float x, float y, uint8_t bytevector[], uint8_t pxl_size, uint16_t color);
void remove_draw(float x, float y, uint8_t dimension, uint16_t space_color);

#endif