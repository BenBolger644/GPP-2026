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
    float speed;
    int health;
    float breathTimer;
    Color color;
    Vector2 facing; // Direction of the last movement (Added for Dash and to make it different from DODGE)
} Player;

// Player Behaviours
void Idle(Player *player, float deltaTime);
void MoveUp(Player *player, float deltaTime);
void MoveDown(Player *player, float deltaTime);
void MoveLeft(Player *player, float deltaTime);
void MoveRight(Player *player, float deltaTime);

void Jump(Player *player, float deltaTime);
void Fire(Player *player, float deltaTime);
void Dodge(Player *player, float deltaTime);
void Dash(Player *player, float deltaTime);

void JumpFire(Player *player, float deltaTime);
void MoveUpFire(Player *player, float deltaTime);
void DashFire(Player *player, float deltaTime);

void ClampPlayerOnScreen(Player *player); // Player stays within screen bounds

#endif
