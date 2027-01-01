#include "enemy.h"

#include <M5Unified.h>
#include <stdlib.h>
#include "drawing.h"
#include "collision.h"

#define ENEMY_TIMER 100
#define SHOT_TIMER 200
#define ENEMY_SHOT_SIZE 5
#define ENEMY_SHOT_SPEED 2
#define KILL_STREAK 10

// Represents an enemy in numbers.
uint8_t enemy_bitmap[] = {24, 60, 102, 90, 90, 36, 102, 195};
uint16_t enemy_shot_color = M5.Lcd.color565(255, 0, 0);
/*
Each array contains the information about a villain.

Position 0: Speed
Position 1: Shooting pace
Position 2: #Lives
Position 3: Reward
Position 4: Nr of pixels
*/
uint8_t enemies_table[4][5] = { {0, 1, 1, 1, 4}, {1, 2, 2, 2, 4}, {2, 3, 3, 3, 4}, {3, 4, 6, 10, 5}};
uint16_t enemies_color_table[4] = {GREEN, RED, YELLOW, ORANGE};

// Returns the size of the enemy based on the type.
uint8_t enemy_size(uint8_t type){
    return 8 * enemies_table[type][4];
}

// Returns the award that you get for a certain enemy based on the type.
uint8_t enemy_reward (uint8_t type){
    return enemies_table[type][3];
}

// Creates an enemy with dynamic memory and returns the pointer.
Enemy *create_enemy(uint8_t idx){
    Enemy *new_enemy = (Enemy *) malloc(sizeof(Enemy));

    if(new_enemy == NULL){
        return NULL;
    }

    new_enemy->x = 0;
    new_enemy->y = 0;
    new_enemy->type = idx;
    new_enemy->shot_timer = random(0, SHOT_TIMER);
    new_enemy->lives = enemies_table[idx][2];
    new_enemy->next = NULL;

    return new_enemy;
}

// Adds the enemy to the list of enemies. It is added in the front.
Enemy *add_enemy(Enemy *enemies, Enemy *enemy){
    if (enemies == NULL){
        enemy->next = NULL;

        return enemy;
    }

    enemy->next = enemies;

    return enemy;
}

// Removes an enemy from a list. Recources are disposed.
Enemy *remove_enemy(Enemy *enemies, Enemy *enemy){

    if(enemies == NULL || enemy == NULL){
        return enemies;
    }

    // If the enemy to remove is at the start.
    if(enemies == enemy){
        Enemy *next = enemies->next;
        free(enemy);
        return next;
    }

    Enemy *current = enemies;

    while(current->next != NULL && current->next != enemy){
        current = current->next;
    }
    
    if(current->next == enemy){
        current->next = enemy->next;
        free(enemy);
    }

    return enemies;
}

// Goes trough every enemy and disposes resources.
Enemy *free_all_enemies(Enemy* enemies){

    if(enemies == NULL){
        return enemies;
    }

    Enemy *current = enemies;

    while(current != NULL){
        Enemy *next = current->next;
        free(current);
        current = next;
    }

    return NULL;
}

// Updates each enemy of the passed trough variable. Based on the type of enemy it will substract from y value.
// If it goes under 0, it is being removed, a possibly new head is being given back and resources are disposed through the other function.
Enemy *update_enemies(Game *game, SpaceShip *ship, Enemy *enemies, uint16_t space_color){
    if(enemies == NULL){
        return enemies;
    }

    Enemy *current = enemies;

    while(current != NULL){
        uint8_t current_sprite_size = enemies_table[current->type][4] * 8;

        remove_draw(current->x, current->y, current_sprite_size, space_color);
        int16_t p = current->y - enemies_table[current->type][0];


        if(p < 0){
            Enemy *next = current->next;
            uint8_t type = current->type;
            enemies = remove_enemy(enemies, current);
            current = next;

            if(type == 3){
                game->stage = STAGE_NORMAL;
                game->enemy_kill_count = 0;
            }

            if(ship->lives > 0){
                ship->lives -= 1;
            }

            if(ship->lives == 0){
                game->game_over = 1;
            }
        }
        else{
            current->y = p;
            current = current->next;
        }
    }

    return enemies;
}

// Function that draws every enemy based on the enemy list that is being passed through.
void draw_enemies(Enemy *enemies){
    if(enemies == NULL){
        return;
    }

    Enemy *current = enemies;

    while(current != NULL){
        draw(current->x, current->y, enemy_bitmap, enemies_table[current->type][4], enemies_color_table[current->type]);
        current = current->next;
    }
}

// Creates the boss player. 
Enemy *spawn_boss(Enemy *enemies){

    // The third is the boss
    Enemy *boss = create_enemy(3);
    if(boss == NULL){
        return enemies;
    }

    uint8_t sprite_size = enemy_size(3);
    uint8_t x = random(0, (M5.Lcd.width() - sprite_size + 1));
    uint8_t y = M5.Lcd.height() - sprite_size;

    boss->x = x;
    boss->y = y;

    enemies = add_enemy(enemies, boss);

    return enemies;
}

/*
Spawn enemy will create and add a new enemy to the list if the counter reaches the timer that was preset.

If it hasn't reached it, the counter is being incremented and then it is being returned.

If it reached, then we will spawn a random enemy (type 0 - 2), at a random x value, using the same y at the farthest point. 
It only spawns if there isn't already something there. 
*/
Enemy *spawn_enemy(Game *game, Enemy *enemies , SpaceShip ship){
    if(game->stage == STAGE_BOSS){
        return enemies;
    }
    else if(game->stage == STAGE_WAITING){
        if(enemies == NULL){
            enemies = spawn_boss(enemies);
            game->stage = enemies == NULL ? STAGE_WAITING : STAGE_BOSS;
        }

        return enemies;
    }
    else{
        if(game->spawn_counter != ENEMY_TIMER){
            game->spawn_counter += 1;
            return enemies;
        }

        game->spawn_counter = 0;
        uint8_t r = random(0, 3);

        Enemy *new_enemy = create_enemy(r);
        if(new_enemy == NULL){
            return enemies;
        }

        uint8_t sprite_size = (enemies_table[r][4] * 8);
        uint8_t x = random(0, (M5.Lcd.width() - sprite_size + 1));
        uint8_t y = M5.Lcd.height() - sprite_size;
        Enemy *current = enemies;

        while(current != NULL){
            uint8_t current_sprite_size = enemy_size(current->type);

            // Checks if it can be spawned on that position
            if(overlap(x, y, sprite_size, current->x, current->y, current_sprite_size)){
                free(new_enemy);
                return enemies;
            }

            current = current->next;
        }

        if(overlap(x, y, sprite_size, ship.x, ship.y, ship.dimension)){
            free(new_enemy);
            return enemies;
        }

        new_enemy->x = x;
        new_enemy->y = y;

        enemies = add_enemy(enemies, new_enemy);

        return new_enemy;
    }
}

/*
Will spawn shots fired by the enemies, based on the enemies own timer. 

If the timer is not reached for a certain enemy,
then we will just increment the timer, but not spawn a new shot for him.
*/
Shot *spawn_enemy_shots(Shot* shots, Enemy *enemies){
    Enemy *current = enemies;

    while(current != NULL){
        if(current->shot_timer > SHOT_TIMER){
            Shot *new_shot = create_shot();

            if(new_shot == NULL){
                break;
            }
            uint8_t sprite_size = enemy_size(current->type);

            new_shot->x = current->x + (sprite_size / 2);
            new_shot->y = current->y;

            shots = add_shot(shots, new_shot);
            current->shot_timer = 0;
        }
        else{
            current->shot_timer += enemies_table[current->type][1];
        }

        current = current->next;
    }

    return shots;
}

/*
Here we will update the shots of the enemies.

If they touch the spaceship, the ship loses a life and it might be game over.
*/
Shot *update_enemy_shots(Game *game, Shot *shots, SpaceShip *ship, uint16_t color){
    Shot *current = shots;

    while (current != NULL){
        Shot *next = current->next;
        remove_draw(current->x, current->y, ENEMY_SHOT_SIZE, color);

        int16_t y = current->y -2;

        if(y + ENEMY_SHOT_SIZE < 0){
            shots = remove_shot(shots, current);
        }
        else if(overlap(current->x, current->y - ENEMY_SHOT_SPEED, ENEMY_SHOT_SIZE, ship->x, ship->y, ship->dimension)){
            shots = remove_shot(shots, current);

            if(ship->lives > 0){
                ship->lives -= 1;
            }

            if(ship->lives == 0){
                game->game_over = 1;
            }
        }
        else{
            current->y -= ENEMY_SHOT_SPEED;
        }

        current = next;
    }

    return shots;
}

// Counts how many enemies are in the list.
uint8_t count_enemies(Enemy *enemies){
    if(enemies == NULL){
        return 0;
    }

    Enemy *current = enemies;
    uint8_t count = 0;

    while(current != NULL){
        count++;
        current = current->next;
    }

    return count;
}

/*
If an enemy dies it goes trough here. The game struct is used as the source of truth,
and we will take certrain actions based on the values inside. 

The  type 3 is the 4th enemy in our 2d array containing enemy information. It represents the big boss.
*/
Enemy *handle_dead_enemy(Game *game, SpaceShip *ship, Enemy *enemies, Enemy *deceased, uint16_t color){
    ship->score += enemy_reward(deceased->type);
    remove_draw(deceased->x, deceased->y, enemy_size(deceased->type), color);

    if(deceased->type == 3){
        game->stage = STAGE_NORMAL;
        game->enemy_kill_count = 0;
    }
    else if(deceased->type < 3){
        if(game->enemy_kill_count < KILL_STREAK){
            game->enemy_kill_count += 1;
        }
        if(game->enemy_kill_count >= KILL_STREAK){
            game->stage = STAGE_WAITING;
        }
    }

    enemies = remove_enemy(enemies, deceased);

    return enemies;
}