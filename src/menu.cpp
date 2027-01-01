#include "menu.h"

#include <M5Unified.h>
#include "shot.h"
#include "persistence.h"

#define NUMBER_OF_MENU_OPTIONS 4

void back(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color);

const char *menu_items[] = {"back", "save", "load", "reset"};

// Will draw the menu and highlight the currunt selected opton.
void draw_menu(uint8_t menu_option){
    M5.Lcd.fillScreen(BLACK);
    M5.Display.setTextSize(3);
    M5.Display.setCursor(0, 0);

    for(int i = 0; i < NUMBER_OF_MENU_OPTIONS; i++){
        M5.Display.setTextColor(i == menu_option ? RED : WHITE);
        M5.Display.printf("%s\n\n", menu_items[i]);

        M5.Display.setTextColor(WHITE);
    }
}

// Will pauze the game, so that the actual game stops running. It will draw the innitial menu.
void open_menu(Game *game, uint8_t *menu_option){
    game->pauze = 1;
    *menu_option = 0;

    draw_menu(*menu_option);
}

// Handles the selected input.
void handle_menu_input(Game *game, uint8_t *menu_option, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color){
    if(M5.BtnA.wasPressed()){
        *menu_option = *menu_option < NUMBER_OF_MENU_OPTIONS - 1 ? *menu_option + 1 : 0;
        draw_menu(*menu_option);
    }

    if(M5.BtnB.wasPressed()){
        switch (*menu_option){
            case BACK:
                back(game, ship, enemies, enemy_shots, spaceship_shots, color);
                break;

            case SAVE:
                M5.Display.setTextSize(1);
                M5.Display.setCursor(0, 200);

                if(save(game, ship, *enemies)){
                    M5.Display.setTextColor(GREEN);
                    M5.Display.printf("saved succesfully");
                }
                else{
                    M5.Display.setTextColor(RED);
                    M5.Display.printf("saved unsuccesfully");
                }
                break;
            
            case LOAD:
                if (load(game, ship, enemies, enemy_shots, spaceship_shots))
                {
                    game->pauze = 0;
                    game->game_over = 0;
                    game->game_over_shown = 0;
                    M5.Lcd.fillScreen(color);
                }
                else{
                    M5.Display.setTextSize(1);
                    M5.Display.setCursor(0, 200);
                    M5.Display.setTextColor(RED);
                    M5.Display.printf("loaded unsuccesfully"); 
                }
                break;
            
            case RESET:
                reset(game, ship, enemies, enemy_shots, spaceship_shots, color);
                break;
            
            default:
                break;
        }
    }
}

// handles going back from the menu
void back(Game *game, SpaceShip *ship, Enemy **enemies, Shot **enemy_shots, Shot **spaceship_shots, uint16_t color){
    if(game->game_over){
        reset(game, ship, enemies, enemy_shots, spaceship_shots, color);
        game->game_over = 0;
        game->game_over_shown = 0;
    }
    else{
        game->pauze = 0;
        M5.Lcd.fillScreen(color);
    }
}