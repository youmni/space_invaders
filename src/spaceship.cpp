#include "spaceship.h"

#include <M5Unified.h>
#include <stdint.h>
#include <stdlib.h>
#include "drawing.h"
#include "collision.h"

// Space ship config. 
#define MIN_TILT 0.15
#define SPEED 4
#define LIVES 10

uint16_t space_ship_color = M5.Lcd.color565(0, 240, 255);
// Representation of the spaceship in numbers.
uint8_t space_ship_bitmap[] = {129,66,36,60,60,24,24,24};
uint16_t spaceship_shot_color = M5.Lcd.color565(0, 0, 83);

/*
Moves the x and y based on the accelerometer values. The old position is cleaned.

The size is used to define the bounds. 

Reference: this function is based of exercise 4 of the wpo 8.
*/
void update_spaceship_position(float acc_x, float acc_y, SpaceShip *ship, uint16_t space_color) {

  int16_t ship_x = ship->x;
  int16_t ship_y = ship->y;
  uint8_t ship_size = ship->dimension;

  // Based on if there is a tilt bigger (or smaller than the negative one) to adjust coördinates.
  if(acc_x > MIN_TILT) {
    remove_draw(ship_x, ship_y, ship_size, space_color);
    ship->x -= SPEED;
  }
  else if(acc_x < -MIN_TILT) {
    remove_draw(ship_x, ship_y, ship_size, space_color);
    ship->x += SPEED;
  }

  if(acc_y > MIN_TILT) {
    remove_draw(ship_x, ship_y, ship_size, space_color);
    ship->y += SPEED;
  }
  else if(acc_y < -MIN_TILT) {
    remove_draw(ship_x, ship_y, ship_size, space_color);
    ship->y -= SPEED;
  }


  // Constraint to not go off the screen.
  if(ship->x >= M5.Lcd.width() - ship_size) {
    ship->x = M5.Lcd.width() - ship_size;
  }

  // Constraint to not go off the screen.
  if(ship->y >= M5.Lcd.height() - ship_size) {
    ship->y = M5.Lcd.height() - ship_size;
  }

  // Constraint to not go off the screen.
  if(ship->x < 0){
    ship->x = 0;
  }

  // Constraint to not go off the screen.
  if(ship->y < 0){
    ship->y = 0;
  }
}

// Created a spaceship dynamically and returns the pointer.
SpaceShip *create_spaceship(){
  SpaceShip *ship = (struct space_ship *) malloc(sizeof(struct space_ship));
  if(ship == NULL){
    return NULL;
  }

  ship->x = 0;
  ship->y = 0;
  ship->lives = LIVES;
  // should be 8 times your pxl size
  ship->dimension = 32;
  ship->pxl_size = 4;
  ship->score = 0;

  return ship;
}

// Creates spaceship shots and returns the pointer to the head of the list.
Shot *spawn_spaceship_shot(Shot *shots, SpaceShip *ship){
    if(M5.BtnA.wasPressed()){

      Shot *new_shot = create_shot();

      if(new_shot == NULL){
        return shots;
      }

      new_shot->x = ship->x + (ship->dimension / 2);
      new_shot->y = ship->y + ship->dimension;

      shots = add_shot(shots, new_shot);
    }

    return shots;
}