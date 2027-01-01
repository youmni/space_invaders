#include <M5Unified.h>

#include <stdint.h>
#include "EEPROM.h"
#include "drawing.h"
#include "spaceship.h"
#include "enemy.h"
#include "collision.h"
#include "game.h"
#include "menu.h"

void update_spaceship_shots();
void critical_error();

#define SPACESHIP_SHOT_SPEED 2
#define SPACESHIP_SHOT_SIZE 5
#define SPACESHIP_HIGHSCORE 60000

uint16_t space_color = M5.Lcd.color565(25, 25, 112);

// Holds the coördinates of x and y. z is not really needed, but the accelerometer gives it back by default.
// This was taken over from wpo 8 exercise 4
float acc_x, acc_y, acc_z;
uint8_t menu_item = 0;

SpaceShip *ship = NULL;
Enemy *enemies = NULL;
Shot *enemy_shots = NULL;
Shot *spaceship_shots = NULL;
Game game;

void setup() {
  M5.begin();

  M5.Imu.init();
  Serial.begin(115200);
  Serial.flush();
  EEPROM.begin(512);

  M5.Lcd.fillScreen(space_color);

  ship = create_spaceship();

  if(ship == NULL){
    critical_error();
  }

  game.game_over = 0;
  game.enemy_kill_count = 0;
  game.stage = 0;
  game.game_over_shown = 0;
  game.pauze = 0;
  game.spawn_counter = 0;
}

void loop() {
  M5.update();
  delay(20);

  // This was taken over from wpo 8 exercise 4
  M5.Imu.getAccel(&acc_x, &acc_y, &acc_z);

  // checks if the user reached the highscore
  if(ship->score > SPACESHIP_HIGHSCORE){
    // same behavior as a game over if the highscore is reached
    game.game_over = 1;
  }

  if(game.pauze){
    handle_menu_input(&game, &menu_item, ship, &enemies, &enemy_shots, &spaceship_shots, space_color);
  }
  else if(M5.BtnB.wasPressed()){
    open_menu(&game, &menu_item);
  }
  else if(game.game_over && game.game_over_shown == 0 && game.pauze == 0){
    M5.Lcd.fillScreen(BLACK);

    enemies = free_all_enemies(enemies);
    spaceship_shots = free_all_shots(spaceship_shots);
    enemy_shots = free_all_shots(enemy_shots);

    M5.Display.setTextSize(3);
    M5.Display.setCursor(0, 0);
    M5.Display.printf("Score:\n\n");
    M5.Display.printf("%i", ship->score);

    game.game_over_shown = 1;
  }
  else if(game.game_over == 0 && game.pauze == 0){
    update_spaceship_position(acc_x, acc_y, ship, space_color);
    spaceship_shots = spawn_spaceship_shot(spaceship_shots, ship);
    update_spaceship_shots();

    enemies = update_enemies(&game, ship, enemies, space_color);
    enemies = spawn_enemy(&game, enemies, *ship);

    enemy_shots = spawn_enemy_shots(enemy_shots, enemies);
    enemy_shots = update_enemy_shots(&game, enemy_shots, ship, space_color);

    draw(ship->x, ship->y, space_ship_bitmap, ship->pxl_size, space_ship_color);
    draw_enemies(enemies);
    draw_shots(enemy_shots, enemy_shot_color);
    draw_shots(spaceship_shots, spaceship_shot_color);
  }
}

/*
Will check for each shot if it touches an enemy.

Reason why it is in main: affect both shots and enemies, so it wouldn't be a fit in neither of the files. 
This is the most accurate for me personally.
*/
void update_spaceship_shots(){
  Shot *current_shot = spaceship_shots;

  while(current_shot != NULL){

    remove_draw(current_shot->x, current_shot->y, SPACESHIP_SHOT_SIZE, space_color);

    Enemy *current_enemy = enemies;
    Shot *next_shot = current_shot->next;

    int16_t new_y = current_shot->y + SPACESHIP_SHOT_SPEED;
    int8_t collision = 0;

    while(current_enemy != NULL){
      Enemy *next_enemy = current_enemy->next;

      if(overlap(current_shot->x, new_y, SPACESHIP_SHOT_SIZE, current_enemy->x, current_enemy->y, enemy_size(current_enemy->type))){
        
        remove_draw(current_shot->x, current_shot->y, 8 * ENEMY_SHOT_SIZE, space_color);
        spaceship_shots = remove_shot(spaceship_shots, current_shot);
        current_enemy->lives -= 1;

        if(current_enemy->lives == 0){
          enemies = handle_dead_enemy(&game, ship, enemies, current_enemy, space_color);
        }

        collision = 1;
        break;
      }

      current_enemy = next_enemy;
    }

    if(!collision){
      current_shot->y = new_y;

      if(current_shot->y > M5.Lcd.height()){
        spaceship_shots = remove_shot(spaceship_shots, current_shot);
      }    
    }

    current_shot = next_shot;
  }
}

// In case of an error that is not fixable
void critical_error(){
  M5.Lcd.fillScreen(BLACK);

  M5.Display.setTextColor(RED);
  M5.Display.setTextSize(1);
  M5.Display.setCursor(20, 100);
  M5.Display.printf("Critical Error");

  while(1){
    delay(100);
  }
}