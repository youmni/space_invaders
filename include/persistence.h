#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include <stdint.h>
#include "game.h"
#include "spaceship.h"
#include "enemy.h"

uint8_t save(Game *game, SpaceShip *ship, Enemy *enemies);
uint8_t load(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots);
void reset(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color);

#endif