#ifndef ENEMY_H
#define ENEMY_H

#include <stdint.h>
#include "shot.h"
#include "game.h"
#include "spaceship.h"

#define ENEMY_SHOT_SIZE 5

extern uint8_t enemy_bitmap[];
extern uint8_t enemies_tabel[4][5];
extern uint16_t enemy_shot_color;

typedef struct enemy {
    int16_t x;
    int16_t y;
    uint8_t type;
    struct enemy *next;
    uint8_t shot_timer;
    uint8_t lives;
} Enemy;

Enemy *create_enemy(uint8_t idx);
Enemy *add_enemy(Enemy *enemies, Enemy *enemy);
Enemy *remove_enemy(Enemy *enemies, Enemy *enemy);
Enemy *free_all_enemies(Enemy* enemies);
Enemy *update_enemies(Game *game, SpaceShip *ship, Enemy *enemies, uint16_t space_color);
void draw_enemies(Enemy *enemies);
Enemy *spawn_enemy(Game *game, Enemy *enemies , SpaceShip ship);
Shot *spawn_enemy_shots(Shot* shots, Enemy *enemies);
Shot *update_enemy_shots(Game *game, Shot *shots, SpaceShip *ship, uint16_t color);
uint8_t enemy_size(uint8_t type);
uint8_t count_enemies(Enemy *enemies);
Enemy *handle_dead_enemy(Game *game, SpaceShip *ship, Enemy *enemies, Enemy *deceased, uint16_t color);

#endif