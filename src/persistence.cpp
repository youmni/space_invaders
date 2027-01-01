#include "persistence.h"

#include <M5Unified.h>
#include "EEPROM.h"
#include "shot.h"

/*
Saved: 1 bit (if there is already a save)
Stage: 2 bits
Enemy kill count: 4 bits
Spawn counter: 8 bits
Spaceship x: 8 bits
Spaceship y: 8 bits
Spaceship lives: 4 bits
Spaceship score: 16 bits
Enemy count: 5 bits

Each enemy is encoded seperatly:

Enemy x: 8 bits
Enemy y: 8 bits
Enemy type: 2 bits
Enemy timer: 8 bits
Enemy lives: 3 bits

*/
uint8_t save(Game *game, SpaceShip *ship, Enemy *enemies){

    uint8_t enemies_length = count_enemies(enemies);

    if(enemies_length > 31 || ship == NULL || game->game_over){
        return 0;
    }

    // It is done in 2 steps, because score is only a uint16_t by itself, so the bitshift would be too big.
    uint64_t score = ship->score;
    score = score << 40;

    uint64_t spawn_ctr = game->spawn_counter;
    spawn_ctr = spawn_ctr << 32;

    uint64_t ship_x = ship->x;
    ship_x = ship_x << 24;

    uint64_t ship_y = ship->y;
    ship_y = ship_y << 16;

    uint64_t enemy_kill_count = game->enemy_kill_count;
    enemy_kill_count = enemy_kill_count << 12;

    uint64_t ship_lives = ship->lives;
    ship_lives = ship_lives << 8;

    uint64_t enemy_count = enemies_length << 3;
    uint64_t stage = game->stage << 1;
    uint64_t saved = 0;

    uint64_t encoded = score | spawn_ctr | ship_x | ship_y | enemy_kill_count | ship_lives | enemy_count | stage | saved;

    uint32_t address = 0;

    for(int i = 0; i < 7; i++){
        EEPROM.write(address++, (encoded >> (i * 8)));
    }

    if(enemies_length > 0){
        Enemy *current = enemies;

        while(current != NULL){
            uint32_t enemy_x = current->x;
            enemy_x = enemy_x << 21;

            uint32_t enemy_y = current->y;
            enemy_y = enemy_y << 13;

            uint32_t enemy_timer = current->shot_timer;
            enemy_timer = enemy_timer << 5;

            uint32_t enemy_lives = current->lives << 2;
            uint32_t enemy_type = current->type;

            uint32_t encoded_enemy = enemy_x | enemy_y | enemy_timer | enemy_lives | enemy_type;

            for(int i = 0; i < 4; i++){
                EEPROM.write(address++, (encoded_enemy >> (i * 8)));
            }

            current = current->next;
        }
    }

    return 1;
}

/*
Loads the game in from a previous save. 

Everything is first stored in a temp value, and only when everything goes perfectly, then those become the real ones.
It is structured like this, because when something goes wrong and you would have already started changing stuff, then it becomes hard to undo it.

To know how many bits each field is, please check the 'save' function and it comments.
*/
uint8_t load(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots){
    uint64_t encoded = 0;
    uint32_t address = 0;

    // from 0 - 7 (excluded) because we save 56 bits (7 bytes)
    for(int i = 0; i < 7; i++){
        // the cast is done because read gives back a uint8_t, and the bitshift would not work with it.
        encoded = encoded | (uint64_t) EEPROM.read(address++) << (i * 8);
    }

    if((encoded & 0b1) == 1){
        return 0;
    }

    uint8_t enemies_length = (encoded >> 3) & 0b11111;
    Game temp_game = *game;
    SpaceShip temp_ship = *ship;
    Enemy *temp_enemies = NULL;

    temp_game.stage = (encoded >> 1) & 0b11;
    temp_game.enemy_kill_count = (encoded >> 12) & 0b1111;
    temp_game.spawn_counter = (encoded >> 32) & 0b11111111;
    temp_game.game_over = 0;
    temp_game.game_over_shown = 0;

    temp_ship.x = (encoded >> 24) & 0b11111111;
    temp_ship.y = (encoded >> 16) & 0b11111111;
    temp_ship.score = (encoded >> 40) & 0xFFFF;
    temp_ship.lives = (encoded >> 8) & 0b1111;

    if(enemies_length > 0){

        for(int i = 0; i < enemies_length; i++){
            uint32_t encoded_enemy = 0;

            for(int j = 0; j < 4; j++){
                // the cast is done because read gives back a uint8_t, and the bitshift would not work with it.
                encoded_enemy = encoded_enemy | (uint32_t) EEPROM.read(address++) << (j * 8);
            }

            uint8_t type = encoded_enemy & 0b11;

            Enemy *new_current = create_enemy(type);

            if(new_current == NULL){
                return 0;
            }

            new_current->x = (encoded_enemy >> 21) & 0b11111111;
            new_current->y = (encoded_enemy >> 13) & 0b11111111;
            new_current->lives = (encoded_enemy >> 2) & 0b111;
            new_current->type = type;
            new_current->shot_timer = (encoded_enemy >> 5) & 0b11111111;

            temp_enemies = add_enemy(temp_enemies, new_current);
        }
    }

    *enemies = free_all_enemies(*enemies);
    *enemy_shots = free_all_shots(*enemy_shots);
    *spaceship_shots = free_all_shots(*spaceship_shots);

    *game = temp_game;
    *ship = temp_ship;
    *enemies = temp_enemies;

    return 1;
}

// resets the game
void reset(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color){
    game->enemy_kill_count = 0;
    game->stage = STAGE_NORMAL;
    game->game_over = 0;
    game->game_over_shown = 0;

    ship->score = 0;
    ship->lives = 10;
    ship->x = 0;
    ship->y = 0;

    *enemies = free_all_enemies(*enemies);
    *enemy_shots = free_all_shots(*enemy_shots);
    *spaceship_shots = free_all_shots(*spaceship_shots);

    game->pauze = 0;
    M5.Lcd.fillScreen(color);
}