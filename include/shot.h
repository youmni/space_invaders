#ifndef SHOT_H
#define SHOT_H

#include <stdint.h>

typedef struct shot {
    int16_t x;
    int16_t y;
    struct shot *next;
} Shot;

Shot *create_shot();
Shot *add_shot(Shot *shots, Shot *new_shot);
Shot *remove_shot(Shot *shots, Shot *shot);
Shot *free_all_shots(Shot* shots);
void draw_shots(Shot *shots, uint16_t color);

#endif