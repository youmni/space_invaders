#ifndef GAME_H
#define GAME_H

#include <stdint.h>

// The game struct contains general information abou the game.
typedef struct game {
    uint8_t stage;
    uint8_t enemy_kill_count;
    uint8_t game_over;
    uint8_t game_over_shown;
    uint8_t pauze;
    uint8_t spawn_counter;
} Game;

enum stages {
    STAGE_NORMAL,
    STAGE_WAITING,
    STAGE_BOSS
};

#endif