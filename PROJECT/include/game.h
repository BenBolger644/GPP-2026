#ifndef GAME_H
#define GAME_H

#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "constants.h"

#include "player.h"
#include "hud.h"
#include "mediator.h"

#include "input_manager.h"
#include "command.h"

// defines the different turn states that the game can be in
typedef enum
{
    TURN_PLAYER,
    TURN_PLAYER_ACT,
    TURN_ALIEN,
    TURN_ALIEN_ACT,
    TURN_GAME_OVER
} TurnState;

// Define GameData struct
typedef struct
{
    Player player;
    Player alien; // for the enemy
    Hud hud;
    Score score;
    Mediator *mediator;
    Command activeCommand;
    TurnState turn; // Who and what turn is it
    float turnTimer; // the time taken for a character to attack
} GameData;

// Function prototypes
void InitGame(GameData *data);
void UpdateGame(GameData *data, float deltaTime);
void DrawGame(const GameData *data);
void CloseGame(GameData *data);

#endif // GAME_H