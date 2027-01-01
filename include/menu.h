#ifndef MENU_H
#define MENU_H

#include <stdint.h>
#include "game.h"
#include "spaceship.h"
#include "enemy.h"

enum menu {
    BACK,
    SAVE,
    LOAD,
    RESET
};

void open_menu(Game *game, uint8_t *menu_option);
void handle_menu_input(Game *game, uint8_t *menu_option, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color);

#endif