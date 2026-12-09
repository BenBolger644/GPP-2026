#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include "constants.h"

// Player Structure Data
typedef struct
{
    float x;
    float y;
    int r;
    int health;
    int maxHealth;
    float breathTimer;
    Color healthBarColor;
    Color color;
} Player;

// Player Behaviours
void Idle(Player *player, float deltaTime);

#endif
