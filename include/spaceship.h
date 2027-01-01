#ifndef SPACESHIP_H
#define SPACESHIP_H

#include <stdint.h>
#include "shot.h"

extern uint16_t space_ship_color;
extern uint16_t spaceship_shot_color;
extern uint8_t space_ship_bitmap[];

typedef struct space_ship { 
  int16_t x;
  int16_t y;
  uint8_t lives;
  uint8_t dimension;
  uint8_t pxl_size;
  uint16_t score;
} SpaceShip;

void update_spaceship_position(float acc_x, float acc_y, SpaceShip *ship, uint16_t space_color);
SpaceShip *create_spaceship();
Shot *spawn_spaceship_shot(Shot *shots, SpaceShip *ship);

#endif