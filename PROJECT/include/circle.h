#ifndef CIRCLE_H
#define CIRCLE_H

#include <stdbool.h>

typedef struct
{
    float x; // x position of circles
    float y; // y position of circles
    float r; // radius of the circles
} Circle;

// function that returns true or false depending on if circles collided
bool collision(Circle a, Circle b); 

#endif