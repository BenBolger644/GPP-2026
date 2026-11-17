#ifndef GAME_H
#define GAME_H

#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "constants.h"
#include "game_object.h"

// Game data structure
typedef struct GameData
{
	Player player;		// Player circle
	NPC npcs[NUM_NPCS]; // Array of NPCs (Non-Player Characters / could also be obstacles)

	int points;			  // Game Points
	int collisionCounter; // Counter for collisions
	char message[200];	  // Message buffer for collision status

	c2Ray aimRay;
	c2v lastRayDir; // holds the direction when the mouse isn't moving this frame
	float rayHitDistance;
	bool rayHitSomething;
	int rayHitNpcIndex; // which NPC index the ray is hitting, -1 if none
} GameData;

// Function prototypes
void InitGame(GameData *data);
void UpdateGame(GameData *data);
void DrawGame(const GameData *data);
void CloseGame(GameData *data);

#endif // GAME_H