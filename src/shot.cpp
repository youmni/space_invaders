#include "shot.h"

#include <M5Unified.h>
#include <stdlib.h>
#include "drawing.h"

// Creates a new shot dynamiclly and gives back the pointer.
Shot *create_shot(){
    Shot *new_shot = (Shot *) malloc(sizeof(Shot));

    if(new_shot == NULL){
        return NULL;
    }

    new_shot->x = 0;
    new_shot->y = 0;
    new_shot->next = NULL;

    return new_shot;
}

// Adds the new_shot to the list of shots. It is added in the front.
Shot *add_shot(Shot *shots, Shot *new_shot){
    if (shots == NULL){
        new_shot->next = NULL;

        return new_shot;
    }

    new_shot->next = shots;

    return new_shot;
}

// Removes a shot from a list. Recources are disposed.
Shot *remove_shot(Shot *shots, Shot *shot){

    if(shots == NULL || shot == NULL){
        return shots;
    }

    // If the shot to remove is at the start.
    if(shots == shot){
        Shot *next = shots->next;
        free(shot);
        return next;
    }

    Shot *current = shots;

    while(current->next != NULL && current->next != shot){
        current = current->next;
    }
    
    if(current->next == shot){
        current->next = shot->next;
        free(shot);
    }

    return shots;
}

// Goes trough every shot and disposes resources.
Shot *free_all_shots(Shot* shots){

    if(shots == NULL){
        return shots;
    }

    Shot *current = shots;

    while(current != NULL){
        Shot *next = current->next;
        free(current);
        current = next;
    }

    return NULL;
}

// Function that draws every shot based on what is being passed trough.
void draw_shots(Shot *shots, uint16_t color){
    if(shots == NULL){
        return;
    }

    Shot *current = shots;

    while(current != NULL){
        M5.Lcd.fillRect(current->x, current->y, 5, 5, color);
        current = current->next;
    }
}