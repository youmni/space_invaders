#include "collision.h"

// Calculates if there is any overlap between 2 points.
uint8_t overlap(uint8_t x1, uint8_t y1, int8_t d1, uint8_t x2, uint8_t y2, uint8_t d2){
    if(x1 < x2 + d2 && x2 < x1 + d1 && y1 < y2 + d2 && y2 < y1 + d1 ){
        return 1;
    }

    return 0;
}